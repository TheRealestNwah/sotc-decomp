#ifndef GAMECORE_CERBERUS_SCRIPT_H
#define GAMECORE_CERBERUS_SCRIPT_H

#include "port.h"
#include "common.h"

/* GAMECORE Cerberus boss scripts (src/xff/GAMECORE/cerberus_script.c). */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec4;

typedef union {
    struct { float x, y, z, w; } v;
    s128 q;
} Vec;

typedef struct { char pad[0x40]; Vec at; } Hit;

void nico_cerberusRStart(void);
int SCRConditionSendDamageToCollisionObject2(void *obj, int a1, int a2, int a3, float angle, float side, float far, EE_LONG mask, EE_LONG match);
int SCRConditionSendDamageToCollisionObject3(void *obj, int a1, int a2, int a3, float angle, float side, float far, EE_LONG mask, EE_LONG match, int t2, int table);
void nico_leoBodyExpression(void *obj);
void SCRCerberusEventLineCut(void *actor, int line);
void SCRCerberusArmorBroken(void *a);
void SCRCerberusPollFalldown(void *character);
int SCRConditionSendDamageToCollisionObject(void *obj, int u1, int u2, int u3, EE_LONG mask, EE_LONG match, float angle);
void SCRFuncCerberusSetPlayerParentObj(void *obj);

#endif /* GAMECORE_CERBERUS_SCRIPT_H */
