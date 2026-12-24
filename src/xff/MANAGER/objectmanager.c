/* Object manager: creates layout, character, light, sprite and LWS orient objects from their
 * definitions in the resource modules, and loads and unloads the modules themselves. */
#include "port.h"
#include "object_class.h"
#include "manager/objectmanager.h"

typedef struct Ptn Ptn;

typedef struct {
    u32 size;
    u32 x4;
    u32 next;
    u8 padC[3];
    s8 flags;
} MemBlock;

typedef struct {
    s32 pad0[2];
    u32 first;
} MemPartition;

#define BLOCK(w) ((MemBlock *)(((w) & 0xFFFFFF) << 2))

typedef struct {
    s32 optionCount;
    s32 nodeCount;
    struct SkelNode *nodes;
    char padC[0x14];
    s32 count2;
    struct SkelOption *options;
    char *names;
} Skeleton;

typedef struct SkelNode {
    char *name;
    char pad4[0x3C];
} SkelNode;

typedef struct SkelOption {
    s32 nameOffset;
    char pad4[0x3C];
} SkelOption;

typedef struct {
    char *name;
    s32 x4;
    s32 index;
} SkelRef;

typedef struct {
    char pad0[8];
    char *definition;
    char padC[0xC];
    DldRef refs[2];
    DldRef finalRef;
} SkeletonSegment;

typedef struct {
    void *def;
    LwsOrientEntry *entry;
    LwsOrientElement *element;
} OrientParam;

typedef struct {
    void *def;
    AnimDefElement *element;
} AnimationDefParam;

typedef struct {
    char pad0[0xC];
    ModuleObj *obj;
} MotionSheet;

typedef struct {
    float v[4];
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 v[4];
} GeoPointer;

/* Creation records. Their nesting gives the Original's order of the stores. */
typedef struct {
    LayoutDef p0;
    struct {
        void *w7C;
        int w80;
        void *w84, *w88;
        int w8C;
        void *w90;
        int w94, w98;
        float w9C, wA0, wA4, wA8, wAC, wB0, wB4, wB8, wBC, wC0, wC4, wC8, wCC, wD0;
        int wD4;
        void *wD8;
    } p1;
    struct {
        float wDC;
    } p2;
    struct {
        float wE0;
        void *wE4;
        int wE8, wEC, wF0;
        void *wF4, *wF8, *wFC, *w100, *w104, *w108, *w10C, *w110, *w114, *w118;
    } p3;
    struct {
        int w11C, w120, w124, w128, w12C, w130, w134;
        void *w138, *w13C;
        int w140;
        void *w144;
        int w148;
    } p4;
} CharParam;

typedef struct {
    int w0, w4;
    short w8, wA;
    DldRef wC;
    int w10;
    DldRef w14, w18, w1C, w20, w24[4];
    int w34, w38, w3C, w40;
    float w44;
    int w48, w4C, w50;
    float w54;
    int w58;
    float w5C, w60, w64, w68, w6C, w70, w74, w78, w7C, w80, w84, w88, w8C;
    float w90, w94, w98, w9C, wA0, wA4, wA8, wAC;
    float wB0, wB4, wB8, wBC, wC0, wC4, wC8, wCC;
    int wD0, wD4, wD8;
    DldRef wDC;
    int wE0;
    DldRef wE4, wE8;
    int wEC, wF0, wF4, wF8, wFC;
    int w100, w104, w108;
    DldRef w10C, w110, w114, w118;
    int w11C, w120;
    int w124;
    DldRef w128;
    char p12C[0x20];
    int w14C;
    char w150[0xC];
    int w15C;
} CharDef;

typedef struct {
    LayoutDef layout;
    struct {
        int w7C;
        int w80;
        int w84;
        int w88;
        int w8C;
        int w90;
        int w94;
        int w98;
        float w9C;
        float wA0;
        float wA4;
        float wA8;
        float wAC;
        float wB0;
        float wB4;
        float wB8;
        float wBC;
        float wC0;
        float wC4;
        float wC8;
        float wCC;
        float wD0;
        int wD4;
        int wD8;
        float wDC;
    } p1;
    struct {
        float wE0;
        int wE4;
        int wE8;
        int wEC;
        int wF0;
        int wF4;
        int wF8;
        int wFC;
        int w100;
        int w104;
        int w108;
        int w10C;
        int w110;
        int w114;
        int w118;
        int w11C;
        int w120;
        int w124;
        int w128;
        float w12C;
        int w130;
    } p2;
    struct {
        int w134;
        int w138;
        int w13C;
        int w140;
        int w144;
        int w148;
        int w14C;
        int w150;
        int w154;
    } p3;
} LwsOrientParam;

typedef struct {
    struct {
        struct {
            int w0;
            int w4;
            int w8;
            int wC;
            int w10;
            int w14;
            int w18;
            int w1C;
            int w20;
            int w24;
            int w28;
            int w2C;
            int w30;
            int w34;
            int w38;
            int w3C;
            int w40;
            int w44;
            int w48;
            int w4C;
        } a;
        struct {
            float w50;
            int w54;
            int w58;
            int w5C;
            int w60;
            int w64;
            int w68;
            int w6C;
            int w70;
            int w74;
            int w78;
        } b;
    } head;
    struct {
        int w7C;
        int w80;
        int w84;
        int w88;
        int w8C;
        int w90;
        int w94;
        int w98;
        int w9C;
        int wA0;
        int wA4;
        int wA8;
        int wAC;
        int wB0;
        int wB4;
        int wB8;
        int wBC;
    } tail;
} AnimationParam;

typedef struct {
    char *name;
    int one;
    char pad8[0x4C - 0x8];
    int b5;
    float b6;
    int b9;
    char pad58[0x7C - 0x58];
} LightBase;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef struct {
    LightBase base;
    int kind;
    V4 first;
    V4 second;
    float param0;
    float param1;
} LightDefinition;

typedef struct {
    int x0;
    int kind;
    float first[3];
    float second[3];
    float param0;
    float param1;
} LightArgs;

typedef struct {
    char pad0[0x14];
    int x14;
    float x18;
    char pad1C[8];
    int x24;
} LightSpec;

typedef struct {
    int unk0;
    int *ref;
    int def;
    float f0[5];
    int i0;
    float f1[4];
    int i1;
    int unk38;
    int unk3C;
    int a2;
    int unk44;
    int t0;
    int a3;
    int t1;
    int pad[3];
} ScriptSpriteParam;

typedef struct {
    int unk0;
    unsigned int ref;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    float f0[5];
    int i0;
    float f1[4];
    int i1;
} ScriptSpriteDesc;

typedef struct {
    int w0;
    int sym;
    int *lang;
    float f0, f1, f2, f3, f4, f5;
    int w24;
    int w28;
    int w2C;
    int w30;
    int w34;
    int w38;
    int w3C;
    int w40;
    int w44;
    int w48;
    int w4C;
} SpriteMenuDef;

typedef struct {
    int color;
    int unk4;
    int unk8;
} AmbientLightParam;

typedef struct {
    int unk0;
    DldRef def;
    int unk8;
    int unkC;
} AmbientLightDesc;

typedef struct {
    int name;
    int disp;
    int pad;
    int clip;
    int light;
    int flag;
} GeoDef;

