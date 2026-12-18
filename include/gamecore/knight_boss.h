#ifndef GAMECORE_KNIGHT_BOSS_H
#define GAMECORE_KNIGHT_BOSS_H

typedef struct {
    char p0[8];
    int id;
}
GameObj;

typedef struct {
    float x, y, z, w;
} Vec;

typedef struct { char pad[0x180]; float dt; } GcGlobal;

void nico_KnightBossStart(void);
int SCRFuncKnightParentMoveControlScriptKey(void *chara, float waitTime, float moveTime, float stopTime);
void SCRKnightBossPartsBroken(void *character);

#endif /* GAMECORE_KNIGHT_BOSS_H */
