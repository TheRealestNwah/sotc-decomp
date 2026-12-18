/* Parked: 36 of 1201 words differ (62 before the per-call x/y register pins below) with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json), same length and frame (0x210). The boss
 * death effect's end pass. It downsamples the frame buffer through a chain of
 * scratch surfaces, repeating the smallest pair D_00130390 + 1 times. Each
 * copy optionally clears its target first. Then it blends the first one or
 * two surfaces back over the screen, tinted by D_001303A0, and finally
 * updates the effect flags. The surface table sits in its own block, like
 * depthOfField's. The repeat loop bound is `n + 1`, which gives the
 * Original's counter and blezl. The copies down the chain and in the loop
 * take the source offset y first (bdeCopyYX), the copies back up x first
 * (bdeCopy). The blend is a block macro (BDE_BLEND), not an inline function,
 * with the colour inside a statement expression: an inline function holds
 * its whole frame until the enclosing block closes, while the macro frees
 * all but blend 1's uv/colour slots, so blend 2 lands at the Original's
 * 0xF0/0x110/0x120 and every stack slot matches. Remaining: blend alpha
 * (D_001303A0[0] is loaded early into t2, shifting the 1<<34 constant to t3)
 * and the FBOfs registers in the copies (ox in t0 against t1). */
#ifdef NONMATCHING
#include "manager/bg_end.h"

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSize(void);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern unsigned long *gsRegBegin(void);
extern void gsReg(long reg, long data);
extern void gsRegEnd(void);
extern void texResetVRAMRequest(int);
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern int FBOfs[4];
extern int D_00130350[4];
extern int D_00130360[4];
extern int D_00130380;
extern int D_00130384;
extern int D_00130390;
extern int D_001303A0[3];
extern int D_001303B0;
extern int D_001303B4;

typedef struct {
    BgSurface s[6];
} BdeSurfaces;

static inline void bdeCopyYX(BgSurface *dst, BgSurface *src, int oy, int ox, int *clr, int *rgba)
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
    if (clr)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, 0xFFFFFF, clr, 0);
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}

static inline void bdeCopy(BgSurface *dst, BgSurface *src, int ox, int oy, int *clr, int *rgba)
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
    if (clr)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, 0xFFFFFF, clr, 0);
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}
/* The same copy with ox/oy held in fixed registers through an empty "+r" asm:
 * gcc otherwise picks $t0/$t1 the other way round from the Original for some
 * calls. Which register each call needs differs, so there are two variants. */
static inline void bdeCopyYX98(BgSurface *dst, BgSurface *src, int oy0, int ox0, int *clr, int *rgba)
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
    if (clr)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, 0xFFFFFF, clr, 0);
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}

static inline void bdeCopyYX89(BgSurface *dst, BgSurface *src, int oy0, int ox0, int *clr, int *rgba)
{
    BgVec uv;
    BgVec rect;
    register int ox asm("$8") = ox0;
    register int oy asm("$9") = oy0;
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
    if (clr)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, 0xFFFFFF, clr, 0);
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) | ((unsigned long)src->psm << 20)
                 | ((unsigned long)src->tw << 26) | ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, rgba, 0);
}



#define BDE_BLEND(dst, src, alpha) { BgVec uv; BgVec rect; rect.v[0] = FBOfs[2]; rect.v[1] = FBOfs[3]; rect.v[2] = (src)->width << 4; rect.v[3] = (src)->height << 4; uv = rect; rect = (BgVec){ { FBOfs[2] - (dst)->width * 8, FBOfs[3] - (dst)->height * 8, (dst)->width << 4, (dst)->height << 4 } }; ({ BgVec color; color = (BgVec){ { D_001303A0[0], D_001303A0[1], D_001303A0[2], alpha } }; gsReg(6, (unsigned long)(src)->tbp | ((unsigned long)((src)->width >> 6) << 14) | ((unsigned long)(src)->tw << 26) | ((unsigned long)(src)->th << 30) | ((unsigned long)1 << 34)); spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, color.v, 1); }); }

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
        s.s[2].fbp = (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11);
        s.s[2].tbp = (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6);
        s.s[2].tw = 8;
        s.s[2].th = 8;
        s.s[2].width = 0x100;
        s.s[2].height = 0x100;
        s.s[3].psm = 0;
        s.s[3].fbp = (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x20;
        s.s[3].tbp = (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x400;
        s.s[3].tw = 7;
        s.s[3].th = 7;
        s.s[3].width = 0x80;
        s.s[3].height = 0x80;
        s.s[4].psm = 0;
        s.s[4].fbp = (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x28;
        s.s[4].tbp = (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x500;
        s.s[4].tw = 6;
        s.s[4].th = 6;
        s.s[4].width = 0x40;
        s.s[4].height = 0x40;
        s.s[5].psm = 0;
        s.s[5].fbp = (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) + 0x2A;
        s.s[5].tbp = (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) + 0x540;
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
        gsReg(0x42, 0x44 | ((unsigned long)0x80 << 32));
        gsReg(0x14, 0x60);
        gsReg(8, 5);
        bdeCopyYX(&t.s[2], &t.s[1], FBOfs[1], FBOfs[0], D_00130360, D_00130350);
        if (D_00130390 > 0) {
            bdeCopyYX98(&t.s[3], &t.s[2], FBOfs[1], FBOfs[0], D_00130360, D_00130350);
            if (D_00130390 >= 2) {
                bdeCopyYX98(&t.s[4], &t.s[3], FBOfs[1], FBOfs[0], D_00130360, rgba);
                if ((n = D_00130390) >= 3) {
                    for (i = 0; i < n + 1; i++) {
                        bdeCopyYX98(&t.s[5], &t.s[4], FBOfs[1], FBOfs[0], D_00130360, D_00130350);
                        bdeCopyYX89(&t.s[4], &t.s[5], FBOfs[3], FBOfs[2], D_00130360, D_00130350);
                    }
                }
                bdeCopy(&t.s[3], &t.s[4], FBOfs[2], FBOfs[3], D_00130360, D_00130350);
            }
            bdeCopy(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_00130360, D_00130350);
        }
        gsReg(0x4C, (unsigned long)getDrawBufferAddressFBP() | ((unsigned long)((t.s[0].width >> 6) & 0x3F) << 16));
        gsReg(0x18, (unsigned long)((0x800 - t.s[0].width / 2) << 4)
                    | ((unsigned long)((0x800 - t.s[0].height / 2) << 4) << 32));
        gsReg(0x40, ((unsigned long)(t.s[0].width - 1) << 16) | ((unsigned long)(t.s[0].height - 1) << 48));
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
#endif
