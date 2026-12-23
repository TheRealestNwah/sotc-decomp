#include "common.h"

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
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern int FBOfs[4];
extern int D_00136184;
extern int D_001361B0[4];
extern int D_001361D0[4];
extern int D_001361E0[4];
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
static inline void copySurface(BgSurface *dst, BgSurface *src, int x, int y, int *rgba, int *clear)
{
    EffectVec uv = (EffectVec){x, y, src->width << 4, src->height << 4};
    EffectVec rect =
        (EffectVec){x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

    clearSurface(dst, clear, 0xFFFFFF);
    setTexture(src);
    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, rgba, 0);
}

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

extern char *iosgluGetCameraContext(void);
extern void iosFTOI4Vector(void *, void *);
extern void iosGetSinCosf(void *, float);
extern int D_00136188;

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void scale3(void *d, void *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline void transform(void *d, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(m), "r"(v)
                         : "memory");
}

/* setTarget for a surface in the default format. */
static inline void setTarget32(int fbp, BgSurface *dst)
{
    gsReg(0x4C, (unsigned long)fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4) |
                    ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
}

static inline void setColor(int *rgb, int a)
{
    gsReg(1,
          (((((unsigned long)rgb[0] | ((unsigned long)a << 24)) | ((unsigned long)rgb[2] << 16)) |
            ((unsigned long)rgb[1] << 8)) |
           ((unsigned long)0x3F800000 << 32)));
}

static inline void setVertex(int *p, int z)
{
    gsReg(4, (unsigned long)p[0] | ((unsigned long)p[1] << 16) | ((unsigned long)z << 32) |
                 ((unsigned long)0xFF << 56));
}

/* The solar flare drawn for the sun itself. When the sun is on screen, draws five soft-edged discs
 * around it over the copied screen, copies the result down through smaller surfaces, draws four
 * shrinking ghost images around the sun's position and copies everything back over the screen.
 * Otherwise fades out what is left in the last surface. */
