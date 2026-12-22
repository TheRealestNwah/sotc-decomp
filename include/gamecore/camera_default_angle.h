#ifndef GAMECORE_CAMERA_DEFAULT_ANGLE_H
#define GAMECORE_CAMERA_DEFAULT_ANGLE_H

#include "common.h"

/* GAMECORE camera default angle (src/xff/GAMECORE/camera_default_angle.c). Names of fields and types are descriptive. */

typedef union {
    s128 q;
    float f[4];
} CameraVec;

/* The mode's camera parameters: a padded view of what the default angle and the distance use. */
typedef struct {
    char pad0[4];
    int x4;
    int x8;
    char padC[0x80];
    int dirMode; /* see get_base_default_direction */
    int dirObj;
    char pad94[4];
    int dirNode;
    int dirObj2;
    char padA0[4];
    int dirNode2;
    int flatPitch;
    float pitchMin; /* degrees, as the other angles here */
    float pitchMax;
    int keepInterp;
    float yawRate;
    float yawMax;
    float pitchRate;
    float pitchSpeedMax;
    float yawOffset;
    float pitchOffset;
    int avoidHidden;
    char padD4[0x6C];
    int leaveDist; /* 2: the distance is left alone */
    float springA;
    float springC;
    float springB;
} CameraParam;

/* A camera placement: position, look-at point, direction to the camera, and the same as angles and distance. */
typedef struct {
    CameraVec pos;
    CameraVec target;
    CameraVec dir;
    float yaw;
    float pitch;
    float dist;
    float x3C;
} CameraPosture;

/* The start of the target visibility work. */
typedef struct {
    CameraVec pos;
    char pad10[0x24];
    char status[0x7C];
    int state;
    char padB4[0x8C];
} CameraVisibility;

/* A padded view of the camera. */
typedef struct {
    CameraParam *param;
    char pad4[0x10];
    float hiddenTime; /* seconds the target may stay hidden */
    char pad18[0x18];
    float dist;
    char pad34[0x2C];
    CameraPosture now;
    CameraPosture base;
    char padE0[0x15C];
    char targetObj[0x2E4];
    CameraVisibility vis;
    char lostAngle[0x40];
    char approach[0x90];
    char defaultAngle[0x808];
    int yawInterp;
    int pitchInterp;
    char padF40[0x330];
    char placeStatus[0x150];
    char place2[0x80];
    char place[0x31C];
    float avoidRatio;
    char pad1760[0xD8];
    int warp;
} Camera;

/* A padded view of the camera manager. */
typedef struct {
    char pad0[0x50];
    char param[0x1310];
    int x1360;
    int x1364;
    char pad1368[0x18DC];
    CameraParam *cur; /* the current mode's parameters */
} CameraManagerView;

/* Interpolated angle: the value sits 0xC into its control. */
typedef struct {
    char pad0[0xC];
    float value;
} AimAngle;

typedef struct {
    char status[0x10];
    AimAngle yawAim;
    AimAngle pitchAim;
    float yaw;
    float pitch;
    float fromYaw;
    float fromPitch;
    float outYaw;
    float outPitch;
    char pad48[8];
    CameraVec dir;
    char ratio[0x20];
    int x80;
    char pad84[0xC];
    char slope[0x2C0];
    float wantYaw;
    float wantPitch;
    AimAngle wantYawAim;
    AimAngle wantPitchAim;
    int visible;
    char visibleStatus[0x14];
    char visibleAngle[0x3F0];
    int baseFlag; /* what get_base_default_direction reports back */
    char pad784[0xC];
    CameraVec baseQuat;
    CameraVec basePos;
    int baseFlag2;
    char pad7B4[0xC];
    CameraVec base4;
    CameraVec base5;
    CameraVec checkPos; /* where the camera would be at the wanted angles */
} CameraDefaultAngle;

void constructor_camera_default_angle(CameraDefaultAngle *c);
void doit_camera_default_angle(CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr, char *coll, float dt);
int get_base_default_direction(CameraVec *out, int *flag, void *a2, void *a3, int *flag2, void *a5, void *a6,
                               CameraParam *param, Camera *cam);
int get_cur_attr_camera_default_angle(CameraDefaultAngle *c);
int is_safety_camera_default_angle(CameraDefaultAngle *c);
int is_must_reach_normal_default_angle(Camera *cam, CameraManagerView *mgr);

#endif /* GAMECORE_CAMERA_DEFAULT_ANGLE_H */
