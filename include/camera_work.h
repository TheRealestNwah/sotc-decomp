#ifndef CAMERA_WORK_H
#define CAMERA_WORK_H

/* The state the game camera's parts share. A field named xNNN is at offset 0xNNN and its meaning is unknown. */

typedef union {
    int q __attribute__((mode(TI)));
    float f[4];
} CamQuad;

/* Where the camera is and what it looks at. */
typedef struct {
    CamQuad pos;
    CamQuad lookAt;
    CamQuad dir; /* 0x20: unit vector from pos to lookAt */
    float yaw; /* 0x30 */
    float pitch;
    float dist; /* 0x38 */
    char pad3C[0x4];
} CameraView;

/* The camera state inside a game camera (at 0x1370). xNNN fields are not understood yet. */
typedef struct CameraWork {
    char pad000[0x4];
    int x004;
    int x008;
    char stick[0x8]; /* 0xC */
    char x014[0x4C];
    CameraView cur; /* 0x60 */
    CameraView base; /* 0xA0 */
    CameraView next; /* 0xE0 */
    CameraView final; /* 0x120 */
    CameraView prev; /* 0x160 */
    float horizontalDist; /* 0x1A0 */
    char x1A4[0x24];
    char viewAngle[0x40]; /* 0x1C8 */
    char x208[0x20];
    int x228;
    float x22C;
    float x230;
    float yawSpeed; /* 0x234 */
    float pitchSpeed; /* 0x238 */
    char target[0x2E4]; /* 0x23C */
    char visibility[0x140]; /* 0x520 */
    char lostAngle[0x40]; /* 0x660 */
    char approach[0x90]; /* 0x6A0 */
    char defaultAngle[0x40]; /* 0x730 */
    float x770;
    float x774;
    char pad778[0x31C];
    float xA94;
    char padA98[0xC];
    float xAA4;
    char padAA8[0x478];
    char xF20[0x10];
    float xF30;
    float xF34;
    int xF38;
    int xF3C;
    char lookAtSpring[0x80]; /* 0xF40 */
    char baseLookAt[0x50]; /* 0xFC0 */
    CamQuad x1010;
    float targetDist; /* 0x1020 */
    char pad1024[0xC];
    char targetOffset[0x80]; /* 0x1030 */
    char x10B0[0x140];
    char distToLookAt[0x80]; /* 0x11F0 */
    char placeStatus[0x1D0]; /* 0x1270 */
    char colPlane[0x60]; /* 0x1440 */
    char followRot[0x210]; /* 0x14A0 */
    char viewCut[0x9C]; /* 0x16B0 */
    char obstacleAvoid[0x14]; /* 0x174C */
    char finalUpdate[0x50]; /* 0x1760 */
    int x17B0;
    char pad17B4[0x4];
    int x17B8;
    int x17BC;
    char pad17C0[0x40];
    char finder0[0x14]; /* 0x1800 */
    char finder1[0x14]; /* 0x1814 */
    float x1828;
    int x182C;
    int x1830;
    int x1834;
    int x1838;
    char pad183C[0x4];
    char warp[0x80]; /* 0x1840 */
    int x18C0;
    int x18C4;
    int x18C8;
    char pad18CC[0x4];
} CameraWork;

/* A game camera. xNNN fields are not understood yet. */
typedef struct GameCamera {
    int x000;
    int x004;
    char pad008[0x8];
    char etcCondition[0x40]; /* 0x10 */
    char paramManager[0x1310]; /* 0x50 */
    int mode; /* 0x1360 */
    int lastMode; /* 0x1364 */
    char pad1368[0x8];
    CameraWork work; /* 0x1370 */
    int x2C40;
    char x2C44[0xDC];
    char x2D20[0xC0];
    char x2DE0[0xF0];
    char x2ED0[0x120];
    char x2FF0[0x120];
    int x3110;
    int x3114;
    void *x3118;
    char pad311C[0x4];
    char x3120[0x150];
    char x3270[0x270];
    char x34E0[0x270];
    char pauseRise[0x10]; /* 0x3750 */
} GameCamera;

#endif /* CAMERA_WORK_H */
