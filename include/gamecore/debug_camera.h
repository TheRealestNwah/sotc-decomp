#ifndef GAMECORE_DEBUG_CAMERA_H
#define GAMECORE_DEBUG_CAMERA_H

typedef float Vec4[4] __attribute__((aligned(16)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

typedef union { u_long128 q; float f[4]; } VecU;

void doit_debug_camera(int arg);
void DebugGetCameraWithManual(VecU *pos, VecU *out, VecU *src, float *yaw, float *pitch);

#endif /* GAMECORE_DEBUG_CAMERA_H */
