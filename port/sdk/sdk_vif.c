#include "sdk_vif.h"

#include "gs_translate.h"

#include <string.h>

#define VU1_QWORDS (VU1_MEM_SIZE / 16u)
/* A microprogram that runs this long has no end. */
#define MAX_PAIRS (1u << 22)
/* The longest data a code carries: MPG's 256 pairs, or UNPACK's 256 qwords. */
#define MAX_DATA 1024

static struct {
    struct vu1 vu;
    struct gs_translator *t;
    uint32_t cl, wl, mode, mask, row[4], col[4];
    uint32_t base, offset, tops, itops, dbf;
    uint32_t direct; /* qwords of DIRECT data still to come */
    int align;       /* ... which start at the next qword of memory */
    uint32_t qword[4], qword_words;
    uint32_t code, need, got; /* the code waiting for data */
    uint32_t data[MAX_DATA];
    int loaded, started;
    int changed; /* micro memory was written since `program` was looked up */
    const struct sdk_vif_program *program;
    struct sdk_vif_stats stats;
} vif;

static const struct sdk_vif_program *programs;
static int program_count;

void sdk_vif_set_programs(const struct sdk_vif_program *list, int count)
{
    programs = list;
    program_count = count;
    vif.changed = 1;
}

/* The registered translation of what micro memory holds, or NULL. */
static const struct sdk_vif_program *find_program(void)
{
    const struct sdk_vif_program *best = NULL;

    for (int i = 0; i < program_count; i++) {
        const struct sdk_vif_program *p = &programs[i];

        if (p->size && p->size <= VU1_MICRO_SIZE && (!best || p->size > best->size) &&
            !memcmp(vif.vu.micro, p->micro, p->size))
            best = p;
    }
    return best;
}

static void kick(void *ctx, const uint8_t *packet, size_t size)
{
    (void)ctx;
    if (vif.t)
        gs_translator_gif(vif.t, 1, packet, size);
}

void sdk_vif_reset(void)
{
    memset(&vif, 0, sizeof(vif));
    vif.cl = vif.wl = 1;
    vif.vu.kick = kick;
    vu1_reset(&vif.vu);
    vif.started = 1;
    vif.changed = 1;
}

const struct sdk_vif_stats *sdk_vif_stats(void)
{
    return &vif.stats;
}

struct vu1 *sdk_vif_vu1(void)
{
    return &vif.vu;
}

int sdk_vif_in_direct(void)
{
    return vif.direct != 0;
}

static void run(uint32_t pc, int resume)
{
    int ended;

    vif.vu.top = vif.tops;
    vif.vu.itop = vif.itops;
    vif.dbf ^= 1;
    vif.tops = (vif.base + (vif.dbf ? vif.offset : 0)) & 0x3FF;
    if (!vif.loaded) {
        vif.stats.ignored++;
        return;
    }
    vif.stats.runs++;
    if (vif.changed) {
        vif.program = find_program();
        vif.changed = 0;
    }
    if (vif.program) {
        vif.stats.translated++;
        if (resume)
            vif.program->cont(&vif.vu);
        else
            vif.program->call(&vif.vu, pc);
        return;
    }
    ended = resume ? vu1_continue(&vif.vu, MAX_PAIRS) : vu1_run(&vif.vu, pc, MAX_PAIRS);
    if (ended)
        vif.stats.ignored++;
}

/* Data words UNPACK `code` reads: in a filling write (CL < WL) only the first
 * CL of every WL vectors come from the stream. */
static uint32_t unpack_words(uint32_t code)
{
    uint32_t cmd = code >> 24, num = (code >> 16) & 0xFF, vn = (cmd >> 2) & 3, vl = cmd & 3;
    uint32_t bytes = vl == 3 ? 2 : (vn + 1) * (4u >> vl);

    if (!num)
        num = 256;
    if (vif.cl < vif.wl) {
        uint32_t tail = num % vif.wl;
        num = vif.cl * (num / vif.wl) + (tail < vif.cl ? tail : vif.cl);
    }
    return (num * bytes + 3) / 4;
}

static uint32_t element(const uint8_t *p, uint32_t vl, int usn)
{
    if (vl == 0) {
        uint32_t v;
        memcpy(&v, p, 4);
        return v;
    }
    if (vl == 1) {
        uint16_t v;
        memcpy(&v, p, 2);
        return usn ? v : (uint32_t)(int16_t)v;
    }
    return usn ? *p : (uint32_t)(int8_t)*p;
}

