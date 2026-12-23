/* Refraction, of the whole frame and seen from under water. */
#include "sce.h"
#include "port.h"
#include "manager/refraction.h"


extern unsigned EE_LONG *gsRegBegin(void);
extern void gsReg(EE_LONG reg, EE_LONG value);
extern void gsRegEnd(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int getFrameBufferSizeFBP(void);
extern int getFrameBufferSizeTBP(void);
extern int getDrawBufferAddressFBP(void);
extern int getDrawBufferAddressTBP(void);
extern int getTWH(int);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void spriteTexFast(int x, int y, int w, int h, u32 z, int *uv, int *rgba, int abe);
extern void iosFree(void *);
extern void *iosMallocAlign(void *, int, int);
extern float iosGetRandom(void);
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern void *getFogUnderWater(void);
extern void iosSetRootDC(void);

extern char rootPtn[];
extern int D_00136124;
extern float D_00136128;
extern float D_0013612C;
extern float D_00136130;
extern float D_00136134;
extern float D_00136138;
extern int D_STR_0013613C;
extern int D_00136140;
extern float D_00136144;
extern RefractionVertex *D_00136148;

#define SCE_GS_SET_FRAME(fbp, fbw, psm, fbmsk)                                            \
    ((unsigned EE_LONG)(fbp) | ((unsigned EE_LONG)(fbw) << 16) | ((unsigned EE_LONG)(psm) << 24) | \
     ((unsigned EE_LONG)(fbmsk) << 32))
#define SCE_GS_SET_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)                 \
    ((unsigned EE_LONG)(tbp) | ((unsigned EE_LONG)(tbw) << 14) | ((unsigned EE_LONG)(psm) << 20) |          \
     ((unsigned EE_LONG)(tw) << 26) | ((unsigned EE_LONG)(th) << 30) | ((unsigned EE_LONG)(tcc) << 34) |    \
     ((unsigned EE_LONG)(tfx) << 35) | ((unsigned EE_LONG)(cbp) << 37) | ((unsigned EE_LONG)(cpsm) << 51) | \
     ((unsigned EE_LONG)(csm) << 55) | ((unsigned EE_LONG)(csa) << 56) | ((unsigned EE_LONG)(cld) << 61))
#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((unsigned EE_LONG)(ofx) | ((unsigned EE_LONG)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1)                                          \
    ((unsigned EE_LONG)(scax0) | ((unsigned EE_LONG)(scax1) << 16) | ((unsigned EE_LONG)(scay0) << 32) | \
     ((unsigned EE_LONG)(scay1) << 48))

void refractionBegin(float brightness)
{
    int width;
    int height;
    int center = 0x800;
    int texOfs = 4;

    width = getDrawScreenWidth();
    height = getDrawScreenHeight();
    D_00136144 = brightness;
    iosDlPushLayer(0x13);
    gsRegBegin();
    {
        int fbp = getFrameBufferSizeFBP();
        unsigned EE_LONG frameWidth = 4ULL << 16;
        gsReg(0x4C, fbp | frameWidth);
    }
    gsReg(0x18, 0x0000780000007800);
    gsReg(0x40, 0x00FF000000FF0000);
    gsReg(0x4A, 0);
    gsReg(0x3B, 0x0000008000000080);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x14, 0x60);
    {
        sceVu0IVECTOR rect = {-center, -center, center * 2, center * 2};
        sceVu0IVECTOR color = {0x80, 0x80, 0x80, 0x80};
        sceVu0IVECTOR uv = {texOfs, texOfs, width << 4, height << 4};

        gsReg(6,
              SCE_GS_SET_TEX0(getDrawBufferAddressTBP(), width / 64, 1, 9, 9, 1, 0, 0, 0, 0, 0, 0));
        spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv, color, 0);
    }
    gsReg(0x47, 0x5000D);
    gsReg(6, SCE_GS_SET_TEX0(getFrameBufferSizeTBP(), texOfs, 1, 8, 8, 1, 0, 0, 0, 0, 0, 0));
    gsReg(0x4C, SCE_GS_SET_FRAME(getDrawBufferAddressFBP(), (width >> 6) & 0x3F, 0, 0));
    gsReg(0x18, SCE_GS_SET_XYOFFSET((center - width / 2) << 4, (center - height / 2) << 4));
    gsReg(0x40, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    gsReg(8, 5);
    gsRegEnd();
    iosDlPopLayer();
}

