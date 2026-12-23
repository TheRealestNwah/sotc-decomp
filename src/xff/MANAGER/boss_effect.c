/* The boss death effect: a tinted glow made from the frame buffer, shrunk through a chain of
 * scratch surfaces and blended back over the screen. */
#include "port.h"
#include "manager/bg_end.h"

typedef unsigned EE_LONG ulong64;

typedef struct {
    BgSurface fb[6];
} BdeTargets;

extern int FBOfs[4];
extern int D_00130350[4];
extern int D_00130360[4];
extern int D_00130370[];
extern int D_00130380;   /* flags; 1: the effect is on */
extern int D_00130384;   /* shadow effect */
extern float D_00130388; /* time since the start */
extern float D_0013038C;
extern int D_00130390;      /* blur level */
extern int D_001303A0[3];   /* colour */
extern int D_001303B0;      /* blend ratio */
extern int D_001303B4;      /* outline */
extern float B_00147300[2]; /* centre on the screen */

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSize(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern void texResetVRAMRequest(int);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int, ulong64);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif
extern void *memset(void *, int, unsigned int);
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern void glDisable(int);
extern void glEnable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glColor4fv(float *);
extern void glVertex2f(float, float);
extern float iosGetSinf(float);
extern float iosGetCosf(float);

static inline int log2i(int v)
{
    int i;

    for (i = 0; i < 11; i++) {
        if (!((1 << i) < v)) {
            return i;
        }
    }
    return -1;
}

void setBossEffectTexture(void)
{
    if (D_00130380 & 1) {
        gsRegBegin();
        gsReg(0x3F, 1);
        gsReg(0x47, 0x51003);
        gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x44);
        gsReg(6, (unsigned EE_LONG)(getFrameBufferSizeTBP() +
                                 ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6)) |
                     0x10000 | ((unsigned EE_LONG)log2i(0x100) << 26) |
                     ((unsigned EE_LONG)log2i(0x100) << 30) | ((unsigned EE_LONG)0x8000 << 19));
        gsReg(0x14, 0x60);
        gsReg(0x48, 0x51003);
        gsReg(0x43, ((unsigned EE_LONG)0x80 << 32) | 0x44);
        gsReg(7, (unsigned EE_LONG)(getFrameBufferSizeTBP() +
                                 ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6)) |
                     0x10000 | ((unsigned EE_LONG)log2i(0x100) << 26) |
                     ((unsigned EE_LONG)log2i(0x100) << 30) | ((unsigned EE_LONG)0x8000 << 19));
        gsReg(0x15, 0x60);
        gsRegEnd();
    }
}

typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) Rect;
static const Rect D_0013C8D0 = {-0x800, -0x800, 0x1000, 0x1000};

static inline ulong64 gsFrame(int fbp, int w, int psm)
{
    return (ulong64)fbp | ((ulong64)((w >> 6) & 0x3F) << 16) | ((ulong64)(psm & 0xF) << 24);
}

static inline ulong64 gsFrameSize(int size, int w)
{
    return gsFrame(size >> 11, w, 0);
}

static inline ulong64 gsXyoffset(int w, int h)
{
    return (ulong64)((0x800 - w / 2) << 4) | ((ulong64)((0x800 - h / 2) << 4) << 32);
}

static inline ulong64 gsScissor(int w, int h)
{
    return ((ulong64)(w - 1) << 16) | ((ulong64)(h - 1) << 48);
}

static inline void drawFull(BgSurface *fb, int *col)
{
    gsReg(0x4C, gsFrame(fb->fbp, fb->width, fb->psm));
    gsReg(0x18, gsXyoffset(fb->width, fb->height));
    gsReg(0x40, gsScissor(fb->width, fb->height));
    if (col != 0)
        spriteNoTexFast(-fb->width * 8, -fb->height * 8, fb->width * 16, fb->height * 16, 0xFFFFFF,
                        col, 0);
}

