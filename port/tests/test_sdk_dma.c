/* libdma and libpkt over the Render translator (sdk_dma.h). */
#include "lowmem.h"
#include "check.h"
#include "gs_regs.h"
#include "gs_translate.h"
#include "sdk_dma.h"
#include "sdk_vif.h"

#include <stdio.h>
#include <string.h>

static int primitives;

static void on_draw(void *user, const struct gs_batch *batch)
{
    (void)user;
    primitives += (int)batch->primitives;
}

static sceGifTag giftag(uint32_t nloop, int eop, int flg, int nreg, uint64_t regs)
{
    sceGifTag t;

    t.tag[0] = nloop | (uint64_t)(eop != 0) << 15 | (uint64_t)flg << 58 | (uint64_t)nreg << 60;
    t.tag[1] = regs;
    return t;
}

static uint32_t word(const void *base, int i)
{
    uint32_t w;

    memcpy(&w, (const uint8_t *)base + 4 * i, 4);
    return w;
}

/* The Loader's SetPrimColor, word by word. */
static void test_packet_layout(void)
{
    _Alignas(16) uint32_t buf[64];
    sceVif1Packet pk;
    uint64_t d;
    void *end;

    memset(buf, 0xEE, sizeof(buf));
    sceVif1PkInit(&pk, buf);
    sceVif1PkReset(&pk);
    sceVif1PkCnt(&pk, 0);
    sceVif1PkOpenDirectCode(&pk, 0);
    sceVif1PkOpenGifTag(&pk, giftag(0, 1, 1, 2, GS_PRIM | GS_RGBAQ << 4));
    sceVif1PkAddGsData(&pk, 6 | 0x40);
    sceVif1PkAddGsData(&pk, 0x80402010u);
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkCloseDirectCode(&pk);
    sceVif1PkEnd(&pk, 0);
    end = sceVif1PkTerminate(&pk);

    CHECK(end == buf + 16);
    CHECK_EQ(word(buf, 0), 1u << 28 | 2u); /* cnt, 2 qwords */
    CHECK_EQ(word(buf, 1), 0u);
    CHECK_EQ(word(buf, 2), 0u);           /* VIF NOP */
    CHECK_EQ(word(buf, 3), 0x50000002u);  /* DIRECT 2 */
    memcpy(&d, buf + 4, 8);
    CHECK_EQ(d, 1u | 1u << 15 | 1ull << 58 | 2ull << 60); /* NLOOP 1 */
    memcpy(&d, buf + 8, 8);
    CHECK_EQ(d, 0x46u);
    memcpy(&d, buf + 10, 8);
    CHECK_EQ(d, 0x80402010u);
    CHECK_EQ(word(buf, 12), 7u << 28); /* end, 0 qwords */
    CHECK_EQ(word(buf, 13), 0u);
    CHECK_EQ(word(buf, 15), 0u);

    /* Odd REGLIST data is padded; PACKED counts qwords per register. */
    sceVif1PkReset(&pk);
    sceVif1PkCnt(&pk, 0);
    sceVif1PkOpenDirectCode(&pk, 1);
    sceVif1PkOpenGifTag(&pk, giftag(0, 1, 1, 1, GS_XYZ2));
    for (int i = 0; i < 3; i++)
        sceVif1PkAddGsData(&pk, (uint64_t)i);
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkOpenGifTag(&pk, giftag(0, 1, 0, 1, 0xE));
    sceVif1PkAddGsData(&pk, 0x123);
    sceVif1PkAddGsData(&pk, GS_FOGCOL);
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkCloseDirectCode(&pk);
    end = sceVif1PkTerminate(&pk);
    CHECK(end == buf + 24);
    CHECK_EQ(word(buf, 0), 1u << 28 | 5u);
    CHECK_EQ(word(buf, 3), 0x51000005u); /* DIRECTHL 5 */
    CHECK_EQ(word(buf, 4) & 0x7FFF, 3u);
    memcpy(&d, buf + 14, 8);
    CHECK_EQ(d, 0u); /* the pad */
    CHECK_EQ(word(buf, 16) & 0x7FFF, 1u);
}

