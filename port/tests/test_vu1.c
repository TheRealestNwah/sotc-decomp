/*
 * The VU1 reference interpreter on hand-assembled microprograms (synthetic
 * data only), plus, when the owner's MANAGER.XFF is given as argv[1] and
 * exists, a check that every microprogram set loads and fully decodes.
 */
#include "check.h"
#include "vu1.h"
#include "vu1_asm.h"
#include "vu1_mc.h"
#include "vu1_ops.h"

#include <stdlib.h>
#include <string.h>

static struct vu1 vu;

struct kicks {
    int count;
    size_t size[8];
    uint32_t first_word[8];
};

static void on_kick(void *ctx, const uint8_t *packet, size_t size)
{
    struct kicks *k = ctx;
    if (k->count < 8) {
        k->size[k->count] = size;
        memcpy(&k->first_word[k->count], packet, 4);
    }
    k->count++;
}

static void fresh(void)
{
    vu.kick = NULL;
    vu.kick_ctx = NULL;
    vu1_reset(&vu);
    for (uint32_t pc = 0; pc < 64; pc++)
        put_pair(&vu, pc, UNOP, LNOP);
}

/* A 4x4 transform as games write it: MULAx/MADDAy/MADDAz/MADDw, row-major columns in memory. */
static void test_transform(void)
{
    fresh();
    put_f(&vu, 0, 1, 2, 3, 0);      /* column 0 */
    put_f(&vu, 1, 4, 5, 6, 0);      /* column 1 */
    put_f(&vu, 2, 7, 8, 9, 0);      /* column 2 */
    put_f(&vu, 3, 10, 11, 12, 1);   /* column 3 */
    put_f(&vu, 4, 0.5f, -1, 2, 1);  /* vertex */
    for (unsigned r = 0; r < 5; r++)
        put_pair(&vu, r, UNOP, lo(0x00, DXYZW, 1 + r, 0, (int)r)); /* lq vf(1+r), r(vi0) */
    put_pair(&vu, 5, up_special(0x18, DXYZW, 5, 1), LNOP);         /* mulax ACC, vf1, vf5 */
    put_pair(&vu, 6, up_special(0x09, DXYZW, 5, 2), LNOP);         /* madday ACC, vf2, vf5 */
    put_pair(&vu, 7, up_special(0x0A, DXYZW, 5, 3), LNOP);         /* maddaz ACC, vf3, vf5 */
    put_pair(&vu, 8, up(0x0B, DXYZW, 5, 4, 6), LNOP);              /* maddw vf6, vf4, vf5 */
    put_pair(&vu, 9, UNOP | EBIT, lo(0x01, DXYZW, 0, 6, 8));       /* sq vf6, 8(vi0) [E] */
    CHECK_EQ(vu1_run(&vu, 0, 100), 0);
    float x = ((1 * 0.5f + 4 * -1.0f) + 7 * 2.0f) + 10 * 1.0f;
    float y = ((2 * 0.5f + 5 * -1.0f) + 8 * 2.0f) + 11 * 1.0f;
    CHECK_EQ(get_f(&vu, 8, 0), x);
    CHECK_EQ(get_f(&vu, 8, 1), y);
    CHECK_EQ(get_f(&vu, 8, 3), 1.0f);
    CHECK_EQ(vu.tpc, 11u);  /* after the E bit's delay slot */
    CHECK(vu.executed == 11); /* the delay slot ran */
    CHECK_EQ(vu.unknown, 0u);
}

/* FMAC results arrive after 4 cycles: a dependent instruction stalls but sees the new value. */
static void test_fmac_stall(void)
{
    fresh();
    vu.vf[1].f[0] = 3.0f;
    put_pair(&vu, 0, up(0x28, DX, 1, 1, 2), LNOP);           /* add.x vf2, vf1, vf1 */
    put_pair(&vu, 1, up(0x28, DX, 2, 2, 3) | EBIT, LNOP);    /* add.x vf3, vf2, vf2 [E] */
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(vu.vf[3].f[0], 12.0f);

    /* Without a dependency there is no stall: two pairs plus the delay slot take 3 cycles before the drain. */
    fresh();
    put_pair(&vu, 0, up(0x28, DX, 1, 1, 2), LNOP);
    put_pair(&vu, 1, UNOP | EBIT, LNOP);
    vu1_run(&vu, 0, 10);
    uint64_t plain = vu.cycle;
    fresh();
    vu.vf[1].f[0] = 3.0f;
    put_pair(&vu, 0, up(0x28, DX, 1, 1, 2), LNOP);
    put_pair(&vu, 1, up(0x28, DX, 2, 2, 3) | EBIT, LNOP);
    vu1_run(&vu, 0, 10);
    CHECK_EQ(vu.cycle - plain, 3u); /* the add waited from cycle 1 to cycle 4 */
}

