/*
 * The Sound driver in C (sound/sg2drv.c).
 *
 * In CI: the hand-worked scenario of sg2_scenario.h and the pitch formula.
 * Locally, with the owner's Disc image as argv[1]: random command streams
 * run on the C driver and on the original (sg2_ref.h) side by side, and
 * every libsd call, status block and PCM buffer must be identical.
 */
#include "sg2_ref.h"
#include "sg2_scenario.h"
#include "sg2drv.h"

static int drv_rpc(void *drv, const struct sg2_cmd *cmds, int n, uint8_t *reply)
{
    sg2drv_rpc(drv, cmds, n, reply);
    return 0;
}

static void test_scenario(void)
{
    uint8_t *ram = calloc(1, SG2_IOP_RAM_SIZE);
    struct sg2drv *drv = calloc(1, sizeof *drv);
    if (!ram || !drv)
        exit(1);
    sd_record_init(&rec, ram, SG2_REF_BASE, 1);
    mark = 0;
    sg2drv_init(drv, ram, &sd_record_ops, &rec);
    scenario_rpc = drv_rpc;
    scenario_drv = drv;
    sg2_scenario(ram);
    sd_record_free(&rec);
    free(drv);
    free(ram);
}

static void test_pitch(void)
{
    /* base, note, fine, bend in arg2; bend range and 4.12 scale in arg3 */
    CHECK_EQ(sg2drv_note_pitch(0x3C3C0040u, 0x00001000u), 0x1000 * 441 / 480);
    CHECK_EQ(sg2drv_note_pitch(0x3C3D0040u, 0x00001000u), 0x10F3 * 441 / 480); /* a semitone up: entry 224 */
    CHECK_EQ(sg2drv_note_pitch(0x3C3C0140u, 0x00001000u), 0x100E * 441 / 480); /* fine +1 */
    CHECK_EQ(sg2drv_note_pitch(0x3C3C0050u, 0x04001000u), 0x10F3 * 441 / 480); /* bend +16 at range 4 */
    CHECK_EQ(sg2drv_note_pitch(0x3C3B0040u, 0x00001000u), (0x1E34 >> 1) * 441 / 480); /* a semitone down: 384 */
    CHECK_EQ(sg2drv_note_pitch(0x3C540040u, 0x00001000u), (0x1000u << 2) * 441 / 480); /* two octaves up */
    CHECK_EQ(sg2drv_note_pitch(0x00000040u, 0x00000000u), 0);                          /* scale 0 */
    /* The table's out-of-sequence entries are kept: 64 (0x0938) and 172 (0x0D0C). */
    CHECK_EQ(sg2drv_note_pitch(0x170C8000u, 0x02001000u), (0x0938 >> 1) * 441 / 480); /* 16 + 208 - 128 - 32 */
    CHECK_EQ(sg2drv_note_pitch(0x0C0CDC40u, 0x00001000u), 0x0D0C * 441 / 480);        /* 208 - 36 */
}

/* ---- local: against the original ---- */

static uint32_t rng_state = 12345;
static uint32_t rnd(void)
{
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}
static uint32_t rnd_below(uint32_t n)
{
    return n ? rnd() % n : 0;
}

struct opened {
    int voice;
    uint32_t base, size;
};

static struct opened opened[8];
static int nopened;

static uint32_t mask24(void)
{
    return rnd() & 0xFFFFFF & (rnd_below(3) ? rnd() : 0xFFFFFFu);
}

/* A queued or just-sent stream key on for voice n: closing the voice before
 * it runs makes the original divide by zero (a keyed-on voice without an
 * interleave count). The C driver's queue stands in for both, being equal. */
static const struct sg2drv *gen_drv;
static uint32_t batch_played[2];
static int key_on_pending(int n)
{
    uint32_t bit = 1u << (n % 24);
    if (batch_played[n / 24] & bit)
        return 1;
    for (int i = gen_drv->request_read; i != gen_drv->request_write; i = (i + 1) % 128) {
        const struct sg2drv_request *r = &gen_drv->request[i];
        if (r->type == 2 && ((uint32_t)(n < 24 ? r->voice : r->half) & bit))
            return 1;
    }
    return 0;
}

/* Streams mode: ADPCM stream commands on a few voices, so requests queue
 * up and get cancelled. */
static int streams_mode;
static const uint8_t stream_cmds[] = { SG2_ADPCM_STREAM_OPEN, SG2_ADPCM_STREAM_OPEN, SG2_ADPCM_STREAM_PLAY,
                                       SG2_ADPCM_STREAM_PLAY, SG2_ADPCM_STREAM_STOP, SG2_ADPCM_STREAM_CLOSE,
                                       SG2_ADPCM_STREAM_VOLUME, SG2_ADPCM_STREAM_PITCH, SG2_NOP };

