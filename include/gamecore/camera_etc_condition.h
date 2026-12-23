#ifndef GAMECORE_CAMERA_ETC_CONDITION_H
#define GAMECORE_CAMERA_ETC_CONDITION_H

#include "camera_work.h"

typedef int s128 __attribute__((mode(TI)));

typedef union {
    s128 q;
    float f[4];
} VecQ;

typedef struct {
    int inWater;
    int hit;
    int pad8;
    int ground;
    int boss;
    int pad14[3];
    s128 pos;
    int f30;
    float time;
} EtcCond;

typedef struct {
    int a;
    int b;
    int c;
    int d;
    int e;
} CameraEtcFlags;

typedef struct {
    char pad[0x50];
} __attribute__((aligned(16))) WaterHit;

void doit_camera_etc_condition(EtcCond *st, GameCamera *cam, void *coll, float dt);
void constructor_camera_etc_condition(EtcCond *st);
int is_pass_camera_etc_condition(unsigned int cond, CameraEtcFlags *f);
void set_post_boss_dead_playable_flag_camera_etc_condition(void *object, int flag);

#endif /* GAMECORE_CAMERA_ETC_CONDITION_H */
