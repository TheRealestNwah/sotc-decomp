#include "vu1.h"

#include "vu1_ops.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* ---- instruction fields ---- */

#define DEST(w) (((w) >> 21) & 15u) /* bit 3 = x ... bit 0 = w */
#define FT(w) (((w) >> 16) & 31u)
#define FS(w) (((w) >> 11) & 31u)
#define FD(w) (((w) >> 6) & 31u)
#define BC(w) ((w) & 3u)
#define FSF(w) (((w) >> 21) & 3u)
#define FTF(w) (((w) >> 23) & 3u)
#define IMM11(w) ((int32_t)((w) << 21) >> 21)
#define IMM5(w) ((int32_t)((w) << 21) >> 27)
#define IMM15(w) ((((w) >> 10) & 0x7800u) | ((w) & 0x7FFu))
#define IMM12(w) ((((w) >> 10) & 0x800u) | ((w) & 0x7FFu))
#define IMM24(w) ((w) & 0xFFFFFFu)

#define FIELD_ON(dest, i) (((dest) >> (3 - (i))) & 1u)

/* Upper flag bits. */
#define UPPER_I (1u << 31)
#define UPPER_E (1u << 30)

#define FMAC_LATENCY 4u
#define DIV_LATENCY 7u
#define RSQRT_LATENCY 13u

/* Upper opcodes: bits 0-5, and the 0x3C-0x3F table indexed by bits 6-10:0-1. */
enum {
    U_ADDBC = 0x00,
    U_SUBBC = 0x04,
    U_MADDBC = 0x08,
    U_MSUBBC = 0x0C,
    U_MAXBC = 0x10,
    U_MINIBC = 0x14,
    U_MULBC = 0x18,
    U_MULQ = 0x1C,
    U_MAXI = 0x1D,
    U_MULI = 0x1E,
    U_MINII = 0x1F,
    U_ADDQ = 0x20,
    U_MADDQ = 0x21,
    U_ADDI = 0x22,
    U_MADDI = 0x23,
    U_SUBQ = 0x24,
    U_MSUBQ = 0x25,
    U_SUBI = 0x26,
    U_MSUBI = 0x27,
    U_ADD = 0x28,
    U_MADD = 0x29,
    U_MUL = 0x2A,
    U_MAX = 0x2B,
    U_SUB = 0x2C,
    U_MSUB = 0x2D,
    U_OPMSUB = 0x2E,
    U_MINI = 0x2F
};

enum {
    US_ADDABC = 0x00,
    US_SUBABC = 0x04,
    US_MADDABC = 0x08,
    US_MSUBABC = 0x0C,
    US_ITOF = 0x10,
    US_FTOI = 0x14,
    US_MULABC = 0x18,
    US_MULAQ = 0x1C,
    US_ABS = 0x1D,
    US_MULAI = 0x1E,
    US_CLIP = 0x1F,
    US_ADDAQ = 0x20,
    US_MADDAQ = 0x21,
    US_ADDAI = 0x22,
    US_MADDAI = 0x23,
    US_SUBAQ = 0x24,
    US_MSUBAQ = 0x25,
    US_SUBAI = 0x26,
    US_MSUBAI = 0x27,
    US_ADDA = 0x28,
    US_MADDA = 0x29,
    US_MULA = 0x2A,
    US_SUBA = 0x2C,
    US_MSUBA = 0x2D,
    US_OPMULA = 0x2E,
    US_NOP = 0x2F
};

/* Lower opcodes: bits 25-31. */
enum {
    L_LQ = 0x00,
    L_SQ = 0x01,
    L_ILW = 0x04,
    L_ISW = 0x05,
    L_IADDIU = 0x08,
    L_ISUBIU = 0x09,
    L_FCEQ = 0x10,
    L_FCSET = 0x11,
    L_FCAND = 0x12,
    L_FCOR = 0x13,
    L_FSEQ = 0x14,
    L_FSSET = 0x15,
    L_FSAND = 0x16,
    L_FSOR = 0x17,
    L_FMEQ = 0x18,
    L_FMAND = 0x1A,
    L_FMOR = 0x1B,
    L_FCGET = 0x1C,
    L_B = 0x20,
    L_BAL = 0x21,
    L_JR = 0x24,
    L_JALR = 0x25,
    L_IBEQ = 0x28,
    L_IBNE = 0x29,
    L_IBLTZ = 0x2C,
    L_IBGTZ = 0x2D,
    L_IBLEZ = 0x2E,
    L_IBGEZ = 0x2F,
    L_OP = 0x40
};

/* Lower 0x40 group: bits 0-5, and the 0x3C-0x3F table indexed by bits 6-10:0-1. */
enum { LO_IADD = 0x30, LO_ISUB = 0x31, LO_IADDI = 0x32, LO_IAND = 0x34, LO_IOR = 0x35 };

enum {
    LS_MOVE = 0x30,
    LS_MR32 = 0x31,
    LS_LQI = 0x34,
    LS_SQI = 0x35,
    LS_LQD = 0x36,
    LS_SQD = 0x37,
    LS_DIV = 0x38,
    LS_SQRT = 0x39,
    LS_RSQRT = 0x3A,
    LS_WAITQ = 0x3B,
    LS_MTIR = 0x3C,
    LS_MFIR = 0x3D,
    LS_ILWR = 0x3E,
    LS_ISWR = 0x3F,
    LS_RNEXT = 0x40,
    LS_RGET = 0x41,
    LS_RINIT = 0x42,
    LS_RXOR = 0x43,
    LS_MFP = 0x64,
    LS_XTOP = 0x68,
    LS_XITOP = 0x69,
    LS_XGKICK = 0x6C,
    LS_ESADD = 0x70,
    LS_ERSADD = 0x71,
    LS_ELENG = 0x72,
    LS_ERLENG = 0x73,
    LS_EATANXY = 0x74,
    LS_EATANXZ = 0x75,
    LS_ESUM = 0x76,
    LS_ESQRT = 0x78,
    LS_ERSQRT = 0x79,
    LS_ERCPR = 0x7A,
    LS_WAITP = 0x7B,
    LS_ESIN = 0x7C,
    LS_EATAN = 0x7D,
    LS_EEXP = 0x7E
};

static unsigned special_index(uint32_t w)
{
    return ((w >> 4) & 0x7Cu) | (w & 3u);
}

static unsigned upper_op(uint32_t w)
{
    return (w & 0x3Cu) == 0x3Cu ? 0x100u | special_index(w) : (w & 0x3Fu);
}

static unsigned lower_op(uint32_t w)
{
    unsigned op = w >> 25;
    if (op != L_OP)
        return op;
    return (w & 0x3Cu) == 0x3Cu ? 0x200u | special_index(w) : 0x100u | (w & 0x3Fu);
}

/* ---- names, for the disassembler ---- */

static const char *const bc_names = "xyzw";

