/* libgraph over the Render translator (sdk_graph.h). */
#include "check.h"
#include "ee_kernel.h"
#include "gs_regs.h"
#include "gs_translate.h"
#include "gs_vram.h"
#include "sdk_graph.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static struct {
    int draws, primitives, transfers, vsyncs, last_field;
    struct gs_transfer last;
    struct gs_pipe pipe;
} seen;

static void on_draw(void *user, const struct gs_batch *batch)
{
    (void)user;
    seen.draws++;
    seen.primitives += (int)batch->primitives;
    seen.pipe = *batch->pipe;
}

static void on_transfer(void *user, const struct gs_transfer *tr, const uint8_t *vram)
{
    (void)user;
    (void)vram;
    seen.transfers++;
    seen.last = *tr;
}

static void on_vsync(void *user, const struct gs_display *d, const uint8_t *vram)
{
    (void)user;
    (void)vram;
    seen.vsyncs++;
    seen.last_field = d->field;
}

static struct gs_translator tr;

static void begin(void)
{
    struct gs_sink sink = { NULL, on_draw, on_transfer, on_vsync };

    memset(&seen, 0, sizeof(seen));
    CHECK_EQ(gs_translator_init(&tr, &sink), 0);
    sdk_gs_init(&tr);
}

static void end(void)
{
    gs_translator_free(&tr);
}

static uint64_t priv(uint32_t offset)
{
    uint64_t v;

    memcpy(&v, sdk_gs_privregs() + offset, 8);
    return v;
}

/* Hand-computed values for the Loader's 640x448 display. */
static void test_environments(void)
{
    sceGsDrawEnv1 draw;
    sceGsDBuff db;
    sceGsAlphaEnv alpha;
    sceGsTexEnv tex;

    begin();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FIELD);
    CHECK_EQ(priv(GS_PRIV_SMODE2), 1u);
    CHECK_EQ(priv(GS_PRIV_IMR), 0xFF00u);

    CHECK_EQ(sceGsSetDefDrawEnv(&draw, GS_PSMCT32, 640, 448, SCE_GS_ZGEQUAL, 0), 8);
    CHECK_EQ(draw.frame1, 0xA0000u);       /* FBW 10 */
    CHECK_EQ(draw.zbuf1, 140u);            /* 10 x 14 pages, Z32, written */
    CHECK_EQ(draw.xyoffset1, 0x720000006C00ull); /* (2048 - 320, 2048 - 224) << 4 */
    CHECK_EQ(draw.scissor1, 0x01BF0000027F0000ull);
    CHECK_EQ(draw.test1, 0x50000u); /* ZTE, GEQUAL */
    CHECK_EQ(draw.prmodecont, 1u);
    CHECK_EQ(draw.colclamp, 1u);
    CHECK_EQ(draw.dthe, 0u);
    CHECK_EQ(draw.frame1addr, GS_FRAME_1);
    CHECK_EQ(draw.test1addr, GS_TEST_1);

    /* The Loader's SetTexDrawEnvironment: Z24, then depth writes masked. */
    sceGsSetDefDrawEnv(&draw, GS_PSMCT16, 640, 448, SCE_GS_ZALWAYS, GS_PSMZ24);
    CHECK_EQ(draw.zbuf1, 70u | 1u << 24); /* 10 x 7 16-bit pages */
    CHECK_EQ(draw.dthe, 1u);
    sceGsSetDefDrawEnv(&draw, GS_PSMCT32, 64, 32, SCE_GS_ZNOUSE, 0);
    CHECK_EQ(draw.zbuf1, 1u | 1ull << 32); /* no depth: writes masked */
    CHECK_EQ(draw.test1, 0x30000u);         /* ALWAYS */

    CHECK_EQ(sceGsSetDefDBuff(&db, GS_PSMCT32, 640, 448, SCE_GS_ZGEQUAL, 0, 1), 0);
    CHECK_EQ(db.giftag0.tag[0], 14u | 1u << 15 | 1ull << 60);
    CHECK_EQ(db.giftag0.tag[1], 0xEu);
    CHECK_EQ(db.draw0.frame1 & 0x1FF, 0u);
    CHECK_EQ(db.draw1.frame1 & 0x1FF, 140u);
    CHECK_EQ(db.draw0.zbuf1, 280u);
    CHECK_EQ(db.draw1.zbuf1, 280u);
    CHECK_EQ(db.disp[0].dispfb, 140u | 10u << 9);
    CHECK_EQ(db.disp[1].dispfb, 10u << 9);
    CHECK_EQ(db.disp[0].pmode, 0xFF25u);
    CHECK_EQ(db.disp[0].smode2, 1u);
    /* DX 636, DY 50, MAGH 3, DW 2559, DH 447 */
    CHECK_EQ(db.disp[0].display, 636u | 50u << 12 | 3u << 23 | 2559ull << 32 | 447ull << 44);
    CHECK_EQ(db.clear0.xyz2a, (uint64_t)(1728 * 16) | (uint64_t)(1824 * 16) << 16);
    CHECK_EQ(db.clear0.xyz2b, (uint64_t)(2368 * 16) | (uint64_t)(2272 * 16) << 16);
    CHECK_EQ(db.clear0.testb, 0x50000u);
    CHECK_EQ(db.clear0.prim, 6u);
    /* The SDK layout: draw0 at 0x60, draw1 at 0x150 (the Loader's offsets). */
    CHECK_EQ((int)((char *)&db.draw0 - (char *)&db), 0x60);
    CHECK_EQ((int)((char *)&db.giftag1 - (char *)&db), 0x140);
    CHECK_EQ((int)((char *)&db.draw1 - (char *)&db), 0x150);

    /* Sync's half-pixel offset for the odd field. */
    sceGsSetHalfOffset(&db.draw1, 0x800, 0x800, 1);
    CHECK_EQ(db.draw1.xyoffset1, 0x720800006C00ull);
    sceGsSetHalfOffset(&db.draw1, 0x800, 0x800, 0);
    CHECK_EQ(db.draw1.xyoffset1, db.draw0.xyoffset1);

    CHECK_EQ(sceGsSetDefAlphaEnv(&alpha, 1), 2);
    CHECK_EQ(alpha.alpha1, 0x44u);
    CHECK_EQ(alpha.alpha1addr, GS_ALPHA_1);
    CHECK_EQ(alpha.pabe, 1u);
    CHECK_EQ(alpha.pabeaddr, GS_PABE);

    /* The Loader's SetDrawnTextureEnvironment. */
    CHECK_EQ(sceGsSetDefTexEnv(&tex, 0, 0x1A40, 10, GS_PSMCT32, 10, 8, 0, 0, 0, 0, 1), 4);
    CHECK_EQ(tex.texflushaddr, GS_TEXFLUSH);
    CHECK_EQ(tex.tex11, 0x60u);
    CHECK_EQ(tex.tex01, 0x1A40u | 10u << 14 | 10ull << 26 | 8ull << 30 | 1ull << 34);
    CHECK_EQ(tex.clamp1, 5u);
    end();
}

