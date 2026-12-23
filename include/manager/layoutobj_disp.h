#ifndef MANAGER_LAYOUTOBJ_DISP_H
#define MANAGER_LAYOUTOBJ_DISP_H

#include "port.h"
#include "common.h"

/* MANAGER layout object display (src/xff/MANAGER/layoutobj_disp.c). Names of fields and types are descriptive; a field
 * named xNN is at offset 0xNN and its meaning is unknown. */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) DispVec;

typedef DispVec DispMatrix[4];

/* What one frame's drawing of a model needs; a model has two and draws from one while the other is filled. */
typedef struct {
    char pad0[0x10];
    float lightDir[4][4];
    float lightColor[4][4];
    char pad90[0x44];
    float specular;
    float specularDir;
    char padDC[0x28];
    DispMatrix *nodes; /* camera space */
    char pad108[8];
} ModelBuffer;

typedef struct {
    char pad0[0x2C];
    float x2C;
    char pad30[0xC];
    int fixedSize;
} ModelScaleInfo;

typedef struct {
    char pad0[8];
    ModelScaleInfo *scaleInfo;
    char padC[0xC];
    int skinned; /* bit 0 */
    char pad1C[4];
    float center[3]; /* bounding sphere */
    float radius;
} ModelShape;

typedef struct {
    char pad0[0x20];
    ModelShape *shape;
} ModelData;

/* The part of the model flags that InitLayoutObjMatrix flips, as bit-fields. */
typedef struct {
    unsigned short pad0 : 9;
    unsigned short side : 1;
    unsigned EE_LONG rest : 54;
} ModelSide;

typedef struct {
    ModelData *data;
    char pad4[8];
    ModelBuffer *cur;
    ModelBuffer buffer[2];
    float x230;
    float x234;
    float x238;
    char pad23C[8];
    float x244;
    char pad248[8];
    union {
        float f;
        struct {
            EE_LONG pad : 40;
            EE_LONG clip : 3;
        } b;
    } radius;
    char pad258[8];
    union {
        u64 bits;
        ModelSide b;
    } flags;
    char pad268[0x18];
    char *shadow;
    char pad284[4];
    float x288;
    float x28C;
} LayoutModel;

/* Display data of an object: sort key, light and callbacks. */
typedef struct {
    char pad0[4];
    float sortKey;
    char pad8[8];
    union {
        s128 q;
        float f[4];
    } sphere; /* bounding sphere: center and radius */
    float dist;
    float x24;
    float x28;
    char pad2C[4];
    float clip;
    float alpha;
    char pad38[8];
    float lightDir[4][4];
    float lightColor[4][4];
    u64 flags;
    char padC8[8];
    void (*draw)(void *, void *);
    void (*predraw)(void *, void *, int);
    void (*update)(void *);
    int (*check)(void *);
    void (*light)(void *);
    int arg;
    char padE8[4];
    int xEC;
} GeoDisp;

typedef struct {
    char pad0[0x40];
    DispVec pos;
    char pad50[0x30];
    DispVec rot;
    DispVec scale;
    char padA0[0x20];
    char geometryPointer[0x64];
    int hasParent;
    char pad128[8];
    int x130;
    DispVec *worldPos;
    char pad138[4];
    DispVec *quat;
    GeoDisp *geo;
    LayoutModel *model;
    char pad148[0x10];
    void *matrix;
    DispMatrix *nodes;
    DispMatrix *nodes2;
    char pad164[4];
    DispMatrix *prevNodes;
    void *view;
    char pad170[8];
    int cloth;
    char pad17C[4];
    int hasCloth;
    char pad184[0x10];
    void *source; /* object whose matrices are shared, or 0 */
    void *lightParent; /* object whose light is shared, or 0 */
    char pad19C[0x18];
    short nodeCount;
    char upd;
    char updPos;
    char dispUpd;
} LayoutClass;

/* One strip of screen drawn again behind a moving segment between two nodes. */
typedef struct {
    float radius;
    float unk4;
    short node;
    float position[3];
    float radius2;
    float unk1C;
    short node2;
    float position2[3];
    float amount;
} Trail;

void ClipLayoutObjModel(void *obj);
void CalcLightLayoutObj(void *obj);
void DispDispObjGroupModel(void *camera);
void SetVIF1MarkCallbackFunc(void);
void SetCameraResetSw(int on);
void InitLayoutObjMatrix(void *camera);
void DispLayoutObjModel(void *camera, void *obj);
void initSortDisplayObj(void);
void deleteSortLayoutObj(void);
int GetResetCameraFlagForDisplay(void);
void *getSubObjDispSw(void);
void *getMotionBlurSw(void);
void *motionBlurTestType(void);
void SetLayoutDisplayFlag(int on);
float GetAmbientBrightnessOfLayoutObject(void *obj);

#endif