static const char *upper_name(unsigned op)
{
    static const char *const base[0x30] = {
        "addx",  "addy",  "addz",  "addw",  "subx",  "suby",  "subz",  "subw",  "maddx", "maddy", "maddz", "maddw",
        "msubx", "msuby", "msubz", "msubw", "maxx",  "maxy",  "maxz",  "maxw",  "minix", "miniy", "miniz", "miniw",
        "mulx",  "muly",  "mulz",  "mulw",  "mulq",  "maxi",  "muli",  "minii", "addq",  "maddq", "addi",  "maddi",
        "subq",  "msubq", "subi",  "msubi", "add",   "madd",  "mul",   "max",   "sub",   "msub",  "opmsub", "mini",
    };
    static const char *const special[0x30] = {
        "addax",  "adday",  "addaz",  "addaw",  "subax",  "subay",  "subaz",  "subaw",  "maddax", "madday",
        "maddaz", "maddaw", "msubax", "msubay", "msubaz", "msubaw", "itof0",  "itof4",  "itof12", "itof15",
        "ftoi0",  "ftoi4",  "ftoi12", "ftoi15", "mulax",  "mulay",  "mulaz",  "mulaw",  "mulaq",  "abs",
        "mulai",  "clipw",  "addaq",  "maddaq", "addai",  "maddai", "subaq",  "msubaq", "subai",  "msubai",
        "adda",   "madda",  "mula",   NULL,     "suba",   "msuba",  "opmula", "nop",
    };
    if (op & 0x100u)
        return (op & 0xFFu) < 0x30 ? special[op & 0xFFu] : NULL;
    return op < 0x30 ? base[op] : NULL;
}

/* ---- pipeline helpers ---- */

static void commit_flags(struct vu1 *vu)
{
    while (vu->flags_count && vu->flags_q[vu->flags_head].ready <= vu->cycle) {
        const struct vu1_pending_flags *f = &vu->flags_q[vu->flags_head];
        vu->mac = f->mac;
        vu->status = (vu->status & ~0xFu) | f->status | (f->status << 6);
        vu->flags_head = (vu->flags_head + 1) & 15u;
        vu->flags_count--;
    }
    while (vu->clip_count && vu->clip_ready[vu->clip_head] <= vu->cycle) {
        vu->clip = vu->clip_value[vu->clip_head];
        vu->clip_head = (vu->clip_head + 1) & 7u;
        vu->clip_count--;
    }
    if (vu->q_pending && vu->q_ready <= vu->cycle) {
        vu->q = vu->q_next;
        vu->q_pending = 0;
    }
    if (vu->p_pending && vu->p_ready <= vu->cycle) {
        vu->p = vu->p_next;
        vu->p_pending = 0;
    }
}

/* The clipping flag as the next CLIP will shift it: the newest value, arrived or not. */
static uint32_t newest_clip(const struct vu1 *vu)
{
    if (!vu->clip_count)
        return vu->clip;
    return vu->clip_value[(vu->clip_head + vu->clip_count - 1) & 7u];
}

static void push_flags(struct vu1 *vu, uint64_t ready, uint32_t mac)
{
    uint32_t status = 0;
    if (mac & 0x000Fu)
        status |= 1u; /* Z */
    if (mac & 0x00F0u)
        status |= 2u; /* S */
    if (mac & 0x0F00u)
        status |= 4u; /* U */
    if (mac & 0xF000u)
        status |= 8u; /* O */
    if (vu->flags_count == 16) {
        /* Cannot happen with a 4-cycle latency; drop the oldest to be safe. */
        vu->flags_head = (vu->flags_head + 1) & 15u;
        vu->flags_count--;
    }
    struct vu1_pending_flags *f = &vu->flags_q[(vu->flags_head + vu->flags_count) & 15u];
    f->ready = ready;
    f->mac = mac;
    f->status = status;
    vu->flags_count++;
}

static void push_clip(struct vu1 *vu, uint64_t ready, uint32_t value)
{
    if (vu->clip_count == 8) {
        vu->clip_head = (vu->clip_head + 1) & 7u;
        vu->clip_count--;
    }
    unsigned slot = (vu->clip_head + vu->clip_count) & 7u;
    vu->clip_ready[slot] = ready;
    vu->clip_value[slot] = value & 0xFFFFFFu;
    vu->clip_count++;
}

/* MAC flag bits for one result field (i = 0 for x ... 3 for w). */
static uint32_t mac_bits(float v, int i)
{
    uint32_t u = vu1_bits(v), bit = 1u << (3 - i), m = 0;
    if ((u & 0x7FFFFFFFu) == 0)
        m |= bit;
    if (u & 0x80000000u)
        m |= bit << 4;
    if ((u & 0x7F800000u) == 0 && (u & 0x7FFFFFu))
        m |= bit << 8;
    if ((u & 0x7F800000u) == 0x7F800000u)
        m |= bit << 12;
    return m;
}

void vu1_reset_pipeline(struct vu1 *vu)
{
    vu->cycle = 0;
    memset(vu->vf_ready, 0, sizeof(vu->vf_ready));
    vu->flags_head = vu->flags_count = 0;
    vu->clip_head = vu->clip_count = 0;
    vu->q_pending = vu->p_pending = 0;
}

void vu1_reset(struct vu1 *vu)
{
    vu1_kick_fn kick = vu->kick;
    void *ctx = vu->kick_ctx;
    memset(vu, 0, sizeof(*vu));
    vu->kick = kick;
    vu->kick_ctx = ctx;
    vu->vf[0].f[3] = 1.0f;
    vu->r = 1.0f;
}

void vu1_xgkick(struct vu1 *vu, uint32_t qword)
{
    uint32_t addr = (qword & 0x3FFu) * 16u;
    size_t size = vu1_gif_packet_size(vu->mem, addr);
    if (!vu->kick || !size)
        return;
    if (addr + size <= VU1_MEM_SIZE) {
        vu->kick(vu->kick_ctx, vu->mem + addr, size);
    } else {
        uint8_t wrapped[VU1_MEM_SIZE];
        size_t first = VU1_MEM_SIZE - addr;
        memcpy(wrapped, vu->mem + addr, first);
        memcpy(wrapped + first, vu->mem, size - first);
        vu->kick(vu->kick_ctx, wrapped, size);
    }
}

uint64_t vu1_fetch(const struct vu1 *vu, uint32_t pc)
{
    const uint8_t *p = vu->micro + (pc & 0x7FFu) * 8u;
    uint64_t v = 0;
    for (int i = 7; i >= 0; i--)
        v = v << 8 | p[i];
    return v;
}

size_t vu1_gif_packet_size(const uint8_t *mem, uint32_t addr)
{
    size_t size = 0;
    addr &= VU1_MEM_SIZE - 16u;
    while (size < VU1_MEM_SIZE) {
        const uint8_t *t = mem + ((addr + size) & (VU1_MEM_SIZE - 1u));
        uint64_t lo = 0;
        for (int i = 7; i >= 0; i--)
            lo = lo << 8 | t[i];
        uint32_t nloop = (uint32_t)(lo & 0x7FFFu), eop = (uint32_t)(lo >> 15) & 1u;
        uint32_t flg = (uint32_t)(lo >> 58) & 3u, nreg = (uint32_t)(lo >> 60) & 15u;
        if (nreg == 0)
            nreg = 16;
        size += 16;
        if (flg == 0)
            size += (size_t)nloop * nreg * 16u;
        else if (flg == 1)
            size += ((size_t)nloop * nreg + 1) / 2 * 16u;
        else
            size += (size_t)nloop * 16u;
        if (eop)
            return size <= VU1_MEM_SIZE ? size : 0;
    }
    return 0;
}

