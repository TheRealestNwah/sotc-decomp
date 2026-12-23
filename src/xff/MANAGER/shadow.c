/* Screen-space shadows: the mask buffer, the models' shadow packets and the pass that darkens the
   screen. */
#include "manager/bg_end.h"
#include "manager/camera_context.h"
#include "manager/shadow.h"

typedef struct {
    BgSurface s[3];
} ShadowSurfaces;

typedef struct {
    int x, y, w, h;
} __attribute__((aligned(16))) ShadowVec;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) ShadowPosition;

typedef struct {
    char data[0x190];
} DrawContext;

typedef struct {
    char pad0[0x1C];
    DrawContext *contexts;
} DrawContextSet;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getFrameBufferSize(void);
extern int getZBufferAddressFBP(void);
extern CamCtx *iosgluGetCameraContext(void);
extern void iosFTOI0Vector(void *, void *);
extern DrawContextSet *iosCreateDC(void *, int);
extern int iosDlGetWorkBufId(void);
extern void iosSetDC(void *, DrawContextSet *);
extern void iosSetDCParam(DrawContext *, int, int, int, int);
extern void iosSetDCClearParam(DrawContext *, int, int, int, int, int);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosDlChainTailCurrent(void *);
extern void iosSetRootDC(void);
extern void *iosMallocAlign(void *, int, int);
extern void transMicroCode(int);
extern unsigned long *gsRegBegin(void);
extern void gsReg(long reg, long data);
extern void gsRegEnd(void);
extern void spriteNoTexFast(int x, int y, int w, int h, u32 z, int *rgba, int abe);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern void texResetVRAMRequest(int);
extern void *memset(void *, int, unsigned int);

extern int rootPtn;
extern int FBOfs[4];
extern float D_00136150[3];
extern int D_00136160[3];
extern int D_0013616C; /* display flag */
extern int D_00136170; /* the mask was started this frame */
extern int D_00136174; /* intensity */
extern int D_00136178; /* debug */
extern DrawContextSet *D_0013617C;

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%1)\n"
                         "lqc2 vf15, 16(%1)\n"
                         "lqc2 vf16, 32(%1)\n"
                         "lqc2 vf17, 48(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void scale3(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

/* Copies one surface over another, scaled. */
static inline void copySurface(BgSurface *dst, BgSurface *src, int x, int y, int *clear, int *rgba)
{
    ShadowVec uv = {x, y, src->width << 4, src->height << 4};
    ShadowVec rect = {x - dst->width * 8, y - dst->height * 8, dst->width << 4, dst->height << 4};

    gsReg(0x4C, (unsigned long)dst->fbp | ((unsigned long)((dst->width >> 6) & 0x3F) << 16) |
                    ((unsigned long)(dst->psm & 0xF) << 24));
    gsReg(0x18, (unsigned long)((0x800 - dst->width / 2) << 4) |
                    ((unsigned long)((0x800 - dst->height / 2) << 4) << 32));
    gsReg(0x40, ((unsigned long)(dst->width - 1) << 16) | ((unsigned long)(dst->height - 1) << 48));
    spriteNoTexFast(-dst->width * 8, -dst->height * 8, dst->width << 4, dst->height << 4, 0xFFFFFF,
                    clear, 0);
    gsReg(6, (unsigned long)src->tbp | ((unsigned long)(src->width >> 6) << 14) |
                 ((unsigned long)src->psm << 20) | ((unsigned long)src->tw << 26) |
                 ((unsigned long)src->th << 30) | ((unsigned long)1 << 34));
    spriteTexFast(rect.x, rect.y, rect.w, rect.h, 0xFFFFFF, &uv.x, rgba, 1);
}

static inline void drawVolume(void *chain, ShadowModel *model, int setup, int draw)
{
    iosDlPushLayer((D_00136178 != 0) ? 3 : 7);
    transMicroCode(setup);
    iosDlChainTailCurrent(chain);
    if (D_00136178 != 0) {
        gsRegBegin();
        gsReg(0x42, 0x4000000064L);
        gsReg(0x47, 0x51001);
        gsReg(0x43, 0x4000000064L);
        gsReg(0x48, 0x51001);
        gsRegEnd();
    }
    transMicroCode(draw);
    iosDlChainTailCurrent(model->packet);
    iosDlPopLayer();
    __asm__ __volatile__(""); /* keeps the two arms from being merged */
}