extern DldModule *DldSysUndefSymbol;
extern Ptn rootPtn;
extern MemPartition *gbPtn;
extern int mallocStartAdrs;
extern int sheetFsLanguageCode;
extern float IdentityQuaternion[4];
extern float ZeroPoint[4];
extern ObjectManagerGroups *D_00136C10;
extern u8 D_00136C14[]; /* print a message for each object created */
extern int D_00136C88[];
extern int D_00136CC0[];
extern u8 D_00136CC4[];
extern int B_001498C0[]; /* loaded sizes, by SIZE_... */
extern int B_001498F0[]; /* sizes shown in the memory window */

extern int strcmp(const char *, const char *);
extern void *memset(void *, int, unsigned int);
extern void iosWaitMalloc(void);
extern void iosSignalMalloc(void);
extern void *iosMallocInGarbagePtn(int, int);
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosFree(void *);
extern void iosMallocSetExecGarbageCallback(void *, void *, void *);
extern void iosJumpRecoverPoint(const char *, ...);
extern void vschedSetNextFrameForceGarbage(void);
extern void sheetWait(void);
extern void sheetFileRead(void *, void *, int);
extern void *sheetFileGetDataAdrs(void *);
extern int sheetFileGetSize(void *);
extern ModuleObj *isysCreateModuleObjExisted(void *, int, Ptn *, int, int, int, Ptn *);
extern void *isysGetXffEntryPointPreRelocation(void *);
extern int isysResolveOneModuleObj(ModuleObj *);
extern void isysMoveModuleObj(ModuleObj *, void *);
extern void isysRequestDeleteObj(void *);
extern void isysInitGroup(ObjGroup *);
extern int isysAddGroupWithLinkParam(void *, ObjGroup *, int, int);
/* modelInitialize returns int; declaring it void changes the register for the next load. */
extern int modelInitialize(void *, void *, void *);
extern int modelGetWorkSize(void *);
extern void modelReInitialize(void *, void *);
extern int shadowGetWorkSize(void *);
extern void shadowModelInit(void *, void *, float);
extern void shadowModelReInit(void *);
extern int texGetWorkSize(void *);
extern void texInitialize(ModuleObj *, void *);
extern void texDelete(ModuleObj *);
extern void windowSetTex(ModuleObj *);
extern void kSetTex(void *);
extern int IsClusterCollision(void *);
extern void DispLayoutObjModel();
extern void ClipLayoutObjModel();
extern void CalcLightLayoutObj();
extern void disp_particle_geodisp(void);
extern void clip_particle_geodisp(void);
extern void calc_light_particle_geodisp(void);
extern ObjCharacter *GetCharacterClass(void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void *CreateAnimationDefObj(Ptn *, int, AnimationDefParam *);
extern void *CreateScriptLwsOrientDefObj(Ptn *, int, OrientParam *);
extern void *CreateScriptLayoutObj(void *, int, AliasParam *);
extern void *CreateAliasScriptLayoutObj(void *, int, AliasParam *, void *);
#ifdef TARGET_PC
/* Declared with a pointer here: a by-value declaration would copy the struct even
 * through the cast. */
extern void *CreateScriptCharObj(void *, int, void *);
#define CreateScriptCharObj(heap, extra, def) \
    ((void *(*)(int, int, void *))CreateScriptCharObj)((int)(heap), extra, &(def))
#else
extern void *CreateScriptCharObj(void *, int, CharParam);
#endif
#ifdef TARGET_PC
extern void *CreateScriptLwsOri(void *, int, void *);
#define CreateScriptLwsOri(heap, extra, def) \
    ((void *(*)(int, int, void *))CreateScriptLwsOri)((int)(heap), extra, &(def))
#else
extern void *CreateScriptLwsOri(void *, int, LwsOrientParam);
#endif
#ifdef TARGET_PC
extern void *CreateScriptAnimationObj(int, int, void *);
#define CreateScriptAnimationObj(heap, extra, def) \
    ((void *(*)(int, int, void *))CreateScriptAnimationObj)((int)(heap), extra, &(def))
#else
extern void *CreateScriptAnimationObj(int, int, AnimationParam);
#endif
#ifdef TARGET_PC
extern unsigned char *CreateLightObj(void *, int, void *);
#define CreateLightObj(heap, extra, def) CreateLightObj(heap, extra, &(def))
#else
extern PS2_VOID(unsigned char *) CreateLightObj(void *, int, LightDefinition);
#endif
#ifdef TARGET_PC
extern void *CreateScriptSpriteObj(void *, int, void *);
#define CreateScriptSpriteObj(heap, extra, def) \
    ((void *(*)(int, int, void *))CreateScriptSpriteObj)((int)(heap), extra, &(def))
#else
extern void *CreateScriptSpriteObj(void *, int, ScriptSpriteParam);
#endif
#ifdef TARGET_PC
extern void *CreateScriptSpriteMenuObj(void *, int, void *);
#define CreateScriptSpriteMenuObj(heap, extra, def) \
    ((void *(*)(int, int, void *))CreateScriptSpriteMenuObj)((int)(heap), extra, &(def))
#else
extern void *CreateScriptSpriteMenuObj(void *, int, SpriteMenuDef);
#endif
#ifdef TARGET_PC
extern void *CreateAmbientLightObj(void *, int, void *);
#define CreateAmbientLightObj(heap, extra, def) CreateAmbientLightObj(heap, extra, &(def))
#else
extern void *CreateAmbientLightObj(void *, int, AmbientLightParam);
#endif
extern char *CreateGeoDispObj(void *, int, GeoDef *);

static inline DldModule *dldModule(DldRef *ref)
{
    u32 offset = *ref & 0x3FFFF;

    return offset != 0 ? *(DldModule **)((char *)ref - offset) : 0;
}

static inline int dldCount(DldRef *ref)
{
    DldModule *module = dldModule(ref);

    return (module != 0 && module != DldSysUndefSymbol) ? module->count : 0;
}

static inline void *dldData(DldRef *ref)
{
    DldModule *module = dldModule(ref);

    return (module != 0 && module != DldSysUndefSymbol) ? module->data : 0;
}

/* The element a reference stands for, or 0 when its module isn't loaded. */
static inline void *dldElement(DldRef *ref)
{
    DldModule *module = dldModule(ref);

    return (module != 0 && module != DldSysUndefSymbol)
               ? (char *)module->data + ((*ref >> 18) & 0xFFF) * module->type->size
               : 0;
}

/* The data of the object a reference stands for, or 0. */
static inline void *dldResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);
    void *data = 0;

    if (resource != 0)
        data = resource->data;
    return data;
}

/* Memory for a file: movable when the module can be relocated again after a garbage collection. */
static inline void *allocFile(Ptn *ptn, int garbage, int size)
{
    void *buffer;

    if (garbage) {
        while ((buffer = iosMallocInGarbagePtn(size, 16)) == 0) {
            vschedSetNextFrameForceGarbage();
            sheetWait();
        }
    } else {
        buffer = iosMallocAlign(ptn, size, 16);
    }
    return buffer;
}

