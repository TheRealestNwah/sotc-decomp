#include "sdk_graph.h"

#include <string.h>

#include "ee_kernel.h"
#include "gs_regs.h"
#include "gs_translate.h"
#include "gs_vram.h"

#define CSR_FIELD (1ull << 13)
#define IMR_ALL 0xFF00

/* GIF tag fields. */
#define GIF_PACKED 0
#define GIF_REGLIST 1
#define GIF_IMAGE 2
#define GIF_AD 0xE
#define GIF_NLOOP_MAX 0x7FFF

static struct {
    struct gs_translator *t;
    uint8_t priv[GS_PRIV_SIZE];
    int interlace;
    int field;
    int sema, waiters;
    uint64_t frames;
} gs = { .sema = -1 };

static void priv_write(uint32_t offset, uint64_t value)
{
    memcpy(gs.priv + offset, &value, 8);
    if (gs.t)
        memcpy(gs.t->privregs + offset, &value, 8);
}

static uint64_t priv_read(uint32_t offset)
{
    uint64_t value;

    memcpy(&value, gs.priv + offset, 8);
    return value;
}

void sdk_gs_init(struct gs_translator *translator)
{
    EeSemaParam sp;

    memset(&gs, 0, sizeof(gs));
    gs.t = translator;
    if (gs.t)
        memset(gs.t->privregs, 0, GS_PRIV_SIZE);
    memset(&sp, 0, sizeof(sp));
    sp.maxCount = 0x7FFFFFFF;
    gs.sema = ee_CreateSema(&sp);
}

void sdk_gs_vsync(void)
{
    if (gs.interlace)
        gs.field ^= 1;
    priv_write(GS_PRIV_CSR, (priv_read(GS_PRIV_CSR) & ~CSR_FIELD) | (gs.field ? CSR_FIELD : 0));
    gs.frames++;
    if (gs.t)
        gs_translator_vsync(gs.t, gs.field);
    for (; gs.waiters > 0; gs.waiters--)
        ee_iSignalSema(gs.sema);
}

struct gs_translator *sdk_gs_translator(void)
{
    return gs.t;
}

const uint8_t *sdk_gs_privregs(void)
{
    return gs.priv;
}

uint64_t sdk_gs_frames(void)
{
    return gs.frames;
}

/* GIF data */

void sdk_gs_write_priv(uint32_t offset, uint64_t value)
{
    if (offset <= GS_PRIV_SIZE - 8)
        priv_write(offset, value);
}

static void gif_tag(sceGifTag *tag, uint32_t nloop, int eop, int flg, int nreg, uint64_t regs)
{
    tag->tag[0] = (uint64_t)(nloop & GIF_NLOOP_MAX) | (uint64_t)(eop != 0) << 15 | (uint64_t)flg << 58 |
                  (uint64_t)(nreg & 0xF) << 60;
    tag->tag[1] = regs;
}

static void send(const void *data, size_t size)
{
    if (gs.t)
        gs_translator_gif(gs.t, 3, data, size);
}

/* Qwords that follow a tag. */
static size_t tag_qwords(const sceGifTag *tag)
{
    size_t nloop = tag->tag[0] & GIF_NLOOP_MAX;
    size_t nreg = (tag->tag[0] >> 60) & 0xF;

    if (nreg == 0)
        nreg = 16;
    switch ((tag->tag[0] >> 58) & 3) {
    case GIF_PACKED:
        return nloop * nreg;
    case GIF_REGLIST:
        return (nloop * nreg + 1) / 2;
    default:
        return nloop;
    }
}

/* Reset and sync */

void sceGsResetGraph(short mode, short inter, short omode, short ffmode)
{
    (void)omode; /* NTSC and PAL differ only in timing the host keeps */
    if (mode == 0) {
        uint64_t csr = priv_read(GS_PRIV_CSR);
        memset(gs.priv, 0, sizeof(gs.priv));
        if (gs.t)
            memset(gs.t->privregs, 0, GS_PRIV_SIZE);
        priv_write(GS_PRIV_CSR, csr);
        priv_write(GS_PRIV_IMR, IMR_ALL);
    }
    gs.interlace = inter == SCE_GS_INTERLACE;
    if (!gs.interlace)
        gs.field = 0;
    priv_write(GS_PRIV_SMODE2, (uint64_t)(gs.interlace ? 1 : 0) | (uint64_t)(ffmode & 1) << 1);
}