void bossDeathEffectBegin(float dt)
{
    BdeTargets tbl;
    union {
        BdeTargets t;
        struct {
            Rect rect;
            int col[4];
        } r;
        struct {
            float c0[4];
            float c1[4];
        } c;
    } w;
    int i;
    float cx;
    float cy;
    float a;
    float s;

    w.t.fb[0].psm = 0;
    w.t.fb[0].fbp = getDrawBufferAddressFBP();
    w.t.fb[0].tbp = getDrawBufferAddressTBP();
    w.t.fb[0].tw = 9;
    w.t.fb[0].th = 9;
    w.t.fb[0].width = getDrawScreenWidth();
    w.t.fb[0].height = getDrawScreenHeight();
    w.t.fb[1].psm = 0;
    w.t.fb[1].fbp = getFrameBufferSize() >> 11;
    w.t.fb[1].tbp = getFrameBufferSize() >> 6;
    w.t.fb[1].tw = 9;
    w.t.fb[1].th = 9;
    w.t.fb[1].width = getDrawScreenWidth();
    w.t.fb[1].height = getDrawScreenHeight();
    w.t.fb[2].psm = 0;
    w.t.fb[2].fbp =
        (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11);
    w.t.fb[2].tbp =
        (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6);
    w.t.fb[2].tw = 8;
    w.t.fb[2].th = 8;
    w.t.fb[2].width = 0x100;
    w.t.fb[2].height = 0x100;
    w.t.fb[3].psm = 0;
    w.t.fb[3].fbp = (getFrameBufferSize() >> 11) +
                    ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x20;
    w.t.fb[3].tbp =
        (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x400;
    w.t.fb[3].tw = 7;
    w.t.fb[3].th = 7;
    w.t.fb[3].width = 0x80;
    w.t.fb[3].height = 0x80;
    w.t.fb[4].psm = 0;
    w.t.fb[4].fbp = (getFrameBufferSize() >> 11) +
                    ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x28;
    w.t.fb[4].tbp =
        (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x500;
    w.t.fb[4].tw = 6;
    w.t.fb[4].th = 6;
    w.t.fb[4].width = 0x40;
    w.t.fb[4].height = 0x40;
    w.t.fb[5].psm = 0;
    w.t.fb[5].fbp = (getFrameBufferSize() >> 11) +
                    ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x2A;
    w.t.fb[5].tbp =
        (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x540;
    w.t.fb[5].tw = 6;
    w.t.fb[5].th = 6;
    w.t.fb[5].width = 0x40;
    w.t.fb[5].height = 0x40;
    tbl = w.t;
    if (D_00130380 == 0)
        return;
    iosDlPushLayer(8);
    texResetVRAMRequest((getDrawScreenWidth() * getDrawScreenHeight() + 0x15000) >> 6);
    if (D_00130380 & 1) {
        if (dt > 0.0f)
            D_00130388 += D_0013038C * dt;
        if (1.0f <= D_00130388)
            D_00130388 = 1.0f;
        i = 0;
        gsRegBegin();
        gsReg(0x4C,
              (getFrameBufferSizeFBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11)) |
                  0x40000);
        gsReg(0x18, gsXyoffset(0x100, 0x100));
        gsReg(0x40, gsScissor(0x100, 0x100));
        gsReg(0x42, 0x44 | ((ulong64)0x80 << 32));
        gsReg(0x47, 0x31001);
        w.r.rect = D_0013C8D0;
        memset(w.r.col, 0, sizeof(w.r.col));
        spriteNoTexFast(w.r.rect.x, w.r.rect.y, w.r.rect.w, w.r.rect.h, 0xFFFFFF, w.r.col, 1);
        gsRegEnd();
        glDisable(2);
        glBegin(6);
        {
            memset(w.c.c0, 0, sizeof(w.c.c0));
            w.c.c0[3] = 1.0f;
            memset(w.c.c1, 0, sizeof(w.c.c1));
            w.c.c1[3] = 1.0f;
            cx = B_00147300[0] * 256.0f - 128.0f;
            cy = B_00147300[1] * 256.0f - 128.0f;
            glColor4fv(w.c.c1);
            glVertex2f(cx, cy);
            glColor4fv(w.c.c0);
            do {
                a = 2.0f * (i * 3.1415926f) * 0.0625f;
                i++;
                s = iosGetSinf(a);
                glVertex2f(cx + iosGetCosf(a) * 256.0f * D_00130388, cy + s * 256.0f * D_00130388);
            } while (i < 16);
            glVertex2f(cx + iosGetCosf(0.0f) * 256.0f * D_00130388,
                       cy + iosGetSinf(0.0f) * 256.0f * D_00130388);
        }
        glEnd();
        glEnable(2);
    }
    gsRegBegin();
    gsReg(0x4C, gsFrameSize(getFrameBufferSize(), getDrawScreenWidth()));
    gsReg(0x18, gsXyoffset(getDrawScreenWidth(), getDrawScreenHeight()));
    gsReg(0x40, gsScissor(getDrawScreenWidth(), getDrawScreenHeight()));
    gsReg(0x4D, gsFrameSize(getFrameBufferSize(), getDrawScreenWidth()));
    gsReg(0x19, gsXyoffset(getDrawScreenWidth(), getDrawScreenHeight()));
    gsReg(0x41, gsScissor(getDrawScreenWidth(), getDrawScreenHeight()));
    gsReg(0x47, 0x31001);
    drawFull(&tbl.fb[1], D_00130370);
    gsRegEnd();
    iosDlPopLayer();
}

typedef struct {
    BgSurface s[6];
} BdeSurfaces;

typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) EffectVec;

/* Copies one surface over another, scaled, clearing the target first when asked. */
static inline void bdeCopy(BgSurface *dst, BgSurface *src, int x, int y, int *clear, int *rgba)
{
    EffectVec uv = {x, y, src->width << 4, src->height << 4};
    EffectVec rect = {x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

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

/* A macro, so that each blend's vectors reuse the stack slots of the block it is in. */
#define BDE_BLEND(dst, src, alpha)                                                         \
    {                                                                                      \
        EffectVec uv = {FBOfs[2], FBOfs[3], (src)->width << 4, (src)->height << 4};        \
        EffectVec rect = {FBOfs[2] - (dst)->width * 8, FBOfs[3] - (dst)->height * 8,       \
                          (dst)->width << 4, (dst)->height << 4};                          \
        EffectVec color = {D_001303A0[0], D_001303A0[1], D_001303A0[2], alpha};            \
                                                                                           \
        gsReg(6, (unsigned EE_LONG)(src)->tbp | ((unsigned EE_LONG)((src)->width >> 6) << 14) |  \
                     ((unsigned EE_LONG)(src)->tw << 26) | ((unsigned EE_LONG)(src)->th << 30) | \
                     ((unsigned EE_LONG)1 << 34));                                            \
        spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, &color.x, 1);       \
    }

void bossDeathEffectEnd(void)
{
    BdeSurfaces t;
    int *rgba;
    int n;
    int i;

    {
        BdeSurfaces s;

        s.s[0].psm = 0;
        s.s[0].fbp = getDrawBufferAddressFBP();
        s.s[0].tbp = getDrawBufferAddressTBP();
        s.s[0].tw = 9;
        s.s[0].th = 9;
        s.s[0].width = getDrawScreenWidth();
        s.s[0].height = getDrawScreenHeight();
        s.s[1].psm = 0;
        s.s[1].fbp = getFrameBufferSize() >> 11;
        s.s[1].tbp = getFrameBufferSize() >> 6;
        s.s[1].tw = 9;
        s.s[1].th = 9;
        s.s[1].width = getDrawScreenWidth();
        s.s[1].height = getDrawScreenHeight();
        s.s[2].psm = 0;
        s.s[2].fbp =
            (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11);
        s.s[2].tbp =
            (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6);
        s.s[2].tw = 8;
        s.s[2].th = 8;
        s.s[2].width = 0x100;
        s.s[2].height = 0x100;
        s.s[3].psm = 0;
        s.s[3].fbp = (getFrameBufferSize() >> 11) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x20;
        s.s[3].tbp = (getFrameBufferSize() >> 6) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x400;
        s.s[3].tw = 7;
        s.s[3].th = 7;
        s.s[3].width = 0x80;
        s.s[3].height = 0x80;
        s.s[4].psm = 0;
        s.s[4].fbp = (getFrameBufferSize() >> 11) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x28;
        s.s[4].tbp = (getFrameBufferSize() >> 6) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x500;
        s.s[4].tw = 6;
        s.s[4].th = 6;
        s.s[4].width = 0x40;
        s.s[4].height = 0x40;
        s.s[5].psm = 0;
        s.s[5].fbp = (getFrameBufferSize() >> 11) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x2A;
        s.s[5].tbp = (getFrameBufferSize() >> 6) +
                     ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x540;
        s.s[5].tw = 6;
        s.s[5].th = 6;
        s.s[5].width = 0x40;
        s.s[5].height = 0x40;
        t = s;
    }
    if (D_00130380 != 0) {
        rgba = D_00130350;
        iosDlPushLayer(8);
        gsRegBegin();
        gsReg(0x47, 0x31001);
        gsReg(0x42, 0x44 | ((unsigned EE_LONG)0x80 << 32));
        gsReg(0x14, 0x60);
        gsReg(8, 5);
        bdeCopy(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], D_00130360, D_00130350);
        if (D_00130390 > 0) {
            bdeCopy(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_00130360, D_00130350);
            if (D_00130390 >= 2) {
                bdeCopy(&t.s[4], &t.s[3], FBOfs[0], FBOfs[1], D_00130360, rgba);
                if ((n = D_00130390) >= 3) {
                    for (i = 0; i < n + 1; i++) {
                        bdeCopy(&t.s[5], &t.s[4], FBOfs[0], FBOfs[1], D_00130360, D_00130350);
                        bdeCopy(&t.s[4], &t.s[5], FBOfs[2], FBOfs[3], D_00130360, D_00130350);
                    }
                }
                bdeCopy(&t.s[3], &t.s[4], FBOfs[2], FBOfs[3], D_00130360, D_00130350);
            }
            bdeCopy(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_00130360, D_00130350);
        }
        gsReg(0x4C, (unsigned EE_LONG)getDrawBufferAddressFBP() |
                        ((unsigned EE_LONG)((t.s[0].width >> 6) & 0x3F) << 16));
        gsReg(0x18, (unsigned EE_LONG)((0x800 - t.s[0].width / 2) << 4) |
                        ((unsigned EE_LONG)((0x800 - t.s[0].height / 2) << 4) << 32));
        gsReg(0x40, ((unsigned EE_LONG)(t.s[0].width - 1) << 16) |
                        ((unsigned EE_LONG)(t.s[0].height - 1) << 48));
        if (D_001303B4 != 0)
            BDE_BLEND(&t.s[0], &t.s[1], D_001303B4);
        if (D_001303B0 != 0)
            BDE_BLEND(&t.s[0], &t.s[2], D_001303B0);
        gsRegEnd();
        texResetVRAMRequest(0);
        iosSetRootDC();
        iosDlPopLayer();
    }
    if (D_00130384 != 0) {
        D_00130384 = 0;
        D_00130380 |= 2;
    } else {
        D_00130380 &= 1;
    }
}

int getNowBossEffect(void)
{
    return D_00130380;
}

void setBossDeathEffect(unsigned int x, unsigned int y, float time)
{
    D_00130380 |= 1;
    D_00130388 = 0.0f;
    D_0013038C = time;
    B_00147300[0] = x * (1.0f / 4096.0f);
    B_00147300[1] = y * (1.0f / 4096.0f);
}

void setShadowEffect(void)
{
    D_00130384 = 1;
}

void endBossDeathEffect(void)
{
    D_00130388 = 0.0f;
    D_00130380 &= ~1;
}

void *getBossEffectBlurLevel(void)
{
    return &D_00130390;
}

void *getBossEffectColorR(void)
{
    return &D_001303A0[0];
}

void *getBossEffectColorG(void)
{
    return &D_001303A0[1];
}

void *getBossEffectColorB(void)
{
    return &D_001303A0[2];
}

void *getBossEffectBlendRatio(void)
{
    return &D_001303B0;
}

void *getBossEffectOutLine(void)
{
    return &D_001303B4;
}
