/* The solar flare: the glare of bright screen areas and of the sun itself. */
#include "port.h"
#include "manager/camera_context.h"
#include "manager/solar_flare.h"
#include "vu0.h"

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSize(void);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern unsigned EE_LONG *gsRegBegin(void);
extern void gsReg(EE_LONG reg, EE_LONG data);
extern void gsRegEnd(void);
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern CamCtx *iosgluGetCameraContext(void);
extern void iosFTOI4Vector(void *, void *);
extern void iosGetSinCosf(void *, float);
extern int FBOfs[4]; /* the reduce and zoom offsets, u then v */
extern int D_00136180; /* which flare is drawn */
extern int D_00136184; /* panel z */
extern int D_00136188; /* sample size in pixels */
extern int D_0013618C; /* blur */
extern int D_00136190; /* solar level */
extern int D_00136194; /* glow level */
extern int D_00136198; /* colour, red */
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

static inline void setTarget(BgSurface *dst)
{
    gsReg(0x4C, (unsigned EE_LONG)dst->fbp | ((unsigned EE_LONG)((dst->width >> 6) & 0x3F) << 16) |
                    ((unsigned EE_LONG)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned EE_LONG)((0x800 - dst->width / 2) << 4) |
                    ((unsigned EE_LONG)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(dst->width - 1) << 16) | ((unsigned EE_LONG)(dst->height - 1) << 48));
}

static inline void clearSurface(BgSurface *dst, int *rgba, u32 z)
{
    setTarget(dst);
    if (rgba)
        spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, z,
                        rgba, 0);
}

/* The width is read from the surface; the rest of TEX0 is passed by value (the hash order of the colour addresses in
 * gcc's gcse, and through it which of them is kept in $fp, depends on that). */
static inline void setTexture(BgSurface *src, int tbp, int psm, int tw, int th)
{
    gsReg(6, (unsigned EE_LONG)tbp | ((unsigned EE_LONG)(src->width >> 6) << 14) | ((unsigned EE_LONG)psm << 20) |
                 ((unsigned EE_LONG)tw << 26) | ((unsigned EE_LONG)th << 30) | ((unsigned EE_LONG)1 << 34));
}

