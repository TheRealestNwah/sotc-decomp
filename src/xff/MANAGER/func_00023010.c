#include "common.h"

#ifdef NONMATCHING
typedef struct {
    s32 psm;
    s32 fbp;
    s32 tbp;
    s32 tw;
    s32 th;
    s32 width;
    s32 height;
} BgSurface;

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
extern int D_00136184;
extern int D_0013618C;
extern int D_00136190;
extern int D_00136194;
extern int D_00136198;
extern int D_0013619C;
extern int D_001361A0;
extern int D_001361B0[4];
extern int D_001361C0[4];
extern int D_001361D0[4];
extern int D_001361E0[4];
extern int D_001361F0[4];
extern int D_00136200[4];
extern int D_00136210[4];
extern int D_00136220[4];
extern int D_00136230[4];

typedef struct {
    BgSurface s[6];
} BdeSurfaces;

typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) EffectVec;

static inline void setTarget(BgSurface *dst)
{
    gsReg(0x4C, (unsigned long)dst->fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16) |
                    ((unsigned long)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4) |
                    ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
}

static inline void clearSurface(BgSurface *dst, int *rgba, u32 z)
{
    setTarget(dst);
    if (rgba)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, z,
                        rgba, 0);
}

static inline void setTexture(BgSurface *src)
{
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) |
                 ((unsigned long)src->psm << 20) | ((unsigned long)src->tw << 26) |
                 ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
}

/* The same for a surface read as 24-bit, whatever its own format. */
static inline void setTexture24(BgSurface *src)
{
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) |
                 ((unsigned long)1 << 20) | ((unsigned long)src->tw << 26) |
                 ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
}

/* Copies one surface over another, scaled, clearing the target first when asked. */
static inline void copySurface(BgSurface *dst, BgSurface *src, int x, int y, int *clear, int *rgba)
{
    EffectVec uv = (EffectVec){x, y, src->width << 4, src->height << 4};
    EffectVec rect =
        (EffectVec){x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

    clearSurface(dst, clear, 0xFFFFFF);
    setTexture(src);
    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, rgba, 0);
}

/* Moves a value towards its target, a twelfth of the way or at least 1. */
static inline int approach(int value, int target)
{
    if (target != value) {
        int distance = target - value;
        int step = distance / 12;
        int least = distance < 0 ? -1 : distance > 0;

        if (step != 0)
            value += step;
        else
            value += least;
    }
    return value;
}

static inline void spread(EffectVec *rect, EffectVec *uv, int distance, int *rgba)
{
    spriteTexFast(rect->x - distance, rect->y, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x + distance, rect->y, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x, rect->y - distance, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x, rect->y + distance, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
}

/* The solar flare's screen pass: eases the flare's colour and levels towards their targets, copies
 * the bright parts of the screen down through smaller surfaces, spreads them out twice and draws
 * the result back over the screen.
 *
 * 36 of 1,548 words differ. In the set-up of s[5], th and height are stored too early (6 words). In
 * the second pass, D_001361E0 and D_00136200 should both be formed before the copy's texture
 * register is written; here only the first is. The two empty asm statements give those addresses
 * the Original's registers. */
static void func_00023010(void)
{
    BdeSurfaces t;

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
        s.s[5].tw = 6;
        s.s[5].th = 6;
        s.s[5].width = 0x40;
        s.s[5].height = 0x40;
        s.s[5].fbp = 0x1FE;
        s.s[5].tbp = 0x3FC0;
        t = s;
    }
    D_00136230[0] = approach(D_00136230[0], D_00136198);
    D_00136230[1] = approach(D_00136230[1], D_0013619C);
    D_00136230[2] = approach(D_00136230[2], D_001361A0);
    D_00136230[3] = approach(D_00136230[3], D_00136194);
    D_00136220[3] = approach(D_00136220[3], D_00136190);
    D_00136210[3] = approach(D_00136210[3], D_0013618C);
    iosDlPushLayer(0x14);
    gsRegBegin();
    gsReg(0x42, 0x44);
    gsReg(0x4A, 0);
    gsReg(0x3B, ((unsigned long)0x80 << 32) | 0x80);
    gsReg(0x14, 0x60);
    gsReg(0x49, 0);
    gsReg(0x47, 0x31001);
    clearSurface(&t.s[1], D_001361B0, 0xFFFFFF);
    gsReg(0x47, 0x51001);
    clearSurface(&t.s[1], D_001361C0, D_00136184 + 1);
    gsReg(0x47, 0x31001);
    copySurface(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], D_001361B0, D_001361D0);
    copySurface(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_001361B0, D_001361D0);
    copySurface(&t.s[4], &t.s[3], FBOfs[0], FBOfs[1], D_001361B0, D_001361D0);
    {
        EffectVec uvA;

        if (D_00136210[3] != 0) {
            uvA = (EffectVec){0, 0, t.s[5].width << 4, t.s[5].height << 4};
            {
                EffectVec rect = (EffectVec){-(t.s[4].width * 8), -(t.s[4].height * 8),
                                             t.s[4].width << 4, t.s[4].height << 4};

                gsReg(0x4C, (unsigned long)t.s[4].fbp |
                                ((unsigned long)((t.s[4].width >> 6) & 0x3F) << 16));
                gsReg(0x18, (unsigned long)((0x800 - t.s[4].width / 2) << 4) |
                                ((unsigned long)((0x800 - t.s[4].height / 2) << 4) << 32));
                gsReg(0x40, ((unsigned long)(t.s[4].width - 1) << 16) |
                                ((unsigned long)(t.s[4].height - 1) << 48));
                setTexture24(&t.s[5]);
                spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uvA.x, D_00136210, 1);
                copySurface(&t.s[5], &t.s[4], FBOfs[0], FBOfs[1], D_001361B0, D_001361D0);
                spread(&rect, &uvA, 0x10, D_001361E0);
                spread(&rect, &uvA, 0x20, D_001361F0);
                spread(&rect, &uvA, 0x30, D_00136200);
            }
        }
        {
            EffectVec uvB;
            EffectVec *uvs;

            {
                uvB = (EffectVec){0, 0, t.s[4].width << 4, t.s[4].height << 4};
                {
                    EffectVec rect = (EffectVec){-(t.s[3].width * 8), -(t.s[3].height * 8),
                                                 t.s[3].width << 4, t.s[3].height << 4};

                    copySurface(&t.s[3], &t.s[4], FBOfs[2], FBOfs[3], D_001361B0, D_001361D0);
                    uvs = &uvB;
                    __asm__("" : "+r"(uvs) : "m"(D_001361E0[0]));
                    __asm__("" : "+r"(uvs) : "m"(D_00136200[0]));
                    spread(&rect, uvs, 0x10, D_001361E0);
                    spread(&rect, uvs, 0x20, D_001361F0);
                    spread(&rect, uvs, 0x30, D_00136200);
                }
            }
            {
                copySurface(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_001361B0, D_001361D0);
            }
            gsRegEnd();
            iosSetRootDC();
            gsRegBegin();
            {
                EffectVec uv = (EffectVec){0, 0, t.s[2].width << 4, t.s[2].height << 4};
                EffectVec rect = (EffectVec){-(t.s[0].width * 8), -(t.s[0].height * 8),
                                             t.s[0].width << 4, t.s[0].height << 4};

                gsReg(0x47, 0x31001);
                gsReg(0x42, 0x48);
                setTexture24(&t.s[2]);
                spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136230, 1);
            }
        }
    }
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    iosDlPopLayer();
}
#endif
