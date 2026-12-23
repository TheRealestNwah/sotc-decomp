/* Reflections: the frame mirrored through a chain of scratch surfaces. */
#include "port.h"
#include "manager/bg_end.h"

typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) ReflectVec;

typedef struct {
    BgSurface s[5];
} ReflectSurfaces;

typedef struct {
    char pad0[0x16C];
    unsigned char r, g, b;
} DrawContext;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getZBufferAddressFBP(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern DrawContext *iosGetRootDC(void);
extern float iosGetSinf(float);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern unsigned EE_LONG *gsRegBegin(void);
extern void gsReg(EE_LONG reg, EE_LONG data);
extern void gsRegEnd(void);
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern void texResetVRAMRequest(int);

extern int FBOfs[4];
extern int D_001360F0;
extern int D_00136100[4];
extern int D_00136110[4];
extern float D_00136120;

/* Copies one surface over another, scaled, clearing the target first when asked. */
static inline void copySurface(BgSurface *dst, BgSurface *src, int x, int y, int *rgba, int *clear)
{
    ReflectVec uv = {x, y, src->width << 4, src->height << 4};
    ReflectVec rect = {x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

    gsReg(0x4C, (unsigned EE_LONG)dst->fbp | ((unsigned EE_LONG)((dst->width >> 6) & 0x3F) << 16) |
                    ((unsigned EE_LONG)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned EE_LONG)((0x800 - dst->width / 2) << 4) |
                    ((unsigned EE_LONG)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(dst->width - 1) << 16) | ((unsigned EE_LONG)(dst->height - 1) << 48));
    if (clear)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4,
                        0xFFFFFF, clear, 0);
    gsReg(6, (unsigned EE_LONG)src->tbp | ((unsigned EE_LONG)(src->width >> 6) << 14) |
                 ((unsigned EE_LONG)src->psm << 20) | ((unsigned EE_LONG)src->tw << 26) |
                 ((unsigned EE_LONG)src->th << 30) | ((unsigned EE_LONG)1 << 34));
    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, rgba, 0);
}

static inline unsigned EE_LONG frame(int fbp, int width)
{
    return (unsigned EE_LONG)fbp | ((unsigned EE_LONG)((width >> 6) & 0x3F) << 16);
}

static inline unsigned EE_LONG tex0(int tbp, int width, unsigned EE_LONG rest)
{
    return (unsigned EE_LONG)tbp | ((unsigned EE_LONG)(width >> 6) << 14) | rest;
}

static inline unsigned EE_LONG view(int width, int height)
{
    return (unsigned EE_LONG)((0x800 - width / 2) << 4) |
           ((unsigned EE_LONG)((0x800 - height / 2) << 4) << 32);
}

static inline unsigned EE_LONG scissor(int width, int height)
{
    return ((unsigned EE_LONG)(width - 1) << 16) | ((unsigned EE_LONG)(height - 1) << 48);
}

static inline int clampU(int u)
{
    return u < 0 ? 0 : u;
}

/* Draws one tile of the wave: a w by h piece of the texture at (u, v), in a centred square. */
static inline void drawStrip(int x, int y, int size, int u, int v, int w, int h)
{
    int left = -size / 2 + x;
    int arg = left;
    ReflectVec rect = {left, -size / 2 + y, w, h};
    BgVec color = {{0x80, 0x80, 0x80, 0x80}};
    ReflectVec uv;

    ASM_BARRIER("" : "+r"(arg)); /* Gives the call its own copy of left. */
    uv.x = u;
    uv.w = w;
    uv.h = h;
    uv.y = v;
    spriteTexFast(arg, rect.y, w, h, 0, &uv.x, color.v, 1);
}

#define RGBAQ(r, g, b, a, q)                                                       \
    ((unsigned EE_LONG)(r) | ((unsigned EE_LONG)(g) << 8) | ((unsigned EE_LONG)(b) << 16) | \
     ((unsigned EE_LONG)(a) << 24) | ((unsigned EE_LONG)(q) << 32))
#define MAX(a, b) ((a) < (b) ? (b) : (a))

/* Sets up the reflection buffer. It clears the buffer, then in the layer after the scene blurs it
 * D_001360F0 times, draws it back in 32 rows shifted sideways by a sine wave that grows with
 * depth, and points the screen's texture registers at the result. */
