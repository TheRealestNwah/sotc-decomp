/* Downsample the frame buffer through three scratch surfaces, then blend it
 * back D_001303C8 times. Each pass uses the projected focus depth shifted
 * right by the pass index. The nested scopes let the surface table and
 * copy temporaries reuse stack slots in the same order as bgEnd. */
#include "manager/bg_end.h"

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern char *iosgluGetCameraContext(void);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern unsigned long *gsRegBegin(void);
extern void gsReg(long reg, long data);
extern void gsRegEnd(void);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern int FBOfs[4];
extern int D_001303C0;
extern int D_001303C4;
extern int D_001303C8;
extern int D_001303CC;
extern int D_001303D0[4];

typedef struct {
    BgSurface s[4];
} DofSurfaces;

typedef struct {
    float v[4];
} __attribute__((aligned(16))) DofFVec;

static inline void dofCopy(BgSurface *dst, BgSurface *src, int ox, int oy, int *rgba)
{
    BgVec uv;
    BgVec rect;

    rect.v[0] = ox;
    rect.v[1] = oy;
    rect.v[2] = src->width << 4;
    rect.v[3] = src->height << 4;
    uv = rect;
    rect = (BgVec){ { ox - dst->width * 8, oy - dst->height * 8, dst->width << 4, dst->height << 4 } };
    gsReg(0x4C, (unsigned long)dst->fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16)
                    | ((unsigned long)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4)
                | ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}

static inline void dofCopyYX(BgSurface *dst, BgSurface *src, int oy, int ox, int *rgba)
{
    BgVec uv;
    BgVec rect;

    rect.v[0] = ox;
    rect.v[1] = oy;
    rect.v[2] = src->width << 4;
    rect.v[3] = src->height << 4;
    uv = rect;
    rect = (BgVec){ { ox - dst->width * 8, oy - dst->height * 8, dst->width << 4, dst->height << 4 } };
    gsReg(0x4C, (unsigned long)dst->fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16)
                    | ((unsigned long)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4)
                | ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}

/* dofCopy with ox/oy held in $t1/$t0 through an empty "+r" asm: gcc otherwise
 * picks the registers the other way round from the Original for these calls. */
static inline void dofCopy98(BgSurface *dst, BgSurface *src, int ox0, int oy0, int *rgba)
{
    BgVec uv;
    BgVec rect;
    register int ox asm("$9") = ox0;
    register int oy asm("$8") = oy0;
    __asm__("" : "+r"(ox), "+r"(oy));

    rect.v[0] = ox;
    rect.v[1] = oy;
    rect.v[2] = src->width << 4;
    rect.v[3] = src->height << 4;
    uv = rect;
    rect = (BgVec){ { ox - dst->width * 8, oy - dst->height * 8, dst->width << 4, dst->height << 4 } };
    gsReg(0x4C, (unsigned long)dst->fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16)
                    | ((unsigned long)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4)
                | ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}