static void test_swap_and_draw(void)
{
    sceGsDBuff db;

    begin();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FIELD);
    sceGsSetDefDBuff(&db, GS_PSMCT32, 640, 448, SCE_GS_ZGEQUAL, 0, 1);
    CHECK_EQ(sceGsSwapDBuff(&db, 1), 0);
    CHECK_EQ(priv(GS_PRIV_DISPFB1), db.disp[1].dispfb);
    CHECK_EQ(priv(GS_PRIV_DISPLAY1), db.disp[1].display);
    CHECK_EQ(priv(GS_PRIV_PMODE), 0xFF25u);
    CHECK(memcmp(tr.privregs, sdk_gs_privregs(), GS_PRIV_SIZE) == 0);
    /* The translator saw draw1 and the clear sprite. */
    CHECK_EQ(tr.regs[GS_FRAME_1], db.draw1.frame1);
    CHECK_EQ(tr.regs[GS_XYOFFSET_1], db.draw1.xyoffset1);
    CHECK_EQ(tr.regs[GS_TEST_1], db.draw1.test1); /* restored after the clear */
    CHECK_EQ(sceGsSyncPath(0, 0), 0);
    sdk_gs_vsync(); /* flushes */
    CHECK_EQ(seen.primitives, 1);
    CHECK_EQ(seen.pipe.fbp, 140);
    CHECK_EQ(seen.pipe.ztest, GS_CMP_ALWAYS);
    CHECK_EQ(seen.vsyncs, 1);

    /* An environment packet on its own. */
    sceGsSwapDBuff(&db, 2); /* id 0 */
    CHECK_EQ(tr.regs[GS_FRAME_1], db.draw0.frame1);
    end();
}

