#ifndef MANAGER_LAYOUTOBJ_H
#define MANAGER_LAYOUTOBJ_H

#include "common.h"
#include "manager/layoutobj_disp.h"

/* MANAGER layout object management (src/xff/MANAGER/layoutobj.c). A field named xNN is at offset 0xNN and its meaning
 * is unknown. The model (LayoutModel) and sort/display (GeoDisp) blocks are the ones in layoutobj_disp.h, whose
 * LayoutClass is a partial view of the LayoutObjClass here. */

typedef union {
    s128 q;
    float f[4];
} LayoutVec;

typedef struct {
    s128 m[4];
} LayoutMatrix;

typedef struct {
    void *next, *prev, *data;
} LayoutLink;

typedef struct {
    char pad0[0x20];
    int data; /* 0x20 */
} LayoutModelRes;

typedef struct {
    char pad0[8];
    LayoutModelRes *res;
} LayoutClothDef;

typedef struct {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    char pad14[0x18];
    float radius; /* 0x2C */
} LayoutCollisionData;

typedef struct {
    char pad0[0x20];
    LayoutCollisionData *data;
} LayoutCollisionRes;

typedef struct {
    char pad0[8];
    LayoutCollisionRes *res;
    char padC[2];
    char xE; /* collision work is waited for */
} LayoutCollisionDef;

/* A layout object's definition. */
typedef struct {
    char *name; /* 0x00 */
    int nodeCount;
    LayoutModelRes *model;
    LayoutClothDef *cloth;
    LayoutModelRes *shadow;
    LayoutCollisionDef *collision;
    int x18;
    int x1C;
    int x20;
    void *parent; /* geometry pointer */
    s128 *pos;
    s128 *offset;
    s128 *quat;
    s128 *scale;
    int x38;
    int modelFlags;
    int x40;
    int x44;
    int x48;
    int x4C;
    float x50;
    void *releaseArg; /* 0x54 */
    void (*init)(void *);
    int x5C;
    void (*draw)(void *, void *); /* 0x60 */
    void (*predraw)(void *, void *, int);
    void (*update)(void *);
    void (*light)(void *);
    int x70;
    void (*release)(void *); /* 0x74 */
    int x78;
} LayoutDef;

/* Movement state of a layout object's cloth. */
typedef struct {
    s128 x0;
    s128 x10;
    s128 x20;
    s128 x30;
    s128 x40;
    int x50;
    char pad54[0xC];
    LayoutVec relativeWind; /* 0x60: wind minus the object's own movement */
    LayoutVec wind;
    float x80;              /* length of relativeWind */
    float x84;              /* length of wind minus the class's velocity */
    int x88;
    char x8C; /* moved along with the parent */
    char x8D;
    char x8E;
} LayoutDynamics;

typedef struct {
    int x0;
    int x4;
    int x8;
    float xC;
} LayoutSwitch;

typedef struct LayoutObjClass {
    s128 pos;
    s128 x10;
    s128 x20;
    float vel[4];
    s128 x40;
    s128 x50;
    s128 rootQuat; /* rotation relative to the parent */
    s128 localPos; /* position relative to the parent */
    s128 x80;
    LayoutVec scale; /* f[3] is the largest element */
    LayoutVec inverseScale;
    s128 prevInverseScale;
    char geometryPointer[0x40]; /* 0xC0 */
    LayoutLink parentLink;      /* 0x100 */
    LayoutLink childLink;       /* 0x10C */
    LayoutLink subLink;         /* 0x118 */
    int hasParent;              /* 0x124 */
    char pad128[8];
    char *name;                 /* 0x130 */
    LayoutVec *worldPos;        /* 0x134 */
    s128 *pastPos;
    s128 *quat;                 /* 0x13C */
    GeoDisp *geo;               /* 0x140 */
    LayoutModel *model;         /* 0x144 */
    int collisionWorkSize;
    void (*debugReset)(void *); /* 0x14C */
    char x150;
    char deleted;
    char pad152[2];
    s128 *nodeQuats;            /* 0x154 */
    LayoutMatrix *matrices;     /* 0x158 */
    LayoutMatrix *nodes;        /* 0x15C */
    LayoutMatrix *nodes2;       /* 0x160 */
    LayoutMatrix *inverses;     /* 0x164 */
    LayoutMatrix *prevNodes;    /* 0x168 */
    LayoutMatrix *x16C;
    LayoutMatrix *x170;
    int collisionWork;          /* 0x174: negative while a task creates it */
    int clothWork;              /* 0x178 */
    void *collisionGroup;       /* 0x17C */
    int hasCloth;               /* 0x180 */
    LayoutCollisionRes *collision; /* 0x184 */
    int x188;
    int x18C;
    void (*release)(void *);    /* 0x190 */
    unsigned char *source;      /* 0x194: object whose matrices are shared, or 0 */
    unsigned char *lightParent; /* 0x198 */
    LayoutDynamics *dynamics;   /* 0x19C */
    int x1A0;
    void *releaseArg;           /* 0x1A4 */
    LayoutSwitch *switches;     /* 0x1A8 */
    int x1AC;
    char pad1B0[4];
    short nodeCount;            /* 0x1B4 */
    char x1B6;
    char x1B7;
    signed char accessSwitch;   /* 0x1B8 */
    char pad1B9;
    signed char flushed;        /* 0x1BA */
    signed char collisionEnable;
    u8 matrixFlags;             /* 0x1BC */
} LayoutObjClass;