static void func_00024878(void)
{
    BdeSurfaces t = {
        {{0, getDrawBufferAddressFBP(), getDrawBufferAddressTBP(), 9, 9, getDrawScreenWidth(),
          getDrawScreenHeight()},
         {0, getFrameBufferSize() >> 11, getFrameBufferSize() >> 6, 9, 9, getDrawScreenWidth(),
          getDrawScreenHeight()},
         {0, (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11),
          (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6), 8, 8,
          0x100, 0x100},
         {0,
          (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) +
              0x20,
          (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) +
              0x400,
          7, 7, 0x80, 0x80},
         {0,
          (getFrameBufferSize() >> 11) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 11) +
              0x28,
          (getFrameBufferSize() >> 6) + ((getDrawScreenWidth() * getDrawScreenHeight()) >> 6) +
              0x500,
          6, 6, 0x40, 0x40},
         {0, 0x1FE, 0x3FC0, 6, 6, 0x40, 0x40}}};
    {
        Vec4 dir = {f : {0.6f, 0.7f, 0.0f, 1.0f}};
        Vec4 pos;
        Vec4 proj;
        float w = getDrawScreenWidth();
        float h = getDrawScreenHeight();

        dir.f[2] = squareRoot(1.0f - dir.f[0] * dir.f[0] - dir.f[1] * dir.f[1]);
        scale3(&pos, &dir, 40000.0f);
        transform(&proj, iosgluGetCameraContext() + 0x5A0, &pos);
        proj.f[0] /= proj.f[3];
        proj.f[1] /= proj.f[3];
        if (ABS(proj.f[0]) < 1.07f && ABS(proj.f[1]) < 1.07f && proj.f[2] > 0.0f) {
            Vec4 screen;
            int i, j;
            BgSurface *src;
            BgSurface *dst;

            iosDlPushLayer(0x14);
            gsRegBegin();
            gsReg(0x47, 0x31001);
            clearSurface(&t.s[1], D_001361B0, 0xFFFFFF);
            gsReg(0x47, 0x51001);
            gsReg(0x42, 0x48);
            transform(&pos, iosgluGetCameraContext() + 0x660, &pos);
            pos.f[0] /= pos.f[3];
            pos.f[1] /= pos.f[3];
            for (i = 0; i < 5; i++) {
                int z;

                z = D_00136184;
                iosFTOI4Vector(&screen, &pos);
                gsReg(0, 0x4D);
                if (i == 0)
                    setColor(D_00136230, 0x80);
                else
                    setColor(D_00136230, 8);
                setVertex(screen.i, z);
                gsReg(1, (unsigned long)0x3F800000 << 32);
                for (j = 0; j < 33; j++) {
                    iosGetSinCosf(&proj, (float)j * 3.1415927f * 0.0625f);
                    scale3(&proj, &proj, ((float)i + 0.25f) * 96.0f);
                    proj.f[0] = pos.f[0] + proj.f[0] * w / 640.0f;
                    proj.f[1] = pos.f[1] + proj.f[1] * h / 480.0f;
                    iosFTOI4Vector(&screen, &proj);
                    setVertex(screen.i, z);
                }
            }
            copySurface(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
            copySurface(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
            copySurface(&t.s[4], &t.s[3], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
            if (D_00136210[3] != 0) {
                EffectVec uv = (EffectVec){0, 0, t.s[5].width << 4, t.s[5].height << 4};
                EffectVec rect = (EffectVec){-(t.s[4].width * 8), -(t.s[4].height * 8),
                                             t.s[4].width << 4, t.s[4].height << 4};

                setTarget32(t.s[4].fbp, &t.s[4]);
                setTexture24(&t.s[5]);
                spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136210, 1);
                copySurface(&t.s[5], &t.s[4], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
                spriteTexFast(rect.x - 0x10, rect.y - 0x10, rect.w, rect.h, 0xFFFFFF, &uv.x,
                              D_001361E0, 1);
                spriteTexFast(rect.x + 0x10, rect.y - 0x10, rect.w, rect.h, 0xFFFFFF, &uv.x,
                              D_001361E0, 1);
                spriteTexFast(rect.x - 0x10, rect.y + 0x10, rect.w, rect.h, 0xFFFFFF, &uv.x,
                              D_001361E0, 1);
                spriteTexFast(rect.x + 0x10, rect.y + 0x10, rect.w, rect.h, 0xFFFFFF, &uv.x,
                              D_001361E0, 1);
            }
            src = &t.s[4];
            dst = &t.s[5];
            pos.f[0] = (pos.f[0] - 2048.0f + w * 0.5f) / w;
            pos.f[1] = (pos.f[1] - 2048.0f + h * 0.5f) / h;
            {

                setTarget32(dst->fbp, dst);
                setTexture24(src);
                gsReg(8, (unsigned long)2 | ((unsigned long)2 << 2) | ((unsigned long)2 << 4) |
                             ((unsigned long)(src->width - 3) << 14) | ((unsigned long)2 << 24) |
                             ((unsigned long)(src->height - 3) << 34));
                for (j = 0; j < 4; j++) {
                    EffectVec uv;
                    EffectVec rect;

                    proj.f[0] = pos.f[0] * (float)src->width;
                    proj.f[1] = pos.f[1] * (float)src->height;
                    iosFTOI4Vector(&screen, &proj);
                    uv.x = screen.i[0] - ((D_00136188 << 4) >> j);
                    uv.y = screen.i[1] - ((D_00136188 << 4) >> j);
                    uv.w = (D_00136188 << 5) >> j;
                    uv.h = (D_00136188 << 5) >> j;
                    proj.f[0] = pos.f[0] * (float)dst->width;
                    proj.f[1] = pos.f[1] * (float)dst->height;
                    iosFTOI4Vector(&screen, &proj);
                    rect.x = screen.i[0] - dst->width * 16 - dst->width * 8 - 0x200;
                    rect.y = screen.i[1] - dst->height * 16 - dst->height * 8 - 0x200;
                    rect.w = dst->width * 32 + 0x400;
                    rect.h = dst->height * 32 + 0x400;
                    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136220, 1);
                }
                gsReg(8, 5);
            }
            copySurface(&t.s[3], &t.s[4], FBOfs[2], FBOfs[3], D_001361D0, D_001361B0);
            {
                EffectVec uv;

                copySurface(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_001361D0, D_001361B0);
                setTarget32(getDrawBufferAddressFBP(), &t.s[0]);
                uv = (EffectVec){0, 0, t.s[2].width << 4, t.s[2].height << 4};
                {
                    EffectVec rect = (EffectVec){-(t.s[0].width * 8), -(t.s[0].height * 8),
                                                 t.s[0].width << 4, t.s[0].height << 4};

                    gsReg(0x47, 0x31001);
                    gsReg(0x42, 0x48);
                    setTexture24(&t.s[2]);
                    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136230, 1);
                }
            }
            gsReg(0x42, 0x44);
            gsReg(0x47, 0x5100D);
            gsRegEnd();
            iosDlPopLayer();
        } else {
            iosDlPushLayer(0x14);
            gsRegBegin();
            {
                EffectVec rect = (EffectVec){-(t.s[5].width * 8), -(t.s[5].height * 8),
                                             t.s[5].width << 4, t.s[5].height << 4};
                EffectVec rgba = {0, 0, 0, 8};

                setTarget32(t.s[5].fbp, &t.s[5]);
                gsReg(0x47, 0x31001);
                gsReg(0x42, 0x44);
                spriteNoTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &rgba.x, 1);
            }
            gsReg(0x47, 0x5100D);
            gsRegEnd();
            iosDlPopLayer();
        }
    }
    iosDlPushLayer(0x14);
    iosSetRootDC();
    iosDlPopLayer();
}