static struct sg2_cmd random_command(void)
{
    struct sg2_cmd c = { rnd_below(SG2_COMMAND_COUNT), 0, 0, 0 };
    uint32_t voice = rnd_below(48);
    if (streams_mode) {
        static const uint8_t voices[] = { 0, 1, 2, 6, 24, 25, 26, 30 };
        c.command = stream_cmds[rnd_below(sizeof stream_cmds)];
        voice = voices[rnd_below(sizeof voices)];
    }
    switch (c.command) {
    case SG2_VOICE_VOLUME:
    case SG2_VOICE_ADSR:
    case SG2_VOICE_SSA:
        c.arg1 = voice;
        c.arg2 = rnd_below(4) ? rnd() & 0xFFFF : rnd() | 0x80000000u;
        c.arg3 = rnd_below(4) ? rnd() & 0xFFFF : (uint32_t)-(int32_t)rnd_below(0x8000);
        break;
    case SG2_VOICE_NOTE_PITCH: {
        uint32_t base = rnd_below(128), note = rnd_below(128);
        uint32_t fine = (uint32_t)(int32_t)(rnd_below(65) - 32) & 0xFF, bend = rnd_below(128);
        c.arg1 = voice;
        c.arg2 = base << 24 | note << 16 | fine << 8 | bend;
        c.arg3 = rnd_below(5) << 24 | rnd_below(0x2000);
        break;
    }
    case SG2_CORE_ATTR:
        c.arg1 = rnd_below(3);
        c.arg2 = rnd_below(48);
        c.arg3 = rnd() & 0x3F;
        break;
    case SG2_MASTER_VOLUME:
    case SG2_EFFECT_RETURN_VOLUME:
        c.arg1 = rnd_below(2);
        c.arg2 = rnd() & 0xFFFF;
        c.arg3 = rnd() & 0xFFFF;
        break;
    case SG2_KEY_ON:
    case SG2_KEY_OFF:
    case SG2_EFFECT_SEND:
    case SG2_NOISE_ON:
        c.arg2 = mask24();
        c.arg3 = mask24();
        break;
    case SG2_EFFECT_END_ADDR:
        c.arg1 = rnd_below(2);
        c.arg2 = rnd() & 0x1FFFFF;
        break;
    case SG2_EFFECT_MODE:
    case SG2_EFFECT_MODE_CLEAR:
        c.arg1 = rnd_below(2);
        c.arg2 = rnd_below(10) | (rnd_below(4) ? 0 : 0x100);
        break;
    case SG2_EFFECT_DEPTH:
    case SG2_EFFECT_DELAY:
    case SG2_EFFECT_FEEDBACK:
        c.arg1 = rnd_below(2);
        c.arg2 = rnd();
        c.arg3 = rnd();
        break;
    case SG2_CHIP_INIT: c.arg1 = rnd_below(3); break;
    case SG2_VOICE_TRANS_WRITE:
    case SG2_VOICE_TRANS_READ:
        c.arg1 = 0x10000 + rnd_below(0x70000);
        c.arg2 = rnd() & 0x1FFFF0;
        c.arg3 = rnd_below(0x10000);
        break;
    case SG2_ADPCM_STREAM_OPEN: {
        uint32_t unit = 1 + rnd_below(4), size = (2 + rnd_below(0x7F)) << 8;
        uint32_t base = 0x20000 + (rnd_below(0x1000) << 4), ring = 0x20000 + rnd_below(0x20000);
        uint32_t loop = 0x800 + rnd_below(0x40000);
        c.arg1 = voice << 24 | unit << 16 | size | base >> 16;
        c.arg2 = (base & 0xFFFF) << 16 | (loop >> 8 & 0xFFFF);
        c.arg3 = (loop & 0xFF) << 24 | ring;
        for (int i = 0; i < nopened; i++)
            if (opened[i].voice == (int)voice)
                opened[i--] = opened[--nopened];
        if (nopened < 8) {
            opened[nopened].voice = (int)voice;
            opened[nopened].base = base;
            opened[nopened].size = size;
            nopened++;
        }
        break;
    }
    case SG2_ADPCM_STREAM_CLOSE:
        if (key_on_pending((int)voice)) {
            c.command = SG2_NOP;
            break;
        }
        c.arg1 = voice;
        for (int i = 0; i < nopened; i++)
            if (opened[i].voice == (int)voice)
                opened[i--] = opened[--nopened];
        break;
    case SG2_ADPCM_STREAM_PLAY:
    case SG2_ADPCM_STREAM_STOP:
        /* Only opened voices: the original divides by zero on the others'
         * interleave count. */
        if (nopened) {
            int v = opened[rnd_below((uint32_t)nopened)].voice;
            if (v < 24)
                c.arg1 = 1u << v;
            else
                c.arg2 = 1u << (v - 24);
            if (c.command == SG2_ADPCM_STREAM_PLAY)
                batch_played[v / 24] |= 1u << (v % 24);
        }
        break;
    case SG2_ADPCM_STREAM_VOLUME:
    case SG2_ADPCM_STREAM_PITCH:
        if (nopened && rnd_below(4)) {
            int v = opened[rnd_below((uint32_t)nopened)].voice;
            if (v < 24)
                c.arg1 = 1u << v;
            else
                c.arg2 = 1u << (v - 24);
        } else {
            c.arg1 = mask24() & rnd() & rnd();
            c.arg2 = mask24() & rnd() & rnd();
        }
        c.arg3 = c.command == SG2_ADPCM_STREAM_PITCH ? rnd_below(96000) : rnd();
        break;
    case SG2_PCM_STREAM_START:
        c.arg1 = 0x100000 + (rnd_below(0x100) << 10);
        c.arg2 = (2 + rnd_below(0x80)) << 10;
        break;
    case SG2_PCM_STREAM_VOLUME:
        c.arg1 = rnd() & 0xFFFF;
        c.arg2 = rnd() & 0xFFFF;
        break;
    case SG2_PCM_STREAM_EFFECT: c.arg1 = rnd_below(3); break;
    default:
        c.arg1 = rnd();
        c.arg2 = rnd();
        c.arg3 = rnd();
        break;
    }
    if (c.command == SG2_ADPCM_STREAM_INIT)
        nopened = 0;
    return c;
}

