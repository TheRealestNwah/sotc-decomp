#ifndef GAMECORE_OPFLOW_H
#define GAMECORE_OPFLOW_H

#include "port.h"

typedef union {
    struct {
        float x, y, z, w;
    };
    EE_LONG l[2];
} Vec;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    signed char area;
    char pad[0x13];
    float ppos[3];
    float prot;
    float hpos[3];
    float hrot;
    float kpos[3];
    float krot;
} SavePoint;

void st_opflow(void (*arg0)(void), int *result);
void opflowOp1End(void);
void opflowOp2Start(void);
void opflowOp2End(int arg0);
int opflowChkTitleDemoStart(void);
void opflowTitleDmoeEnd(void);
void opflowSetDemoFrame(float fparg0);
int opflowChkAbort(void);
int opflowChkLoadStart(void);
int opflowCompareOptionData(void);

#endif /* GAMECORE_OPFLOW_H */