/* Q arrives 7 cycles after DIV; reads before that see the old Q, WAITQ waits. */
static void test_q_latency(void)
{
    fresh();
    vu.q = 2.0f;
    vu.vf[1].f[0] = 1.0f;
    vu.vf[2].f[0] = 4.0f;
    vu.vf[4] = (union vu1_reg){ { 10, 10, 10, 10 } };
    put_pair(&vu, 0, UNOP, lo_fields(0x38, 2, 0, 1, 0));      /* div Q, vf1x, vf2x */
    put_pair(&vu, 1, up(0x1C, DX, 0, 4, 3), LNOP);             /* mulq.x vf3, vf4, Q (old Q) */
    put_pair(&vu, 2, UNOP, lo_special(0x3B, 0, 0, 0));         /* waitq */
    put_pair(&vu, 3, up(0x1C, DX, 0, 4, 5) | EBIT, LNOP);      /* mulq.x vf5, vf4, Q (new Q) */
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(vu.vf[3].f[0], 20.0f);
    CHECK_EQ(vu.vf[5].f[0], 2.5f);
    CHECK_EQ(vu.q, 0.25f);

    /* WAITQ in the lower slot stalls its pair, so the upper sees the new Q. */
    fresh();
    vu.q = 2.0f;
    vu.vf[1].f[0] = 1.0f;
    vu.vf[2].f[0] = 4.0f;
    vu.vf[4] = (union vu1_reg){ { 10, 10, 10, 10 } };
    put_pair(&vu, 0, UNOP, lo_fields(0x38, 2, 0, 1, 0));                          /* div Q, vf1x, vf2x */
    put_pair(&vu, 1, up(0x1C, DX, 0, 4, 3) | EBIT, lo_special(0x3B, 0, 0, 0)); /* mulq.x vf3, vf4, Q; waitq */
    put_pair(&vu, 2, UNOP, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(vu.vf[3].f[0], 2.5f);
}

/* The I bit loads I after the upper instruction beside it has read the old I (#4980). */
static void test_i_bit(void)
{
    fresh();
    vu.vf[4] = (union vu1_reg){ { 10, 10, 10, 10 } };
    put_pair(&vu, 0, UNOP | IBIT, vu1_bits(255.0f));                         /* loi 255 */
    put_pair(&vu, 1, up(0x1E, DX, 0, 4, 3) | IBIT, vu1_bits(128.0f));        /* muli.x vf3, vf4, I; loi 128 */
    put_pair(&vu, 2, up(0x1E, DX, 0, 4, 5) | EBIT, LNOP);                    /* muli.x vf5, vf4, I */
    put_pair(&vu, 3, UNOP, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(vu.vf[3].f[0], 2550.0f);
    CHECK_EQ(vu.vf[5].f[0], 1280.0f);
    CHECK_EQ(vu.i, 128.0f);
}

/* MAC flags arrive 4 cycles after the FMAC op; FMAND before then sees the old flags. */
static void test_flag_latency(void)
{
    fresh();
    vu.vi[2] = 0xFFFF;
    vu.vf[1].f[0] = 5.0f;
    put_pair(&vu, 0, up(0x2C, DX, 1, 1, 3), LNOP);             /* sub.x vf3, vf1, vf1: zero -> Z(x) */
    put_pair(&vu, 1, UNOP, lo(0x1A, 0, 4, 2, 0));              /* fmand vi4, vi2 (too early) */
    put_pair(&vu, 2, UNOP, LNOP);
    put_pair(&vu, 3, UNOP, LNOP);
    put_pair(&vu, 4, UNOP, lo(0x1A, 0, 5, 2, 0));              /* fmand vi5, vi2 (arrived) */
    put_pair(&vu, 5, UNOP | EBIT, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 20), 0);
    CHECK_EQ(vu.vi[4], 0);
    CHECK_EQ(vu.vi[5], 0x0008); /* Z for x */
}

/* Branches: delay slot, and the old-VI rule right after an integer write. */
static void test_branches(void)
{
    fresh();
    put_pair(&vu, 0, UNOP, lo(0x08, 0, 1, 0, 1));              /* iaddiu vi1, vi0, 1 */
    put_pair(&vu, 1, UNOP, lo(0x29, 0, 1, 0, 3));              /* ibne vi1, vi0, +3 (reads old vi1 = 0) */
    put_pair(&vu, 2, UNOP, lo(0x08, 0, 2, 0, 7));              /* delay slot: iaddiu vi2, vi0, 7 */
    put_pair(&vu, 3, UNOP | EBIT, lo(0x08, 0, 3, 0, 1));       /* not-taken path: vi3 = 1 */
    put_pair(&vu, 4, UNOP, LNOP);
    put_pair(&vu, 5, UNOP | EBIT, lo(0x08, 0, 3, 0, 2));       /* taken path: vi3 = 2 */
    put_pair(&vu, 6, UNOP, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 20), 0);
    CHECK_EQ(vu.vi[2], 7);
    CHECK_EQ(vu.vi[3], 1);
    CHECK_EQ(vu.vi_branch_old, 1u);

    /* With a pair in between the branch sees the new value. */
    fresh();
    put_pair(&vu, 0, UNOP, lo(0x08, 0, 1, 0, 1));
    put_pair(&vu, 1, UNOP, LNOP);
    put_pair(&vu, 2, UNOP, lo(0x29, 0, 1, 0, 3));              /* ibne -> 6 */
    put_pair(&vu, 3, UNOP, LNOP);
    put_pair(&vu, 4, UNOP | EBIT, lo(0x08, 0, 3, 0, 1));
    put_pair(&vu, 5, UNOP, LNOP);
    put_pair(&vu, 6, UNOP | EBIT, lo(0x08, 0, 3, 0, 2));
    put_pair(&vu, 7, UNOP, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 20), 0);
    CHECK_EQ(vu.vi[3], 2);
    CHECK_EQ(vu.tpc, 8u);

    /* BAL/JR round trip; MSCNT resumes after the E bit. */
    fresh();
    put_pair(&vu, 0, UNOP, lo(0x21, 0, 15, 0, 9));             /* bal vi15, 10 */
    put_pair(&vu, 1, UNOP, LNOP);
    put_pair(&vu, 2, UNOP | EBIT, lo(0x08, 0, 4, 0, 5));       /* vi4 = 5 [E] */
    put_pair(&vu, 3, UNOP, LNOP);
    put_pair(&vu, 4, UNOP | EBIT, lo(0x08, 0, 4, 0, 6));       /* continued: vi4 = 6 [E] */
    put_pair(&vu, 5, UNOP, LNOP);
    put_pair(&vu, 10, UNOP, LNOP);
    put_pair(&vu, 11, UNOP, lo(0x24, 0, 0, 15, 0));            /* jr vi15 */
    put_pair(&vu, 12, UNOP, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 20), 0);
    CHECK_EQ(vu.vi[15], 2);
    CHECK_EQ(vu.vi[4], 5);
    CHECK_EQ(vu.tpc, 4u);
    CHECK_EQ(vu1_continue(&vu, 20), 0);
    CHECK_EQ(vu.vi[4], 6);

    /* IADDI's 5-bit immediate is signed, in bits 6-10. */
    fresh();
    vu.vi[2] = 10;
    put_pair(&vu, 0, UNOP, lo_op(0x32, 1, 2, (unsigned)-3 & 31u)); /* iaddi vi1, vi2, -3 */
    put_pair(&vu, 1, UNOP | EBIT, lo_op(0x32, 3, 0, 15));          /* iaddi vi3, vi0, 15 */
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(vu.vi[1], 7);
    CHECK_EQ(vu.vi[3], 15);

    /* A program that never ends. */
    fresh();
    put_pair(&vu, 0, UNOP, lo(0x20, 0, 0, 0, -1));             /* b 0 */
    CHECK_EQ(vu1_run(&vu, 0, 50), -1);
}

