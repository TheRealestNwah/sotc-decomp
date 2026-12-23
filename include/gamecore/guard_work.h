#ifndef GAMECORE_GUARD_WORK_H
#define GAMECORE_GUARD_WORK_H

/* AI work of the shaman's guards, which GetSCRCharaAIWorkPtr returns for them. */
#define GUARD_WORK_HEAD \
    char pad0[0x10]; \
    char path[0x3C60]; /* 0x10: user path work */ \
    char human[0x40] /* 0x3C70: human control work */

/* Guard A */
typedef struct {
    GUARD_WORK_HEAD;
} GuardWork;

/* Guards B and D, on either side of the shaman */
typedef struct {
    GUARD_WORK_HEAD;
    float yaw; /* 0x3CB0: where it stands, seen from the shaman */
    int damageFront; /* 0x3CB4: script controls when hit */
    int damageBack; /* 0x3CB8 */
    char pad3CBC[4];
} GuardSideWork;

/* Guards C and E, who run for the sword */
typedef struct {
    GUARD_WORK_HEAD;
    int damageFront; /* 0x3CB0 */
    int damageBack; /* 0x3CB4 */
    int pickedUp; /* 0x3CB8 */
    char pad3CBC[4];
} GuardSwordWork;

#endif /* GAMECORE_GUARD_WORK_H */
