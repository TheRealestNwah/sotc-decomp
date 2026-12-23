#ifndef GAMECORE_YAMORI_SCRIPT_H
#define GAMECORE_YAMORI_SCRIPT_H

#include "common.h"

/* GAMECORE Yamori B boss script functions (src/xff/GAMECORE/yamori_script.c). */

/* The yamori's AI work. xNNN fields are not understood yet. */
typedef struct YamoriAIWork {
    char pad000[0x41B0];
    float x41B0;
    float x41B4;
    float x41B8;
    float x41BC;
    char pad41C0[0x4];
    int x41C4;
    char pad41C8[0x4];
    int x41CC;
    int x41D0;
    int x41D4;
    int x41D8;
    int x41DC;
    int x41E0;
    float x41E4;
    float x41E8;
    char pad41EC[0x4];
    char x41F0[0x10];
} YamoriAIWork;

void nico_yamori2Start(void);
void SCRFuncYamoriBSendFallKey(int obj);
void SCRFuncYamoriBProgramRotForWindAttack(void *obj, int b, int c, int d, int e, int f, unsigned int *mot, float deg, float g, float off);
void SCRFuncYamoriAdjustment(void *obj, float f, int a1, int a2, int a3, int t0, int t1, unsigned int *h);
void SCRYamori2BeginStand(void *character);
void SCRYamoriBReadyToBreeze(void *character);
void SCRYamoriBReadyToBreeze2(void *character);
void SCRFuncYamoriBDamageCheckInit(void *actor);
void SCRFuncYamoriBDamageCheckMain(void *obj, float limit);
int SCRConditionYamoriBDamageCheckFrontR(void *actor);
int SCRConditionYamoriBDamageCheckBackR(void *actor);
int SCRConditionYamoriBDamageCheckFrontL(void *actor);
int SCRConditionYamoriBDamageCheckBackL(void *actor);
void SCRFuncYamoriBSendKLeftStandUpLey(int obj, int a1, int a2, int a3, int a4, int a5, int a6, int a7, unsigned int *ref);
void SCRFuncYamoriBSetCalcPosOffset(void *actor, float fparg0);
void SCRFuncYamoriBSetAttainPointForAttack(void *actor, int a1, int point);
int SCRFuncYamoriBSetAttainPointForWindAttack(void *obj, float f);
int SCRConditionYamoriBChangeAttainPointForAttack(void *actor, int a1, int point);
void SCRFuncYamoriBSetBreathVolume(void *actor, int a, int b, int c, int d, int e, int volume);
void SCRFuncYamoriBGounrdAttackMain(void *a);
void SCRFuncYamoriBSetRandomRadius(void *actor, float fparg0, float fparg1);
void SCRFuncYamoriBSetRandomRadius2(void *actor, float first, float second);
void SCRFuncYamoriBUnsetRandom(void *actor);
void SCRFuncYamoriBSetAttackPosAndGazePosInit(void *actor);
void SCRFuncYamoriBSetAttackPosAndGazePosMain(void *obj, int a1, int a2, float f22, float f20, float f21, int u1, int u2, int u3, int u4, int u5, unsigned int *key);
void SCRFuncYamoriBSetBellyDamageParam(void *actor, float fparg0);
void SCRFuncYamoriBSetBellyDamageInitWork(void *actor);
int SCRConditionYamoriBLessBellyDamageProgress(void *actor, float fparg0);
int SCRConditionYamoriBBellyDamageCheck(void *actor, int damage);
void SCRFuncYamoriBSetAttainPos(void *obj, int b, int ev);
void SCRFuncYamoriBSetAttainPosForGroundAttack(void *obj);
void SCRFuncYamoriBAimInit(void *obj, float a, float dist);
void nico_yamoriArmRightTexEnd(void);
void nico_yamoriArmRightTexStart(void);
void nico_yamoriArmLeftTexEnd(void);
void nico_yamoriArmLeftTexStart(void);
void nico_yamoriLegRightTexEnd(void);
void nico_yamoriLegRightTexStart(void);
void nico_yamoriLegLeftTexEnd(void);
void nico_yamoriLegLeftTexStart(void);
void nico_yamoriAllTexEnd(void);
void nico_yamoriAllTexStart(void);

#endif /* GAMECORE_YAMORI_SCRIPT_H */