/* The usual UNPACK: no mask, no offset mode, no filling. `vn`, `vl` and `usn`
 * are constants at each use, so each format gets its own loop. */
static inline __attribute__((always_inline)) void unpack_plain(const uint8_t *in, uint32_t addr, uint32_t num,
    uint32_t vn, uint32_t vl, int usn)
{
    uint32_t size = 4u >> vl, k = 0, skip = vif.cl - vif.wl;

    for (uint32_t n = 0; n < num; n++) {
        uint32_t v[4] = { 0, 0, 0, 0 };

        for (uint32_t f = 0; f <= vn; f++, in += size)
            v[f] = element(in, vl, usn);
        if (vn == 0)
            v[1] = v[2] = v[3] = v[0];
        else if (vn == 1)
            v[2] = v[0], v[3] = v[1];
        memcpy(vif.vu.mem + (addr % VU1_QWORDS) * 16, v, 16);
        addr++;
        if (++k == vif.wl) {
            k = 0;
            addr += skip;
        }
    }
}

static void unpack(uint32_t code)
{
    uint32_t cmd = code >> 24, num = (code >> 16) & 0xFF, vn = (cmd >> 2) & 3, vl = cmd & 3;
    uint32_t addr = code & 0x3FF, size = 4u >> vl, k = 0;
    const uint8_t *in = (const uint8_t *)vif.data;
    int usn = (code >> 14) & 1, masked = (cmd >> 4) & 1;

    if (!num)
        num = 256;
    if (code & 0x8000)
        addr += vif.tops;
    if (!masked && !vif.mode && vif.cl >= vif.wl && vl != 3) {
#define PLAIN(vn_, vl_) \
    case (vn_) * 4 + (vl_): \
        if (usn) \
            unpack_plain(in, addr, num, vn_, vl_, 1); \
        else \
            unpack_plain(in, addr, num, vn_, vl_, 0); \
        return
        switch (cmd & 0xF) {
            PLAIN(0, 0);
            PLAIN(0, 1);
            PLAIN(0, 2);
            PLAIN(1, 0);
            PLAIN(1, 1);
            PLAIN(1, 2);
            PLAIN(2, 0);
            PLAIN(2, 1);
            PLAIN(2, 2);
            PLAIN(3, 0);
            PLAIN(3, 1);
            PLAIN(3, 2);
        }
#undef PLAIN
    }
    for (uint32_t n = 0; n < num; n++) {
        uint32_t v[4] = { 0, 0, 0, 0 }, cycle = k < 3 ? k : 3;
        int input = vif.cl >= vif.wl || k < vif.cl;

        if (input && vl == 3) { /* V4-5: a 16-bit colour */
            uint16_t c;
            memcpy(&c, in, 2);
            in += 2;
            v[0] = (c & 0x1Fu) << 3;
            v[1] = ((c >> 5) & 0x1Fu) << 3;
            v[2] = ((c >> 10) & 0x1Fu) << 3;
            v[3] = (uint32_t)(c >> 15) << 7;
        } else if (input) {
            for (uint32_t f = 0; f <= vn; f++, in += size)
                v[f] = element(in, vl, usn);
            if (vn == 0)
                v[1] = v[2] = v[3] = v[0];
            else if (vn == 1)
                v[2] = v[0], v[3] = v[1];
        }
        for (uint32_t f = 0; f < 4; f++) {
            uint32_t m = masked ? (vif.mask >> (8 * cycle + 2 * f)) & 3 : 0, value;

            if (m == 3)
                continue; /* write protected */
            if (m == 1) {
                value = vif.row[f];
            } else if (m == 2) {
                value = vif.col[cycle];
            } else {
                value = v[f];
                if (vif.mode == 1 || vif.mode == 2)
                    value += vif.row[f];
                if (vif.mode == 2)
                    vif.row[f] = value;
            }
            memcpy(vif.vu.mem + (addr % VU1_QWORDS) * 16 + 4 * f, &value, 4);
        }
        addr++;
        if (++k == vif.wl) {
            k = 0;
            if (vif.cl > vif.wl)
                addr += vif.cl - vif.wl;
        }
    }
}

