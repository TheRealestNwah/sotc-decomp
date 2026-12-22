#ifndef GAMECORE_ATTACK_WORK_H
#define GAMECORE_ATTACK_WORK_H

#include "common.h"

typedef struct {
    char *list;
    char *active;
    int shifts;
    float elapsed;
    float motionTime;
    float cooldown;
} AttackWork;

typedef struct {
    char pad[0x190];
    float dt;
} AttackGlobals;

typedef void (*AttackMotionCallback)(void *actor, void *a1, void *a2, char *entry);

void updateAttackWork(void *obj, void *arg);
void updateAttackWork2(void *obj, void *arg);
void createAttackWork(void *actor);
void resetAttackWork(void *obj);
void setAttackHeadDataFormNewMode(void *actor);
void setAttackHeadDataFormNowMode(void *actor);

#endif /* GAMECORE_ATTACK_WORK_H */