/* ---- register read/write sets, for stalls ---- */

struct regset {
    uint8_t reg[3];
    uint8_t mask[3]; /* fields, bit 3 = x */
    int n;
};

static void add_read(struct regset *s, unsigned reg, unsigned mask)
{
    if (reg && mask && s->n < 3) {
        s->reg[s->n] = (uint8_t)reg;
        s->mask[s->n] = (uint8_t)mask;
        s->n++;
    }
}

static unsigned field_mask(unsigned f)
{
    return 8u >> f;
}

static void upper_reads(uint32_t w, struct regset *s)
{
    unsigned op = upper_op(w), dest = DEST(w);
    if (op & 0x100u) {
        op &= 0xFFu;
        if (op == US_NOP)
            return;
        if (op == US_CLIP) {
            add_read(s, FS(w), 0xEu);
            add_read(s, FT(w), 1u);
            return;
        }
        if (op == US_OPMULA) {
            add_read(s, FS(w), 0xEu);
            add_read(s, FT(w), 0xEu);
            return;
        }
        add_read(s, FS(w), dest);
        if (op < 0x10 || (op >= 0x18 && op < 0x1C))
            add_read(s, FT(w), field_mask(BC(w)));
        else if (op >= 0x28)
            add_read(s, FT(w), dest);
        return;
    }
    if (op == U_OPMSUB) {
        add_read(s, FS(w), 0xEu);
        add_read(s, FT(w), 0xEu);
        return;
    }
    add_read(s, FS(w), dest);
    if (op < 0x1C)
        add_read(s, FT(w), field_mask(BC(w)));
    else if (op >= 0x28)
        add_read(s, FT(w), dest);
}

static void lower_reads(uint32_t w, struct regset *s)
{
    unsigned op = lower_op(w), dest = DEST(w);
    switch (op) {
    case L_SQ:
    case 0x200u | LS_SQI:
    case 0x200u | LS_SQD:
        add_read(s, FS(w), dest);
        break;
    case 0x200u | LS_MOVE:
        add_read(s, FS(w), dest);
        break;
    case 0x200u | LS_MR32:
        add_read(s, FS(w), (dest >> 1) | ((dest & 1u) << 3)); /* x reads y ... w reads x */
        break;
    case 0x200u | LS_DIV:
    case 0x200u | LS_RSQRT:
        add_read(s, FS(w), field_mask(FSF(w)));
        add_read(s, FT(w), field_mask(FTF(w)));
        break;
    case 0x200u | LS_SQRT:
        add_read(s, FT(w), field_mask(FTF(w)));
        break;
    case 0x200u | LS_MTIR:
    case 0x200u | LS_RINIT:
    case 0x200u | LS_RXOR:
    case 0x200u | LS_ERCPR:
    case 0x200u | LS_ESQRT:
    case 0x200u | LS_ERSQRT:
    case 0x200u | LS_ESIN:
    case 0x200u | LS_EATAN:
    case 0x200u | LS_EEXP:
        add_read(s, FS(w), field_mask(FSF(w)));
        break;
    case 0x200u | LS_ESADD:
    case 0x200u | LS_ERSADD:
    case 0x200u | LS_ELENG:
    case 0x200u | LS_ERLENG:
        add_read(s, FS(w), 0xEu);
        break;
    case 0x200u | LS_EATANXY:
        add_read(s, FS(w), 0xCu);
        break;
    case 0x200u | LS_EATANXZ:
        add_read(s, FS(w), 0xAu);
        break;
    case 0x200u | LS_ESUM:
        add_read(s, FS(w), 0xFu);
        break;
    default:
        break;
    }
}

static uint64_t ready_cycle(const struct vu1 *vu, const struct regset *s)
{
    uint64_t r = 0;
    for (int k = 0; k < s->n; k++)
        for (int i = 0; i < 4; i++)
            if (FIELD_ON(s->mask[k], i) && vu->vf_ready[s->reg[k]][i] > r)
                r = vu->vf_ready[s->reg[k]][i];
    return r;
}

static void mark_written(struct vu1 *vu, unsigned reg, unsigned dest, uint64_t ready)
{
    if (!reg)
        return;
    for (int i = 0; i < 4; i++)
        if (FIELD_ON(dest, i))
            vu->vf_ready[reg][i] = ready;
}

/* ---- upper execution ---- */

struct upper_result {
    int writes_vf, writes_acc, sets_flags;
    unsigned reg, dest;
    union vu1_reg value;
};