/* XGKICK sends the packet up to the EOP tag. */
static void test_xgkick(void)
{
    struct kicks k = { 0 };
    fresh();
    vu.kick = on_kick;
    vu.kick_ctx = &k;
    /* tag 1: PACKED, NLOOP 2, NREG 3 -> 6 qwords; tag 2: REGLIST NLOOP 3 NREG 1 -> 2 qwords, EOP. */
    uint64_t t1 = 2u | (uint64_t)3 << 60, t2 = 3u | 1u << 15 | (uint64_t)1 << 58 | (uint64_t)1 << 60;
    memcpy(vu.mem + 0x100 * 16, &t1, 8);
    memcpy(vu.mem + 0x107 * 16, &t2, 8);
    put_pair(&vu, 0, UNOP, lo(0x08, 0, 1, 0, 0x100));          /* iaddiu vi1, vi0, 0x100 */
    put_pair(&vu, 1, UNOP | EBIT, lo_special(0x6C, 0, 0, 1));  /* xgkick vi1 */
    CHECK_EQ(vu1_run(&vu, 0, 10), 0);
    CHECK_EQ(k.count, 1);
    CHECK_EQ(k.size[0], (size_t)(16 + 6 * 16 + 16 + 2 * 16));
    CHECK_EQ(k.first_word[0], 2u);
    static uint8_t zero[VU1_MEM_SIZE];
    CHECK_EQ(vu1_gif_packet_size(zero, 0), 0u); /* no EOP anywhere */
}