void SetLayoutClassScaleElem(LayoutObjClass *layout, LayoutVec *scale, int inverse);

void UpdateLayoutClassSimpleGeometry(LayoutObjClass *layout, float dt);
int UnparentLayoutObj(unsigned char *object, float *offset, float *local);
int InitAliasLayoutObj(unsigned char *object, LayoutDef *definition, unsigned char *parent);
int FlushLayoutObj(unsigned char *object);
void FlushLayoutObjImmediate(unsigned char *object);
void *GetLayoutObjChildWithName(unsigned char *object, char *name);
void SaveLayoutObjGroupAllGeo(void);
int SetLayoutObjAccessSwitch(unsigned char *object, int enabled);
unsigned char *CreateLayoutObj(void *heap, int extra, LayoutDef *definition);
unsigned char *CreateLayoutObjVU0Secure(void *heap, int extra, LayoutDef *definition);
int GetLayoutObjNum(void *l);
int GetLayoutDispObjNum(void *l);
LayoutObjClass *GetLayoutClass(unsigned char *object);
void SetLayoutUserClipFunc(unsigned char *object, int (*check)(void *));
int InitLayoutObj(unsigned char *object, LayoutDef *definition);
unsigned char *CreateAliasLayoutObj(void *heap, int extra, LayoutDef *definition, unsigned char *parent);
int GetLayoutObjWorkSize(LayoutDef *definition);
int FlushCollisionWork(unsigned char *object);
void SetLayoutObjSubDispFunc(unsigned char *object, void (*predraw)(void *, void *, int), int arg);
int ParentLayoutObj(unsigned char *object, char *geometry);
void ForceUnparentLayoutObj(unsigned char *object);
void ForceDeleteLayoutObjChildLink(unsigned char *object);
int ForceParentLayoutObj(unsigned char *object, char *geometry);
void AddLayoutObjSubLink(unsigned char *object, unsigned char *subLink);
void ForceUnparentLayoutObjChildLink(unsigned char *object);
void SetLayoutClassRootQuaternion(LayoutObjClass *layout, LayoutVec *quat);
int UpdateLayoutClassParentGeometry(LayoutObjClass *layout, float *offset, float *local);
void *GetLayoutClassObjectName(LayoutObjClass *layout);
void UpdateLayoutClassPastSimpleGeometry(LayoutObjClass *layout);
int UpdateLayoutClassParentSimpleGeometry(LayoutObjClass *layout);
void UpdateLayoutClassGeometry(LayoutObjClass *layout);
void UpdateLayoutClassPastGeometry(LayoutObjClass *layout);
LayoutObjClass *SetLayoutObjAccessSwitchThisObjOnly(unsigned char *object, int enabled);
void GetLayoutClassWindGeometry(LayoutObjClass *layout, float *vel);
int CheckLayoutObjChainExist(unsigned char *object);
void SetLayoutObjDebugResetFunc(unsigned char *object, void (*func)(void *));
void CallLayoutObjDebugResetFunc(unsigned char *object);
int GetLayoutClassCollisionBoundaryInfo(LayoutVec *out, LayoutObjClass *layout);
void SetLayoutObjCollisionEnableFlag(unsigned char *object, int flag);
int GetLayoutObjCollisionEnableFlag(unsigned char *object);
void SetLayoutClassCollisionWorkAdr(LayoutObjClass *layout, int work);
void ChangeLayoutObjCollisionResourceAttribute(unsigned char *object, int a, int b, int c, int d, int e, int f);
int SaveLayoutObjGeo(unsigned char *object);
void GetLayoutRootMatrix(void *dst, LayoutObjClass *layout);
int GetLayoutParentObj(LayoutObjClass *layout);
int getSeqNo(void);
int GetAliasLayoutObjWorkSize(LayoutDef *definition);
void UpdateAliasLayoutObjClothGeometry(unsigned char *object);

#endif
