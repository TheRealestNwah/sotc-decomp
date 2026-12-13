#ifndef MOTION_IK_H
#define MOTION_IK_H

#include "common.h"

typedef float FVEC[4] __attribute__((aligned(16)));

typedef struct IkWork IkWork;

typedef struct {
    IkWork *work;
    int state;
    int mode;
    int reset;
    char spring[0x10];
    float speed;
    char pad24[0xC];
    FVEC goal;
    FVEC cur;
    FVEC targetRot;
    union {
        float speed;
        int bits;
    } yaw;
    char pad64[0xC];
    FVEC last;
    int done[3];
} IkInterest;

typedef struct {
    FVEC q;
    FVEC ofs;
    FVEC pos;
    FVEC axisZ;
    FVEC axisY;
    float ratio_max;
    float yaw_max;
    float yaw_min;
    float yaw_thr;
    float pitch_max;
    float blend_max;
    char pad68[8];
} IkTemp;

void get_temp_parameter_motion_ik_base(IkTemp *out, IkInterest *ik);

#endif /* MOTION_IK_H */
