#ifndef MANAGER_OBJECTMANAGER_H
#define MANAGER_OBJECTMANAGER_H

#include "common.h"
#include "manager/layoutobj.h"

/* MANAGER object manager (src/xff/MANAGER/objectmanager.c): creates the stage's objects from their
 * definitions in the resource modules, and loads and unloads those modules. A field named xNN is at
 * offset 0xNN and its meaning is unknown. */

/* A reference into another resource module: the offset back to the module's address (18 bits) and
 * the index of the element (12 bits). */
typedef u32 DldRef;

typedef struct {
    char pad0[0xC];
    s32 size; /* of one element */
} DldType;

typedef struct {
    char pad0[8];
    DldType *type;
    s32 count;
    void *data;
} DldModule;

/* What a reference to a loaded module's own object leads to. */
typedef struct {
    char pad0[8];
    void *data;
} DldResource;

typedef void *ObjGroup;

typedef struct {
    ObjGroup x0;
    ObjGroup group[16];
} ObjGroupSet;

typedef struct {
    ObjGroup modules;
    ObjGroup models;
    ObjGroup definitions;
    ObjGroup layouts;
    ObjGroup displayLayouts;
    ObjGroup ambientLights;
    ObjGroup chained;      /* 0x18: layout objects with a cloth chain */
    ObjGroupSet interest;  /* 0x1C */
    ObjGroupSet collision; /* 0x60 */
} ObjectManagerGroups;

/* Indices of the loaded sizes in B_001498C0. */
enum {
    SIZE_MOTION,
    SIZE_COLLISION_CLUSTER,
    SIZE_COLLISION_BOSS,
    SIZE_COLLISION,
    SIZE_COLLISION_STAGE,
    SIZE_MODEL,
    SIZE_SHADOW,
    SIZE_TEXTURE,
    SIZE_SEAMLESS,
    SIZE_SHEET,
    SIZE_XFF,
    SIZE_GAME_OBJECT,
    SIZE_COUNT
};

/* A module object made from a loaded file. */
typedef struct {
    void *model;
    char pad4[0x18];
    void *mem; /* 0x1C */
    void *work;
    char pad24[8];
    u32 flags; /* 0x2C */
} ModuleObj;

/* Where and how a new object is placed. */
typedef struct {
    s128 *pos;
    s128 *offset;
    s128 *quat;
    s128 *scale;
    s32 x10;
    s32 x14;
    f32 x18;
    s32 x1C;
    void *parent; /* 0x20: geometry pointer */
    void *releaseArg;
    void (*release)(void *);
    s32 x2C;
    s32 x30;
    s32 modelFlags;
} LayoutInfo;

typedef struct {
    char *name;
    DldRef model;
    DldRef cloth;
    DldRef shadow;
    DldRef collision;
    DldRef interest;
} LayoutResource;

typedef struct {
    char *name;
    s32 x4;
    DldRef model;
    DldRef cloth;
    DldRef shadow;
    DldRef collision;
    void *draw; /* 0x18 */
    s32 x1C;
    s32 x20;
    s32 x24;
    s32 x28;
    DldRef interest;
    s32 x30;
} ScriptLayoutResource;

/* What an alias or script layout object takes from its definition. */
typedef struct {
    char *name;
    s32 nodeCount;
    void *cloth;
    void *collision;
    DldRef *interest;
    s32 x14;
    s32 x18;
    s32 x1C;
    void *x20;
    void *draw;
} AliasSource;

typedef struct {
    LayoutDef layout;
    struct {
        s32 x7C;
        s32 x80;
        s32 x84;
        s32 x88;
        s32 x8C;
        s32 x90;
        s32 x94;
        s32 x98;
        s32 x9C;
        void *xA0;
    } alias;
} AliasParam;

/* An element of an animation definition segment. */
typedef struct {
    char *name;
    DldRef resource;
    char pad8[0x64];
    void *obj; /* 0x6C */
    s32 x70;
} AnimDefElement;

typedef struct {
    char pad0[4];
    DldRef skeleton;
    u16 skeletonId;
    char padA[0x12];
    DldRef x1C;
    u16 x20;
    char pad22[0x12];
} FinalRef;

/* An entry of a script LWS orient definition; obj is its definition object. */
typedef struct {
    char pad0[0x28];
    void *obj;
} LwsOrientEntry;

typedef struct {
    char *name;
    DldRef resource;
    DldRef script;
    s32 xC;
    DldRef entries;
    s32 x14;
} LwsOrientElement;