static void exec_upper(struct vu1 *vu, uint32_t w, struct upper_result *res)
{
    unsigned op = upper_op(w), dest = DEST(w);
    const union vu1_reg *fs = &vu->vf[FS(w)], *ft = &vu->vf[FT(w)];
    const union vu1_reg *acc = &vu->acc;
    union vu1_reg out = { { 0, 0, 0, 0 } };
    memset(res, 0, sizeof(*res));
    res->dest = dest;

    if (op & 0x100u) {
        unsigned s = op & 0xFFu;
        if (s == US_NOP)
            return;
        if (s == US_CLIP) {
            uint32_t c = vu1_clip_bits(fs->f[0], fs->f[1], fs->f[2], ft->f[3]);
            push_clip(vu, vu->cycle + FMAC_LATENCY, (newest_clip(vu) << 6) | c);
            return;
        }
        if (s >= US_ITOF && s < US_FTOI + 4) {
            static const int shifts[4] = { 0, 4, 12, 15 };
            int sh = shifts[s & 3u];
            for (int i = 0; i < 4; i++) {
                if (s < US_FTOI)
                    out.f[i] = vu1_itof((int32_t)fs->u[i], sh);
                else
                    out.u[i] = (uint32_t)vu1_ftoi(fs->f[i], sh);
            }
            res->writes_vf = 1;
            res->reg = FT(w);
            res->value = out;
            return;
        }
        if (s == US_ABS) {
            for (int i = 0; i < 4; i++)
                out.f[i] = fabsf(fs->f[i]);
            res->writes_vf = 1;
            res->reg = FT(w);
            res->value = out;
            return;
        }
        /* Accumulator forms. */
        float b[4];
        int kind; /* 0 add, 1 sub, 2 madd, 3 msub, 4 mul, 5 opmula */
        if (s < 0x10 || (s >= 0x18 && s < 0x1C)) {
            for (int i = 0; i < 4; i++)
                b[i] = ft->f[BC(w)];
            kind = s < 0x10 ? (int)(s >> 2) : 4;
        } else if (s >= 0x1C && s < 0x28) {
            float scalar = (s == US_MULAQ || s == US_ADDAQ || s == US_MADDAQ || s == US_SUBAQ || s == US_MSUBAQ) ? vu->q
                                                                                                                : vu->i;
            for (int i = 0; i < 4; i++)
                b[i] = scalar;
            switch (s) {
            case US_MULAQ:
            case US_MULAI:
                kind = 4;
                break;
            case US_ADDAQ:
            case US_ADDAI:
                kind = 0;
                break;
            case US_MADDAQ:
            case US_MADDAI:
                kind = 2;
                break;
            case US_SUBAQ:
            case US_SUBAI:
                kind = 1;
                break;
            default:
                kind = 3;
                break;
            }
        } else {
            for (int i = 0; i < 4; i++)
                b[i] = ft->f[i];
            switch (s) {
            case US_ADDA:
                kind = 0;
                break;
            case US_SUBA:
                kind = 1;
                break;
            case US_MADDA:
                kind = 2;
                break;
            case US_MSUBA:
                kind = 3;
                break;
            case US_MULA:
                kind = 4;
                break;
            case US_OPMULA:
                kind = 5;
                dest = 0xEu;
                res->dest = dest;
                break;
            default:
                vu->unknown++;
                return;
            }
        }
        for (int i = 0; i < 4; i++) {
            float a = fs->f[i], p;
            switch (kind) {
            case 0:
                out.f[i] = a + b[i];
                break;
            case 1:
                out.f[i] = a - b[i];
                break;
            case 2:
                p = a * b[i];
                out.f[i] = acc->f[i] + p;
                break;
            case 3:
                p = a * b[i];
                out.f[i] = acc->f[i] - p;
                break;
            case 4:
                out.f[i] = a * b[i];
                break;
            default:
                break;
            }
        }
        if (kind == 5) {
            out.f[0] = fs->f[1] * ft->f[2];
            out.f[1] = fs->f[2] * ft->f[0];
            out.f[2] = fs->f[0] * ft->f[1];
        }
        res->writes_acc = 1;
        res->sets_flags = 1;
        res->value = out;
        return;
    }

    float b[4];
    if (op < 0x1C) {
        for (int i = 0; i < 4; i++)
            b[i] = ft->f[BC(w)];
    } else if (op < 0x28) {
        float scalar = (op == U_MULQ || op == U_ADDQ || op == U_MADDQ || op == U_SUBQ || op == U_MSUBQ) ? vu->q : vu->i;
        for (int i = 0; i < 4; i++)
            b[i] = scalar;
    } else {
        for (int i = 0; i < 4; i++)
            b[i] = ft->f[i];
    }

    int kind; /* 0 add, 1 sub, 2 madd, 3 msub, 4 mul, 6 max, 7 min, 8 opmsub */
    if (op < 0x1C) {
        static const int kinds[7] = { 0, 1, 2, 3, 6, 7, 4 };
        kind = kinds[op >> 2];
    } else {
        switch (op) {
        case U_MULQ:
        case U_MULI:
        case U_MUL:
            kind = 4;
            break;
        case U_MAXI:
        case U_MAX:
            kind = 6;
            break;
        case U_MINII:
        case U_MINI:
            kind = 7;
            break;
        case U_ADDQ:
        case U_ADDI:
        case U_ADD:
            kind = 0;
            break;
        case U_MADDQ:
        case U_MADDI:
        case U_MADD:
            kind = 2;
            break;
        case U_SUBQ:
        case U_SUBI:
        case U_SUB:
            kind = 1;
            break;
        case U_MSUBQ:
        case U_MSUBI:
        case U_MSUB:
            kind = 3;
            break;
        case U_OPMSUB:
            kind = 8;
            break;
        default:
            vu->unknown++;
            return;
        }
    }
    for (int i = 0; i < 4; i++) {
        float a = fs->f[i], p;
        switch (kind) {
        case 0:
            out.f[i] = a + b[i];
            break;
        case 1:
            out.f[i] = a - b[i];
            break;
        case 2:
            p = a * b[i];
            out.f[i] = acc->f[i] + p;
            break;
        case 3:
            p = a * b[i];
            out.f[i] = acc->f[i] - p;
            break;
        case 4:
            out.f[i] = a * b[i];
            break;
        case 6:
            out.f[i] = vu1_max(a, b[i]);
            break;
        case 7:
            out.f[i] = vu1_min(a, b[i]);
            break;
        default:
            break;
        }
    }
    if (kind == 8) {
        float p0 = fs->f[1] * ft->f[2], p1 = fs->f[2] * ft->f[0], p2 = fs->f[0] * ft->f[1];
        out.f[0] = acc->f[0] - p0;
        out.f[1] = acc->f[1] - p1;
        out.f[2] = acc->f[2] - p2;
        dest &= 0xEu;
        res->dest = dest;
    }
    res->writes_vf = 1;
    res->sets_flags = kind != 6 && kind != 7;
    res->reg = FD(w);
    res->value = out;
}

/* ---- lower execution ---- */

struct lower_result {
    int writes_vf;
    unsigned reg, dest;
    union vu1_reg value;
    int writes_vi;
    unsigned vi_reg;
    uint16_t vi_value;
    int branch; /* 1: taken, target in `target` */
    uint32_t target;
};

static uint8_t *qword(struct vu1 *vu, uint32_t index)
{
    return vu->mem + (index & 0x3FFu) * 16u;
}

static void load_q(struct vu1 *vu, uint32_t index, union vu1_reg *out)
{
    memcpy(out->u, qword(vu, index), 16);
}

static void store_q(struct vu1 *vu, uint32_t index, const union vu1_reg *v, unsigned dest)
{
    uint8_t *p = qword(vu, index);
    for (int i = 0; i < 4; i++)
        if (FIELD_ON(dest, i))
            memcpy(p + 4 * i, &v->u[i], 4);
}

static int first_field(unsigned dest)
{
    for (int i = 0; i < 4; i++)
        if (FIELD_ON(dest, i))
            return i;
    return 0;
}

static void start_efu(struct vu1 *vu, float value, unsigned latency)
{
    if (vu->p_pending && vu->p_ready > vu->cycle) {
        vu->cycle = vu->p_ready;
        commit_flags(vu);
    }
    vu->p_next = value;
    vu->p_ready = vu->cycle + latency;
    vu->p_pending = 1;
}

static void start_div(struct vu1 *vu, float value, unsigned latency, uint32_t status_bits)
{
    if (vu->q_pending && vu->q_ready > vu->cycle) {
        vu->cycle = vu->q_ready;
        commit_flags(vu);
    }
    vu->q_next = value;
    vu->q_ready = vu->cycle + latency;
    vu->q_pending = 1;
    vu->status = (vu->status & ~0x30u) | status_bits | (status_bits << 6);
}

static void rnext(struct vu1 *vu)
{
    uint32_t r = vu1_bits(vu->r);
    uint32_t x = ((r >> 4) & 1u) ^ ((r >> 22) & 1u);
    r = ((r << 1) ^ x) & 0x7FFFFFu;
    vu->r = vu1_float(r | 0x3F800000u);
}