void reflectionBegin(float speed)
{
    int width = getDrawScreenWidth();
    int height = getDrawScreenHeight();
    int i;
    int span;

    iosDlPushLayer(0xC);
    texResetVRAMRequest(0xC00);
    gsRegBegin();
    gsReg(0x4C, frame(getFrameBufferSizeFBP(), 0x100));
    gsReg(0x18, 0x0000780000007800);
    gsReg(0x40, 0x00FF000000FF0000);
    gsReg(0x4E, (getFrameBufferSizeFBP() + 0x20) | 0x31000000);
    gsReg(0x47, 0x30000);
    gsReg(0, 6);
    gsReg(1, RGBAQ(iosGetRootDC()->r, iosGetRootDC()->g, iosGetRootDC()->b, 0x80, 0x3F800000));
    gsReg(4, -0x800);
    gsReg(4, 0x8000800);
    gsReg(0x47, 0x5000D);
    gsReg(0x4D, frame(getFrameBufferSizeFBP(), 0x100));
    gsReg(0x19, 0x0000780000007800);
    gsReg(0x41, 0x00FF000000FF0000);
    gsReg(0x4F, (getFrameBufferSizeFBP() + 0x20) | 0x31000000);
    gsReg(0x48, 0x30000);
    gsReg(0, 6);
    gsReg(1, RGBAQ(iosGetRootDC()->r, iosGetRootDC()->g, iosGetRootDC()->b, 0x80, 0x3F800000));
    gsReg(4, -0x800);
    gsReg(4, 0x8000800);
    gsReg(0x48, 0x5000D);
    gsReg(0x47, 0x5100D);
    gsReg(0x48, 0x5100D);
    gsReg(0x42, 0x0000008000000044);
    gsReg(0x43, 0x0000008000000044);
    gsRegEnd();
    iosDlPopLayer();
    iosDlPushLayer(0xE);
    gsRegBegin();
    {
        int cx = 0x800;
        int cy = 0x800;

        gsReg(0x4C, (unsigned EE_LONG)getDrawBufferAddressFBP() |
                        ((unsigned EE_LONG)((width >> 6) & 0x3F) << 16));
        gsReg(0x18, ((unsigned EE_LONG)((cx - width / 2) << 4) |
                     ((unsigned EE_LONG)((cy - height / 2) << 4) << 32)));
        gsReg(0x40, scissor(width, height));
        gsReg(0x4E, getZBufferAddressFBP() | 0x31000000);
        gsReg(0x4D, (unsigned EE_LONG)getDrawBufferAddressFBP() |
                        ((unsigned EE_LONG)((width >> 6) & 0x3F) << 16));
        gsReg(0x19, ((unsigned EE_LONG)((cx - width / 2) << 4) |
                     ((unsigned EE_LONG)((cy - height / 2) << 4) << 32)));
        gsReg(0x41, scissor(width, height));
        gsReg(0x4F, getZBufferAddressFBP() | 0x31000000);
    }
    gsReg(6, tex0(getFrameBufferSizeTBP(), 0x100, (unsigned EE_LONG)0x8800 << 18));
    gsReg(7, tex0(getFrameBufferSizeTBP(), 0x100, (unsigned EE_LONG)0x8800 << 18));
    gsReg(0x14, 0xFFFFFFCE00000360);
    gsReg(0x15, 0xFFFFFFCE00000360);
    gsReg(0x47, 0x51001);
    gsReg(0x48, 0x51001);
    gsRegEnd();
    iosDlPopLayer();
    iosDlPushLayer(0xF);
    gsRegBegin();
    {
        ReflectSurfaces t;

        {
            ReflectSurfaces s;
            int size0 = 0x100;
            int log3 = 7;
            int size3 = 0x80; /* Set up here so the constants are live across the calls. */

            s.s[0].psm = 0;
            s.s[0].fbp = getFrameBufferSizeFBP();
            s.s[0].tbp = getFrameBufferSizeTBP();
            s.s[0].tw = 8;
            s.s[0].th = 8;
            s.s[0].width = size0;
            s.s[0].height = size0;
            s.s[1].psm = 0;
            s.s[1].fbp = getFrameBufferSizeFBP() + 0x20;
            s.s[1].tbp = getFrameBufferSizeTBP() + 0x400;
            s.s[1].tw = 9;
            s.s[1].th = 9;
            s.s[1].width = 0x200;
            s.s[1].height = 0x200;
            s.s[2].psm = 0;
            s.s[2].fbp = getFrameBufferSizeFBP();
            s.s[2].tbp = getFrameBufferSizeTBP();
            s.s[2].tw = 8;
            s.s[2].th = 8;
            s.s[2].width = size0;
            s.s[2].height = size0;
            s.s[3].psm = 0;
            s.s[3].fbp = getFrameBufferSizeFBP() + 0x20;
            s.s[3].tbp = getFrameBufferSizeTBP() + 0x400;
            s.s[3].tw = log3;
            s.s[3].th = log3;
            s.s[3].width = size3;
            s.s[3].height = size3;
            s.s[4].psm = 0;
            s.s[4].fbp = getFrameBufferSizeFBP();
            s.s[4].tbp = getFrameBufferSizeTBP();
            s.s[4].tw = 6;
            s.s[4].th = 6;
            s.s[4].width = 0x40;
            s.s[4].height = 0x40;
            t = s;
        }
        gsReg(0x14, 0x60);
        gsReg(0x47, 0x31001);
        gsReg(0x42, 0x0000008000000044);
        gsReg(8, 5);
        if (D_001360F0 > 0) {
            copySurface(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_00136100, D_00136110);
            if (D_001360F0 >= 2) {
                copySurface(&t.s[4], &t.s[3], FBOfs[0], FBOfs[1], D_00136100, D_00136110);
                copySurface(&t.s[3], &t.s[4], FBOfs[2], FBOfs[3], D_00136100, D_00136110);
            }
            copySurface(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_00136100, D_00136110);
        }
    }
    gsReg(0x4C, frame(getFrameBufferSizeFBP() + 0x20, 0x100));
    gsReg(0x18, 0x0000780000007800);
    gsReg(0x40, 0x00FF000000FF0000);
    gsReg(0x4E, getZBufferAddressFBP() | 0x31000000);
    gsReg(6, tex0(getFrameBufferSizeTBP(), 0x100, (unsigned EE_LONG)0x8804 << 18));
    gsReg(0x14, 0x60);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x0000008000000044);
    gsReg(8, 5);
    D_00136120 += speed * 0.1f;
    span = 0x100;
    for (i = 0; i < span / 8; i++) {
        int shift =
            (iosGetSinf(((float)i * 12.0f + D_00136120) * 75.39822f * 2.0f / (float)span) + 1.0f) *
            16.0f * ((float)(i * 8) / (float)span * 0.8f + 0.2f);
        int j;
        int size = 0x1000;

        for (j = 0; j < 4; j++) {
            drawStrip(j * 0x400, i * 0x80, size, clampU(j * 0x400 + shift), MAX(i * 0x80, 0), 0x400,
                      0x80);
        }
    }
    gsReg(0x4C,
          (unsigned EE_LONG)getDrawBufferAddressFBP() | ((unsigned EE_LONG)((width >> 6) & 0x3F) << 16));
    gsReg(0x18, view(width, height));
    gsReg(0x40, scissor(width, height));
    gsReg(0x4E, getZBufferAddressFBP() | 0x31000000);
    gsReg(0x4D,
          (unsigned EE_LONG)getDrawBufferAddressFBP() | ((unsigned EE_LONG)((width >> 6) & 0x3F) << 16));
    gsReg(0x19, view(width, height));
    gsReg(0x41, scissor(width, height));
    gsReg(0x4F, getZBufferAddressFBP() | 0x31000000);
    gsReg(6, tex0(getFrameBufferSizeTBP() + 0x400, 0x100, (unsigned EE_LONG)0x8804 << 18));
    gsReg(7, tex0(getFrameBufferSizeTBP() + 0x400, 0x100, (unsigned EE_LONG)0x8804 << 18));
    gsReg(0x14, 0xFFFFFFCE00000360);
    gsReg(0x15, 0xFFFFFFCE00000360);
    gsReg(0x47, 0x51001);
    gsReg(0x48, 0x51001);
    gsRegEnd();
    iosDlPopLayer();
}

void reflectionEnd(void)
{
    iosDlPushLayer(0xF);
    texResetVRAMRequest(0);
    iosSetRootDC();
    iosDlPopLayer();
}

void *getRefBlurLevel(void)
{
    return &D_001360F0;
}

void reflectionInit(void)
{
}
