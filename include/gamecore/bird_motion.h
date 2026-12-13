#ifndef GAMECORE_BIRD_MOTION_H
#define GAMECORE_BIRD_MOTION_H

#include "common.h"

typedef struct {
    char pad0[0x41B0];
    void *lws;
    char pad41B4[0x20];
    f32 distance;
    f32 previousDistance;
} BirdMotionWork;

typedef struct {
    char pad0[0x134];
    char *position;
} BirdLayout;

void SCRBirdStartBreath(void *character);
void SCRBirdStopBreath(void *character);
void SCRBirdStartFlap(void *character);
void SCRFuncBirdSetAttainNearPosForPathData(void *obj, int ev0, int ev1);
int SCRConditionBirdPassingEachOther(void *actor);
int SCRConditionBirdBeginningApproaching(void *actor);
void SCRFuncBirdSetAttainFarPosForPathData(void *obj, int ev0, int ev1);

#endif /* GAMECORE_BIRD_MOTION_H */