/* Transfers from game memory. */

static struct gs_translator tr;

static void put_ad(uint8_t *p, int *q, uint32_t reg, uint64_t value)
{
    sceGifTag t = giftag(1, 1, 0, 1, 0xE);

    memcpy(p + 16 * (*q)++, t.tag, 16);
    memcpy(p + 16 * *q, &value, 8);
    memcpy(p + 16 * (*q)++ + 8, &(uint64_t){ reg }, 8);
}

static uint32_t test_base; /* a quadword-aligned stretch of game RAM */

static void put_tag(uint8_t *p, uint32_t id, uint32_t qwc, uint32_t addr)
{
    uint32_t w[4] = { id << 28 | qwc, addr, 0, 0 };

    memcpy(p, w, 16);
}

static void test_gif_chain(void)
{
    uint8_t *ram = (uint8_t *)(uintptr_t)test_base;
    sceDmaChan *gif = sceDmaGetChan(SCE_DMA_GIF);
    int q;

    sceDmaReset(0);
    /* next -> ref -> call -> ret -> end, each carrying one A+D write. */
    q = 1;
    put_tag(ram, 2 /* next */, 2, test_base + 0x100);
    put_ad(ram, &q, GS_FOGCOL, 0x11);
    put_tag(ram + 0x100, 3 /* ref */, 2, test_base + 0x200);
    q = 0;
    put_ad(ram + 0x200, &q, GS_TEXA, 0x22);
    q = 1;
    put_tag(ram + 0x110, 5 /* call */, 2, test_base + 0x300);
    put_ad(ram + 0x110, &q, GS_TEXCLUT, 0x33);
    q = 1;
    put_tag(ram + 0x300, 6 /* ret */, 2, 0);
    put_ad(ram + 0x300, &q, GS_SCANMSK, 2);
    q = 1;
    put_tag(ram + 0x140, 7 /* end */, 2, 0);
    put_ad(ram + 0x140, &q, GS_DIMX, 0x55);

    CHECK_EQ(sceDmaSend(gif, test_base), 0);
    CHECK_EQ(sceDmaSync(gif, 0, 0), 0);
    CHECK_EQ(tr.regs[GS_FOGCOL], 0x11u);
    CHECK_EQ(tr.regs[GS_TEXA], 0x22u);
    CHECK_EQ(tr.regs[GS_TEXCLUT], 0x33u);
    CHECK_EQ(tr.regs[GS_SCANMSK], 2u);
    CHECK_EQ(tr.regs[GS_DIMX], 0x55u);
    CHECK_EQ(sdk_dma_stats()->tags, 5u);
    CHECK_EQ(sdk_dma_stats()->qwords, 10u);
    CHECK_EQ(gif->tadr, 0u);

    /* A ret with an empty stack ends the chain too. */
    CHECK_EQ(sceDmaSend(gif, test_base + 0x300), 0);

    /* Chains that leave committed memory, loop, or nest calls too deep. */
    put_tag(ram + 0x400, 2, 0, 0x1F000000); /* past game RAM */
    CHECK_EQ(sceDmaSend(gif, test_base + 0x400), -1);
    put_tag(ram + 0x400, 3, 4, 0x01FFFFF0); /* data past EE RAM's end */
    CHECK_EQ(sceDmaSend(gif, test_base + 0x400), -1);
    CHECK_EQ(sceDmaSend(gif, 0x100408), -1); /* misaligned */
    put_tag(ram + 0x400, 2, 0, test_base + 0x400);    /* next to itself */
    CHECK_EQ(sceDmaSend(gif, test_base + 0x400), -1);
    put_tag(ram + 0x400, 5, 0, test_base + 0x400); /* calls itself */
    CHECK_EQ(sceDmaSend(gif, test_base + 0x400), -1);
    CHECK_EQ(sdk_dma_stats()->errors, 5u);
    CHECK_EQ(sceDmaSend(NULL, test_base), -1);
    CHECK(sceDmaGetChan(SDK_DMA_CHANNELS) == NULL);
}

