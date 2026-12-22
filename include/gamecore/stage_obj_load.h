#ifndef GAMECORE_STAGE_OBJ_LOAD_H
#define GAMECORE_STAGE_OBJ_LOAD_H

#include "common.h"

/* GAMECORE stage object loading and the stage reload task (src/xff/GAMECORE/stage_obj_load.c). */

typedef struct {
    char pad0[0x88];
    long tcount;
    char pad90[0x180 - 0x90];
    float delta;
    float time;
    char pad188[0x270 - 0x188];
    char x270[4];
    char x274[4];
    char x278[4];
    char x27C[4];
    char x280[4];
    char x284[4];
    int x288[8];
    int x2A8[0x11];
    int x2EC[4];
    char x2FC[4];
    char x300[0xC];
    int stage;
} GcGlobal;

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

typedef struct {
    int enable;
    unsigned int name;
    int unk8;
    unsigned int parent;
    unsigned int node;
    int unk14;
    float pos[3];
    float rot[3];
    float scale[3];
    unsigned int res;
    float unk40;
    int unk44;
    int obj;
} LayoutRec;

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