typedef struct {
    char pad0[0xC];
    s32 count;
    void *elements;
} Segment;

ModuleObj *loadCdNmoFile(void *file, s32 unused, s32 size);
ModuleObj *loadCdNsoFile(void *file, s32 unused, s32 size);
ModuleObj *loadCdNtoFile(void *file, s32 unused, s32 size);
ModuleObj *loadCdColResFile(void *file, s32 unused, s32 size);
void *initAnimDefSegOneElement(AnimDefElement *element);
void setLayoutClassInitParam(LayoutDef *out, char *name, s32 a2, LayoutResource *def,
                             LayoutInfo *info);
u8 *initLayoutObj(char *name, void *heap, LayoutResource *def, LayoutInfo *info);
u8 *initLayoutObjVU0Secure(char *name, void *heap, LayoutResource *def, LayoutInfo *info);
ObjGroup *GetLayoutObjGroup(void);
ObjGroup *GetLayoutDispObjGroup(void);
void InitObjectManagerResourceInfo(ObjectManagerGroups *groups);
void *initSkelObjResource(DldRef *ref);
void *initDispObjResource(DldRef *ref);
void *initShadowObjResource(DldRef *ref);
void *initColObjResource(DldRef *ref);
void *initAnimationObjResource(DldRef *ref);
void *initClothObjResource(DldRef *ref);
s32 GetSkeletonFocusNode(DldRef *ref);
s32 GetSkeletonFocusNodeDirect(void *skeleton);
LayoutResource *SearchLayoutObjDefByName(DldRef *ref, const char *name);
ScriptLayoutResource *SearchScriptLayoutObjDefByName(DldRef *ref, const char *name);
LwsOrientElement *SearchLwsOrientObjDefByName(DldRef *ref, const char *name);
void InitBinarySize(void);
void createBinaryMemoryInfoWindow(void);
void AddObjectManagerCollisionWorkSizeBoss(s32 size);
void AddObjectManagerCollisionWorkSizeStage(s32 size);
void AddObjectManagerSheetWorkSize(s32 size);
void AddObjectManagerGameObjectSize(s32 size);
void AddObjectManagerSeamlessWorkSize(s32 size);
void *getObjInitMessageDebugSw(void);
ObjGroup *GetAmbientLightObjGroup(void);
ObjGroup *GetModelObjGroup(void);
void skelSegInit(Segment *segment);
void skelSegDel(void);
void debugCreateAnimObjSegmentDisp(void);
void debugDeleteAnimObjSegmentDisp(void);
void debugCreateAnimObjSegmentDefDisp(void);
void debugDeleteAnimObjSegmentDefDisp(void);
ModuleObj *loadCdMotionFile(void *file, s32 unused, s32 size);
void unloadCdMotionFile(void *file, s32 unused, ModuleObj *obj);
void garbageNmoCallBack(ModuleObj *obj, void *info);
void unloadCdNmoFile(void *file, s32 unused, ModuleObj *obj);
void garbageNsoCallBack(ModuleObj *obj, void *info);
void unloadCdNsoFile(void *file, s32 unused, ModuleObj *obj);
void garbageNtoCallBack(ModuleObj *obj, void *info);
void unloadCdNtoFile(void *file, s32 unused, ModuleObj *obj);
ModuleObj *loadCdWinTexFile(void *file, s32 unused, s32 size);
void unloadCdWinTexFile(void *file, s32 unused, ModuleObj *obj);
void *loadCdNfbFile(void *file, s32 unused, s32 size);
void unloadCdNfbFile(void *file, s32 unused, void *buffer);
ModuleObj *loadCdXffFile(void *file, s32 unused, s32 size);
void unloadCdXffFile(void *file, s32 unused, ModuleObj *obj);
void garbageColResCallBack(ModuleObj *obj, void *info);
void unloadCdColResFile(void *file, s32 unused, ModuleObj *obj);
void initAnimDefSeg(Segment *segment);
void deleteAnimDefSeg(Segment *segment);
void initLwsOriDefSeg(Segment *segment);
void deleteLwsOriDefSeg(Segment *segment);
void EntryInterestGroup(ObjGroupSet *groups, void *object, DldRef *ref);
void deleteAmbientLightObj(void);
void *getMemoryInfoMode(void);
void *getMemoryInfoLightSw(void);
void objectmanager_mallocerrorfunc(void);

#endif /* MANAGER_OBJECTMANAGER_H */