/* Adds an object to every interest group its definition enables. */
static inline void addInterestGroups(void *object, DldRef *ref)
{
    ObjGroupSet *set = &D_00136C10->interest;
    char *flags = dldElement(ref);
    ObjGroup *group = set->group;
    int *enabled = (int *)(flags + 0x34);
    int i;

    for (i = 0xF; i >= 0; i--) {
        int on = *enabled++;

        if (on != 0)
            isysAddGroupWithLinkParam(object, group, 0, 0);
        group++;
    }
}

static inline int findRef(Skeleton *skel, char *name)
{
    int n = skel->nodeCount;
    int i;
    SkelNode *node = skel->nodes;

    for (i = 0; i < n; i++, node++) {
        if (strcmp(node->name, name) == 0)
            return i;
    }
    if (skel->optionCount > 0) {
        int m = skel->count2;
        SkelOption *opt = skel->options;
        char *names = skel->names;

        for (i = 0; i < m; i++, opt++) {
            if (strcmp("__MOTION_ROOTPOSITION__", name) == 0)
                return -2;
            if (strcmp(names + opt->nameOffset, name) == 0)
                return i | 0x10000;
        }
    }
    return -0x100;
}

/* Resolves every named reference of a table to a node index of the skeleton, or to an option node
 * (0x10000 | index); -0x100 when neither exists. */
static void func_00081198(Skeleton *skel, DldRef *ref)
{
    int count = dldCount(ref);
    SkelRef *r = dldData(ref);
    int i;

    for (i = 0; i < count; i++) {
        if (!(skel->optionCount <= 0 && r[i].index > 0 && (r[i].index & 0x10000)))
            r[i].index = findRef(skel, r[i].name);
    }
}

/* Copies the ids of the resources a skeleton segment's final references lead to. */
static void func_00081388(DldRef *ref, Skeleton *skel)
{
    int count = dldCount(ref);
    FinalRef *e;
    char *resource;
    DldRef *p;

    if (count == 0)
        return;
    e = dldElement(ref);
    while (count--) {
        resource = dldElement(&e->skeleton);
        p = &e->x1C;
        e->skeletonId = *(u16 *)(resource + 8);
        ASM_BARRIER("");
        resource = dldElement(p);
        if (resource != 0)
            e->x20 = *(u16 *)(resource + 8);
        else
            e->x20 = -1;
        e++;
    }
}

static inline ModuleObj *createModule(void *buffer, int work, Ptn *ptn, int garbage)
{
    ModuleObj *obj = isysCreateModuleObjExisted(buffer, work, ptn, 1, 0, 1, garbage ? 0 : ptn);

    if (obj != 0)
        isysAddGroupWithLinkParam(obj, &D_00136C10->modules, 0, 0);
    return obj;
}

/* The same for a file without a garbage callback, which has to have the flag that lets it stay
 * usable. Defined here because its string follows the skeleton code's in the Original. */
static inline ModuleObj *createCheckedModule(void *buffer, Ptn *ptn, int garbage)
{
    ModuleObj *obj = isysCreateModuleObjExisted(buffer, 0, ptn, 1, 0, 1, garbage ? 0 : ptn);

    if (obj != 0) {
        isysAddGroupWithLinkParam(obj, &D_00136C10->modules, 0, 0);
        if (!(obj->flags & 0x40000000))
            iosJumpRecoverPoint(
                "objman:\t\272\306\307\333\303\326\311\324\307\275\262\275\274\272\307\324\n");
    }
    return obj;
}

static inline int *loadedSizes(void)
{
    return B_001498C0;
}

ModuleObj *loadCdNmoFile(void *file, s32 unused, s32 size)
{
    char *data = sheetFileGetDataAdrs(file);
    Ptn *ptn = ((DldResource *)dldElement((DldRef *)(data + 0x10)))->data;
    int garbage = garbageNmoCallBack != 0;
    int work = 0;
    int (*getWork)(void *);
    void *buffer;
    ModuleObj *obj;

    getWork = modelGetWorkSize;
    buffer = allocFile(ptn, garbage, size);
    sheetFileRead(file, buffer, size);
    if (getWork != 0)
        work = modelGetWorkSize(isysGetXffEntryPointPreRelocation(buffer));
    obj = createModule(buffer, work, ptn, garbage);
    if (obj != 0) {
        void *objWork = obj->work;

        B_001498C0[SIZE_MODEL] += size;
        isysResolveOneModuleObj(obj);
        modelInitialize(obj->model, objWork, data);
        isysAddGroupWithLinkParam(obj, &D_00136C10->models, 0, 0);
        iosMallocSetExecGarbageCallback(obj->mem, garbageNmoCallBack, obj);
    }
    return obj;
}

ModuleObj *loadCdNsoFile(void *file, s32 unused, s32 size)
{
    int work = 0;
    int (*getWork)(void *);
    Ptn *ptn = &rootPtn;
    int garbage = garbageNsoCallBack != 0;
    void *buffer;
    ModuleObj *obj;

    getWork = shadowGetWorkSize;
    buffer = allocFile(ptn, garbage, size);
    sheetFileRead(file, buffer, size);
    if (getWork != 0)
        work = shadowGetWorkSize(isysGetXffEntryPointPreRelocation(buffer));
    obj = createModule(buffer, work, ptn, garbage);
    if (obj != 0) {
        void *objWork = obj->work;
        char *data = sheetFileGetDataAdrs(file);

        B_001498C0[SIZE_SHADOW] += size;
        isysResolveOneModuleObj(obj);
        shadowModelInit(obj->model, objWork, *(float *)(data + 0xC));
        iosMallocSetExecGarbageCallback(obj->mem, garbageNsoCallBack, obj);
    }
    return obj;
}

ModuleObj *loadCdNtoFile(void *file, s32 unused, s32 size)
{
    int work = 0;
    int (*getWork)(void *);
    void *data = sheetFileGetDataAdrs(file);
    Ptn *ptn = &rootPtn;
    int garbage = garbageNtoCallBack != 0;
    void *buffer;
    ModuleObj *obj;

    getWork = texGetWorkSize;
    buffer = allocFile(ptn, garbage, size);
    sheetFileRead(file, buffer, size);
    if (getWork != 0)
        work = texGetWorkSize(isysGetXffEntryPointPreRelocation(buffer));
    obj = createModule(buffer, work, ptn, garbage);
    if (obj != 0) {
        B_001498C0[SIZE_TEXTURE] += size;
        texInitialize(obj, data);
        iosMallocSetExecGarbageCallback(obj->mem, garbageNtoCallBack, obj);
    }
    return obj;
}

ModuleObj *loadCdColResFile(void *file, s32 unused, s32 size)
{
    Ptn *ptn = &rootPtn;
    int garbage = garbageColResCallBack != 0;
    void *buffer;
    ModuleObj *obj;

    buffer = allocFile(ptn, garbage, size);
    sheetFileRead(file, buffer, size);
    obj = createModule(buffer, 0, ptn, garbage);
    sheetFileGetDataAdrs(file);
    if (obj != 0) {
        iosMallocSetExecGarbageCallback(obj->mem, garbageColResCallBack, obj);
        if (IsClusterCollision(obj->work))
            B_001498C0[SIZE_COLLISION_CLUSTER] += size;
        else
            B_001498C0[SIZE_COLLISION] += size;
    }
    return obj;
}