int sceGsResetPath(void)
{
    return 0;
}

int sceGsSyncPath(int mode, unsigned short timeout)
{
    (void)mode;
    (void)timeout;
    return 0;
}

int sceGsSyncV(int mode)
{
    (void)mode;
    if (ee_GetThreadId() >= 0 && gs.sema >= 0) {
        gs.waiters++;
        if (ee_WaitSema(gs.sema) < 0)
            gs.waiters--;
    }
    return gs.field;
}

int sceGsGetIMR(void)
{
    return (int)priv_read(GS_PRIV_IMR);
}

int sceGsPutIMR(int imr)
{
    int old = sceGsGetIMR();

    priv_write(GS_PRIV_IMR, (uint64_t)(uint32_t)imr & 0xFFFF);
    return old;
}

int isceGsPutIMR(int imr)
{
    return sceGsPutIMR(imr);
}

/* Environments */

/* Pages (2048 words) a w x h buffer of this mode takes. */
static uint32_t buffer_pages(int psm, int w, int h)
{
    unsigned bpp = gs_psm_bpp((unsigned)psm);
    int pw = bpp <= 8 ? 128 : 64, ph = bpp == 4 ? 128 : bpp <= 16 ? 64 : 32;

    return (uint32_t)(((w + pw - 1) / pw) * ((h + ph - 1) / ph));
}

static int is_16bit(int psm)
{
    return psm == GS_PSMCT16 || psm == GS_PSMCT16S;
}

static uint64_t test_value(int ztest)
{
    return 1ull << 16 | (uint64_t)(ztest ? ztest & 3 : SCE_GS_ZALWAYS) << 17;
}

static uint64_t xyoffset(int centerx, int centery, int w, int h, int halfoff)
{
    uint32_t x = (uint32_t)((centerx - w / 2) << 4) & 0xFFFF;
    uint32_t y = ((uint32_t)((centery - h / 2) << 4) + (halfoff ? 8 : 0)) & 0xFFFF;

    return (uint64_t)x | (uint64_t)y << 32;
}

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy)
{
    int magh = w > 0 ? 2560 / w - 1 : 0;
    int interlace = (priv_read(GS_PRIV_SMODE2) & 1) != 0;

    if (magh < 0)
        magh = 0;
    /* Read circuit 1 on, CRTMD 1, alpha from ALP (opaque). */
    disp->pmode = 1 | 1 << 2 | 1 << 5 | 0xFFull << 8;
    disp->smode2 = priv_read(GS_PRIV_SMODE2);
    disp->dispfb = (uint64_t)((w + 63) / 64) << 9 | (uint64_t)(psm & 0x1F) << 15;
    disp->display = (uint64_t)(636 + dx * (magh + 1)) | (uint64_t)((interlace ? 50 : 25) + dy) << 12 |
                    (uint64_t)magh << 23 | (uint64_t)(w * (magh + 1) - 1) << 32 | (uint64_t)(h - 1) << 44;
    disp->bgcolor = 0;
}

int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm)
{
    draw->frame1 = (uint64_t)((w + 63) / 64) << 16 | (uint64_t)(psm & 0x3F) << 24;
    draw->frame1addr = GS_FRAME_1;
    draw->zbuf1 = (uint64_t)buffer_pages(psm, w, h) | (uint64_t)(zpsm & 0xF) << 24 | (uint64_t)(ztest == 0) << 32;
    draw->zbuf1addr = GS_ZBUF_1;
    draw->xyoffset1 = xyoffset(0x800, 0x800, w, h, 0);
    draw->xyoffset1addr = GS_XYOFFSET_1;
    draw->scissor1 = (uint64_t)(w - 1) << 16 | (uint64_t)(h - 1) << 48;
    draw->scissor1addr = GS_SCISSOR_1;
    draw->prmodecont = 1;
    draw->prmodecontaddr = GS_PRMODECONT;
    draw->colclamp = 1;
    draw->colclampaddr = GS_COLCLAMP;
    draw->dthe = is_16bit(psm);
    draw->dtheaddr = GS_DTHE;
    draw->test1 = test_value(ztest);
    draw->test1addr = GS_TEST_1;
    return 8;
}