static void exec_lower(struct vu1 *vu, uint32_t w, uint32_t pc, const uint16_t *vi_branch, struct lower_result *res)
{
    unsigned op = lower_op(w), dest = DEST(w);
    unsigned it = FT(w), is = FS(w);
    uint16_t *vi = vu->vi;
    memset(res, 0, sizeof(*res));
    res->dest = dest;

#define SET_VI(r, v)                                                                                               \
    do {                                                                                                           \
        res->writes_vi = 1;                                                                                        \
        res->vi_reg = (r);                                                                                         \
        res->vi_value = (uint16_t)(v);                                                                             \
    } while (0)
#define SET_VF(r, v)                                                                                               \
    do {                                                                                                           \
        res->writes_vf = 1;                                                                                        \
        res->reg = (r);                                                                                            \
        res->value = (v);                                                                                          \
    } while (0)

    union vu1_reg tmp;
    switch (op) {
    case L_LQ:
        load_q(vu, (uint32_t)(vi[is] + IMM11(w)), &tmp);
        SET_VF(it, tmp);
        break;
    case L_SQ:
        store_q(vu, (uint32_t)(vi[it] + IMM11(w)), &vu->vf[is], dest);
        break;
    case L_ILW: {
        const uint8_t *p = qword(vu, (uint32_t)(vi[is] + IMM11(w))) + 4 * first_field(dest);
        SET_VI(it, p[0] | p[1] << 8);
        break;
    }
    case L_ISW: {
        uint8_t *p = qword(vu, (uint32_t)(vi[is] + IMM11(w)));
        uint32_t v = vi[it];
        for (int i = 0; i < 4; i++)
            if (FIELD_ON(dest, i))
                memcpy(p + 4 * i, &v, 4);
        break;
    }
    case L_IADDIU:
        SET_VI(it, vi[is] + IMM15(w));
        break;
    case L_ISUBIU:
        SET_VI(it, vi[is] - IMM15(w));
        break;
    case L_FCEQ:
        SET_VI(1, (vu->clip & 0xFFFFFFu) == IMM24(w));
        break;
    case L_FCSET:
        vu->clip = IMM24(w);
        vu->clip_count = 0;
        break;
    case L_FCAND:
        SET_VI(1, (vu->clip & IMM24(w)) != 0);
        break;
    case L_FCOR:
        SET_VI(1, ((vu->clip | IMM24(w)) & 0xFFFFFFu) == 0xFFFFFFu);
        break;
    case L_FSEQ:
        SET_VI(it, (vu->status & 0xFFFu) == IMM12(w));
        break;
    case L_FSSET:
        vu->status = (vu->status & 0x3Fu) | (IMM12(w) & 0xFC0u);
        break;
    case L_FSAND:
        SET_VI(it, vu->status & IMM12(w));
        break;
    case L_FSOR:
        SET_VI(it, (vu->status & 0xFFFu) | IMM12(w));
        break;
    case L_FMEQ:
        SET_VI(it, (vu->mac & 0xFFFFu) == vi[is]);
        break;
    case L_FMAND:
        SET_VI(it, vu->mac & vi[is]);
        break;
    case L_FMOR:
        SET_VI(it, vu->mac | vi[is]);
        break;
    case L_FCGET:
        SET_VI(it, vu->clip & 0xFFFu);
        break;
    case L_B:
        res->branch = 1;
        res->target = pc + 1 + (uint32_t)IMM11(w);
        break;
    case L_BAL:
        SET_VI(it, pc + 2);
        res->branch = 1;
        res->target = pc + 1 + (uint32_t)IMM11(w);
        break;
    case L_JR:
        res->branch = 1;
        res->target = vi_branch[is];
        break;
    case L_JALR:
        SET_VI(it, pc + 2);
        res->branch = 1;
        res->target = vi_branch[is];
        break;
    case L_IBEQ:
    case L_IBNE:
    case L_IBLTZ:
    case L_IBGTZ:
    case L_IBLEZ:
    case L_IBGEZ: {
        int16_t a = (int16_t)vi_branch[is], b = (int16_t)vi_branch[it];
        int taken;
        switch (op) {
        case L_IBEQ:
            taken = a == b;
            break;
        case L_IBNE:
            taken = a != b;
            break;
        case L_IBLTZ:
            taken = a < 0;
            break;
        case L_IBGTZ:
            taken = a > 0;
            break;
        case L_IBLEZ:
            taken = a <= 0;
            break;
        default:
            taken = a >= 0;
            break;
        }
        if (taken) {
            res->branch = 1;
            res->target = pc + 1 + (uint32_t)IMM11(w);
        }
        break;
    }
    case 0x100u | LO_IADD:
        SET_VI(FD(w), vi[is] + vi[it]);
        break;
    case 0x100u | LO_ISUB:
        SET_VI(FD(w), vi[is] - vi[it]);
        break;
    case 0x100u | LO_IADDI:
        SET_VI(it, vi[is] + IMM5(w));
        break;
    case 0x100u | LO_IAND:
        SET_VI(FD(w), vi[is] & vi[it]);
        break;
    case 0x100u | LO_IOR:
        SET_VI(FD(w), vi[is] | vi[it]);
        break;
    case 0x200u | LS_MOVE:
        SET_VF(it, vu->vf[is]);
        break;
    case 0x200u | LS_MR32: {
        const union vu1_reg *s = &vu->vf[is];
        tmp.u[0] = s->u[1];
        tmp.u[1] = s->u[2];
        tmp.u[2] = s->u[3];
        tmp.u[3] = s->u[0];
        SET_VF(it, tmp);
        break;
    }
    case 0x200u | LS_LQI:
        load_q(vu, vi[is], &tmp);
        SET_VF(it, tmp);
        if (is)
            SET_VI(is, vi[is] + 1);
        break;
    case 0x200u | LS_SQI:
        store_q(vu, vi[it], &vu->vf[is], dest);
        if (it)
            SET_VI(it, vi[it] + 1);
        break;
    case 0x200u | LS_LQD: {
        uint16_t a = is ? (uint16_t)(vi[is] - 1) : 0;
        load_q(vu, a, &tmp);
        SET_VF(it, tmp);
        if (is)
            SET_VI(is, a);
        break;
    }
    case 0x200u | LS_SQD: {
        uint16_t a = it ? (uint16_t)(vi[it] - 1) : 0;
        store_q(vu, a, &vu->vf[is], dest);
        if (it)
            SET_VI(it, a);
        break;
    }
    case 0x200u | LS_DIV: {
        float x = vu->vf[is].f[FSF(w)], y = vu->vf[it].f[FTF(w)];
        uint32_t st = y == 0.0f ? (x == 0.0f ? 0x10u : 0x20u) : 0;
        start_div(vu, vu1_div(x, y), DIV_LATENCY, st);
        break;
    }
    case 0x200u | LS_SQRT: {
        float y = vu->vf[it].f[FTF(w)];
        start_div(vu, vu1_sqrt(y), DIV_LATENCY, y < 0.0f ? 0x10u : 0);
        break;
    }
    case 0x200u | LS_RSQRT: {
        float x = vu->vf[is].f[FSF(w)], y = vu->vf[it].f[FTF(w)];
        uint32_t st = y < 0.0f ? 0x10u : (y == 0.0f ? (x == 0.0f ? 0x10u : 0x20u) : 0);
        start_div(vu, vu1_rsqrt(x, y), RSQRT_LATENCY, st);
        break;
    }
    case 0x200u | LS_WAITQ:
        if (vu->q_pending && vu->q_ready > vu->cycle) {
            vu->cycle = vu->q_ready;
            commit_flags(vu);
        }
        break;
    case 0x200u | LS_MTIR:
        SET_VI(it, vu->vf[is].u[FSF(w)]);
        break;
    case 0x200u | LS_MFIR:
        for (int i = 0; i < 4; i++)
            tmp.u[i] = (uint32_t)(int32_t)(int16_t)vi[is];
        SET_VF(it, tmp);
        break;
    case 0x200u | LS_ILWR: {
        const uint8_t *p = qword(vu, vi[is]) + 4 * first_field(dest);
        SET_VI(it, p[0] | p[1] << 8);
        break;
    }
    case 0x200u | LS_ISWR: {
        uint8_t *p = qword(vu, vi[is]);
        uint32_t v = vi[it];
        for (int i = 0; i < 4; i++)
            if (FIELD_ON(dest, i))
                memcpy(p + 4 * i, &v, 4);
        break;
    }
    case 0x200u | LS_RNEXT:
        rnext(vu);
        /* fall through */
    case 0x200u | LS_RGET:
        for (int i = 0; i < 4; i++)
            tmp.f[i] = vu->r;
        SET_VF(it, tmp);
        break;
    case 0x200u | LS_RINIT:
        vu->r = vu1_float(0x3F800000u | (vu->vf[is].u[FSF(w)] & 0x7FFFFFu));
        break;
    case 0x200u | LS_RXOR:
        vu->r = vu1_float(0x3F800000u | ((vu1_bits(vu->r) ^ vu->vf[is].u[FSF(w)]) & 0x7FFFFFu));
        break;
    case 0x200u | LS_MFP:
        for (int i = 0; i < 4; i++)
            tmp.f[i] = vu->p;
        SET_VF(it, tmp);
        break;
    case 0x200u | LS_XTOP:
        SET_VI(it, vu->top & 0x3FFu);
        break;
    case 0x200u | LS_XITOP:
        SET_VI(it, vu->itop & 0x3FFu);
        break;
    case 0x200u | LS_XGKICK:
        vu1_xgkick(vu, vi[is]);
        break;
    case 0x200u | LS_ESADD:
    case 0x200u | LS_ERSADD:
    case 0x200u | LS_ELENG:
    case 0x200u | LS_ERLENG: {
        const float *v = vu->vf[is].f;
        float sum = v[0] * v[0];
        sum = sum + v[1] * v[1];
        sum = sum + v[2] * v[2];
        unsigned s = op & 0xFFu;
        if (s == LS_ESADD)
            start_efu(vu, sum, 11);
        else if (s == LS_ERSADD)
            start_efu(vu, vu1_div(1.0f, sum), 18);
        else if (s == LS_ELENG)
            start_efu(vu, sqrtf(sum), 18);
        else
            start_efu(vu, vu1_div(1.0f, sqrtf(sum)), 24);
        break;
    }
    case 0x200u | LS_EATANXY:
        start_efu(vu, atanf(vu1_div(vu->vf[is].f[1], vu->vf[is].f[0])), 54);
        break;
    case 0x200u | LS_EATANXZ:
        start_efu(vu, atanf(vu1_div(vu->vf[is].f[2], vu->vf[is].f[0])), 54);
        break;
    case 0x200u | LS_ESUM: {
        const float *v = vu->vf[is].f;
        start_efu(vu, ((v[0] + v[1]) + v[2]) + v[3], 12);
        break;
    }
    case 0x200u | LS_ESQRT:
        start_efu(vu, vu1_sqrt(vu->vf[is].f[FSF(w)]), 12);
        break;
    case 0x200u | LS_ERSQRT:
        start_efu(vu, vu1_rsqrt(1.0f, vu->vf[is].f[FSF(w)]), 18);
        break;
    case 0x200u | LS_ERCPR:
        start_efu(vu, vu1_div(1.0f, vu->vf[is].f[FSF(w)]), 12);
        break;
    case 0x200u | LS_WAITP:
        if (vu->p_pending && vu->p_ready > vu->cycle) {
            vu->cycle = vu->p_ready;
            commit_flags(vu);
        }
        break;
    case 0x200u | LS_ESIN:
        start_efu(vu, sinf(vu->vf[is].f[FSF(w)]), 29);
        break;
    case 0x200u | LS_EATAN:
        start_efu(vu, atanf(vu->vf[is].f[FSF(w)]), 54);
        break;
    case 0x200u | LS_EEXP:
        start_efu(vu, expf(-vu->vf[is].f[FSF(w)]), 44);
        break;
    default:
        if (w != 0x8000033Cu) /* NOP */
            vu->unknown++;
        break;
    }
#undef SET_VI
#undef SET_VF
}