static void test_load_image(void)
{
    sceGsLoadImage li;
    uint32_t pixels[8], odd[3] = { 0x11223344, 0x55667788, 0x99AABBCC };
    uint32_t *big;

    begin();
    for (int i = 0; i < 8; i++)
        pixels[i] = 0x01020304u * (uint32_t)(i + 1);
    CHECK_EQ(sceGsSetDefLoadImage(&li, 0x40, 2, GS_PSMCT32, 1, 1, 4, 2), 6);
    CHECK_EQ(li.giftag0.tag[0], 4u | 1ull << 60);
    CHECK_EQ(li.bitbltbuf, 0x40ull << 32 | 2ull << 48);
    CHECK_EQ(li.trxpos, 1ull << 32 | 1ull << 48);
    CHECK_EQ(li.trxreg, 4u | 2ull << 32);
    CHECK_EQ(li.giftag1.tag[0], 2u | 1u << 15 | 2ull << 58);
    CHECK_EQ(sceGsExecLoadImage(&li, pixels), 0);
    CHECK_EQ(seen.transfers, 1);
    CHECK_EQ(seen.last.w, 4);
    CHECK_EQ(seen.last.h, 2);
    for (int i = 0; i < 8; i++)
        CHECK_EQ(gs_vram_read(tr.vram, 0x40, 2, GS_PSMCT32, 1 + i % 4, 1 + i / 4), pixels[i]);

    /* A size that isn't whole qwords: padded, not read past. */
    sceGsSetDefLoadImage(&li, 0, 1, GS_PSMCT32, 0, 0, 3, 1);
    sceGsExecLoadImage(&li, odd);
    CHECK_EQ(seen.transfers, 2);
    CHECK_EQ(gs_vram_read(tr.vram, 0, 1, GS_PSMCT32, 2, 0), odd[2]);

    /* More than one GIF tag's worth (0x7FFF qwords). */
    big = malloc(512 * 512 * 4);
    CHECK(big != NULL);
    if (big) {
        for (int i = 0; i < 512 * 512; i++)
            big[i] = (uint32_t)i * 2654435761u;
        sceGsSetDefLoadImage(&li, 0x400, 8, GS_PSMCT32, 0, 0, 512, 512);
        CHECK_EQ(li.giftag1.tag[0] & 0x7FFF, 0x7FFFu);
        sceGsExecLoadImage(&li, big);
        CHECK_EQ(seen.transfers, 3);
        CHECK_EQ(gs_vram_read(tr.vram, 0x400, 8, GS_PSMCT32, 511, 511), big[512 * 512 - 1]);
        CHECK_EQ(gs_vram_read(tr.vram, 0x400, 8, GS_PSMCT32, 100, 300), big[300 * 512 + 100]);
        free(big);
    }
    end();
}

static void test_imr(void)
{
    begin();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FIELD);
    /* KERNEL's unmasking of FINISH, and its handler's save and restore. */
    CHECK_EQ(sceGsPutIMR(sceGsGetIMR() & ~0x200), 0xFF00);
    CHECK_EQ(sceGsGetIMR(), 0xFD00);
    CHECK_EQ(isceGsPutIMR(0xFF00), 0xFD00);
    CHECK_EQ(isceGsPutIMR(0xFD00), 0xFF00);
    CHECK_EQ(priv(GS_PRIV_IMR), 0xFD00u);
    /* A mode change (mode 1) keeps the mask. */
    sceGsResetGraph(1, SCE_GS_NOINTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    CHECK_EQ(sceGsGetIMR(), 0xFD00);
    CHECK_EQ(priv(GS_PRIV_SMODE2), 2u);
    CHECK_EQ(sceGsResetPath(), 0);
    end();
}

static int fields[8], nfields;

static void vsync_thread(void *arg)
{
    (void)arg;
    for (int i = 0; i < 3; i++)
        fields[nfields++] = sceGsSyncV(0);
}

static void test_syncv(void)
{
    EeThreadParam p;

    CHECK_EQ(ee_kernel_init(64 * 1024), 0);
    begin();
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FIELD);
    nfields = 0;
    memset(&p, 0, sizeof(p));
    p.entry = vsync_thread;
    p.initPriority = 10;
    CHECK(ee_StartThread(ee_CreateThread(&p), NULL) >= 0);
    CHECK_EQ(ee_kernel_run(), 0);
    CHECK_EQ(nfields, 0); /* waiting */
    for (int i = 0; i < 3; i++) {
        sdk_gs_vsync();
        CHECK_EQ(seen.last_field, (i + 1) & 1);
        CHECK_EQ(ee_kernel_run(), 0);
        CHECK_EQ(nfields, i + 1);
    }
    CHECK_EQ(fields[0], 1);
    CHECK_EQ(fields[1], 0);
    CHECK_EQ(fields[2], 1);
    CHECK_EQ(priv(GS_PRIV_CSR) & (1u << 13), 1u << 13);
    CHECK_EQ(sdk_gs_frames(), 3u);
    /* From the host it doesn't wait. */
    CHECK_EQ(sceGsSyncV(0), 1);
    /* Progressive: the field stays even. */
    sceGsResetGraph(1, SCE_GS_NOINTERLACE, SCE_GS_NTSC, SCE_GS_FRAME);
    sdk_gs_vsync();
    sdk_gs_vsync();
    CHECK_EQ(sceGsSyncV(0), 0);
    end();
    ee_kernel_shutdown();

    /* Without a kernel or translator nothing blocks or crashes. */
    sdk_gs_init(NULL);
    sceGsResetGraph(0, SCE_GS_INTERLACE, SCE_GS_NTSC, SCE_GS_FIELD);
    sdk_gs_vsync();
    CHECK_EQ(sceGsSyncV(0), 1);
}

int main(void)
{
    test_environments();
    test_swap_and_draw();
    test_load_image();
    test_imr();
    test_syncv();
    return check_finish("test_sdk_graph");
}
