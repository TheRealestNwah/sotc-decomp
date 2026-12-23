#ifndef MANAGER_CAMERA_CONTEXT_H
#define MANAGER_CAMERA_CONTEXT_H

#include "camera_class.h"

typedef struct { float x, y, z, w; } __attribute__((aligned(8))) Vec4;
typedef float Mtx[4][4];
typedef int s128 __attribute__((mode(TI)));
typedef CameraMatrix AMtx;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    char pad0[0x10];
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    float f24;
    float f28;
    float f2C;
    float f30;
    char pad34[0x40 - 0x34];
    Mtx m40;
    Mtx m80;
    Mtx mC0;
    Mtx m100;
} VS;
typedef CameraContext CamCtx;
typedef struct {
    char pad0[8];
    float far;
    float near;
    float vs10;
    float vs14;
    float vs18;
} ViewScreen;
typedef struct {
    int width;
    int height;
    float aspect;
    int pad0C;
    float dist;
    int pad14[2];
    float unk1C;
    float unk20;
    float unk24;
    float far;
    float near;
    float unk30;
} ViewContext;
typedef union {
    unsigned short h[2];
    int i;
} DCSize;
typedef struct {
    char pad[0x168];
    DCSize size;
} DC;

void toggleDebPcWinWindow(void);
void update_camera_context(CamCtx *c, void *cam);
float GetScreenRadius(char *camera, Vector position, float radius);
void SetVSMatrix(ViewScreen *vs);
void SetDefaultViewContext(ViewContext *v, int width, int height);
void SetViewContext(void *arg0, int arg1, int arg2, float fparg0, float fparg1, float fparg2, float fparg3, float fparg4);
void *create_camera_context(void);
void release_camera_context(void *p);
void constructor_camera_context(ViewContext *v);
float GetScreenRadiusParticle(void *camera, float z, float x);
void init_camera_context_manager(void);
void push_camera_context(void *m);
void pop_camera_context(void);

#endif /* MANAGER_CAMERA_CONTEXT_H */