/* Creates the definition object of an animation definition, once. */
void *initAnimDefSegOneElement(AnimDefElement *element)
{
    if (element->obj == 0) {
        DldRef *ref = &element->resource;

        if (dldModule(ref) != 0 && dldModule(ref) != DldSysUndefSymbol) {
            void *def = dldResource(ref);

            if (def != 0) {
                AnimationDefParam param = {def, element};
                void *obj = CreateAnimationDefObj(&rootPtn, 0, &param);

                element->obj = obj;
                if (obj != 0) {
                    isysAddGroupWithLinkParam(obj, &D_00136C10->definitions, 0, 0);
                    return obj;
                }
            }
        }
        element->obj = 0;
        return 0;
    }
    return element->obj;
}

/* Creates the definition objects of a script LWS orient element's entries. */
static void func_00081D08(LwsOrientElement *element)
{
    LwsOrientEntry *entry = 0;
    void *def = 0;
    int count = 0;
    char *resource;
    char *script;
    int i;

    if (element->entries & 0x3FFFF) {
        entry = dldData(&element->entries);
        count = dldCount(&element->entries);
    }
    resource = dldElement(&element->resource);
    if (resource != 0) {
        script = dldElement(&element->script);
        if (script == 0)
            script = dldElement((DldRef *)(resource + 0xDC));
        if (script != 0) {
            DldResource *r = dldElement((DldRef *)(script + 0x50));

            def = r != 0 ? r->data : 0;
        }
    }
    if (def == 0)
        return;
    for (i = 0; i < count; i++, entry++) {
        OrientParam param = {def, entry, element};
        void *obj;

        if (entry->obj != 0)
            continue;
        obj = CreateScriptLwsOrientDefObj(&rootPtn, 0, &param);
        if (obj != 0) {
            isysAddGroupWithLinkParam(obj, &D_00136C10->definitions, 0, 0);
            entry->obj = obj;
        }
    }
}

/* def may be 0: then the object has only a name. */
void setLayoutClassInitParam(LayoutDef *out, char *name, s32 a2, LayoutResource *def,
                             LayoutInfo *info)
{
    LayoutDef r;
    LayoutDef p;
    void *model = 0;
    void *shadow = 0;
    void *cloth;
    void *collision;
    DldResource *resource;
    int flags;

    if (def != 0) {
        name = def->name;
        resource = dldElement(&def->model);
        model = 0;
        if (resource != 0)
            model = resource->data;
        resource = dldElement(&def->shadow);
        shadow = 0;
        if (resource != 0)
            shadow = resource->data;
        cloth = dldElement(&def->cloth);
    } else {
        cloth = 0;
    }
    collision = def != 0 ? dldElement(&def->collision) : 0;
    p.name = name;
    p.shadow = shadow;
    p.nodeCount = 1;
    p.model = model;
    p.cloth = cloth;
    p.collision = collision;
    p.x18 = 0;
    p.x1C = 0;
    p.x20 = def != 0 ? (int)dldElement(&def->interest) : 0;
    p.parent = info->parent;
    p.pos = info->pos;
    p.offset = info->offset;
    p.quat = info->quat;
    p.scale = info->scale;
    p.x38 = info->x2C;
    flags = -1;
    if (collision == 0) {
        flags = info->modelFlags;
        if (model != 0 || cloth != 0)
            flags |= 6;
    }
    p.modelFlags = flags;
    p.x40 = info->x10;
    p.x44 = 0;
    p.x48 = 0;
    p.x4C = info->x14;
    p.x50 = info->x18;
    p.releaseArg = info->releaseArg;
    p.init = 0;
    p.x5C = 0;
    p.draw = DispLayoutObjModel;
    p.predraw = 0;
    p.update = ClipLayoutObjModel;
    p.light = CalcLightLayoutObj;
    p.x70 = 0;
    p.release = info->release;
    p.x78 = 0;
    r = p;
    *out = r;
}

u8 *initLayoutObj(char *name, void *heap, LayoutResource *def, LayoutInfo *info)
{
    LayoutDef param __attribute__((aligned(16)));
    u8 *obj;

    setLayoutClassInitParam(&param, name, (s32)heap, def, info);
    obj = CreateLayoutObj(heap, 0, &param);
    if (obj != 0) {
        if (param.cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, &D_00136C10->chained, 0, 0);
        if (def != 0 && dldElement(&def->interest) != 0)
            addInterestGroups(obj, &def->interest);
    }
    return obj;
}

u8 *initLayoutObjVU0Secure(char *name, void *heap, LayoutResource *def, LayoutInfo *info)
{
    LayoutDef param __attribute__((aligned(16)));
    u8 *obj;

    setLayoutClassInitParam(&param, name, (s32)heap, def, info);
    obj = CreateLayoutObjVU0Secure(heap, 0, &param);
    if (obj != 0) {
        if (param.cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, &D_00136C10->chained, 0, 0);
        if (def != 0 && dldElement(&def->interest) != 0)
            addInterestGroups(obj, &def->interest);
    }
    return obj;
}

static inline int aliasModelFlags(void *model, AliasSource *def, LayoutInfo *info)
{
    int flags;

    if (def->collision == 0) {
        int own = info->modelFlags;

        if (model != 0 || def->cloth != 0)
            flags = def->draw == 0 ? own | 6 : -1;
        else
            flags = own;
    } else
        flags = -1;
    return flags;
}

/* Fills in the creation record of an alias or script layout object. */
static void func_00082838(AliasParam *out, void *model, void *shadow, void *owner, AliasSource *def,
                          LayoutInfo *info, s32 x80, s32 x88, s32 x8C, s32 x90)
{
    AliasParam r;

    r = (AliasParam){{def->name,
                      def->nodeCount,
                      model,
                      def->cloth,
                      shadow,
                      def->collision,
                      0,
                      0,
                      (def->interest != 0 ? (int)dldElement(def->interest) : 0),
                      info->parent,
                      info->pos,
                      info->offset,
                      info->quat,
                      info->scale,
                      info->x2C,
                      aliasModelFlags(model, def, info),
                      info->x10,
                      0,
                      0,
                      info->x14,
                      info->x18,
                      info->releaseArg,
                      0,
                      0,
                      def->draw != 0 ? def->draw : (void *)DispLayoutObjModel,
                      0,
                      ClipLayoutObjModel,
                      CalcLightLayoutObj,
                      def->x14,
                      info->release,
                      0},
                     {def->x18, x80, def->x1C, x88, x8C, x90, 0, 0, 0, def->x20}};
    *out = r;
}