void waterRefractionBegin(float brightness)
{
    unsigned EE_LONG frameWidth = 4ULL << 16;
    int width;
    int height;
    int center = 0x800;
    unsigned EE_LONG tcc = 1ULL << 34;
    EE_LONG texOfs = 4;
    int size = 0x1000;
    int neg = -0x800;

    width = getDrawScreenWidth();
    height = getDrawScreenHeight();
    iosDlPushLayer(9);
    gsRegBegin();
    gsReg(0x4A, 0);
    gsReg(0x3B, 0x0000008000400080);
    gsReg(0x47, 0x31001);
    gsReg(0x42, 0x44);
    gsReg(0x14, 0x60);
    gsReg(0x49, 0);

    /* Each pass reuses the same stack space for its sprite vectors. */
    {
        sceVu0IVECTOR rect = {neg, neg, size, size};
        sceVu0IVECTOR color = {0x80, 0x80, 0x80, 0x80};
        sceVu0IVECTOR uv = {texOfs, texOfs, width << 4, height << 4};

        gsReg(0x4C, (unsigned EE_LONG)getFrameBufferSizeFBP() | frameWidth);
        gsReg(0x18, 0x0000780000007800);
        gsReg(0x40, 0x00FF000000FF0000);
        gsReg(6,
              SCE_GS_SET_TEX0(getDrawBufferAddressTBP(), width / 64, 1, 9, 9, 1, 0, 0, 0, 0, 0, 0));
        spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv, color, 0);
    }

    {
        sceVu0IVECTOR rect = {-0x400, -0x400, center, center};
        sceVu0IVECTOR color = {0x80, 0x80, 0x80, 0x80};
        sceVu0IVECTOR uv = {texOfs, texOfs, size, size};

        gsReg(0x4C, (unsigned EE_LONG)(getFrameBufferSizeFBP() + 0x20) | 0x20000);
        gsReg(0x18, 0x00007C0000007C00);
        gsReg(0x40, 0x007F0000007F0000);
        {
            int tbp = getFrameBufferSizeTBP();
            int tw = getTWH(0x100);
            int th = getTWH(0x100);
            unsigned EE_LONG addr = (unsigned EE_LONG)tbp | tcc;
            unsigned EE_LONG x = ((unsigned EE_LONG)tw << 26 | (1ULL << 20));
            unsigned EE_LONG y = ((unsigned EE_LONG)th << 30 | (4ULL << 14));
            gsReg(6, addr | x | y);
        }
        spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv, color, 0);
    }

    {
        sceVu0IVECTOR rect = {neg, neg, size, size};
        sceVu0IVECTOR color = {0x80, 0x80, 0x80, 0x80};
        sceVu0IVECTOR uv = {texOfs, texOfs, center, center};

        gsReg(0x4C, (unsigned EE_LONG)getFrameBufferSizeFBP() | frameWidth);
        gsReg(0x18, 0x0000780000007800);
        gsReg(0x40, 0x00FF000000FF0000);
        {
            int tbp = getFrameBufferSizeTBP();
            int tw = getTWH(0x80);
            int th = getTWH(0x80);
            unsigned EE_LONG addr = (unsigned EE_LONG)(tbp + 0x400) | tcc;
            unsigned EE_LONG x = ((unsigned EE_LONG)tw << 26 | (2ULL << 14));
            unsigned EE_LONG y = (unsigned EE_LONG)th << 30;
            gsReg(6, addr | x | y);
        }
        spriteTexFast(rect[0], rect[1], rect[2], rect[3], 0xFFFFFF, uv, color, 0);
    }
    gsReg(0x49, 1);
    gsReg(0x47, 0x51001);
    {
        int tbp = getFrameBufferSizeTBP();
        int tw = getTWH(0x100);
        int th = getTWH(0x100);
        unsigned EE_LONG addr = (unsigned EE_LONG)tbp | tcc;
        unsigned EE_LONG x = ((unsigned EE_LONG)tw << 26 | (1ULL << 20));
        unsigned EE_LONG y = ((unsigned EE_LONG)th << 30 | (4ULL << 14));
        gsReg(6, addr | x | y);
    }
    gsReg(0x4C, SCE_GS_SET_FRAME(getDrawBufferAddressFBP(), (width >> 6) & 0x3F, 0, 0));
    gsReg(0x18, SCE_GS_SET_XYOFFSET((center - width / 2) << 4, (center - height / 2) << 4));
    gsReg(0x40, SCE_GS_SET_SCISSOR(0, width - 1, 0, height - 1));
    gsReg(8, 5);
    gsRegEnd();
    iosDlPopLayer();
}

#define GRID_COLS (getDrawScreenWidth() / 64)
#define GRID_ROWS (getDrawScreenHeight() / 32)
#define VERTEX(i, j) D_00136148[GRID_COLS * (j) + (j) + (i)]

