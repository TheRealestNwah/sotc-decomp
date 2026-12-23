/* The graphics frame: setup, per-frame start and finish, and the full-screen effects' switches. */
#include "port.h"
#include "manager/bg_end.h"
#include "manager/camera_blur.h"
#include "manager/refraction.h"
#include "manager/vram.h"

typedef struct {
    void *image;
    void *clut;
    void *effect;
    int r;
    int g;
    int b;
    float near;
    float far;
    int mode;
    float time;
} GraphEnv;

/* A display list the start of each layer jumps to; one for each work buffer. */
typedef struct {
    char pad0[0x90];
    EE_LONG fog;
    char pad98[0x18];
} LayerContext;

extern GraphEnv genv;
extern char FBOfs[];
extern int D_00135830; /* feedback blur */
extern int D_00135834; /* brightness */
extern int D_00135838; /* full-screen effects are on */
extern int D_0013583C; /* set up */
extern LayerContext D_00135850[];
extern unsigned char D_001356D0[];
extern float D_001359B0; /* the frame's time step */
extern int D_001359B4;   /* the frame buffer has to be set up again */
extern int D_001359B8;   /* full-screen effects are locked */

extern int getFrameBufferSizeTBP(void);
extern int iosDlGetLayerNum(void);
extern int iosDlGetWorkBufId(void);
extern void iosDlChainTailCurrent(void *);
extern void iosDlPushLayer(int);
extern int iosDlPopLayer(void);
extern void iosSetRootDC(void);
extern void iosSetScreenEnv(void);
extern void texInit(int);
extern void texReset(int, float);
extern void modelInit(int);
extern void kInit(void);
extern void windowInit(void);
extern void windowReInit(void);
extern void windowSetMouseStatus(void);
extern void lineObjectInit(void);
extern void shadowInit(void);
extern void shadowReInit(void);
extern void shadowReset(void);
extern void shadowDraw(void);
extern void zFogInit(void);
extern void zFog(void);
extern int *getFogMode(void);
extern void glReset(void);
extern void resetMicroCodeManager(void);
extern void effectReset(void);
extern void effectSet(void);
extern void bgBegin(void);
extern void refractionBegin(float);
extern void reflectionBegin(float);
extern void reflectionEnd(void);
extern void waterRefractionEnd(void);
extern void depthOfField(void);
extern void bossDeathEffectBegin(float);
extern void bossDeathEffectEnd(void);
extern void solarFlare(void);
extern void feedbackBlur2(int, float, float);
extern void screenBrightness(int);
extern void drawFrontFog(void);

static inline void createBlocks(void)
{
    int frameSize;

    vramInit();
    frameSize = getFrameBufferSizeTBP();
    genv.image = vramCreateBlock("image", 0, frameSize, 0x3F3B - getFrameBufferSizeTBP());
    genv.clut = vramCreateBlock("clut", 1, 0x3F3B, 0x7D);
    genv.effect = vramCreateBlock("effect", 0, 0x3FC0, 0x40);
}

void setv3f(float x, float y, float z, float w)
{
}

void glResetWithLayerNo(int layer)
{
    iosDlPushLayer(layer);
    iosDlChainTailCurrent(D_001356D0);
    iosDlPopLayer();
}

void graphFrameFinish(void)
{
    if (D_0013583C != 0) {
        if (D_00135838 != 0 && D_001359B8 == 0) {
            bossDeathEffectEnd();
            solarFlare();
            reflectionEnd();
            refractionEnd();
            waterRefractionEnd();
            shadowDraw();
            bgEnd();
            if (*getFogMode() != 0)
                zFog();
            if (D_00135830 > 0)
                feedbackBlur2(D_00135830, 1.0f, 0.5f);
            else if (D_00135830 < 0)
                D_00135830 = -D_00135830;
            cameraBlur(1, D_001359B0);
            screenBrightness(D_00135834);
            drawFrontFog();
        }
        iosDlPushLayer(23);
        iosSetRootDC();
        iosDlPopLayer();
        iosDlPushLayer(20);
        iosSetRootDC();
        iosDlPopLayer();
    }
}

void graphFrameBufferReInitialize(void)
{
    if (D_001359B4 != 0) {
        iosSetScreenEnv();
        vramDeleteBlock(genv.image);
        vramDeleteBlock(genv.clut);
        vramDeleteBlock(genv.effect);
        vramEnd();
        createBlocks();
        shadowReInit();
        windowReInit();
        inWaterEffectInit(0);
        D_001359B4 = 0;
    }
}

void LockFullScreenEffect(void)
{
    D_001359B8 = 1;
}

void UnlockFullScreenEffect(void)
{
    D_001359B8 = 0;
}

void graphSetFogParam(int r, int g, int b, int mode, float near, float far)
{
    genv.mode = mode;
    genv.near = near;
    genv.far = far;
    genv.g = g;
    genv.b = b;
    genv.r = r;
    D_00135850[iosDlGetWorkBufId()].fog = r | ((EE_LONG)g << 8) | ((EE_LONG)b << 16);
}

void *getMBlur(void)
{
    return &D_00135830;
}

void setMBlur(int level)
{
    D_00135830 = level;
}

void *getBrightness(void)
{
    return &D_00135834;
}

void graphFrameBufferReInitializeRequest(void)
{
    D_001359B4 = 1;
}

void graphFrameInit(float delta)
{
    if (D_0013583C != 0) {
        int layer;
        effectReset();
        D_001359B0 = delta;
        genv.time += delta;
        texReset(1, delta);
        glReset();
        windowSetMouseStatus();
        resetMicroCodeManager();
        for (layer = 0; layer < iosDlGetLayerNum(); layer++) {
            iosDlPushLayer(layer);
            iosDlChainTailCurrent(&D_00135850[iosDlGetWorkBufId()]);
            iosDlPopLayer();
        }
    }
}

void graphFsEffectReset(void)
{
    float *f;
    if (D_0013583C == 0)
        return;
    effectSet();
    if (D_00135838 == 0)
        return;
    if (D_001359B8 != 0)
        return;
    f = &D_001359B0;
    bgBegin();
    shadowReset();
    waterRefractionBegin(*f);
    refractionBegin(*f);
    reflectionBegin(*f);
    depthOfField();
    bossDeathEffectBegin(*f);
    f = 0;
}

void graphInit(void)
{
    createBlocks();
    texInit(iosDlGetLayerNum());
    modelInit(iosDlGetLayerNum());
    kInit();
    windowInit();
    lineObjectInit();
    shadowInit();
    inWaterEffectInit(1);
    zFogInit();
    D_0013583C = 1;
}

void *getFullScreenEffect(void)
{
    return &D_00135838;
}

void *getFBOfsU(void)
{
    return FBOfs;
}

void *getFBOfsV(void)
{
    return FBOfs + 4;
}

void *getFBOfsX(void)
{
    return FBOfs + 8;
}

void *getFBOfsY(void)
{
    return FBOfs + 0xC;
}

void graphInitLayer(int layer)
{
    iosDlPushLayer(layer);
    iosDlChainTailCurrent(&D_00135850[iosDlGetWorkBufId()]);
    iosDlPopLayer();
}