static int lower_is_branch(uint32_t w)
{
    unsigned op = w >> 25;
    return op >= L_B && op <= L_IBGEZ && op != 0x22 && op != 0x23 && op != 0x26 && op != 0x27 && op != 0x2A &&
           op != 0x2B;
}

int vu1_continue(struct vu1 *vu, uint64_t max_pairs)
{
    return vu1_run(vu, vu->tpc, max_pairs);
}

int vu1_run(struct vu1 *vu, uint32_t pc, uint64_t max_pairs)
{
    int end_after = 0; /* the E-bit's delay slot is executing */
    int have_branch = 0;
    uint32_t branch_target = 0;
    int last_vi = -1;        /* VI register written by the previous pair */
    uint16_t last_vi_old = 0; /* its value before that write */

    for (uint64_t n = 0; n < max_pairs; n++) {
        uint64_t pair = vu1_fetch(vu, pc);
        uint32_t lower = (uint32_t)pair, upper = (uint32_t)(pair >> 32);
        int ibit = (upper & UPPER_I) != 0;

        /* Stall until every VF field this pair reads has arrived. */
        struct regset reads = { { 0 }, { 0 }, 0 };
        upper_reads(upper, &reads);
        if (!ibit)
            lower_reads(lower, &reads);
        uint64_t need = ready_cycle(vu, &reads);
        /* WAITQ stalls the whole pair, so its upper instruction already sees the new Q. */
        if (!ibit && lower_op(lower) == (0x200u | LS_WAITQ) && vu->q_pending && vu->q_ready > need)
            need = vu->q_ready;
        int stalled = need > vu->cycle;
        if (stalled)
            vu->cycle = need;
        commit_flags(vu);

        /* The upper instruction reads I before the I bit loads it, as in PCSX2. */
        struct upper_result ur;
        exec_upper(vu, upper, &ur);
        if (ibit)
            vu->i = vu1_float(lower);

        struct lower_result lr;
        memset(&lr, 0, sizeof(lr));
        int this_vi = -1;
        uint16_t this_vi_old = 0;
        if (!ibit) {
            uint16_t vi_branch[16];
            memcpy(vi_branch, vu->vi, sizeof(vi_branch));
            /* PCSX2 skips the rule when the branch's own pair stalls. */
            if (lower_is_branch(lower) && last_vi > 0 && !stalled) {
                unsigned op = lower >> 25;
                int reads_last = (FS(lower) == (unsigned)last_vi && op != L_B && op != L_BAL) ||
                                 ((op == L_IBEQ || op == L_IBNE) && FT(lower) == (unsigned)last_vi);
                if (reads_last) {
                    vi_branch[last_vi] = last_vi_old;
                    vu->vi_branch_old++;
                }
            }
            exec_lower(vu, lower, pc, vi_branch, &lr);
        }

        /* Write back: the lower pipe first, so the upper wins a shared register. */
        uint64_t arrive = vu->cycle + FMAC_LATENCY;
        if (lr.writes_vf && lr.reg) {
            for (int i = 0; i < 4; i++)
                if (FIELD_ON(lr.dest, i))
                    vu->vf[lr.reg].u[i] = lr.value.u[i];
            mark_written(vu, lr.reg, lr.dest, arrive);
        }
        if (lr.writes_vi && lr.vi_reg) {
            /* Flag reads (FC*, FM*, FS*) are not subject to the old-VI rule, as in PCSX2. */
            unsigned op = lower >> 25;
            if (op < L_FCEQ || op > L_FCGET)
                this_vi = (int)lr.vi_reg;
            this_vi_old = vu->vi[lr.vi_reg];
            vu->vi[lr.vi_reg] = lr.vi_value;
        }
        if (ur.writes_vf && ur.reg) {
            for (int i = 0; i < 4; i++)
                if (FIELD_ON(ur.dest, i))
                    vu->vf[ur.reg].u[i] = ur.value.u[i];
            mark_written(vu, ur.reg, ur.dest, arrive);
        }
        if (ur.writes_acc) {
            for (int i = 0; i < 4; i++)
                if (FIELD_ON(ur.dest, i))
                    vu->acc.u[i] = ur.value.u[i];
        }
        if (ur.sets_flags) {
            uint32_t mac = 0;
            for (int i = 0; i < 4; i++)
                if (FIELD_ON(ur.dest, i))
                    mac |= mac_bits(ur.value.f[i], i);
            push_flags(vu, arrive, mac);
        }
        last_vi = this_vi;
        last_vi_old = this_vi_old;

        vu->executed++;
        vu->cycle++;

        if (end_after) {
            /* Let everything in flight arrive; MSCNT resumes after the delay slot. */
            vu->cycle += 64;
            commit_flags(vu);
            vu->tpc = have_branch ? branch_target & 0x7FFu : (pc + 1) & 0x7FFu;
            return 0;
        }
        if (upper & UPPER_E)
            end_after = 1;

        if (have_branch) {
            pc = branch_target & 0x7FFu;
            have_branch = 0;
        } else {
            pc = (pc + 1) & 0x7FFu;
        }
        if (lr.branch) {
            have_branch = 1;
            branch_target = lr.target;
        }
    }
    return -1;
}