void *initScriptLayoutObj(void *heap, ScriptLayoutResource *def, LayoutInfo *info, s32 a3, s32 t0,
                          s32 t1, s32 t2)
{
    AliasSource source;
    AliasSource tmp;
    AliasParam param;
    void *model;
    void *shadow;
    DldResource *resource;
    void *obj;

    resource = dldElement(&def->model);
    model = resource != 0 ? resource->data : 0;
    resource = dldElement(&def->shadow);
    shadow = resource != 0 ? resource->data : 0;
    tmp.name = def->name;
    tmp.nodeCount = 1;
    tmp.cloth = dldElement(&def->cloth);
    tmp.collision = dldElement(&def->collision);
    tmp.interest = dldElement(&def->interest) != 0 ? &def->interest : 0;
    tmp.x14 = def->x28;
    tmp.x18 = def->x1C;
    tmp.x1C = def->x20;
    tmp.x20 = &def->x30;
    tmp.draw = def->draw;
    source = tmp;
    func_00082838(&param, model, shadow, heap, &source, info, a3, t0, t1, t2);
    obj = CreateScriptLayoutObj(heap, 0, &param);
    if (obj != 0) {
        if (source.cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, &D_00136C10->chained, 0, 0);
        if (dldElement(&def->interest) != 0)
            addInterestGroups(obj, &def->interest);
    }
    return obj;
}

void *initAliasLayoutObj(void *heap, LayoutResource *def, LayoutInfo *info, s32 a3, void *layout,
                         s32 t1, s32 t2)
{
    void *model;
    void *shadow;
    LayoutObjClass *class;

    model = dldResource(&def->model);
    shadow = dldResource(&def->shadow);
    class = GetLayoutClass(layout);
    {
        AliasSource source = {def->name,
                              class->nodeCount,
                              dldElement(&def->cloth),
                              dldElement(&def->collision),
                              0,
                              0,
                              a3,
                              0x1000,
                              0,
                              0};
        AliasParam param;
        void *obj;

        func_00082838(&param, model, shadow, heap, &source, info, 0, t1, 0, t2);
        obj = CreateAliasScriptLayoutObj(heap, 0, &param, layout);
        if (obj != 0 && source.cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, &D_00136C10->chained, 0, 0);
        return obj;
    }
}

/* An alias of the character that collides with one of its extra collisions. */
static inline void *createCollisionAlias(void *owner, LayoutDef *l, void *obj, void *col, void *t1,
                                         int a3, int t3)
{
    AliasParam a;
    GeoPointer gp;
    void *alias;

    memset(&a, 0, sizeof(a));
    a.alias.x7C = (s32)t1;
    a.alias.x84 = 0x1000;
    a.alias.x88 = a3;
    a.alias.x8C = (s32)obj;
    a.alias.x90 = t3;
    a.layout = *l;
    SetGeometryPointerNodePosState(&gp, obj, 0, IdentityQuaternion, ZeroPoint);
    a.layout.name =
        "\245\263\245\352\245\270\245\347\245\363\245\250\245\244\245\352\245\242\245\271";
    a.layout.model = 0;
    a.layout.cloth = 0;
    a.layout.shadow = 0;
    a.layout.collision = col;
    a.layout.parent = &gp;
    a.layout.releaseArg = 0;
    a.layout.draw = DispLayoutObjModel;
    a.layout.update = ClipLayoutObjModel;
    a.layout.release = 0;
    alias = CreateAliasScriptLayoutObj(owner, 0, &a, obj);
    if (alias != 0)
        SetLayoutObjCollisionEnableFlag(alias, GetLayoutObjCollisionEnableFlag(obj));
    return alias;
}

