#ifndef CAMERA_CLASS_H
#define CAMERA_CLASS_H

/* What iosgluGetCameraContext returns: a camera's position and matrices. MANAGER camera_context.c fills it in. */

typedef float CameraMatrix[4][4] __attribute__((aligned(16)));

typedef struct {
    int width;
    int height;
    float aspect;
    float dist;
    char pad10[0x24 - 0x10];
    float zmin;
    float zmax;
    float nearz;
    float farz;
    char pad34[0x40 - 0x34];
    CameraMatrix m40; /* 0x40 */
    CameraMatrix m80;
    CameraMatrix mC0;
    CameraMatrix m100;
    int pos __attribute__((mode(TI))); /* 0x140 */
    int dir __attribute__((mode(TI))); /* 0x150: the way it looks */
    int up __attribute__((mode(TI)));
    int oldPos __attribute__((mode(TI)));
    int oldDir __attribute__((mode(TI)));
    int oldUp __attribute__((mode(TI)));
    CameraMatrix view; /* 0x1A0: world to camera */
    CameraMatrix clip; /* 0x1E0 */
    CameraMatrix scissor0;
    CameraMatrix scissor1;
    CameraMatrix clip128;
    char pad2E0[0x360 - 0x2E0];
    CameraMatrix clip256;
    char pad3A0[0x420 - 0x3A0];
    CameraMatrix fovignore; /* 0x420 */
    CameraMatrix screen; /* 0x460: camera to screen */
    CameraMatrix screenClip; /* 0x4A0 */
    CameraMatrix screenClip128;
    CameraMatrix screenClip256;
    CameraMatrix screenFov;
    CameraMatrix clipView; /* 0x5A0: world to clip space */
    CameraMatrix scissorView; /* 0x5E0 */
    CameraMatrix m620;
    CameraMatrix screenClipView; /* 0x660: world to screen */
} CameraContext;

#endif /* CAMERA_CLASS_H */
