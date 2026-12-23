#ifndef GAMECORE_PLAYER_WORK_H
#define GAMECORE_PLAYER_WORK_H

#include "common.h"

/* The player's AI work, which GetSCRCharaAIWorkPtr returns for the player object. Padding is unnamed, not always
 * unused; the char arrays belong to other parts of the player code. */
typedef struct {
    char pad0[0x10];
    s128 arrowPos; /* 0x10: the last arrow shot */
    int arrowInfo; /* 0x20 */
    char pad24[0xC];
    s128 aimPos; /* 0x30 */
    s128 lastAimPos; /* 0x40 */
    unsigned char aiming; /* 0x50 */
    unsigned char lastAiming; /* 0x51 */
    char pad52[0xE];
    void *arrow; /* 0x60: animation objects held while aiming */
    void *bow; /* 0x64 */
    int arrowState; /* 0x68 */
    int bowState; /* 0x6C */
    int weapon; /* 0x70 */
    unsigned char arrowOwned; /* 0x74 */
    unsigned char bowOwned; /* 0x75 */
    char pad76[0x2];
    void *weaponObj; /* 0x78 */
    int nextWeapon; /* 0x7C: chosen while the weapon-change motion plays */
    int weaponIconMax; /* 0x80 */
    float torchTime; /* 0x84 */
    float torchElapsed; /* 0x88 */
    void *torchAnim; /* 0x8C */
    int torchState; /* 0x90 */
    unsigned char torchLit; /* 0x94 */
    unsigned char torchOwned; /* 0x95 */
    char pad96[0xA];
    char hit[0x40]; /* 0xA0: geometry pointer to what the weapon hit */
    int sendDamage; /* 0xE0 */
    char padE4[0xC];
    char deathBlow[0x40]; /* 0xF0: geometry pointer to the hit that kills the boss */
    int gripHold; /* 0x130 */
    int gameOver; /* 0x134 */
    float gripDamage; /* 0x138: pending, negative */
    float hpWait; /* 0x13C: time since the last health loss */
    float gripWait; /* 0x140: time until grip recovers */
    char pad144[0x4];
    void *foundItem; /* 0x148 */
    void *heldItem; /* 0x14C */
    void *torchObj; /* 0x150 */
    char pad154[0x10];
    float avoidTime; /* 0x164 */
    char pad168[0x4];
    int underwater; /* 0x16C */
    int keepHitAttr; /* 0x170: hitAttr was set this frame */
    char pad174[0x4];
    long hitAttr; /* 0x178 */
    int damageTurned; /* 0x180 */
    float *param; /* 0x184: settings from the edit data */
    int lockFlyWeapon; /* 0x188 */
    char pad18C[0x4];
    char sightOn[0x2E0]; /* 0x190 */
    char aimSpring[0x1C]; /* 0x470 */
    float aimRatio; /* 0x48C: value of aimSpring */
    s128 nodeQuat; /* 0x490 */
    s128 nodePos; /* 0x4A0 */
    int attentionHead; /* 0x4B0 */
    char pad4B4[0xC];
    char headInterest[0x90]; /* 0x4C0 */
    char chestInterest[0x90]; /* 0x550 */
    char expression[0x730]; /* 0x5E0 */
    char expressionChange[0x7C]; /* 0xD10 */
    int accumulateAttack; /* 0xD8C */
    void *pickUp; /* 0xD90: weapon lying near the player */
    char padD94[0x4];
    int riding; /* 0xD98 */
    unsigned char horseCalled; /* 0xD9C */
    unsigned char horseAutoControlled; /* 0xD9D */
    char padD9E[0x2];
    char directTurn[0x20]; /* 0xDA0 */
    char colCont[0x10]; /* 0xDC0 */
    char colCont2[0x30]; /* 0xDD0 */
    char moveHistory[0xCC0]; /* 0xE00 */
    char hangPoint[0xF0]; /* 0x1AC0 */
    char dangerCliff[0xB0]; /* 0x1BB0 */
    void *parachute; /* 0x1C60 */
    char pad1C64[0x4];
    char slipEffect[0x10]; /* 0x1C68 */
    int lastHasParent; /* 0x1C78 */
    char pad1C7C[0x4];
    long lastParentAttr; /* 0x1C80 */
    char pad1C88[0x8];
} PlayerWork; /* 0x1C90 bytes */

#endif /* GAMECORE_PLAYER_WORK_H */