/* NAX somewhere in or around each opened stream's buffer. */
static void random_nax(uint32_t *nax)
{
    for (int i = 0; i < 48; i++)
        nax[i] = rnd() & 0x1FFFF0;
    for (int i = 0; i < nopened; i++) {
        uint32_t r = rnd_below(8), half = opened[i].size / 2;
        uint32_t at = r < 3 ? opened[i].base + 16 + rnd_below(half - 16)
                    : r < 6 ? opened[i].base + half + 16 + rnd_below(half - 16)
                            : opened[i].base + (r == 6 ? 0 : half);
        nax[opened[i].voice] = at;
    }
}

static int compare_calls(const struct sd_record *a, const struct sd_record *b, int from_a, int from_b, int step)
{
    int na = a->count - from_a, nb = b->count - from_b;
    for (int i = 0; i < na && i < nb; i++)
        if (!sd_call_equal(&a->calls[from_a + i], &b->calls[from_b + i])) {
            fprintf(stderr, "step %d: call %d differs\n  C:    ", step, i);
            sd_call_print(stderr, &a->calls[from_a + i]);
            fprintf(stderr, "  orig: ");
            sd_call_print(stderr, &b->calls[from_b + i]);
            return 1;
        }
    if (na != nb) {
        fprintf(stderr, "step %d: %d calls from C, %d from the original\n", step, na, nb);
        return 1;
    }
    return 0;
}

