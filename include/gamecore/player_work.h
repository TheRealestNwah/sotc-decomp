#ifndef GAMECORE_PLAYER_WORK_H
#define GAMECORE_PLAYER_WORK_H

#include "port.h"
#include "common.h"

/* The player's settings in the edit data. */
typedef struct {
    float gripUseRate; /* 0x0: grip lost per unit of use */
    float gripGainRate; /* 0x4 */
    float gripWaitTime; /* 0x8: before grip recovers */
    float breathlessHpRatio; /* 0xC: out of breath at or below it */
    float underwaterGripUse; /* 0x10 */
    float surfaceGripGain; /* 0x14 */
    float heapPower; /* 0x18: time to full power, by the kind of motion */
    float heapPower2; /* 0x1C */
    float jumpPower; /* 0x20 */
    float headAbove; /* 0x24: points above and below the head tested for water */
    float headBelow; /* 0x28 */
    float hurtFall; /* 0x2C: fall height that starts to hurt */
    float deadlyFall; /* 0x30: fall height that kills */
    float diveProbeDepth; /* 0x34: how far down water is searched for in a fall */
    float diveHeight; /* 0x38: fall to the water that becomes a dive */
    float knockBack; /* 0x3C: by damage */
    float pushBack; /* 0x40 */
    float faintShakeRate; /* 0x44: faint time taken off for one shake */
    float faintTime; /* 0x48 */
    float horseMiddleDist; /* 0x4C */
    float horseNearDist; /* 0x50 */
    float boundDamageLevel; /* 0x54 */
    float hpGainRate; /* 0x58 */
    float hpWaitTime; /* 0x5C: before health recovers */
    float hpUseRate; /* 0x60 */
    char pad64[0xC];
    float torchFadeTime; /* 0x70: before the torch goes out */
    float pickUpRange; /* 0x74 */
    float sightBossSpring[2]; /* 0x78: springs of the aim (NicoSightOn), as set_parameter_nico_sight_on takes them */
    float sightYawRange; /* 0x80: both sides together */
    float sightOffsetYaw[6]; /* 0x84 */
    float sightBaseYaw[6]; /* 0x9C */
    float sightPitchRange; /* 0xB4 */
    float sightOffsetPitch[6]; /* 0xB8 */
    float sightBasePitch[6]; /* 0xD0 */
} PlayerParam;

/* What the player holds: the arrow and bow (or harpoon) animation objects, and the weapon. */
typedef struct {
    void *arrow; /* 0x0 */
    void *bow; /* 0x4 */
    int arrowDone; /* 0x8: the animation ended, nothing to delete */
    int bowDone; /* 0xC */
    int weapon; /* 0x10 */
    unsigned char arrowOwned; /* 0x14: delete it even when done */
    unsigned char bowOwned; /* 0x15 */
    char pad16[0x2];
    void *weaponObj; /* 0x18 */
} HeldWeapons;

typedef struct {
    float limit; /* 0x0: burning time */
    float time; /* 0x4: burnt so far, 0 not burning */
    void *anim; /* 0x8 */
    int animDone; /* 0xC */
    unsigned char lit; /* 0x10 */
    unsigned char out; /* 0x11: going out */
} Torch;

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
    HeldWeapons held; /* 0x60 */
    int nextWeapon; /* 0x7C: chosen while the weapon-change motion plays */
    int weaponIconMax; /* 0x80 */
    Torch torch; /* 0x84 */
    char pad98[0x8];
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
    int faintShakes; /* 0x154 */
    float faintElapsed; /* 0x158 */
    float faintLastX; /* 0x15C: stick */
    float faintLastY; /* 0x160 */
    float avoidTime; /* 0x164 */
    char pad168[0x4];
    int underwater; /* 0x16C */
    int keepHitAttr; /* 0x170: hitAttr was set this frame */
    char pad174[0x4];
    EE_LONG hitAttr; /* 0x178 */
    int damageTurned; /* 0x180 */
    PlayerParam *param; /* 0x184: settings from the edit data */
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
    EE_LONG lastParentAttr; /* 0x1C80 */
    char pad1C88[0x8];
} PlayerWork; /* 0x1C90 bytes */

#endif /* GAMECORE_PLAYER_WORK_H */