void shadowReset(void)
{
    int rect[4];
    int col[4];
    int w;
    int h;

    w = getDrawScreenWidth();
    h = getDrawScreenHeight();
    if (D_0013616C != 0) {
        D_00136170 = 1;
        iosDlPushLayer(7);
        texResetVRAMRequest((w * h + 0x10000) >> 6);
        iosSetDC(&D_0013617C->contexts[iosDlGetWorkBufId()], D_0013617C);
        gsRegBegin();
        {
            int x = (-w / 2) * 16;
            int y = -h / 2;

            rect[2] = w * 16;
            rect[3] = h * 16;
            __asm__("" : "+r"(y));
            rect[0] = x;
            rect[1] = y * 16;
        }
        memset(col, 0, 0x10);
        col[3] = 0x80;
        gsReg(0x4A, 0);
        gsReg(0x3B, 0x8000000080UL);
        gsReg(0x47, 0x31001);
        gsReg(0x42, 0x8000000064UL);
        gsReg(0x46, 1);
        gsReg(0x49, 0);
        spriteNoTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, col, 0);
        gsReg(0x47, 0x51001);
        gsReg(0x42, 0x8000000068UL);
        gsReg(0x46, 0);
        gsRegEnd();
        iosDlPopLayer();
    }
}

/* Darkens the screen where shadows were drawn, after softening their mask. */
void shadowDraw(void)
{
    int width = getDrawScreenWidth();
    int height = getDrawScreenHeight();

    if (D_00136170 != 0) {
        D_00136170 = 0;
        iosDlPushLayer(7);
        gsRegBegin();
        gsReg(0x4C, (getFrameBufferSize() >> 11) | (4 << 16));
        gsReg(0x18, 0x0000780000007800);
        gsReg(0x40, 0x00FF000000FF0000);
        gsReg(0x47, 0x31001);
        gsReg(8, 5);
        {
            BgVec color = {{0, 0, 0, 0}};
            BgVec rect = {{-0x800, -0x800, 0x1000, 0x1000}};
            BgVec shade;

            spriteNoTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, color.v, 0);
            gsReg(0x4A, 0);
            gsReg(0x3B, 0x0000008000008080);
            gsReg(0x46, 1);
            gsReg(0x42, 0x44);
            gsReg(0x14, 0x60);
            rect = (BgVec){{-(width >> 1) << 4, -(height >> 1) << 4, width << 4, height << 4}};
            shade = (BgVec){{0, 0, 0, D_00136174}};
            {
                BgVec uv;
                BgVec black;
                BgVec uv2;
                BgVec clear;
                ShadowSurfaces t;

                uv = (BgVec){{0, 0, width << 4, height << 4}};
                gsReg(0x4C, (unsigned long)getDrawBufferAddressFBP() |
                                ((unsigned long)((width >> 6) & 0x3F) << 16));
                gsReg(0x18, (unsigned long)((0x800 - width / 2) << 4) |
                                ((unsigned long)((0x800 - height / 2) << 4) << 32));
                gsReg(0x40,
                      ((unsigned long)(width - 1) << 16) | ((unsigned long)(height - 1) << 48));
                gsReg(0x14, 0x60);
                gsReg(6, (unsigned long)((getFrameBufferSize() + 0x14000) >> 6) |
                             ((unsigned long)(width / 64) << 14) | ((unsigned long)0xCC82 << 19));
                gsReg(0x42, 0x48);
                spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v, shade.v,
                              1);
                gsReg(0x4C, (getFrameBufferSize() >> 11) | (4 << 16));
                gsReg(0x18, 0x0000780000007800);
                gsReg(0x40, 0x00FF000000FF0000);
                gsReg(6, (unsigned long)getDrawBufferAddressTBP() |
                             ((unsigned long)(width / 64) << 14) | ((unsigned long)0xCC80 << 19));
                gsReg(0x42, 0x44);
                rect = (BgVec){{-0x800, -0x800, 0x1000, 0x1000}};
                black = (BgVec){{0, 0, 0, 0x80}};
                uv2 = (BgVec){{0, 0, width << 4, height << 4}};
                spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv2.v, black.v,
                              1);
                rect = (BgVec){{0x80, 0x80, 0x80, 0x80}};
                clear = (BgVec){{0, 0, 0, 0}};
                {
                    {
                        ShadowSurfaces s;

                        s.s[0].psm = 0;
                        s.s[0].fbp = (getFrameBufferSize() + 0x14000) >> 11;
                        s.s[0].tbp = (getFrameBufferSize() + 0x14000) >> 6;
                        s.s[0].tw = 9;
                        s.s[0].th = 9;
                        s.s[0].width = width;
                        s.s[0].height = height;
                        s.s[1].psm = 0;
                        s.s[1].fbp = getFrameBufferSize() >> 11;
                        s.s[1].tbp = getFrameBufferSize() >> 6;
                        s.s[1].tw = 8;
                        s.s[1].th = 8;
                        s.s[1].width = 0x100;
                        s.s[1].height = 0x100;
                        s.s[2].psm = 0;
                        s.s[2].fbp = (getFrameBufferSize() + 0x10000) >> 11;
                        s.s[2].tbp = (getFrameBufferSize() + 0x10000) >> 6;
                        s.s[2].tw = 7;
                        s.s[2].th = 7;
                        s.s[2].width = 0x80;
                        s.s[2].height = 0x80;
                        t = s;
                    }
                }
                gsReg(0x42, 0x0000008000000044);
                /* The block frees the slots of the table above for the copies. */
                {
                    copySurface(&t.s[2], &t.s[1], FBOfs[0], FBOfs[1], clear.v, rect.v);
                    copySurface(&t.s[1], &t.s[2], FBOfs[2], FBOfs[3], clear.v, rect.v);
                }
                gsRegEnd();
                iosSetRootDC();
                gsRegBegin();
                {
                    BgVec rect = {
                        {-(width >> 1) << 4, -(height >> 1) << 4, width << 4, height << 4}};
                    BgVec uv = {{0, 0, 0x1000, 0x1000}};
                    int i;

                    gsReg(0x49, 0);
                    gsReg(6, (unsigned long)(getFrameBufferSize() >> 6) | 0x20010000 |
                                 ((unsigned long)0xC000 << 19));
                    {
                        BgVec black = {{0, 0, 0, 0x80}};

                        gsReg(0x42, 0x0000008000000048);
                        spriteNoTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF,
                                        black.v, 1);
                    }
                    gsReg(0x42, 0x0000008000000044);
                    gsReg(0x47, 0x5D001);
                    for (i = 0; i < 3; i++) {
                        void *matrix = iosgluGetCameraContext()->screenClip;
                        ShadowVec color = {0x80, 0x80, 0x80, D_00136160[i]};
                        ShadowPosition position = {0.0f, 0.0f, D_00136150[i], 1.0f};
                        BgVec screen;

                        transform(&position, matrix, &position);
                        scale3(&position, &position, 1.0f / position.w);
                        iosFTOI0Vector(&screen, &position);
                        spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], screen.v[2], uv.v,
                                      &color.x, 1);
                    }
                    {
                        BgVec color = {{0x80, 0x80, 0x80, 0x80}};

                        spriteTexFast(rect.v[0], rect.v[1], rect.v[2], rect.v[3], 0xFFFFFF, uv.v,
                                      color.v, 1);
                    }
                }
                gsReg(0x42, 0x44);
                gsReg(0x3B, 0x0000008000000080);
                gsReg(0x47, 0x50000);
                gsRegEnd();
                texResetVRAMRequest(0);
                iosSetRootDC();
                iosDlPopLayer();
            }
        }
    }
}

