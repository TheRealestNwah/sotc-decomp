#ifndef GAMECORE_STAGEBOUNDARY_H
#define GAMECORE_STAGEBOUNDARY_H

#include "port.h"

typedef struct {
    EE_LONG a[4];
    int id;
    int pad;
    EE_LONG b[3];
} StageContext;

typedef void (*BoundaryCB)(StageContext *, StageContext *);

typedef struct {
    int kind;
    float near;
    float far;
    float density;
    float min;
    float max;
    int r;
    int g;
    int b;
    int a;
} FogInit;

/* Light and fog of a part of the world. */
typedef struct {
    char pad0[0x20];
    float fogNear; /* 0x20 */
    float fogFar;
    float fogDensity;
    float fogMin;
    unsigned char fogR; /* 0x30 */
    unsigned char fogG;
    unsigned char fogB;
    unsigned char fogA;
    char pad34[0x68];
} WorldLayout;

typedef struct {
    char pad0[0x10];
    WorldLayout *layouts;
} SheetSegHeader;

void st_stageboundary(void);
void PauseStageBoundaryManager(int pause);
void *CreateStageBoundaryManager(int arg);

#endif /* GAMECORE_STAGEBOUNDARY_H */