/* Creates a character from its definition, and up to four collision aliases of it. */
void *initScriptCharObj(void *owner, CharDef *def, LayoutInfo *info, int a3, void *group, void *t1,
                        void *t2, int t3)
{
    void *motion = 0;
    void *model;
    void *shadow;
    void *cloth;
    void *collision;
    DldResource *e;
    void *obj;
    void **out;
    DldRef *h;
    int i;
    DldRef *mh = &def->wC;

    if (mh != 0)
        motion = ((DldResource *)dldElement(mh))->data;
    e = dldElement(&def->w14);
    model = e != 0 ? e->data : 0;
    e = dldElement(&def->w1C);
    shadow = e != 0 ? e->data : 0;
    if (motion == 0 && dldElement(mh) != 0)
        return 0;
    if (model == 0 && dldElement(&def->w14) != 0)
        return 0;
    if (shadow == 0 && dldElement(&def->w1C) != 0)
        return 0;
    collision = dldElement(&def->w20);
    cloth = dldElement(&def->w18);
    {
        CharParam p = {
            {(char *)def->w0,
             0,
             model,
             cloth,
             shadow,
             collision,
             0,
             0,
             (int)dldElement(&def->w128),
             info->parent,
             info->pos,
             info->offset,
             info->quat,
             info->scale,
             info->x2C,
             -1,
             info->x10,
             (int)dldElement(&def->w110),
             (int)dldElement(&def->w114),
             info->x14,
             info->x18,
             info->releaseArg,
             0,
             0,
             DispLayoutObjModel,
             0,
             ClipLayoutObjModel,
             CalcLightLayoutObj,
             def->w108,
             info->release,
             0},
            {dldElement(&def->wDC),
             def->w8,
             motion,
             dldElement(&def->wE4),
             def->wD4,
             &D_00136C10->collision,
             def->w4C,
             def->w48,
             def->w44,
             def->w74,
             def->w88,
             def->w98,
             def->w94,
             def->w8C,
             def->w90,
             def->w5C,
             def->wAC,
             def->wB4,
             def->wB8,
             def->wBC,
             def->w54,
             def->w60,
             def->w40,
             &def->wD0},
            {def->wC0},
            {def->wCC, &def->w104, def->w58, info->x30, 0, &def->wF0, &def->wF4, &def->wF8,
             &def->wDC, &def->wD8, &D_00136C10->chained, t2,
             dldElement(&def->wE8) != 0 ? dldElement(&def->wE8) : dldElement(&def->wDC), &def->wB0,
             def},
            {def->wFC, 0, def->w100, a3, 0, t3, def->w124, &def->w14C, def->w150,
             GetSkeletonFocusNodeDirect(dldElement(&def->w10C)), dldElement(&def->w118), def->w15C},
        };

        obj = CreateScriptCharObj(owner, 0, p);
        if (obj != 0) {
            if (cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
                isysAddGroupWithLinkParam(obj, &D_00136C10->chained, 0, 0);
            if (dldElement(&def->w128) != 0)
                addInterestGroups(obj, &def->w128);
            out = (void **)(GetCharacterClass(obj)->parts);
            h = def->w24;
            for (i = 4; i-- != 0; out++, h++) {
                void *col = dldElement(h);

                if (col != 0) {
                    void *alias = createCollisionAlias(owner, &p.p0, obj, col, t1, a3, t3);

                    if (alias != 0) {
                        if (group != 0)
                            isysAddGroupWithLinkParam(alias, group, 0, 0);
                        *out = alias;
                    }
                }
            }
        }
        return obj;
    }
}

/* Creates an LWS orient object from a script element (src), the placement and the arguments. */
#define W(o) (*(int *)((char *)e + (o)))
#define FL(o) (*(float *)((char *)e + (o)))
void *initScriptLwsorientObj(int a0, void *heap, char *src, LayoutInfo *info, int t0, int t1,
                             int t2, int t3, int t4)
{
    char *e;
    char *p14, *p18, *p20;
    int v14, v18, v20;

    e = dldElement((DldRef *)(src + 4));
    p14 = dldElement((DldRef *)(e + 0x14));
    v14 = p14 != 0 ? *(int *)(p14 + 8) : 0;
    p18 = dldElement((DldRef *)(e + 0x18));
    v18 = p18 != 0 ? *(int *)(p18 + 8) : 0;
    p20 = dldElement((DldRef *)(e + 0x20));
    v20 = p20 != 0 ? *(int *)(p20 + 8) : 0;
    if (v14 == 0 && dldElement((DldRef *)(e + 0x14)) != 0)
        return 0;
    if (v20 == 0 && dldElement((DldRef *)(e + 0x20)) != 0)
        return 0;
    if (v18 == 0 && dldElement((DldRef *)(e + 0x18)) != 0)
        return 0;

    {
        LwsOrientParam c = {
            {(char *)W(0),
             1,
             0,
             0,
             0,
             0,
             0,
             0,
             (int)dldElement((DldRef *)(e + 0x128)),
             info->parent,
             info->pos,
             info->offset,
             info->quat,
             info->scale,
             info->x2C,
             info->modelFlags | 7,
             info->x10,
             0,
             0,
             info->x14,
             info->x18,
             info->releaseArg,
             0,
             0,
             0,
             0,
             0,
             0,
             0,
             info->release,
             0},
            {(int)dldElement((DldRef *)(e + 0xDC)),
             *(short *)(e + 8),
             0,
             (int)dldElement((DldRef *)(e + 0xE4)),
             W(0xD4),
             (int)&D_00136C10->collision,
             W(0x4C),
             W(0x48),
             FL(0x44),
             FL(0x74),
             FL(0x88),
             FL(0x98),
             FL(0x94),
             FL(0x8C),
             FL(0x90),
             FL(0x5C),
             FL(0xAC),
             FL(0xB4),
             FL(0xB8),
             FL(0xBC),
             FL(0x54),
             FL(0x60),
             W(0x40),
             (int)(e + 0xD0),
             FL(0xC0)},
            {FL(0xCC),
             (int)(e + 0x104),
             W(0x58),
             info->x30,
             0,
             (int)(e + 0xF0),
             (int)(e + 0xF4),
             (int)(e + 0xF8),
             (int)(e + 0xDC),
             (int)(e + 0xD8),
             (int)&D_00136C10->chained,
             0,
             (int)(dldElement((DldRef *)(e + 0xE8)) != 0 ? dldElement((DldRef *)(e + 0xE8))
                                                         : dldElement((DldRef *)(e + 0xDC))),
             (int)(e + 0xB0),
             (int)e,
             (int)src,
             a0,
             t1,
             0,
             *(float *)(src + 0xC) * 0.5f,
             0},
            {t2, 0, W(0x100), t0, t3, t4, 0, 0, (int)(e + 0x150)}};

        return CreateScriptLwsOri(heap, 0, c);
    }
}

#undef W
#undef FL

/* Adds up the memory in use, below and above the garbage collected partition; returns what no
 * category accounts for. */
static int func_00084838(int *used, int *base)
{
    MemBlock *b;
    int total = 0;
    int reserved = 0;
    int i;

    *used = 0;
    *base = 0;
    iosWaitMalloc();
    for (b = BLOCK(((MemPartition *)&rootPtn)->first); b != 0; b = BLOCK(b->next)) {
        if ((b->flags & 1) && b != ((MemBlock **)gbPtn)[-1]) {
            total += (int)BLOCK(b->size) + 0x20;
        }
    }
    total += mallocStartAdrs;
    *base = total;
    for (b = BLOCK(gbPtn->first); b != 0; b = BLOCK(b->next)) {
        if (b->flags & 1) {
            total += (int)BLOCK(b->size) + 0x20;
        }
    }
    *used = total - *base;
    iosSignalMalloc();
    for (i = 0; i < 14; i++) {
        if (i < 11) {
            reserved += B_001498F0[i];
        }
    }
    return total - reserved;
}

ObjGroup *GetLayoutObjGroup(void)
{
    return &D_00136C10->layouts;
}

ObjGroup *GetLayoutDispObjGroup(void)
{
    return &D_00136C10->displayLayouts;
}

void InitObjectManagerResourceInfo(ObjectManagerGroups *groups)
{
    D_00136C10 = groups;
    isysInitGroup(&groups->models);
    isysInitGroup(&D_00136C10->modules);
    isysInitGroup(&D_00136C10->definitions);
    isysInitGroup(&D_00136C10->layouts);
    isysInitGroup(&D_00136C10->displayLayouts);
    isysInitGroup(&D_00136C10->ambientLights);
    isysInitGroup(&D_00136C10->chained);
}

void *initSkelObjResource(DldRef *ref)
{
    if (ref == 0)
        return 0;
    return ((DldResource *)dldElement(ref))->data;
}

void *initDispObjResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);

    if (resource == 0)
        return 0;
    return resource->data;
}

void *initShadowObjResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);

    if (resource == 0)
        return 0;
    return resource->data;
}

void *initColObjResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);

    if (resource == 0)
        return 0;
    return resource->data;
}

void *initAnimationObjResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);

    if (resource == 0)
        return 0;
    return resource->data;
}

void *initClothObjResource(DldRef *ref)
{
    DldResource *resource = dldElement(ref);

    if (resource == 0)
        return 0;
    return resource->data;
}

s32 GetSkeletonFocusNode(DldRef *ref)
{
    return GetSkeletonFocusNodeDirect(dldElement(ref));
}

s32 GetSkeletonFocusNodeDirect(void *skeleton)
{
    if (skeleton == 0)
        return -1;
    return *(s32 *)((char *)skeleton + 8);
}

LayoutResource *SearchLayoutObjDefByName(DldRef *ref, const char *name)
{
    int count = dldCount(ref);
    LayoutResource *entry = dldData(ref);

    while (--count != -1) {
        if (strcmp(entry->name, name) == 0)
            return entry;
        entry++;
    }
    return 0;
}

ScriptLayoutResource *SearchScriptLayoutObjDefByName(DldRef *ref, const char *name)
{
    int count = dldCount(ref);
    ScriptLayoutResource *entry = dldData(ref);

    while (--count != -1) {
        if (strcmp(entry->name, name) == 0)
            return entry;
        entry++;
    }
    return 0;
}

LwsOrientElement *SearchLwsOrientObjDefByName(DldRef *ref, const char *name)
{
    int count = dldCount(ref);
    LwsOrientElement *entry = dldData(ref);

    while (--count != -1) {
        if (strcmp(entry->name, name) == 0)
            return entry;
        entry++;
    }
    return 0;
}

/* Creates a script animation object from a definition and its placement. */
void *initScriptAnimationObj(int a0, int a1, int a2, int a3, int *t0, int t1, LayoutInfo *info,
                             int t3, int t4)
{
    AnimationParam c = {
        {{*t0,
          1,
          0,
          0,
          0,
          0,
          0,
          0,
          0,
          (int)info->parent,
          (int)info->pos,
          (int)info->offset,
          (int)info->quat,
          (int)info->scale,
          info->x2C,
          info->modelFlags | 7,
          info->x10,
          0,
          0,
          info->x14},
         {info->x18, (int)info->releaseArg, 0, 0, 0, 0, 0, 0, 0, (int)info->release, 0}},
        {a2, 0, 0x1000, t3, 0, t4, 0, 0, 0, 0, a0, a1, (int)t0, 1, 0, t1, 1}};

    return CreateScriptAnimationObj(a3, 0, c);
}

