#ifndef GAMECORE_KNIGHT_BOSS_SCRIPT_H
#define GAMECORE_KNIGHT_BOSS_SCRIPT_H

typedef struct {
    char p0[8];
    int id;
} GameObj;

void SCRKnightBossPartsDelete(void *character);
void SCRFuncKnightSetStand(void *actor);
void SCRFuncKnightSetWalk(void *actor);
void SCRFuncKnightSetShakeStop(void *actor);
int SCRConditionKnightGetStandKeyFlag(void *actor);

#endif /* GAMECORE_KNIGHT_BOSS_SCRIPT_H */