/* The Loader's SetPrimColor and PutFont: packets in the scratchpad, sent
 * on VIF1 with tag transfer on. */
static void test_vif1_packets(void)
{
    struct {
        sceGifTag tag;
        sceGsDrawEnv1 env;
    } draw;
    uint32_t *spr = (uint32_t *)(uintptr_t)(LOWMEM_SCRATCHPAD_BASE + 0x2000);
    sceDmaChan *ch;
    sceVif1Packet pk;

    sceDmaReset(0);
    primitives = 0;
    draw.tag = giftag(8, 1, 0, 1, 0xE);
    sceGsSetDefDrawEnv(&draw.env, GS_PSMCT32, 640, 448, SCE_GS_ZALWAYS, 0);
    sceGsPutDrawEnv(&draw.tag);

    sceVif1PkInit(&pk, spr);
    sceVif1PkReset(&pk);
    sceVif1PkCnt(&pk, 0);
    sceVif1PkOpenDirectCode(&pk, 0);
    sceVif1PkOpenGifTag(&pk, giftag(0, 0, 1, 2, GS_PRIM | GS_RGBAQ << 4));
    sceVif1PkAddGsData(&pk, 6);
    sceVif1PkAddGsData(&pk, 0x80FFFFFFu);
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkOpenGifTag(&pk, giftag(0, 1, 1, 1, GS_XYZ2));
    for (int i = 0; i < 3; i++) {
        uint64_t x = (uint64_t)(0x6C00 + 16 * 8 * i), y = 0x7200;
        sceVif1PkAddGsData(&pk, x | y << 16);
        sceVif1PkAddGsData(&pk, (x + 16 * 8) | (y + 16 * 8) << 16);
    }
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkCloseDirectCode(&pk);
    sceVif1PkEnd(&pk, 0);
    sceVif1PkTerminate(&pk);

    ch = sceDmaGetChan(SCE_DMA_VIF1);
    ch->chcr |= SDK_DMA_CHCR_TTE;
    CHECK_EQ(sceDmaSend(ch, (0x2000 & 0x3FF0) | 0x80000000u), 0);
    gs_translator_flush(&tr);
    CHECK_EQ(primitives, 3);
    CHECK_EQ(sdk_vif_stats()->direct, 6u); /* 2 tags, 1 + 3 data qwords */
    CHECK_EQ(sdk_vif_stats()->ignored, 0u);
    CHECK_EQ(tr.stats.qwords[2], 6u);

    /* Data is taken by its length, and the DIRECT after it still lands. */
    sceDmaReset(0);
    primitives = 0;
    ch->chcr |= SDK_DMA_CHCR_TTE;
    {
        uint32_t w[] = {
            1u << 28 | 8u, 0, 0x01000404u /* STCYCL */, 0x6C040000u /* UNPACK V4-32, 4 vectors */,
            0, 0, 0, 0, /* 16 words of UNPACK data */
            0, 0, 0, 0,
            0, 0, 0, 0,
            0, 0, 0, 0,
            0x30000000u /* STROW */, 1, 2, 3,
            4, 0x14000000u /* MSCAL */, 0, 0x50000002u /* DIRECT 2 */,
        };
        sceGifTag t = giftag(1, 1, 1, 2, GS_PRIM | GS_XYZ2 << 4);
        uint64_t data[2] = { 0, 0 };
        memcpy(spr, w, sizeof(w));
        memcpy(spr + 28, t.tag, 16);
        memcpy(spr + 32, data, 16);
        put_tag((uint8_t *)(spr + 36), 7, 0, 0);
    }
    CHECK_EQ(sceDmaSend(ch, 0x80002000u), 0);
    CHECK_EQ(sdk_vif_stats()->ignored, 1u); /* MSCAL with no microcode */
    CHECK_EQ(sdk_vif_stats()->direct, 2u);
    CHECK_EQ(tr.regs[GS_PRIM], 0u);

    /* Without TTE the tag's VIF codes aren't sent, so the DIRECT in it isn't
     * seen. */
    sceDmaReset(0);
    sceVif1PkInit(&pk, spr);
    sceVif1PkCnt(&pk, 0);
    sceVif1PkOpenDirectCode(&pk, 0);
    sceVif1PkOpenGifTag(&pk, giftag(0, 1, 0, 1, 0xE));
    sceVif1PkAddGsData(&pk, 0x77);
    sceVif1PkAddGsData(&pk, GS_FOGCOL);
    sceVif1PkCloseGifTag(&pk);
    sceVif1PkCloseDirectCode(&pk);
    sceVif1PkEnd(&pk, 0);
    sceVif1PkTerminate(&pk);
    CHECK_EQ(sceDmaSend(sceDmaGetChan(SCE_DMA_VIF1), 0x80002000u), 0);
    CHECK_EQ(sdk_vif_stats()->direct, 0u);
    sceDmaGetChan(SCE_DMA_VIF1)->chcr |= SDK_DMA_CHCR_TTE;
    CHECK_EQ(sceDmaSend(sceDmaGetChan(SCE_DMA_VIF1), 0x80002000u), 0);
    CHECK_EQ(tr.regs[GS_FOGCOL], 0x77u);
    /* VIF0 isn't modelled: walked, not decoded. */
    CHECK_EQ(sceDmaSend(sceDmaGetChan(SCE_DMA_VIF0), 0x80002000u), 0);
    /* Scratchpad overrun. */
    put_tag((uint8_t *)(uintptr_t)(LOWMEM_SCRATCHPAD_BASE + 0x3FF0), 1, 1, 0);
    CHECK_EQ(sceDmaSend(ch, 0x80003FF0u), -1);
}