/* ---- disassembler ---- */

static void dest_str(unsigned dest, char *out)
{
    int n = 0;
    for (int i = 0; i < 4; i++)
        if (FIELD_ON(dest, i))
            out[n++] = bc_names[i];
    out[n] = 0;
}

static void disasm_upper(uint32_t w, char *out, size_t size)
{
    unsigned op = upper_op(w);
    const char *name = upper_name(op);
    char d[5];
    dest_str(DEST(w), d);
    if (!name) {
        snprintf(out, size, "upper? 0x%08X", w);
        return;
    }
    if (op & 0x100u) {
        unsigned s = op & 0xFFu;
        if (s == US_NOP) {
            snprintf(out, size, "nop");
        } else if (s == US_CLIP) {
            snprintf(out, size, "clipw.xyz vf%02u, vf%02u", FS(w), FT(w));
        } else if ((s >= US_ITOF && s < US_FTOI + 4) || s == US_ABS) {
            snprintf(out, size, "%s.%s vf%02u, vf%02u", name, d, FT(w), FS(w));
        } else if (s < 0x10 || (s >= 0x18 && s < 0x1C)) {
            snprintf(out, size, "%s.%s ACC, vf%02u, vf%02u", name, d, FS(w), FT(w));
        } else if (s >= 0x1C && s < 0x28) {
            snprintf(out, size, "%s.%s ACC, vf%02u, %c", name, d, FS(w),
                     (s == US_MULAQ || s == US_ADDAQ || s == US_MADDAQ || s == US_SUBAQ || s == US_MSUBAQ) ? 'Q' : 'I');
        } else {
            snprintf(out, size, "%s.%s ACC, vf%02u, vf%02u", name, d, FS(w), FT(w));
        }
        return;
    }
    if (op < 0x1C || op >= 0x28)
        snprintf(out, size, "%s.%s vf%02u, vf%02u, vf%02u", name, d, FD(w), FS(w), FT(w));
    else
        snprintf(out, size, "%s.%s vf%02u, vf%02u, %c", name, d, FD(w), FS(w),
                 (op == U_MULQ || op == U_ADDQ || op == U_MADDQ || op == U_SUBQ || op == U_MSUBQ) ? 'Q' : 'I');
}