void depthOfField(void)
{
    DofSurfaces t;
    int depth;
    int i;

    {
        DofSurfaces s;

        s.s[0].psm = 0;
        s.s[0].fbp = getDrawBufferAddressFBP();
        s.s[0].tbp = getDrawBufferAddressTBP();
        s.s[0].tw = 9;
        s.s[0].th = 9;
        s.s[0].width = getDrawScreenWidth();
        s.s[0].height = getDrawScreenHeight();
        s.s[1].psm = 0;
        s.s[1].fbp = getFrameBufferSizeFBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11);
        s.s[1].tbp = getFrameBufferSizeTBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6);
        s.s[1].tw = 8;
        s.s[1].th = 8;
        s.s[1].width = 0x100;
        s.s[1].height = 0x100;
        s.s[2].psm = 0;
        s.s[2].fbp = getFrameBufferSizeFBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x20;
        s.s[2].tbp = getFrameBufferSizeTBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x400;
        s.s[2].tw = 7;
        s.s[2].th = 7;
        s.s[2].width = 0x80;
        s.s[2].height = 0x80;
        s.s[3].psm = 0;
        s.s[3].fbp = getFrameBufferSizeFBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x28;
        s.s[3].tbp = getFrameBufferSizeTBP() + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x500;
        s.s[3].tw = 6;
        s.s[3].th = 6;
        s.s[3].width = 0x40;
        s.s[3].height = 0x40;
        t = s;
    }
    if (D_001303C0 != 0) {
        DofFVec pos;

        pos = (DofFVec){ { 0.0f, 0.0f, (float)D_001303CC, 1.0f } };
        {
            char *m = iosgluGetCameraContext() + 0x4A0;
            __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                                 "lqc2 vf14, 0x0(%1)\n"
                                 "lqc2 vf15, 0x10(%1)\n"
                                 "lqc2 vf16, 0x20(%1)\n"
                                 "lqc2 vf17, 0x30(%1)\n"
                                 "vmulax.xyzw ACC, vf14, vf8x\n"
                                 "vmadday.xyzw ACC, vf15, vf8y\n"
                                 "vmaddaz.xyzw ACC, vf16, vf8z\n"
                                 "vmaddw.xyzw vf10, vf17, vf8w\n"
                                 "sqc2 vf10, 0x0(%0)\n"
                                 : : "r"(&pos), "r"(m) : "memory");
        }
        depth = pos.v[2] / pos.v[3];
        iosDlPushLayer(0x14);
        gsRegBegin();
        gsReg(0x42, 0x44);
        gsReg(0x4A, 0);
        gsReg(0x3B, ((unsigned long)0x80 << 32) | 0x80);
        gsReg(0x14, 0x60);
        gsReg(0x49, 0);
        gsReg(0x47, 0x31001);
        gsReg(8, 5);
        dofCopy(&t.s[1], &t.s[0], FBOfs[0], FBOfs[1], D_001303D0);
        if (D_001303C4 > 0) {
            dofCopy98(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], D_001303D0);
            if (D_001303C4 >= 2) {
                dofCopy98(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_001303D0);
                {
                    /* Read the return offsets in X, Y order and keep X in $t0. */
                    const volatile int *offsets = FBOfs;
                    register int x asm("$8") = offsets[2];
                    int y = offsets[3];

                    dofCopyYX(&t.s[2], &t.s[3], y, x, D_001303D0);
                }
            }
            dofCopy(&t.s[1], &t.s[2], FBOfs[2], FBOfs[3], D_001303D0);
        }
        {
            BgVec rect;

            rect = (BgVec){ { -(t.s[0].width * 8), -(t.s[0].height * 8), t.s[0].width << 4, t.s[0].height << 4 } };
            {
                BgVec uv;

                {
                    BgVec coords;
                    register int alphaReg asm("$4") = 0x42;

                    /* Keep the GS register argument in $a0 across the UV copy.
                     * The rectangle must be copied before loading surface 1. */
                    __asm__("" : "+r"(alphaReg) : : "memory");
                    coords.v[0] = 0;
                    coords.v[1] = 0;
                    coords.v[3] = t.s[1].height << 4;
                    coords.v[2] = t.s[1].width << 4;
                    uv = coords;
                    gsReg(alphaReg, 0x44);
                }
                gsReg(0x47, 0x51001);
                gsReg(0x4C, (unsigned long)t.s[0].fbp | ((unsigned long)((t.s[0].width >> 6) & 0x3F) << 16));
                gsReg(0x18, (unsigned long)((0x800 - t.s[0].width / 2) << 4)
                            | ((unsigned long)((0x800 - t.s[0].height / 2) << 4) << 32));
                gsReg(0x40, ((unsigned long)(t.s[0].width - 1) << 16) | ((unsigned long)(t.s[0].height - 1) << 48));
                gsReg(6, (unsigned long)t.s[1].tbp | ((unsigned long)(t.s[1].width >> 6) << 14) | ((unsigned long)1 << 20)
                             | ((unsigned long)t.s[1].tw << 26) | ((unsigned long)t.s[1].th << 30) | ((unsigned long)1 << 34));
                for (i = 0; i < D_001303C8; i++) {
                    BgVec color;

                    color.v[3] = (0x80 / D_001303C8) * (i + 1);
                    color.v[0] = 0x80;
                    color.v[1] = 0x80;
                    color.v[2] = 0x80;
                    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], depth >> i, uv.v, color.v, 1);
                }
            }
        }
        gsReg(0x47, 0x5100D);
        gsRegEnd();
        iosSetRootDC();
        iosDlPopLayer();
    }
}