void *getShadowIntensity(void)
{
    return &D_00136174;
}

void *getShadowDebug(void)
{
    return &D_00136178;
}

void setShadowIntensity(int intensity)
{
    D_00136174 = intensity;
}

float GetShadowLength(ShadowModel *model)
{
    return model->length;
}

int shadowGetWorkSize(void)
{
    return 0x53;
}

/* Builds the DMA tag that calls the model's vertex data. */
void shadowModelInit(void *ptn, ShadowModel *model, float length)
{
    ShadowPacket *p = iosMallocAlign(ptn, 0x20, 0x10);

    p->s.tag = (model->size >> 4) | 0x30000000 | ((unsigned long)model->data << 32);
    p->s.reg = 0x60000000;
    p->s.pad8 = 0;
    p->s.padC = 0;
    p->s.pad18 = 0;
    p->s.pad1C = 0;
    model->length = length;
    model->packet = p;
}

/* Points the tag at the data again, after the model has moved. */
void shadowModelReInit(ShadowModel *model)
{
    model->packet->s.tag = (model->size >> 4) | 0x30000000 | ((unsigned long)model->data << 32);
}

void shadowReInit(void)
{
    int width = getDrawScreenWidth();
    int height = getDrawScreenHeight();
    int i;

    for (i = 0; i < 2; i++) {
        int frame = (getFrameBufferSize() + 0x14000) >> 11;
        int depth = getZBufferAddressFBP();

        iosSetDCParam(&D_0013617C->contexts[i],
                      frame, depth, width, height);
    }
}

void shadowInit(void)
{
    int width = getDrawScreenWidth();
    int height = getDrawScreenHeight();
    int i;

    D_0013617C = iosCreateDC(&rootPtn, 2);
    for (i = 0; i < 2; i++) {
        int fbp = (getFrameBufferSize() + 0x14000) >> 11;
        iosSetDCParam(&D_0013617C->contexts[i], fbp, getZBufferAddressFBP(), width, height);
        iosSetDCClearParam(&D_0013617C->contexts[i], 0, 0, 0, 0, 0x80);
    }
}

/* Draws one model's shadow volume into the mask, with the soft microprograms if asked. */
void shadowDisp(void *chain, ShadowModel *model, void *a2, void *a3, int a4, void *a5, float a6,
                void *soft)
{
    if (model != 0) {
        if (D_00136170 != 0) {
            if (soft != 0) {
                drawVolume(chain, model, 5, 9);
            } else {
                drawVolume(chain, model, 0, 8);
            }
        }
    }
}

void *getShadowDispFlag(void)
{
    return &D_0013616C;
}