static void disasm_lower(uint32_t w, uint32_t pc, char *out, size_t size)
{
    unsigned op = lower_op(w);
    char d[5];
    static const char fc[4] = { 'x', 'y', 'z', 'w' };
    dest_str(DEST(w), d);
    unsigned it = FT(w), is = FS(w);
    uint32_t target = (pc + 1 + (uint32_t)IMM11(w)) & 0x7FFu;
    switch (op) {
    case L_LQ:
        snprintf(out, size, "lq.%s vf%02u, %d(vi%02u)", d, it, IMM11(w), is);
        return;
    case L_SQ:
        snprintf(out, size, "sq.%s vf%02u, %d(vi%02u)", d, is, IMM11(w), it);
        return;
    case L_ILW:
        snprintf(out, size, "ilw.%s vi%02u, %d(vi%02u)", d, it, IMM11(w), is);
        return;
    case L_ISW:
        snprintf(out, size, "isw.%s vi%02u, %d(vi%02u)", d, it, IMM11(w), is);
        return;
    case L_IADDIU:
        snprintf(out, size, "iaddiu vi%02u, vi%02u, 0x%x", it, is, IMM15(w));
        return;
    case L_ISUBIU:
        snprintf(out, size, "isubiu vi%02u, vi%02u, 0x%x", it, is, IMM15(w));
        return;
    case L_FCEQ:
        snprintf(out, size, "fceq vi01, 0x%06x", IMM24(w));
        return;
    case L_FCSET:
        snprintf(out, size, "fcset 0x%06x", IMM24(w));
        return;
    case L_FCAND:
        snprintf(out, size, "fcand vi01, 0x%06x", IMM24(w));
        return;
    case L_FCOR:
        snprintf(out, size, "fcor vi01, 0x%06x", IMM24(w));
        return;
    case L_FSEQ:
        snprintf(out, size, "fseq vi%02u, 0x%03x", it, IMM12(w));
        return;
    case L_FSSET:
        snprintf(out, size, "fsset 0x%03x", IMM12(w));
        return;
    case L_FSAND:
        snprintf(out, size, "fsand vi%02u, 0x%03x", it, IMM12(w));
        return;
    case L_FSOR:
        snprintf(out, size, "fsor vi%02u, 0x%03x", it, IMM12(w));
        return;
    case L_FMEQ:
        snprintf(out, size, "fmeq vi%02u, vi%02u", it, is);
        return;
    case L_FMAND:
        snprintf(out, size, "fmand vi%02u, vi%02u", it, is);
        return;
    case L_FMOR:
        snprintf(out, size, "fmor vi%02u, vi%02u", it, is);
        return;
    case L_FCGET:
        snprintf(out, size, "fcget vi%02u", it);
        return;
    case L_B:
        snprintf(out, size, "b L%03x", target);
        return;
    case L_BAL:
        snprintf(out, size, "bal vi%02u, L%03x", it, target);
        return;
    case L_JR:
        snprintf(out, size, "jr vi%02u", is);
        return;
    case L_JALR:
        snprintf(out, size, "jalr vi%02u, vi%02u", it, is);
        return;
    case L_IBEQ:
        snprintf(out, size, "ibeq vi%02u, vi%02u, L%03x", it, is, target);
        return;
    case L_IBNE:
        snprintf(out, size, "ibne vi%02u, vi%02u, L%03x", it, is, target);
        return;
    case L_IBLTZ:
        snprintf(out, size, "ibltz vi%02u, L%03x", is, target);
        return;
    case L_IBGTZ:
        snprintf(out, size, "ibgtz vi%02u, L%03x", is, target);
        return;
    case L_IBLEZ:
        snprintf(out, size, "iblez vi%02u, L%03x", is, target);
        return;
    case L_IBGEZ:
        snprintf(out, size, "ibgez vi%02u, L%03x", is, target);
        return;
    case 0x100u | LO_IADD:
        snprintf(out, size, "iadd vi%02u, vi%02u, vi%02u", FD(w), is, it);
        return;
    case 0x100u | LO_ISUB:
        snprintf(out, size, "isub vi%02u, vi%02u, vi%02u", FD(w), is, it);
        return;
    case 0x100u | LO_IADDI:
        snprintf(out, size, "iaddi vi%02u, vi%02u, %d", it, is, IMM5(w));
        return;
    case 0x100u | LO_IAND:
        snprintf(out, size, "iand vi%02u, vi%02u, vi%02u", FD(w), is, it);
        return;
    case 0x100u | LO_IOR:
        snprintf(out, size, "ior vi%02u, vi%02u, vi%02u", FD(w), is, it);
        return;
    case 0x200u | LS_MOVE:
        if (w == 0x8000033Cu)
            snprintf(out, size, "nop");
        else
            snprintf(out, size, "move.%s vf%02u, vf%02u", d, it, is);
        return;
    case 0x200u | LS_MR32:
        snprintf(out, size, "mr32.%s vf%02u, vf%02u", d, it, is);
        return;
    case 0x200u | LS_LQI:
        snprintf(out, size, "lqi.%s vf%02u, (vi%02u++)", d, it, is);
        return;
    case 0x200u | LS_SQI:
        snprintf(out, size, "sqi.%s vf%02u, (vi%02u++)", d, is, it);
        return;
    case 0x200u | LS_LQD:
        snprintf(out, size, "lqd.%s vf%02u, (--vi%02u)", d, it, is);
        return;
    case 0x200u | LS_SQD:
        snprintf(out, size, "sqd.%s vf%02u, (--vi%02u)", d, is, it);
        return;
    case 0x200u | LS_DIV:
        snprintf(out, size, "div Q, vf%02u%c, vf%02u%c", is, fc[FSF(w)], it, fc[FTF(w)]);
        return;
    case 0x200u | LS_SQRT:
        snprintf(out, size, "sqrt Q, vf%02u%c", it, fc[FTF(w)]);
        return;
    case 0x200u | LS_RSQRT:
        snprintf(out, size, "rsqrt Q, vf%02u%c, vf%02u%c", is, fc[FSF(w)], it, fc[FTF(w)]);
        return;
    case 0x200u | LS_WAITQ:
        snprintf(out, size, "waitq");
        return;
    case 0x200u | LS_MTIR:
        snprintf(out, size, "mtir vi%02u, vf%02u%c", it, is, fc[FSF(w)]);
        return;
    case 0x200u | LS_MFIR:
        snprintf(out, size, "mfir.%s vf%02u, vi%02u", d, it, is);
        return;
    case 0x200u | LS_ILWR:
        snprintf(out, size, "ilwr.%s vi%02u, (vi%02u)", d, it, is);
        return;
    case 0x200u | LS_ISWR:
        snprintf(out, size, "iswr.%s vi%02u, (vi%02u)", d, it, is);
        return;
    case 0x200u | LS_RNEXT:
        snprintf(out, size, "rnext.%s vf%02u, R", d, it);
        return;
    case 0x200u | LS_RGET:
        snprintf(out, size, "rget.%s vf%02u, R", d, it);
        return;
    case 0x200u | LS_RINIT:
        snprintf(out, size, "rinit R, vf%02u%c", is, fc[FSF(w)]);
        return;
    case 0x200u | LS_RXOR:
        snprintf(out, size, "rxor R, vf%02u%c", is, fc[FSF(w)]);
        return;
    case 0x200u | LS_MFP:
        snprintf(out, size, "mfp.%s vf%02u, P", d, it);
        return;
    case 0x200u | LS_XTOP:
        snprintf(out, size, "xtop vi%02u", it);
        return;
    case 0x200u | LS_XITOP:
        snprintf(out, size, "xitop vi%02u", it);
        return;
    case 0x200u | LS_XGKICK:
        snprintf(out, size, "xgkick vi%02u", is);
        return;
    case 0x200u | LS_WAITP:
        snprintf(out, size, "waitp");
        return;
    default:
        break;
    }
    if ((op & 0x200u) && (op & 0xFFu) >= LS_ESADD && (op & 0xFFu) <= LS_EEXP) {
        static const char *const efu[15] = { "esadd", "ersadd", "eleng", "erleng", "eatanxy", "eatanxz", "esum", NULL,
                                             "esqrt", "ersqrt", "ercpr", NULL,     "esin",    "eatan",   "eexp" };
        const char *name = efu[(op & 0xFFu) - LS_ESADD];
        if (name) {
            snprintf(out, size, "%s P, vf%02u%c", name, is, fc[FSF(w)]);
            return;
        }
    }
    snprintf(out, size, "lower? 0x%08X", w);
}

void vu1_disasm(uint64_t pair, uint32_t pc, char *out, size_t size)
{
    uint32_t lower = (uint32_t)pair, upper = (uint32_t)(pair >> 32);
    char u[64], l[64];
    disasm_upper(upper, u, sizeof(u));
    if (upper & UPPER_I) {
        float f = vu1_float(lower);
        snprintf(l, sizeof(l), "loi %.9g", (double)f);
    } else {
        disasm_lower(lower, pc, l, sizeof(l));
    }
    snprintf(out, size, "%-36s %-34s%s%s%s", u, l, (upper & UPPER_E) ? " [E]" : "", (upper & (1u << 29)) ? " [M]" : "",
             (upper & (3u << 27)) ? " [DT]" : "");
}