static void test_against_original(const uint8_t *irx, size_t size, int steps)
{
    uint8_t *ram_c = calloc(1, SG2_IOP_RAM_SIZE), *ram_o = calloc(1, SG2_IOP_RAM_SIZE);
    struct sg2drv *drv = calloc(1, sizeof *drv);
    static struct sd_record rc, ro;
    struct sg2_ref *ref = 0;
    if (!ram_c || !ram_o || !drv)
        exit(1);
    for (uint32_t i = 0x10000; i < SG2_REF_BASE; i++)
        ram_c[i] = ram_o[i] = (uint8_t)rnd();
    sd_record_init(&rc, ram_c, SG2_REF_BASE, 7);
    sd_record_init(&ro, ram_o, SG2_REF_BASE, 7);
    if (sg2_ref_open(&ref, irx, size, ram_o, &sd_record_ops, &ro) != 0) {
        fprintf(stderr, "sg2_ref_open: %s\n", ref ? sg2_ref_error(ref) : "out of memory");
        check_failures++;
        goto done;
    }
    sg2drv_init(drv, ram_c, &sd_record_ops, &rc);
    gen_drv = drv;

    int calls = 0, fires = 0, failures = 0;
    struct sg2_cmd cmds[24];
    uint8_t reply_c[SG2_REPLY_SIZE], reply_o[SG2_REPLY_SIZE];
    for (int step = 0; step < steps && !failures; step++) {
        int n = (int)rnd_below(rnd_below(4) ? 6 : 24);
        streams_mode = step / 500 % 2;
        batch_played[0] = batch_played[1] = 0;
        for (int i = 0; i < n; i++) {
            cmds[i] = random_command();
            /* Sometimes close and reopen a voice in one call, while its upload may be in flight. */
            if (cmds[i].command == SG2_ADPCM_STREAM_CLOSE && streams_mode && cmds[i].arg1 < 48 && i + 1 < n && rnd_below(2)) {
                struct sg2_cmd open;
                do
                    open = random_command();
                while (open.command != SG2_ADPCM_STREAM_OPEN);
                /* Forget the voice random_command picked; this one opens cmds[i]'s. */
                for (int k = 0; k < nopened; k++)
                    if (opened[k].voice == (int)(open.arg1 >> 24))
                        opened[k--] = opened[--nopened];
                open.arg1 = (open.arg1 & 0xFFFFFF) | cmds[i].arg1 << 24;
                for (int k = 0; k < nopened; k++)
                    if (opened[k].voice == (int)(open.arg1 >> 24))
                        opened[k--] = opened[--nopened];
                if (nopened < 8) {
                    opened[nopened].voice = (int)(open.arg1 >> 24);
                    opened[nopened].base = (open.arg1 & 0xFF) << 16 | open.arg2 >> 16;
                    opened[nopened].size = open.arg1 & 0xFF00;
                    nopened++;
                }
                cmds[++i] = open;
            }
        }
        random_nax(rc.nax);
        memcpy(ro.nax, rc.nax, sizeof rc.nax);
        rc.block_status = ro.block_status = rnd_below(3) ? 0 : (rnd() & 0x01000000u);
        rc.seed = ro.seed = rnd();

        int from_c = rc.count, from_o = ro.count;
        sg2drv_rpc(drv, cmds, n, reply_c);
        if (sg2_ref_rpc(ref, cmds, n, reply_o) != 0) {
            fprintf(stderr, "step %d: the original failed: %s\n", step, sg2_ref_error(ref));
            for (int i = 0; i < n; i++)
                fprintf(stderr, "  %02X %08X %08X %08X\n", (unsigned)cmds[i].command, (unsigned)cmds[i].arg1,
                        (unsigned)cmds[i].arg2, (unsigned)cmds[i].arg3);
            for (int i = drv->request_read; i != drv->request_write; i = (i + 1) % 128)
                fprintf(stderr, "  queued %d voice %X half %X unit %d\n", (int)drv->request[i].type,
                        (unsigned)drv->request[i].voice, (unsigned)drv->request[i].half, (int)drv->request[i].unit);
            failures++;
            break;
        }
        failures += compare_calls(&rc, &ro, from_c, from_o, step);
        if (memcmp(reply_c, reply_o, SG2_REPLY_SIZE) != 0) {
            fprintf(stderr, "step %d: status blocks differ\n", step);
            failures++;
        }
        calls += n;

        /* Transfer interrupts of a running PCM stream. */
        if (rc.handler[0] && ro.handler[0] && rnd_below(2)) {
            int k = 1 + (int)rnd_below(3);
            for (int i = 0; i < k; i++) {
                rc.block_status = ro.block_status = rnd() & 0x01000000u;
                from_c = rc.count;
                from_o = ro.count;
                CHECK_EQ(sd_record_fire(&rc, 0), sd_record_fire(&ro, 0));
                failures += compare_calls(&rc, &ro, from_c, from_o, step);
                fires++;
            }
            if (!rc.block_buffer[0] != !ro.block_buffer[0] ||
                (rc.block_buffer[0] && memcmp(rc.block_buffer[0], ro.block_buffer[0], 0x800) != 0)) {
                fprintf(stderr, "step %d: PCM buffers differ\n", step);
                failures++;
            }
        }
    }
    check_failures += failures;
    printf("test_sg2drv: %d steps, %d commands, %d libsd calls, %d transfer interrupts: %s\n", steps, calls, rc.count,
           fires, failures ? "DIFFERENT" : "identical to the original");
done:
    sg2_ref_close(ref);
    sd_record_free(&rc);
    sd_record_free(&ro);
    free(drv);
    free(ram_c);
    free(ram_o);
}

int main(int argc, char **argv)
{
    test_scenario();
    test_pitch();
    size_t size = 0;
    uint8_t *irx = argc > 1 && argv[1][0] ? sg2_read_driver(argv[1], &size) : 0;
    if (irx) {
        test_against_original(irx, size, argc > 2 ? atoi(argv[2]) : 40000);
        free(irx);
    } else {
        printf("test_sg2drv: no Disc image, skipping the comparison with the original\n");
    }
    return check_finish("test_sg2drv");
}