/* UNPACK into VU1 memory, and MPG + MSCAL with their double buffering. */
static void test_vif_unpack(void)
{
    /* One packet read from aligned memory. */
    static uint32_t w[] = {
        0x03000010u /* BASE 0x10 */, 0x02000020u /* OFFSET 0x20 */,
        0x6C018002u /* UNPACK V4-32, 1 qword, at 2 from TOPS */, 1, 2, 3, 4,
        0x01000102u /* STCYCL CL 2 WL 1: every other qword */,
        0x69020040u /* UNPACK V3-16 signed, 2 vectors, at 0x40 */,
        0x0002FFFFu, 0x00040003u, 0x00060005u,
        0x01000101u, 0x30000000u /* STROW */, 100, 200, 300, 400,
        0x20000000u /* STMASK: y from the row */, 0x04040404u,
        0x7C010050u /* masked UNPACK V4-32 at 0x50 */, 9, 9, 9, 9,
        0x4A010000u /* MPG: one pair at 0, the end bit on a NOP */, 0x8000033Cu, 0x400002FFu,
        0x14000000u /* MSCAL 0 */,
    };
    const struct vu1 *vu;
    uint32_t v[4];

    sdk_vif_reset();
    sdk_vif_feed(NULL, (const uint8_t *)w, sizeof(w) / 4, 0);
    vu = sdk_vif_vu1();
    memcpy(v, vu->mem + 0x12 * 16, 16); /* TOPS is BASE until a call */
    CHECK_EQ(v[0], 1u);
    CHECK_EQ(v[3], 4u);
    memcpy(v, vu->mem + 0x40 * 16, 16);
    CHECK_EQ(v[0], 0xFFFFFFFFu);
    CHECK_EQ(v[1], 2u);
    CHECK_EQ(v[2], 3u);
    memcpy(v, vu->mem + 0x42 * 16, 16);
    CHECK_EQ(v[0], 4u);
    CHECK_EQ(v[2], 6u);
    memcpy(v, vu->mem + 0x50 * 16, 16);
    CHECK_EQ(v[0], 9u);
    CHECK_EQ(v[1], 200u);
    CHECK_EQ(sdk_vif_stats()->runs, 1u);
    CHECK_EQ(sdk_vif_stats()->ignored, 0u);
    CHECK_EQ(vu->top, 0x10u);
    /* The next data goes to the other buffer. */
    sdk_vif_feed(NULL, (const uint8_t *)w + 2 * 4, 5, 2);
    memcpy(v, vu->mem + 0x32 * 16, 16);
    CHECK_EQ(v[0], 1u);
}