static uint64_t xyz(int x, int y, uint32_t z)
{
    return (uint64_t)((x << 4) & 0xFFFF) | (uint64_t)((y << 4) & 0xFFFF) << 16 | (uint64_t)z << 32;
}

int sceGsSetDefClear(sceGsClear *clear, short ztest, short x, short y, short w, short h, uint8_t r, uint8_t g,
                     uint8_t b, uint8_t a, uint32_t z)
{
    clear->testa = test_value(SCE_GS_ZALWAYS);
    clear->testaaddr = GS_TEST_1;
    clear->prim = 6; /* sprite */
    clear->primaddr = GS_PRIM;
    clear->rgbaq = (uint64_t)r | (uint64_t)g << 8 | (uint64_t)b << 16 | (uint64_t)a << 24 | 0x3F800000ull << 32;
    clear->rgbaqaddr = GS_RGBAQ;
    clear->xyz2a = xyz(x, y, z);
    clear->xyz2aaddr = GS_XYZ2;
    clear->xyz2b = xyz(x + w, y + h, z);
    clear->xyz2baddr = GS_XYZ2;
    clear->testb = test_value(ztest);
    clear->testbaddr = GS_TEST_1;
    return 6;
}

int sceGsSetDefDBuff(sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear)
{
    uint32_t pages = buffer_pages(psm, w, h);
    int nloop = 8 + (clear ? 6 : 0);

    memset(db, 0, sizeof(*db));
    sceGsSetDefDispEnv(&db->disp[0], psm, w, h, 0, 0);
    db->disp[1] = db->disp[0];
    db->disp[0].dispfb |= pages; /* shows buffer 1 while draw0 draws buffer 0 */

    gif_tag(&db->giftag0, (uint32_t)nloop, 1, GIF_PACKED, 1, GIF_AD);
    db->giftag1 = db->giftag0;
    sceGsSetDefDrawEnv(&db->draw0, psm, w, h, ztest, zpsm);
    db->draw1 = db->draw0;
    db->draw1.frame1 |= pages;
    /* Depth goes after both colour buffers. */
    db->draw0.zbuf1 = (db->draw0.zbuf1 & ~0x1FFull) | (uint64_t)(2 * pages);
    db->draw1.zbuf1 = db->draw0.zbuf1;
    if (clear) {
        sceGsSetDefClear(&db->clear0, ztest, 0x800 - w / 2, 0x800 - h / 2, w, h, 0, 0, 0, 0, 0);
        db->clear1 = db->clear0;
    }
    return 0;
}

int sceGsSetDefAlphaEnv(sceGsAlphaEnv *alpha, short pabe)
{
    /* (Cs - Cd) * As + Cd: ordinary blending. */
    alpha->alpha1 = 0 << 0 | 1 << 2 | 0 << 4 | 1 << 6;
    alpha->alpha1addr = GS_ALPHA_1;
    alpha->pabe = pabe & 1;
    alpha->pabeaddr = GS_PABE;
    return 2;
}

int sceGsSetDefTexEnv(sceGsTexEnv *tex, short flush, short tbp0, short tbw, short psm, short w, short h, short tfx,
                      short cbp, short cpsm, short cld, short filter)
{
    (void)flush; /* a texture flush is always sent; it has no visible effect */
    tex->texflush = 0;
    tex->texflushaddr = GS_TEXFLUSH;
    tex->tex11 = filter ? (1 << 5 | 1 << 6) : 0; /* MMAG and MMIN linear */
    tex->tex11addr = GS_TEX1_1;
    tex->tex01 = (uint64_t)(tbp0 & 0x3FFF) | (uint64_t)(tbw & 0x3F) << 14 | (uint64_t)(psm & 0x3F) << 20 |
                 (uint64_t)(w & 0xF) << 26 | (uint64_t)(h & 0xF) << 30 | 1ull << 34 /* TCC */ |
                 (uint64_t)(tfx & 3) << 35 | (uint64_t)(cbp & 0x3FFF) << 37 | (uint64_t)(cpsm & 0xF) << 51 |
                 (uint64_t)(cld & 7) << 61;
    tex->tex01addr = GS_TEX0_1;
    tex->clamp1 = 1 | 1 << 2; /* clamp in both directions */
    tex->clamp1addr = GS_CLAMP_1;
    return 4;
}

