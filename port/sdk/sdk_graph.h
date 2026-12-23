/*
 * libgraph for the Native port: the GS setup calls, over the Render
 * translator (ADR 0007, ADR 0011; contracts in docs/sdk-adapters.md).
 *
 * The sceGsSetDef* helpers only fill memory with GS register values, so they
 * are plain C here; the calls that reach the GS send GIF data to the
 * translator the host attaches (PATH 3) and keep the privileged registers
 * (display mode, double buffer, interrupt mask) that its display composition
 * reads. Everything a send starts has landed by the time it returns, so
 * sceGsSyncPath returns 0. sceGsSyncV blocks an EE thread until the host's
 * next vsync (sdk_gs_vsync).
 *
 * The structures keep the SDK's layout: 64-bit register values, each A+D
 * value followed by its register address.
 */
#ifndef SOTC_PORT_SDK_GRAPH_H
#define SOTC_PORT_SDK_GRAPH_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct gs_translator;

/* sceGsResetGraph */
#define SCE_GS_NOINTERLACE 0
#define SCE_GS_INTERLACE 1
#define SCE_GS_NTSC 2
#define SCE_GS_PAL 3
#define SCE_GS_FIELD 0
#define SCE_GS_FRAME 1

/* Depth tests for sceGsSetDefDrawEnv and sceGsSetDefDBuff (TEST.ZTST);
 * 0 turns depth off. */
#define SCE_GS_ZNOUSE 0
#define SCE_GS_ZALWAYS 1
#define SCE_GS_ZGEQUAL 2
#define SCE_GS_ZGREATER 3

typedef struct sceGifTag {
    uint64_t tag[2];
} sceGifTag;

typedef struct sceGsDispEnv {
    uint64_t pmode, smode2, dispfb, display, bgcolor;
} sceGsDispEnv;

typedef struct sceGsDrawEnv1 {
    uint64_t frame1, frame1addr;
    uint64_t zbuf1, zbuf1addr;
    uint64_t xyoffset1, xyoffset1addr;
    uint64_t scissor1, scissor1addr;
    uint64_t prmodecont, prmodecontaddr;
    uint64_t colclamp, colclampaddr;
    uint64_t dthe, dtheaddr;
    uint64_t test1, test1addr;
} sceGsDrawEnv1;

/* A sprite over the whole buffer, drawn with the depth test off. */
typedef struct sceGsClear {
    uint64_t testa, testaaddr;
    uint64_t prim, primaddr;
    uint64_t rgbaq, rgbaqaddr;
    uint64_t xyz2a, xyz2aaddr;
    uint64_t xyz2b, xyz2baddr;
    uint64_t testb, testbaddr;
} sceGsClear;

/* disp[id] shows the buffer draw<id> doesn't draw to. */
typedef struct sceGsDBuff {
    sceGsDispEnv disp[2];
    sceGifTag giftag0;
    sceGsDrawEnv1 draw0;
    sceGsClear clear0;
    sceGifTag giftag1;
    sceGsDrawEnv1 draw1;
    sceGsClear clear1;
} sceGsDBuff;

typedef struct sceGsAlphaEnv {
    uint64_t alpha1, alpha1addr;
    uint64_t pabe, pabeaddr;
} sceGsAlphaEnv;

typedef struct sceGsTexEnv {
    uint64_t texflush, texflushaddr;
    uint64_t tex11, tex11addr;
    uint64_t tex01, tex01addr;
    uint64_t clamp1, clamp1addr;
} sceGsTexEnv;

/* A host-to-local transfer: the register setup, then the image's tag. */
typedef struct sceGsLoadImage {
    sceGifTag giftag0;
    uint64_t bitbltbuf, bitbltbufaddr;
    uint64_t trxpos, trxposaddr;
    uint64_t trxreg, trxregaddr;
    uint64_t trxdir, trxdiraddr;
    sceGifTag giftag1;
} sceGsLoadImage;

/* Host side. */

/* Where GIF data goes (NULL: nowhere) and the privileged registers it reads,
 * which are copied into it. Creates the semaphore sceGsSyncV waits on, so
 * call it after ee_kernel_init; without a kernel sceGsSyncV doesn't block. */
void sdk_gs_init(struct gs_translator *translator);
/* Ends a field: hands the frame to the translator and wakes sceGsSyncV. In
 * interlaced modes the field alternates; otherwise it stays 0. */
void sdk_gs_vsync(void);
/* The translator sdk_gs_init attached, or NULL. */
struct gs_translator *sdk_gs_translator(void);
/* The privileged registers (GS_PRIV_SIZE bytes). */
const uint8_t *sdk_gs_privregs(void);
/* Number of vsyncs since sdk_gs_init. */
uint64_t sdk_gs_frames(void);
/* Writes a privileged register, for Game code that does so itself. */
void sdk_gs_write_priv(uint32_t offset, uint64_t value);

/* libgraph */

void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
int sceGsResetPath(void);
int sceGsSyncPath(int mode, unsigned short timeout);
/* Returns the field the display shows after the vsync (0 even, 1 odd). */
int sceGsSyncV(int mode);

/* The GS interrupt mask (IMR); the Put calls return the old one. */
int sceGsGetIMR(void);
int sceGsPutIMR(int imr);
int isceGsPutIMR(int imr);

void sceGsSetDefDispEnv(sceGsDispEnv *disp, short psm, short w, short h, short dx, short dy);
/* The fill calls return the number of A+D qwords they wrote. */
int sceGsSetDefDrawEnv(sceGsDrawEnv1 *draw, short psm, short w, short h, short ztest, short zpsm);
int sceGsSetDefClear(sceGsClear *clear, short ztest, short x, short y, short w, short h, uint8_t r, uint8_t g,
                     uint8_t b, uint8_t a, uint32_t z);
int sceGsSetDefDBuff(sceGsDBuff *db, short psm, short w, short h, short ztest, short zpsm, short clear);
int sceGsSetDefAlphaEnv(sceGsAlphaEnv *alpha, short pabe);
/* w and h are log2 sizes, as TEX0 has them; filter 1 is bilinear. */
int sceGsSetDefTexEnv(sceGsTexEnv *tex, short flush, short tbp0, short tbw, short psm, short w, short h, short tfx,
                      short cbp, short cpsm, short cld, short filter);
/* Moves the drawing offset so (centerx, centery) is the buffer's centre,
 * half a pixel down for the odd field when halfoff is set. */
void sceGsSetHalfOffset(sceGsDrawEnv1 *draw, short centerx, short centery, short halfoff);
int sceGsSetDefLoadImage(sceGsLoadImage *lp, short dbp, short dbw, short dpsm, short x, short y, short w, short h);

/* Sends the GIF packet that starts with this tag (an environment's). */
int sceGsPutDrawEnv(const sceGifTag *giftag);
void sceGsPutDispEnv(const sceGsDispEnv *disp);
/* Shows disp[id & 1] and sends draw<id & 1>. */
int sceGsSwapDBuff(const sceGsDBuff *db, int id);
/* Sends the transfer and the image, w * h pixels of the transfer's mode. */
int sceGsExecLoadImage(const sceGsLoadImage *lp, const void *image);

#ifdef __cplusplus
}
#endif

#endif