/* Copies one surface over another, scaled, clearing the target first when asked. */
static inline void copySurface(BgSurface *dst, BgSurface *src, int x, int y, int *rgba, int *clear)
{
    EffectVec uv = (EffectVec){x, y, src->width << 4, src->height << 4};
    EffectVec rect =
        (EffectVec){x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

    clearSurface(dst, clear, 0xFFFFFF);
    setTexture(src, src->tbp, src->psm, src->tw, src->th);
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

/* Adds a texture four times, moved by distance to each side. */
static inline void spread(EffectVec *rect, EffectVec *uv, int distance, int *rgba)
{
    spriteTexFast(rect->x - distance, rect->y, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x + distance, rect->y, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x, rect->y - distance, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
    spriteTexFast(rect->x, rect->y + distance, rect->w, rect->h, 0xFFFFFF, &uv->x, rgba, 1);
}

/* The solar flare's screen pass: eases the flare's colour and levels towards their targets, copies
 * the bright parts of the screen down through smaller surfaces, spreads them out twice and draws
 * the result back over the screen. */
static void func_00023010(void)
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
    gsReg(0x3B, ((unsigned EE_LONG)0x80 << 32) | 0x80);
    gsReg(0x14, 0x60);
    gsReg(0x49, 0);
    gsReg(0x47, 0x31001);
    clearSurface(&t.s[1], D_001361B0, 0xFFFFFF);
    gsReg(0x47, 0x51001);
    clearSurface(&t.s[1], D_001361C0, D_00136184 + 1);
    gsReg(0x47, 0x31001);
    copySurface(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
    copySurface(&t.s[3], &t.s[2], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
    copySurface(&t.s[4], &t.s[3], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
    {
        EffectVec uv;

        if (D_00136210[3] != 0) {
            uv = (EffectVec){0, 0, t.s[5].width << 4, t.s[5].height << 4};
            {
                EffectVec rect = (EffectVec){-(t.s[4].width * 8), -(t.s[4].height * 8), t.s[4].width << 4,
                                             t.s[4].height << 4};

                gsReg(0x4C, (unsigned EE_LONG)t.s[4].fbp | ((unsigned EE_LONG)((t.s[4].width >> 6) & 0x3F) << 16));
                gsReg(0x18, (unsigned EE_LONG)((0x800 - t.s[4].width / 2) << 4) |
                                ((unsigned EE_LONG)((0x800 - t.s[4].height / 2) << 4) << 32));
                gsReg(0x40, ((unsigned EE_LONG)(t.s[4].width - 1) << 16) | ((unsigned EE_LONG)(t.s[4].height - 1) << 48));
                setTexture(&t.s[5], t.s[5].tbp, 1, t.s[5].tw, t.s[5].th);
                spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136210, 1);
                copySurface(&t.s[5], &t.s[4], FBOfs[0], FBOfs[1], D_001361D0, D_001361B0);
                spread(&rect, &uv, 0x10, D_001361E0);
                spread(&rect, &uv, 0x20, D_001361F0);
                spread(&rect, &uv, 0x30, D_00136200);
            }
        }
        {
            BgSurface *src = &t.s[4];
            EffectVec uv;

            uv = (EffectVec){0, 0, src->width << 4, src->height << 4};
            {
                EffectVec rect = (EffectVec){-(t.s[3].width * 8), -(t.s[3].height * 8), t.s[3].width << 4,
                                             t.s[3].height << 4};

                copySurface(&t.s[3], src, FBOfs[2], FBOfs[3], D_001361D0, D_001361B0);
                {
                    EffectVec *uvs = &uv;

                    spread(&rect, uvs, 0x10, D_001361E0);
                    spread(&rect, uvs, 0x20, D_001361F0);
                    spread(&rect, uvs, 0x30, D_00136200);
                }
            }
            /* The block frees the copy's stack slots for the vectors below. */
            {
                copySurface(&t.s[2], &t.s[3], FBOfs[2], FBOfs[3], D_001361D0, D_001361B0);
            }
            gsRegEnd();
            iosSetRootDC();
            gsRegBegin();
            {
                EffectVec uv = (EffectVec){0, 0, t.s[2].width << 4, t.s[2].height << 4};
                EffectVec rect = (EffectVec){-(t.s[0].width * 8), -(t.s[0].height * 8), t.s[0].width << 4,
                                             t.s[0].height << 4};

                gsReg(0x47, 0x31001);
                gsReg(0x42, 0x48);
                setTexture(&t.s[2], t.s[2].tbp, 1, t.s[2].tw, t.s[2].th);
                spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, D_00136230, 1);
            }
        }
    }
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    iosDlPopLayer();
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline float squareRoot(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

/* setTarget for a surface in the default format. */
static inline void setTarget32(int fbp, BgSurface *dst)
{
    gsReg(0x4C, (unsigned EE_LONG)fbp | ((unsigned EE_LONG)((dst->width >> 6) & 0x3F) << 16));
    gsReg(0x18, (unsigned EE_LONG)((0x800 - dst->width / 2) << 4) |
                    ((unsigned EE_LONG)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned EE_LONG)(dst->width - 1) << 16) | ((unsigned EE_LONG)(dst->height - 1) << 48));
}

static inline void setColor(int *rgb, int a)
{
    gsReg(1,
          (((((unsigned EE_LONG)rgb[0] | ((unsigned EE_LONG)a << 24)) | ((unsigned EE_LONG)rgb[2] << 16)) |
            ((unsigned EE_LONG)rgb[1] << 8)) |
           ((unsigned EE_LONG)0x3F800000 << 32)));
}

static inline void setVertex(int *p, int z)
{
    gsReg(4, (unsigned EE_LONG)p[0] | ((unsigned EE_LONG)p[1] << 16) | ((unsigned EE_LONG)z << 32) |
                 ((unsigned EE_LONG)0xFF << 56));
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
        FlareVec dir = {f : {0.6f, 0.7f, 0.0f, 1.0f}};
        FlareVec pos;
        FlareVec proj;
        float w = getDrawScreenWidth();
        float h = getDrawScreenHeight();

        dir.f[2] = squareRoot(1.0f - dir.f[0] * dir.f[0] - dir.f[1] * dir.f[1]);
        vu0_scale3(&pos, &dir, 40000.0f);
        vu0_apply(&proj, iosgluGetCameraContext()->clipView, &pos);
        proj.f[0] /= proj.f[3];
        proj.f[1] /= proj.f[3];
        if (ABS(proj.f[0]) < 1.07f && ABS(proj.f[1]) < 1.07f && proj.f[2] > 0.0f) {
            FlareVec screen;
            int i, j;
            BgSurface *src;
            BgSurface *dst;

            iosDlPushLayer(0x14);
            gsRegBegin();
            gsReg(0x47, 0x31001);
            clearSurface(&t.s[1], D_001361B0, 0xFFFFFF);
            gsReg(0x47, 0x51001);
            gsReg(0x42, 0x48);
            vu0_apply(&pos, iosgluGetCameraContext()->screenClipView, &pos);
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
                gsReg(1, (unsigned EE_LONG)0x3F800000 << 32);
                for (j = 0; j < 33; j++) {
                    iosGetSinCosf(&proj, (float)j * 3.1415927f * 0.0625f);
                    vu0_scale3(&proj, &proj, ((float)i + 0.25f) * 96.0f);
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
                setTexture(&t.s[5], t.s[5].tbp, 1, t.s[5].tw, t.s[5].th);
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
                setTexture(src, src->tbp, 1, src->tw, src->th);
                gsReg(8, (unsigned EE_LONG)2 | ((unsigned EE_LONG)2 << 2) | ((unsigned EE_LONG)2 << 4) |
                             ((unsigned EE_LONG)(src->width - 3) << 14) | ((unsigned EE_LONG)2 << 24) |
                             ((unsigned EE_LONG)(src->height - 3) << 34));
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
                    setTexture(&t.s[2], t.s[2].tbp, 1, t.s[2].tw, t.s[2].th);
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

static const BgSurface D_0013D500 = { 0, 0x1FE, 0x3FC0, 6, 6, 0x40, 0x40 };

/* Clears the last frame's glare. */
void solarFlareReset(void)
{
    iosDlPushLayer(0x13);
    gsRegBegin();
    {
        BgSurface fb = D_0013D500;
        EffectVec r = { -(fb.width * 8), -(fb.height * 8), fb.width * 16, fb.height * 16 };
        EffectVec col = { 0, 0, 0, 0x80 };

        setTarget32(fb.fbp, &fb);
        gsReg(0x47, 0x31001);
        gsReg(0x42, 0x44);
        spriteNoTexFast(r.x, r.y, r.w, r.h, 0xFFFFFF, &col.x, 1);
    }
    gsReg(0x47, 0x5100D);
    gsRegEnd();
    iosDlPopLayer();
}

void solarFlare(void)
{
    int m;
    switch (D_00136180) {
    case 0:
        break;
    case 1:
        func_00023010();
        break;
    case 2:
        func_00024878();
        m = 0;
        break;
    }
}

void *getSolarFlareSw(void)
{
    return &D_00136180;
}

void *getSolarFlareBlur(void)
{
    return &D_0013618C;
}

void *getSolarFlareColorR(void)
{
    return &D_00136198;
}

void *getSolarFlareColorG(void)
{
    return &D_0013619C;
}

void *getSolarFlareColorB(void)
{
    return &D_001361A0;
}

void *getSolarFlareSolarLevel(void)
{
    return &D_00136190;
}

void *getSolarGlowLevel(void)
{
    return &D_00136194;
}

void *getSolarFlareSamplePix(void)
{
    return &D_00136188;
}

void *getSolarFlarePanelZ(void)
{
    return &D_00136184;
}

void *getSolarFlareReduceOfsU(void)
{
    return &FBOfs[0];
}

void *getSolarFlareReduceOfsV(void)
{
    return &FBOfs[1];
}

void *getSolarFlareZoomOfsU(void)
{
    return &FBOfs[2];
}

void *getSolarFlareZoomOfsV(void)
{
    return &FBOfs[3];
}
