#ifndef GAMECORE_BOSS_AI_WORK_H
#define GAMECORE_BOSS_AI_WORK_H

#include "port.h"
#include "common.h"
#include "script_ctrl_work.h"

/* What GetSCRCharaAIWorkPtr returns for a boss: the shared part, then the boss's own fields. */
#define BOSS_AI_WORK_HEAD \
    int boss; /* 0x0: from SCRCharaInitBossWork */ \
    char pad4[0xC]; \
    SCRDataCtrlWork script /* 0x10 */

typedef struct {
    BOSS_AI_WORK_HEAD;
    int rockCount; /* 0x41B0: rocks falling now */
    float rockTimer; /* 0x41B4 */
    int rockTimerOn; /* 0x41B8 */
    int rockDrop; /* 0x41BC: the slope may drop rocks */
} KirinWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    int armorHead; /* 0x41B0: LWS objects */
    int armorNeck1; /* 0x41B4 */
    int armorNeck2; /* 0x41B8 */
    int armorBack; /* 0x41BC */
    int armorShoulderL; /* 0x41C0 */
    int armorShoulderR; /* 0x41C4 */
    int playerParent; /* 0x41C8: object the player's collision is parented to */
    char pad41CC[4];
} CerberusWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    float *missileRange; /* 0x41B0: near and far distance, then the wait at each */
    float missileTimer; /* 0x41B4 */
    float burstWait; /* 0x41B8: until the next shot of a burst */
    int bursting; /* 0x41BC */
    int shotCount; /* 0x41C0: in this burst */
    int shotKind; /* 0x41C4: 2 aimed, 3 aimed off by aimHeight */
    float aimHeight; /* 0x41C8 */
    char pad41CC[4];
} BuddhaWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    int armor[4]; /* 0x41B0: LWS objects */
    int armorStage; /* 0x41C0: 0 intact, 2 gone */
    char pad41C4[0xC];
} LeoWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    int flags; /* 0x41B0: 1 stand, 2 walk, 4 shake stopped */
    float walkTimer; /* 0x41B4 */
    float shakeTimer; /* 0x41B8 */
    char pad41BC[4];
} KnightWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    int x41B0;
    int x41B4;
    int x41B8;
    char pad41BC[4];
    float x41C0[4];
    int rotateMode; /* 0x41D0: 0 to 2, 1 is straight */
    float playerDist; /* 0x41D4 */
    float lastPlayerDist; /* 0x41D8 */
    char pad41DC[4];
} BirdWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    char pad41B0[0x30];
    int breakingWalls; /* 0x41E0: Canossa walls breaking now */
    char pad41E4[0xC];
} MinotaurBWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    char pad41B0[0x30];
    int weapon; /* 0x41E0: LWS object in the hand */
    int fallingWeapon; /* 0x41E4: LWS object for the dropped weapon */
    int attackCount; /* 0x41E8 */
    int addFlag; /* 0x41EC */
    int wallTarget; /* 0x41F0: a wall point is the temporary target */
    int playerInCorridor; /* 0x41F4 */
    int wallChanged; /* 0x41F8: the kind of the target wall changed */
    int wallKind; /* 0x41FC: 1 plain, 2 with a special attribute */
    int dropWeapon; /* 0x4200: asks the main loop to drop the weapon */
    char pad4204[0xC];
} MinotaurCWork;

typedef struct {
    BOSS_AI_WORK_HEAD;
    char pad41B0[0x18D0];
    float wallPos[4]; /* 0x5A80 */
    float wallDir[4]; /* 0x5A90 */
    int wallState; /* 0x5AA0: 0 none, 1 in range, 2 too close, 3 no hit */
    int playerDamage; /* 0x5AA4 */
    EE_LONG wayAttr; /* 0x5AA8: attribute of the way volume the boss is in */
    char pad5AB0[0x10];
} NargaWork;

#endif /* GAMECORE_BOSS_AI_WORK_H */