PS2_VOID(void *) initLightObj(void *heap, LightArgs *a, LightSpec *b)
{
    LightDefinition d = {
        {name : "\245\351\245\244\245\310", one : 1, b5 : b->x14, b6 : b->x18, b9 : b->x24},
        a->kind,
        {a->first[0], a->first[1], a->first[2], 0.0f},
        {a->second[0], a->second[1], a->second[2], 0.0f},
        a->param0,
        a->param1};

    PS2_IMPLICIT(return (void *)) CreateLightObj(heap, 0x10, d);
}

/* a2 is pinned to $t6 so the copy loop's end pointer gets $t7, as in the Original. */
void *initScriptSpriteObj(void *parent, ScriptSpriteDesc *desc, int a2, int a3, int t0, int t1)
{
    ScriptSpriteParam param;
    ScriptSpriteParam tmp;

    register int aa REGPIN("$14") = a2;
    tmp.unk0 = desc->unk0;
    desc->unk0++; /* no-op pair: forces desc reloads, fixes most of the a0/a1 swap */
    desc->unk0--;
    tmp.ref = (int *)&desc->ref;
    tmp.def = dldCount((DldRef *)&desc->ref);
    tmp.f0[0] = desc->f0[0];
    tmp.f0[1] = desc->f0[1];
    tmp.f0[2] = desc->f0[2];
    tmp.f0[3] = desc->f0[3];
    tmp.f0[4] = desc->f0[4];
    tmp.i0 = desc->i0;
    tmp.f1[0] = desc->f1[0];
    tmp.f1[1] = desc->f1[1];
    tmp.f1[2] = desc->f1[2];
    tmp.f1[3] = desc->f1[3];
    tmp.i1 = desc->i1;
    tmp.unk38 = desc->unk14;
    tmp.unk3C = desc->unk8;
    tmp.a2 = aa;
    tmp.unk44 = desc->unkC;
    tmp.t0 = t0;
    tmp.a3 = a3;
    tmp.t1 = t1;
    tmp.pad[0] = 0;
    tmp.pad[1] = 0;
    tmp.pad[2] = 0;
    param = tmp;
    return CreateScriptSpriteObj(parent, desc->unk10, param);
}

/* The layout reference for the current language is read before the record's first store, as in the
 * Original; the empty asm keeps that order. */
static inline int symVal(int *h, int word)
{
    unsigned int off = word & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t[3] : 0;
}

void *initScriptSpriteMenuObj(void *heap, int *src, int a2, int a3, int t0, int t1)
{
    register int w0 REGPIN("$5") = src[0];
    int *lang = (int *)(sheetFsLanguageCode * 4 + (int)src);
    int word = *lang;
    SpriteMenuDef d;

    ASM_BARRIER("" : "+r"(w0) : "r"(word));
    d = (SpriteMenuDef){
        w0,
        symVal(lang, word),
        src + sheetFsLanguageCode,
        ((float *)src)[6],
        ((float *)src)[7],
        ((float *)src)[8],
        ((float *)src)[9],
        ((float *)src)[10],
        ((float *)src)[11],
        src[12],
        src[5],
        src[2],
        a2,
        src[3],
        t0,
        a3,
        t1,
        0,
        0,
        0,
    };
    return CreateScriptSpriteMenuObj(heap, src[4], d);
}

static const char D_0013FD38[] = "particle";
static const GeoDef D_0013FD48 = {(int)D_0013FD38,
                                  (int)disp_particle_geodisp,
                                  0,
                                  (int)clip_particle_geodisp,
                                  (int)calc_light_particle_geodisp,
                                  1};

char *initParticleObject(void *heap, int b)
{
    GeoDef def = D_0013FD48;
    char *o = CreateGeoDispObj(heap, b, &def);

    if (o == 0)
        o = CreateGeoDispObj(&rootPtn, b, &def);
    *(int *)(o + 0x108) = 0;
    return o;
}

void *initAmbientLightObj(void *parent, AmbientLightDesc *desc)
{
    int *def = dldData(&desc->def);
    AmbientLightParam param;
    AmbientLightParam tmp;
    void *obj;

    tmp.color = def[3];
    tmp.unk4 = desc->unk8;
    tmp.unk8 = desc->unkC;
    param = tmp;
    obj = CreateAmbientLightObj(parent, 0x10, param);
    if (obj) {
        isysAddGroupWithLinkParam(obj, &D_00136C10->ambientLights, 0, 0);
    }
    return obj;
}

void InitBinarySize(void)
{
    int i;

    for (i = SIZE_COUNT - 1; i >= 0; i--)
        B_001498C0[i] = 0;
}

void createBinaryMemoryInfoWindow(void)
{
}

void AddObjectManagerCollisionWorkSizeBoss(s32 size)
{
    int *sizes = B_001498C0;

    sizes[SIZE_COLLISION_BOSS] += size;
}

void AddObjectManagerCollisionWorkSizeStage(s32 size)
{
    int *sizes = B_001498C0;

    sizes[SIZE_COLLISION_STAGE] += size;
}

void AddObjectManagerSheetWorkSize(s32 size)
{
    int *sizes = B_001498C0;

    sizes[SIZE_SHEET] += size;
}

void AddObjectManagerGameObjectSize(s32 size)
{
    int *sizes = B_001498C0;

    sizes[SIZE_GAME_OBJECT] += size;
}

void AddObjectManagerSeamlessWorkSize(s32 size)
{
    int *sizes = B_001498C0;

    sizes[SIZE_SEAMLESS] += size;
}

void *getObjInitMessageDebugSw(void)
{
    return D_00136C14;
}

ObjGroup *GetAmbientLightObjGroup(void)
{
    return &D_00136C10->ambientLights;
}

ObjGroup *GetModelObjGroup(void)
{
    return &D_00136C10->models;
}

void skelSegInit(Segment *segment)
{
    int remaining = segment->count;
    SkeletonSegment *s = segment->elements;

    for (--remaining; remaining != -1; --remaining) {
        DldRef *ref = s->refs;
        int pair = 1;
        Skeleton *skel = *(Skeleton **)(s->definition + 0x20);

        do {
            func_00081198(skel, ref++);
        } while (--pair != -1);
        func_00081388(&s->finalRef, skel);
        s++;
    }
}

void skelSegDel(void)
{
}

void debugCreateAnimObjSegmentDisp(void)
{
}

void debugDeleteAnimObjSegmentDisp(void)
{
}

void debugCreateAnimObjSegmentDefDisp(void)
{
}

void debugDeleteAnimObjSegmentDefDisp(void)
{
}

ModuleObj *loadCdMotionFile(void *file, s32 unused, s32 size)
{
    void *buffer;
    ModuleObj *obj;
    MotionSheet *sheet;
    Ptn *ptn = &rootPtn;
    int garbage = 0;

    while ((buffer = iosMallocInGarbagePtn(size, 16)) == 0) {
        vschedSetNextFrameForceGarbage();
        sheetWait();
    }
    sheetFileRead(file, buffer, size);
    obj = createCheckedModule(buffer, ptn, garbage);
    sheet = sheetFileGetDataAdrs(file);
    if (obj != 0)
        B_001498C0[SIZE_MOTION] += size;
    sheet->obj = obj;
    return obj;
}