/* The narrow formats, in a packet that arrives a word at a time. */
static void test_vif_unpack_formats(void)
{
    static uint32_t w[] = {
        0x01000101u,
        0x62024000u /* UNPACK S-8 unsigned, 2 vectors, at 0 */, 0x000080FFu,
        0x65010010u /* UNPACK V2-16 signed, 1 vector, at 0x10 */, 0x0007FFFEu,
        0x6E010020u /* UNPACK V4-8 signed, 1 vector, at 0x20 */, 0x04FD02FFu,
    };
    const uint8_t *mem;
    uint32_t v[4];

    sdk_vif_reset();
    for (uint32_t i = 0; i < sizeof(w) / 4; i++)
        sdk_vif_feed(NULL, (const uint8_t *)&w[i], 1, i);
    mem = sdk_vif_vu1()->mem;
    memcpy(v, mem + 16, 16);
    CHECK_EQ(v[0], 0x80u);
    CHECK_EQ(v[3], 0x80u);
    memcpy(v, mem + 0x10 * 16, 16);
    CHECK_EQ(v[0], 0xFFFFFFFEu);
    CHECK_EQ(v[1], 7u);
    CHECK_EQ(v[2], 0xFFFFFFFEu);
    CHECK_EQ(v[3], 7u);
    memcpy(v, mem + 0x20 * 16, 16);
    CHECK_EQ(v[0], 0xFFFFFFFFu);
    CHECK_EQ(v[1], 2u);
    CHECK_EQ(v[2], 0xFFFFFFFDu);
    CHECK_EQ(v[3], 4u);
}

static int translated_at = -1, translated_resumes;

static void fake_call(struct vu1 *vu, uint32_t addr)
{
    (void)vu;
    translated_at = (int)addr;
}

static void fake_cont(struct vu1 *vu)
{
    (void)vu;
    translated_resumes++;
}

/* A registered translation runs while micro memory holds its program. */
static void test_vif_translation(void)
{
    static uint32_t w[] = {
        0x4A010000u /* MPG: one pair at 0 */, 0x8000033Cu, 0x400002FFu,
        0x14000002u /* MSCAL 2 */, 0x17000000u /* MSCNT */,
    };
    static const uint32_t image[2] = {0x8000033Cu, 0x400002FFu}, other[2] = {1, 2};
    const struct sdk_vif_program programs[] = {
        {(const uint8_t *)other, sizeof(other), fake_call, fake_cont},
        {(const uint8_t *)image, sizeof(image), fake_call, fake_cont},
    };

    sdk_vif_set_programs(programs, 2);
    sdk_vif_reset();
    sdk_vif_feed(NULL, (const uint8_t *)w, sizeof(w) / 4, 0);
    CHECK_EQ(translated_at, 2);
    CHECK_EQ(translated_resumes, 1);
    CHECK_EQ(sdk_vif_stats()->translated, 2u);
    sdk_vif_set_programs(NULL, 0);
}

int main(void)
{
    test_vif_unpack();
    test_vif_unpack_formats();
    test_vif_translation();
    struct gs_sink sink = { NULL, on_draw, NULL, NULL };

    test_packet_layout();
    CHECK_EQ(sceDmaSend(sceDmaGetChan(SCE_DMA_GIF), 0), -1); /* address 0 */
    test_base = lowmem_init();
    CHECK(test_base != 0);
    if (!test_base)
        return check_finish("test_sdk_dma");
    CHECK_EQ(gs_translator_init(&tr, &sink), 0);
    sdk_gs_init(&tr);
    test_gif_chain();
    test_vif1_packets();
    gs_translator_free(&tr);
    sdk_gs_init(NULL);
    return check_finish("test_sdk_dma");
}
