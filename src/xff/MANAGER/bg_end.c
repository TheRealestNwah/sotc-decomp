#include "port.h"
#include "manager/bg_end.h"

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern void *memset(void *, int, unsigned int);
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
extern int D_00130348;

static inline int bgLog2(int n)
{
    int i;
    for (i = 0; i < 11; i++) {
        if (!((1 << i) < n))
            return i;
    }
    return -1;
}

void bgEnd(void)
{
    BgTransfer t;
    /* The texture descriptor and the four sprite vectors share one stack slot. */
    union {
        BgTransfer tex;
        struct {
            BgVec color;
            BgVec opaqueBlack;
            BgVec screen;
            BgVec black;
        } v;
    } scratch;
    BgVec uv;
    BgVec rect;
    register int height REGPIN("$2");
    register int hx REGPIN("$3");
    int hy;
    int alpha;
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight();

    scratch.tex.src.psm = 0;
    scratch.tex.src.fbp = getDrawBufferAddressFBP();
    scratch.tex.src.tbp = getDrawBufferAddressTBP();
    scratch.tex.src.tw = bgLog2(w);
    scratch.tex.src.th = bgLog2(h);
    scratch.tex.src.width = w;
    scratch.tex.src.height = h;
    scratch.tex.dst.psm = 0;
    scratch.tex.dst.fbp = getFrameBufferSizeFBP();
    scratch.tex.dst.tbp = getFrameBufferSizeTBP();
    scratch.tex.dst.tw = 8;
    scratch.tex.dst.th = 8;
    scratch.tex.dst.width = 0x100;
    scratch.tex.dst.height = 0x100;
    t = scratch.tex;
    scratch.v.color = (BgVec){ { 0x80, 0x80, 0x80, 0x80 } };
    memset(&scratch.v.opaqueBlack, 0, sizeof(scratch.v.opaqueBlack));
    alpha = 0x80;
    ASM_BARRIER("" : "+r"(alpha));
    scratch.v.opaqueBlack.v[3] = alpha;
    iosDlPushLayer(1);
    gsRegBegin();
    gsReg(0x42, 0x44 | ((unsigned EE_LONG)0x80 << 32));
    gsReg(0x47, 0x31001);
    rect.v[0] = FBOfs[0];
    rect.v[1] = FBOfs[1];
    rect.v[2] = t.src.width << 4;
    /* Capture the unscaled height before storing the final UV component. */
    height = t.src.height;
    rect.v[3] = height << 4;
    uv = rect;
    rect = (BgVec){ { FBOfs[0] - t.dst.width * 8, FBOfs[1] - t.dst.height * 8,
                     t.dst.width << 4, t.dst.height << 4 } };
    gsReg(0x4C, (unsigned EE_LONG)t.dst.fbp | ((unsigned EE_LONG)((t.dst.width >> 6) & 0x3F) << 16)
                    | ((unsigned EE_LONG)(t.dst.psm & 0xF) << 24));
    gsReg(0x18, (unsigned EE_LONG)((0x800 - t.dst.width / 2) << 4)
                | ((unsigned EE_LONG)((0x800 - t.dst.height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(t.dst.width - 1) << 16) | ((unsigned EE_LONG)(t.dst.height - 1) << 48));
    spriteNoTexFast(-t.dst.width * 8, -t.dst.height * 8, t.dst.width << 4, t.dst.height << 4,
                    0xFFFFFF, scratch.v.opaqueBlack.v, 0);
    gsReg(6, (unsigned EE_LONG)t.src.tbp | ((unsigned EE_LONG)(t.src.width >> 6) << 14) | ((unsigned EE_LONG)t.src.psm << 20)
                 | ((unsigned EE_LONG)t.src.tw << 26) | ((unsigned EE_LONG)t.src.th << 30) | ((unsigned EE_LONG)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, scratch.v.color.v, 0);
    gsRegEnd();
    iosSetRootDC();
    gsRegBegin();
    /* Keep the horizontal half in v1 before computing the vertical half. */
    hx = -w / 2;
    hy = -h / 2;
    scratch.v.screen.v[0] = hx << 4;
    scratch.v.screen.v[1] = hy << 4;
    scratch.v.screen.v[2] = w << 4;
    scratch.v.screen.v[3] = h << 4;
    memset(&scratch.v.black, 0, sizeof(scratch.v.black));
    gsReg(0x47, 0x32001);
    spriteNoTexFast(scratch.v.screen.v[0], scratch.v.screen.v[1],
                    scratch.v.screen.v[2], scratch.v.screen.v[3],
                    1, scratch.v.black.v, 1);
    gsReg(0x42, 0x44 | ((unsigned EE_LONG)0x80 << 32));
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    iosDlPopLayer();
}

/* Not BgVec: sharing that type with bgEnd's union changes the order of the stores. */
typedef struct {
    int v[4];
} __attribute__((aligned(16))) Vec4i;

void bgDraw(void)
{
    int w = getDrawScreenWidth();
    int h = getDrawScreenHeight();
    int rect[4] = {(-w / 2) << 4, (-h / 2) << 4, w << 4, h << 4};
    Vec4i color = {{0x80, 0x80, 0x80, 0x80}};
    Vec4i uv = {{0, 0, 0x1000, 0x1000}};

    iosSetRootDC();
    gsRegBegin();
    gsReg(6, getFrameBufferSizeTBP() | 0x20110000 | ((unsigned EE_LONG)0x8000 << 18));
    gsReg(0x14, ((unsigned EE_LONG)-0x32 << 32) | 0x360);
    gsReg(0x47, 0x31001);
    gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x54);
    spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv.v, color.v, 1);
    gsReg(0x42, ((unsigned EE_LONG)0x80 << 32) | 0x44);
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    texResetVRAMRequest(0);
}

void bgBegin(void)
{
    iosDlPushLayer(1);
    texResetVRAMRequest(0x400);
    iosSetRootDC();
    iosDlPopLayer();
}

void *getBgAntiLevel(void)
{
    return &D_00130348;
}

void bgInit(void)
{
}