void unloadCdMotionFile(void *file, s32 unused, ModuleObj *obj)
{
    MotionSheet *sheet = sheetFileGetDataAdrs(file);

    if (sheet->obj == 0)
        return;
    sheet->obj = 0;
    B_001498C0[SIZE_MOTION] -= sheetFileGetSize(file);
    isysRequestDeleteObj(obj);
}

void garbageNmoCallBack(ModuleObj *obj, void *info)
{
    isysMoveModuleObj(obj, info);
    isysResolveOneModuleObj(obj);
    modelReInitialize(obj->model, obj->work);
}

void unloadCdNmoFile(void *file, s32 unused, ModuleObj *obj)
{
    if (obj != 0) {
        int size = sheetFileGetSize(file);
        int *sizes = B_001498C0;

        sizes[SIZE_MODEL] -= size;
        iosMallocSetExecGarbageCallback(obj->mem, (void *)-1, 0);
        isysRequestDeleteObj(obj);
    }
}

void garbageNsoCallBack(ModuleObj *obj, void *info)
{
    isysMoveModuleObj(obj, info);
    isysResolveOneModuleObj(obj);
    shadowModelReInit(obj->work);
}

void unloadCdNsoFile(void *file, s32 unused, ModuleObj *obj)
{
    if (obj != 0) {
        int size = sheetFileGetSize(file);
        int *sizes = B_001498C0;

        sizes[SIZE_SHADOW] -= size;
        iosMallocSetExecGarbageCallback(obj->mem, (void *)-1, 0);
        isysRequestDeleteObj(obj);
    }
}

void garbageNtoCallBack(ModuleObj *obj, void *info)
{
    isysMoveModuleObj(obj, info);
    *(ModuleObj **)(*(char **)((char *)obj->work + 0xC) + 0x28) = obj;
}

void unloadCdNtoFile(void *file, s32 unused, ModuleObj *obj)
{
    if (obj == 0)
        return;
    B_001498C0[SIZE_TEXTURE] -= sheetFileGetSize(file);
    texDelete(obj);
    iosMallocSetExecGarbageCallback(obj->mem, (void *)-1, 0);
    isysRequestDeleteObj(obj);
}

ModuleObj *loadCdWinTexFile(void *file, s32 unused, s32 size)
{
    ModuleObj *obj = 0;
    void *buffer = iosMallocAlign(&rootPtn, size, 16);

    if (buffer != 0) {
        int work;

        sheetFileRead(file, buffer, size);
        work = texGetWorkSize(isysGetXffEntryPointPreRelocation(buffer));
        obj = isysCreateModuleObjExisted(buffer, work, &rootPtn, 1, 0, 1, &rootPtn);
        if (obj != 0) {
            loadedSizes()[SIZE_TEXTURE] += size;
            texInitialize(obj, 0);
            windowSetTex(obj);
        }
    }
    return obj;
}

void unloadCdWinTexFile(void *file, s32 unused, ModuleObj *obj)
{
    if (obj != 0) {
        B_001498C0[SIZE_TEXTURE] -= sheetFileGetSize(file);
        isysRequestDeleteObj(obj);
    }
}

void *loadCdNfbFile(void *file, s32 unused, s32 size)
{
    void *buffer = iosMallocAlign(&rootPtn, size, 16);

    if (buffer != 0) {
        sheetFileRead(file, buffer, size);
        kSetTex(buffer);
    }
    return buffer;
}

void unloadCdNfbFile(void *file, s32 unused, void *buffer)
{
    if (buffer != 0)
        iosFree(buffer);
}

ModuleObj *loadCdXffFile(void *file, s32 unused, s32 size)
{
    void *buffer;
    ModuleObj *obj;
    Ptn *ptn = &rootPtn;
    int garbage = 0;

    while ((buffer = iosMallocInGarbagePtn(size, 16)) == 0) {
        vschedSetNextFrameForceGarbage();
        sheetWait();
    }
    sheetFileRead(file, buffer, size);
    obj = createCheckedModule(buffer, ptn, garbage);
    if (obj != 0)
        B_001498C0[SIZE_XFF] += size;
    return obj;
}

void unloadCdXffFile(void *file, s32 unused, ModuleObj *obj)
{
    int size = sheetFileGetSize(file);

    B_001498C0[SIZE_XFF] -= size;
    if (obj != 0)
        isysRequestDeleteObj(obj);
}

void garbageColResCallBack(ModuleObj *obj, void *info)
{
    isysMoveModuleObj(obj, info);
}

void unloadCdColResFile(void *file, s32 unused, ModuleObj *obj)
{
    if (IsClusterCollision(obj->work))
        B_001498C0[SIZE_COLLISION_CLUSTER] -= sheetFileGetSize(file);
    else
        B_001498C0[SIZE_COLLISION] -= sheetFileGetSize(file);
    isysRequestDeleteObj(obj);
}

void initAnimDefSeg(Segment *segment)
{
    int i = segment->count;
    AnimDefElement *element = segment->elements;

    while (--i != -1) {
        initAnimDefSegOneElement(element);
        element++;
    }
}

void deleteAnimDefSeg(Segment *segment)
{
    int i = segment->count;
    AnimDefElement *element = segment->elements;

    while (--i != -1) {
        if (element->obj != 0) {
            isysRequestDeleteObj(element->obj);
            element->obj = 0;
        }
        element++;
    }
}

void initLwsOriDefSeg(Segment *segment)
{
    int i = segment->count;
    LwsOrientElement *element = segment->elements;

    while (--i != -1) {
        func_00081D08(element);
        element++;
    }
}

void deleteLwsOriDefSeg(Segment *segment)
{
    int i = segment->count;
    LwsOrientElement *element = segment->elements;

    while (--i != -1) {
        LwsOrientEntry *entry = dldData(&element->entries);
        int j;

        for (j = dldCount(&element->entries) - 1; j != -1; j--) {
            if (entry->obj != 0) {
                isysRequestDeleteObj(entry->obj);
                entry->obj = 0;
            }
            entry++;
        }
        element++;
    }
}

/* Adds an object to every interest group its definition enables. */
void EntryInterestGroup(ObjGroupSet *groups, void *object, DldRef *ref)
{
    char *flags = dldElement(ref);
    ObjGroup *group = groups->group;
    int *enabled = (int *)(flags + 0x34);
    int remaining = 15;

    do {
        if (*enabled++)
            isysAddGroupWithLinkParam(object, group, 0, 0);
        group++;
    } while (--remaining >= 0);
}

void deleteAmbientLightObj(void)
{
}

void *getMemoryInfoMode(void)
{
    return D_00136CC0;
}

void *getMemoryInfoLightSw(void)
{
    return D_00136CC4;
}

void objectmanager_mallocerrorfunc(void)
{
    int i;

    if (D_00136CC0[0]) {
        for (i = 0; i < 14; i++) {
            /* Unused quotient: only the divide-by-zero trap survives. */
            int t = 1 / D_00136C88[i];
        }
    }
}
