#ifndef MANAGER_NECK_TURN_H
#define MANAGER_NECK_TURN_H

#include "motion_ik.h"

typedef struct {
    float unk00;
    float max;
    float min;
    float unk0C;
    float unk10;
    float unk14;
} IkParam;

typedef struct {
    float pad0;
    float min;
    float max;
    float start;
    float v[5];
    float range;
} NeckLimit;

typedef union {
    s128 q;
    float f[4];
} NeckVector;

typedef struct {
    int moving;
    char pad04[0xC];
    NeckVector speed;
    NeckVector cur;
    int active;
    int ending;
} NeckState;

void doit_motion_ik_interest(IkInterest *ik, void *a1, void *a2, float dt);
void constructor_motion_ik_interest(IkInterest *ik);
void begin_motion_ik_interest(IkInterest *ik);
void request_end_motion_ik_interest(IkInterest *ik);
int is_doing_motion_ik_interest(IkInterest *ik);
void constructor_neck_turn(NeckState *neck);
void begin_neck_turn(NeckState *neck);
void request_end_neck_turn(NeckState *neck);
int is_doit_neck_turn_need(NeckState *neck);
void doit_neck_turn(NeckState *neck, s128 *a, s128 *b, unsigned int *reference, float dt);

#endif /* MANAGER_NECK_TURN_H */
