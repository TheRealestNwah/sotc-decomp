#ifndef MANAGER_CAMERA_BLUR_H
#define MANAGER_CAMERA_BLUR_H

#include "port.h"
#include "common.h"

/* A screen rectangle in 1/16 pixels, or an RGBA colour. */
typedef struct {
    s32 x, y, w, h;
} __attribute__((aligned(16))) BlurRect;

typedef union {
    s128 q;
    f32 f[4];
    s32 i[4];
} BlurVec;

typedef struct {
    EE_LONG d[0x6A0 / 8];
} BlurCamera;

void screenBlur(int layer, int w, int h, int count, int dx, int dy, int alpha, float angle,
                float zoom);
float GetBlurRadius(void *camera, float z, float x);
void cameraBlur(int force, float speed);
void skipBlur(int skip);
void setFadeColor(int color);
void setFadeLayer(int layer);
void cameraBlurClearIntensityArray(void);
void *getCameraBlurSw(void);
void *getBlurAlsoChara(void);
void *getBlurWorkSize(void);
void *getNBlurPlanes(void);
void *getBlurIntensity(void);
void *getBlurZBase(void);
void *getBlurMinThreshold(void);
void *getBlurMaxThreshold(void);
void *getBlurShutterSpeed(void);
void *getBlurXYZRatio(void);
void *getBlurCamMoveThreshold(void);
float getBankAngle(char *camera, float *v);

#endif /* MANAGER_CAMERA_BLUR_H */
