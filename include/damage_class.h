#ifndef DAMAGE_CLASS_H
#define DAMAGE_CLASS_H

/* What GetDamageClass returns, as GAMECORE code sees it. MANAGER damage_letter.h has it in full. */

/* What a damage letter carries */
typedef struct {
    char pad0[0x20];
    int turn; /* 0x20: 0x21 to 0x27 turn the player to or away from the hit */
    char pad24[0x4];
    int effect; /* 0x28: dld reference to the effect played on the receiver */
} DamageDef;

typedef struct {
    int state; /* 0x0: 1 hit by a damage letter, 2 direct damage, 3 attacked */
    char pad4[0xC];
    char hit[0x40]; /* 0x10: geometry pointer to where */
    DamageDef *def; /* 0x50 */
    int lockPriority; /* 0x54: negative when it can be damaged */
    float lockTime; /* 0x58: seconds left */
    float directDamage; /* 0x5C: the height of a fall */
    int directPower; /* 0x60: weapon used, -3 for a fall */
    float damage; /* 0x64: added this frame */
    float lastDamage; /* 0x68 */
} DamageClass;

#endif /* DAMAGE_CLASS_H */