/* Draw the underwater grid as one triangle strip per column. */
static void func_00021320(void)
{
    int i;
    int j;
    int w;
    int h;

    for (i = 0; i < GRID_COLS + 1; i++) {
        for (j = 0; j < GRID_ROWS + 1; j++) {
            VERTEX(i, j).phaseS += VERTEX(i, j).speedS * D_00136144 * 30.0f;
            VERTEX(i, j).phaseT += VERTEX(i, j).speedT * D_00136144 * 30.0f;
            VERTEX(i, j).s = (float)i / (float)GRID_COLS;
            VERTEX(i, j).t = (float)j / (float)GRID_ROWS;
            VERTEX(i, j).s += VERTEX(i, j).amplitude * iosGetCosf(VERTEX(i, j).phaseS) * D_00136138;
            VERTEX(i, j).t += VERTEX(i, j).amplitude * iosGetSinf(VERTEX(i, j).phaseT);
        }
    }
    gsRegBegin();
    w = getDrawScreenWidth();
    h = getDrawScreenHeight();
    gsReg(0x47, 0x51001);
    gsReg(0x42, 0x44);
    gsReg(8, 5);
    gsReg(1, (unsigned EE_LONG)D_00136140 | ((unsigned EE_LONG)D_00136140 << 8) |
                 ((unsigned EE_LONG)D_00136140 << 16) | ((unsigned EE_LONG)D_STR_0013613C << 24) |
                 ((unsigned EE_LONG)0x3F800000 << 32));
    for (i = 0; i < GRID_COLS; i++) {
        gsReg(0, 0x54);
        for (j = 0; j < GRID_ROWS + 1; j++) {
            float x;
            float y;
            float x2;

            int ty;
            int tx;

            gsReg(2, (unsigned EE_LONG)*(unsigned int *)&VERTEX(i, j).s |
                         ((unsigned EE_LONG)*(unsigned int *)&VERTEX(i, j).t << 32));
            x = (float)(i * 64) - (float)(w >> 1) + 2048.0f;
            y = (float)(j * 32) - (float)(h >> 1) + 2048.0f;
            ty = (int)y;
            tx = (int)x;
            y -= (float)ty;
            x -= (float)tx;
            ty = (ty << 4) + (int)(y * 16.0f);
            tx = (tx << 4) + (int)(x * 16.0f);
            gsReg(4, (unsigned EE_LONG)tx | ((unsigned EE_LONG)ty << 16) |
                         ((unsigned EE_LONG)0xFFFFFFFF << 32));
            gsReg(2, (unsigned EE_LONG)*(unsigned int *)&(&VERTEX(i, j))[1].s |
                         ((unsigned EE_LONG)*(unsigned int *)&(&VERTEX(i, j))[1].t << 32));
            x2 = (float)(i * 64 + 64) - (float)(w >> 1) + 2048.0f;
            tx = (int)x2;
            x2 -= (float)tx;
            tx = (tx << 4) + (int)(x2 * 16.0f);
            gsReg(4, (unsigned EE_LONG)tx | ((unsigned EE_LONG)ty << 16) |
                         ((unsigned EE_LONG)0xFFFFFFFF << 32));
        }
    }
    gsReg(0x47, 0x5100D);
    gsRegEnd();
}

void inWaterEffectInit(int alloc)
{
    int y;
    int x;

    if (alloc) {
        if (D_00136148) {
            iosFree(D_00136148);
        }
        D_00136148 = iosMallocAlign(rootPtn, 0x120C, 0x10);
    }
    for (y = 0; y < GRID_ROWS + 1; y++) {
        for (x = 0; x < GRID_COLS + 1; x++) {
            VERTEX(x, y).phaseS = 2.0f * (iosGetRandom() * 3.1415926f);
            VERTEX(x, y).phaseT = 2.0f * (iosGetRandom() * 3.1415926f);
            VERTEX(x, y).speedS = (2.0f * iosGetRandom() - 1.0f) * D_0013612C * 0.5f + D_00136128;
            VERTEX(x, y).speedT = (2.0f * iosGetRandom() - 1.0f) * D_0013612C * 0.5f + D_00136128;
            VERTEX(x, y).amplitude = iosGetRandom() * D_00136134 + D_00136130;
        }
    }
}

void refractionEnd(void)
{
    iosDlPushLayer(0x13);
    if (*(int *)getFogUnderWater() != 0)
        func_00021320();
    gsRegBegin();
    gsReg(0x42, 0x44);
    gsReg(0x47, 0x5078D);
    gsRegEnd();
    iosSetRootDC();
    iosDlPopLayer();
}

void waterRefractionEnd(void)
{
    iosDlPushLayer(9);
    gsRegBegin();
    gsReg(0x49, 0);
    gsReg(0x42, 0x44);
    gsReg(0x47, 0x5078D);
    gsRegEnd();
    iosSetRootDC();
    iosDlPopLayer();
}

void *getIsInWater(void)
{
    return &D_00136124;
}

void *getRefractBlurSpeed(void)
{
    return &D_00136128;
}

void *getRefractBlurSpeedRand(void)
{
    return &D_0013612C;
}

void *getRefractBlurLevel(void)
{
    return &D_00136130;
}

void *getRefractBlurLevelRand(void)
{
    return &D_00136134;
}

void *getRefractLengthRatio(void)
{
    return &D_00136138;
}

void *getRefractBlendRatio(void)
{
    return &D_STR_0013613C;
}

void *getRefractBrightness(void)
{
    return &D_00136140;
}