/* The code's data is all here. */
static void finish(void)
{
    uint32_t cmd = (vif.code >> 24) & 0x7F;

    if (cmd >= 0x60) {
        unpack(vif.code & 0x7FFFFFFFu); /* without the interrupt bit */
    } else if (cmd == 0x20) {
        vif.mask = vif.data[0];
    } else if (cmd == 0x30) {
        memcpy(vif.row, vif.data, sizeof(vif.row));
    } else if (cmd == 0x31) {
        memcpy(vif.col, vif.data, sizeof(vif.col));
    } else { /* MPG, to pair `imm` of micro memory */
        uint32_t at = (vif.code & 0xFFFF) * 8;
        for (uint32_t i = 0; i < vif.got * 4; i += 4, at += 4)
            memcpy(vif.vu.micro + at % VU1_MICRO_SIZE, (const uint8_t *)vif.data + i, 4);
        vif.loaded = 1;
        vif.changed = 1;
    }
    vif.need = vif.got = 0;
}

static void vif_code(uint32_t w)
{
    uint32_t cmd = (w >> 24) & 0x7F, num = (w >> 16) & 0xFF, imm = w & 0xFFFF;

    vif.code = w & 0x7FFFFFFFu;
    switch (cmd) {
    case 0x01: /* STCYCL */
        vif.cl = imm & 0xFF;
        vif.wl = imm >> 8;
        if (!vif.wl)
            vif.wl = 256;
        break;
    case 0x02: /* OFFSET */
        vif.offset = imm & 0x3FF;
        vif.dbf = 0;
        vif.tops = vif.base;
        break;
    case 0x03: /* BASE */
        vif.base = imm & 0x3FF;
        break;
    case 0x04: /* ITOP */
        vif.itops = imm & 0x3FF;
        break;
    case 0x05: /* STMOD */
        vif.mode = imm & 3;
        break;
    case 0x14: /* MSCAL */
    case 0x15: /* MSCALF */
        run(imm, 0);
        break;
    case 0x17: /* MSCNT */
        run(0, 1);
        break;
    case 0x20: /* STMASK */
        vif.need = 1;
        break;
    case 0x30: /* STROW */
    case 0x31: /* STCOL */
        vif.need = 4;
        break;
    case 0x4A: /* MPG: num pairs of microcode */
        vif.need = (num ? num : 256) * 2;
        break;
    case 0x50: /* DIRECT; its data starts at the next qword */
    case 0x51: /* DIRECTHL */
        vif.direct = imm ? imm : 0x10000;
        vif.align = 1;
        break;
    default:
        if (cmd >= 0x60) {
            vif.need = unpack_words(w);
            if (!vif.need)
                finish(); /* a fill with nothing from the stream */
        }
        /* The rest (NOP, FLUSH, MARK, MSKPATH3) only order the hardware. */
        break;
    }
}

void sdk_vif_feed(struct gs_translator *t, const uint8_t *data, uint32_t words, uint32_t at)
{
    if (!vif.started)
        sdk_vif_reset();
    vif.t = t;
    for (uint32_t i = 0; i < words; i++, data += 4) {
        uint32_t w;

        memcpy(&w, data, 4);
        if (vif.need) { /* the code's data, as much as is here */
            uint32_t n = vif.need - vif.got < words - i ? vif.need - vif.got : words - i;

            memcpy(vif.data + vif.got, data, (size_t)n * 4);
            vif.got += n;
            i += n - 1;
            data += (size_t)(n - 1) * 4;
            if (vif.got == vif.need)
                finish();
        } else if (vif.direct) {
            if (vif.align && ((at + i) & 3))
                continue;
            vif.align = 0;
            if (!vif.qword_words && words - i >= 4) { /* whole qwords at once */
                uint32_t n = (words - i) / 4 < vif.direct ? (words - i) / 4 : vif.direct;

                if (vif.t)
                    gs_translator_gif(vif.t, 2, data, (size_t)n * 16);
                vif.direct -= n;
                vif.stats.direct += n;
                i += n * 4 - 1;
                data += (size_t)(n * 4 - 1) * 4;
                continue;
            }
            vif.qword[vif.qword_words++] = w;
            if (vif.qword_words == 4) {
                if (vif.t)
                    gs_translator_gif(vif.t, 2, (const uint8_t *)vif.qword, 16);
                vif.qword_words = 0;
                vif.direct--;
                vif.stats.direct++;
            }
        } else {
            vif_code(w);
        }
    }
}
