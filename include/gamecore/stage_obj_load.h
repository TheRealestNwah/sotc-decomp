#ifndef GAMECORE_STAGE_OBJ_LOAD_H
#define GAMECORE_STAGE_OBJ_LOAD_H

#include "common.h"
#include "stage_layout.h"

typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; int count; char *data; } DldTable;

typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) Vec;

typedef struct {
    int unk0;
    Vec *pos;
    void *rot;
    Vec *scale;
    int unk10;
    char *res;
    float unk18;
    int unk1C;
    void *geo;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
} LoadReq;

typedef struct { int pad; int x4; } ScriptDef;
typedef struct { int unk0; void *data; int area; } EventArg;
typedef struct { unsigned int a : 15, own : 1, b : 16; } AnimFlags;

typedef struct {
    char pad0[0x124];
    int alias;
    char pad128[0x6C];
    int cloth;
} LayoutClass;

void jumphokoraGetDemoInfo(int *stage, int *cont);
void *loadObj(unsigned int *h, char **pos, void *group, void *group2, int flag, void *name);
int checkReadyPlayerCollision(void);
int commonDataLoad(int *out);
void st_reloadtask(void);
int gcCheckStageLoadFinish(void);
void st_collisionalias(void);
void unloadObj(void *object);
void getStageLayoutGeometryPointer(void *g, void *obj, unsigned int *node);

#endif /* GAMECORE_STAGE_OBJ_LOAD_H */