/* CLIP shifts six judgement bits into the clipping flag; FCAND tests it. */
static void test_clip(void)
{
    fresh();
    vu.vf[1] = (union vu1_reg){ { 2.0f, -0.5f, -3.0f, 1.0f } }; /* x > w, z < -w */
    put_pair(&vu, 0, up_special(0x1F, DX | DY | DZ, 1, 1), LNOP);
    put_pair(&vu, 1, UNOP, LNOP);
    put_pair(&vu, 2, UNOP, LNOP);
    put_pair(&vu, 3, UNOP, LNOP);
    put_pair(&vu, 4, UNOP, lo(0x12, 0, 0, 0, 0) | 0x000020u); /* fcand vi1, 0x20 (-z) */
    put_pair(&vu, 5, UNOP | EBIT, LNOP);
    CHECK_EQ(vu1_run(&vu, 0, 20), 0);
    CHECK_EQ(vu.clip, 0x21u);
    CHECK_EQ(vu.vi[1], 1);
}

/* VU float details shared with the translations. */
static void test_ops(void)
{
    CHECK_EQ(vu1_bits(vu1_max(-0.0f, 0.0f)), 0u);
    CHECK_EQ(vu1_bits(vu1_min(-0.0f, 0.0f)), 0x80000000u);
    CHECK_EQ(vu1_max(-2.0f, -3.0f), -2.0f);
    CHECK_EQ(vu1_ftoi(1.75f, 4), 28);
    CHECK_EQ(vu1_ftoi(-1.75f, 0), -1);
    CHECK_EQ(vu1_ftoi(1e30f, 0), INT32_MAX);
    CHECK_EQ(vu1_itof(28, 4), 1.75f);
    CHECK_EQ(vu1_bits(vu1_div(1.0f, 0.0f)), 0x7F7FFFFFu);
    CHECK_EQ(vu1_bits(vu1_div(-1.0f, 0.0f)), 0xFF7FFFFFu);
}

static void test_disasm(void)
{
    char s[160];
    vu1_disasm((uint64_t)up_special(0x18, DXYZW, 5, 1) << 32 | lo(0x00, DXYZW, 9, 4, 1), 0, s, sizeof(s));
    CHECK(strncmp(s, "mulax.xyzw ACC, vf01, vf05", 26) == 0);
    CHECK(strstr(s, "lq.xyzw vf09, 1(vi04)") != NULL);
    vu1_disasm((uint64_t)(UNOP | EBIT) << 32 | lo(0x29, 0, 3, 0, -5), 0x10, s, sizeof(s));
    CHECK(strstr(s, "ibne vi03, vi00, L00c") != NULL);
    CHECK(strstr(s, "[E]") != NULL);
    vu1_disasm((uint64_t)(up(0x1E, DX | DY, 0, 30, 30) | IBIT) << 32 | 0x3F000000u, 0, s, sizeof(s));
    CHECK(strstr(s, "muli.xy vf30, vf30, I") != NULL);
    CHECK(strstr(s, "loi 0.5") != NULL);
}

/* Local only: every set in the owner's MANAGER.XFF uploads and decodes. */
static int test_manager(const char *path)
{
    size_t size;
    uint8_t *xff = vu1_mc_read_file(path, &size);
    if (!xff) {
        printf("test_vu1: %s not found, skipping the microcode check\n", path);
        return 0;
    }
    int total = 0;
    for (int set = 0; set < VU1_MC_COUNT; set++) {
        const uint8_t *packet;
        size_t packet_size;
        CHECK_EQ(vu1_mc_find(xff, size, set, &packet, &packet_size), 0);
        fresh();
        int n = vu1_mc_upload(packet, packet_size, vu.micro);
        CHECK(n > 0);
        for (int pc = 0; pc < n; pc++) {
            char s[160];
            vu1_disasm(vu1_fetch(&vu, (uint32_t)pc), (uint32_t)pc, s, sizeof(s));
            if (strstr(s, "?")) {
                fprintf(stderr, "%s L%03x: %s\n", vu1_mc_symbol(set), pc, s);
                check_failures++;
            }
        }
        total += n;
    }
    printf("test_vu1: %d instruction pairs in %d sets decode\n", total, VU1_MC_COUNT);
    free(xff);
    return 1;
}

int main(int argc, char **argv)
{
    test_transform();
    test_fmac_stall();
    test_q_latency();
    test_i_bit();
    test_flag_latency();
    test_branches();
    test_xgkick();
    test_clip();
    test_ops();
    test_disasm();
    if (argc > 1)
        test_manager(argv[1]);
    return check_finish("test_vu1");
}