void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff)
{
    int w = (int)GS_FIELD(draw->scissor1, 16, 11) + 1, h = (int)GS_FIELD(draw->scissor1, 48, 11) + 1;

    draw->xyoffset1 = xyoffset(centerx, centery, w, h, halfoff);
}

int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h)
{
    size_t qwords = (((size_t)w * (size_t)h * gs_psm_bpp((unsigned)dpsm) + 7) / 8 + 15) / 16;

    gif_tag(&lp->giftag0, 4, 0, GIF_PACKED, 1, GIF_AD);
    lp->bitbltbuf = (uint64_t)(dbp & 0x3FFF) << 32 | (uint64_t)(dbw & 0x3F) << 48 | (uint64_t)(dpsm & 0x3F) << 56;
    lp->bitbltbufaddr = GS_BITBLTBUF;
    lp->trxpos = (uint64_t)(x & 0x7FF) << 32 | (uint64_t)(y & 0x7FF) << 48;
    lp->trxposaddr = GS_TRXPOS;
    lp->trxreg = (uint64_t)(w & 0xFFF) | (uint64_t)(h & 0xFFF) << 32;
    lp->trxregaddr = GS_TRXREG;
    lp->trxdir = 0; /* host to local */
    lp->trxdiraddr = GS_TRXDIR;
    gif_tag(&lp->giftag1, (uint32_t)(qwords > GIF_NLOOP_MAX ? GIF_NLOOP_MAX : qwords), 1, GIF_IMAGE, 0, 0);
    return 6;
}

/* Sending */

int sceGsPutDrawEnv(const sceGifTag *giftag)
{
    send(giftag, (1 + tag_qwords(giftag)) * 16);
    return 0;
}

void sceGsPutDispEnv(const sceGsDispEnv *disp)
{
    priv_write(GS_PRIV_PMODE, disp->pmode);
    priv_write(GS_PRIV_SMODE2, disp->smode2);
    priv_write(GS_PRIV_DISPFB1, disp->dispfb);
    priv_write(GS_PRIV_DISPLAY1, disp->display);
    priv_write(GS_PRIV_BGCOLOR, disp->bgcolor);
}

int sceGsSwapDBuff(const sceGsDBuff *db, int id)
{
    id &= 1;
    sceGsPutDispEnv(&db->disp[id]);
    sceGsPutDrawEnv(id ? &db->giftag1 : &db->giftag0);
    return 0;
}

int sceGsExecLoadImage(const sceGsLoadImage *lp, const void *image)
{
    const uint8_t *p = image;
    unsigned w = GS_FIELD(lp->trxreg, 0, 12), h = GS_FIELD(lp->trxreg, 32, 12);
    unsigned psm = GS_FIELD(lp->bitbltbuf, 56, 6);
    size_t bytes = ((size_t)w * h * gs_psm_bpp(psm) + 7) / 8;
    size_t left = (bytes + 15) / 16;
    static const uint8_t zero[16];
    sceGifTag tag;

    /* The setup, then the image in tags of at most 0x7FFF qwords. The last
     * qword is padded rather than read past the image. */
    send(lp, 5 * 16);
    while (left > 0) {
        size_t n = left > GIF_NLOOP_MAX ? GIF_NLOOP_MAX : left;
        size_t chunk = n * 16 < bytes ? n * 16 : bytes;
        gif_tag(&tag, (uint32_t)n, left == n, GIF_IMAGE, 0, 0);
        send(&tag, sizeof(tag));
        send(p, chunk);
        if (chunk < n * 16)
            send(zero, n * 16 - chunk);
        p += chunk;
        bytes -= chunk;
        left -= n;
    }
    return 0;
}
