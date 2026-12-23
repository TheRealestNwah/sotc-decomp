/* Sets up a script animation object: its class, its judge volumes and effect, and a layout object, light or fog
 * collision for each node of the object animation, then starts the first sequence. Needs -fno-strict-aliasing. */
#include "vu0.h"
#include "manager/layoutobj.h"

/* A reference into another resource module: an encoded offset to the module and an index. */
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;

/* A sampled object animation node (ObjectFrame in motion.h). */
typedef struct {
    int type;
    int pad4[3];
    LayoutVec pos;
    LayoutVec quat;
    LayoutVec scale;
    float f40[8];
} ObjectFrame;

typedef struct { int type; int x4; void *track; } AnimNode;
typedef struct {
    short version;
    short x2;
    unsigned int frames; /* bits 20-31: stretch ratio * 4096 */
    int x8;
    int xC;
    AnimNode *nodes;
} ObjectAnimation;
typedef struct { char pad0[0x20]; ObjectAnimation *animation; } AnimHolder;

/* A node of an animation definition: param is a definition, with bit 31 (LWS orient) or 30 (script layout) set. */
typedef struct { int type; int param; int enabled; } SubDef;
typedef struct { int x0; int animation; } DefRes;
typedef struct {
    int n;
    short playMode;
    short playMode2;
    int x8;
    float *sequences;
    float *start;
    DefRes *res;
    SubDef *subs;
} AnimHeader;

typedef struct {
    char pad0[0x10];
    int volume;
    unsigned int flags;
    char pad18[0x48];
    int effect; /* 0x60 */
} AnimDef;

typedef struct { unsigned char *child; void *sub; } SubObj;

typedef struct {
    char pad0[0x28];
    float ratio;
    float inverseRatio;
    char table[0x18];
} AnimClass;

typedef struct {
    char pad0[0x2E0];
    AnimClass anim;
    AnimHeader *header; /* 0x328 */
    AnimDef *def;
    AnimHolder *holder;
    ObjectAnimation *animation;
    SubObj *subs; /* 0x338 */
    void *volume;
    int x340;
    int x344;
    int x348;
    int clothCount; /* 0x34C */
    int x350;
    unsigned char **cloths;
    int x358;
    int x35C;
    int x360;
    char playMode; /* 0x364 */
    char x365;
    char x366;
    char x367;
} ScriptAnimClass;

typedef struct {
    char pad0[0xA4];
    void *group;
    int xA8;
    AnimDef *def;
    int play; /* 0xB0 */
    int playArg;
    int second;
    unsigned char xBC;
} ScriptAnimParam;

typedef struct {
    int x0, x4, x8, xC, x10, x14;
    float x18;
    int x1C;
    void *geo;
    int x24, x28, x2C, x30, x34, x38;
} LayoutParam;

typedef struct { char b[0x40]; } GeometryPointer;

typedef struct {
    int x0;
    void *x4;
    int x8;
    int xC;
    int x10;
    void *lwsGroup; /* 0x14 */
    int x18;
    int x1C;
    int x20;
    void (*initLws)(unsigned char *);
    int *groups; /* 0x28 */
} ScriptAnimationGlobalBaseInfo;

typedef struct { int x0; int group; } LayoutSubDef;
typedef struct { int x0; int def; int x8; float xC; int x10; int flags; } LwsSubDef;

extern int DldSysUndefSymbol;
extern ScriptAnimationGlobalBaseInfo info;
extern LayoutVec IdentityQuaternion;
extern LayoutVec ZeroPoint;
extern LayoutVec ZeroVector;
extern LayoutVec All1Vector;

extern void *initAnimDefSegOneElement(AnimDef *);
extern AnimHeader *GetAnimationDefClass(void *);
extern AnimHolder *initAnimationObjResource(int *);
extern void *iosMallocAlign(void *, int, int);
extern void InitJudgeVolumeClass(void *, int *, void *);
extern void InitAnimationClass(AnimClass *, void *);
extern void *fsEffectCreateSetScriptWithPlayMode(void *, unsigned char *, void *, char *);
extern void SetGeometryPointerNodePosState(GeometryPointer *, unsigned char *, int, LayoutVec *, LayoutVec *);
extern int GetObjectAnimationFloatFrame(ObjectFrame *, ObjectAnimation *, int, float, float);
extern unsigned char *initLayoutObj(char *, void *, void *, LayoutParam *);
extern void updateObjectGeo(unsigned char *, unsigned char *, int, ObjectFrame *, int, int, float, int);
extern unsigned char *initScriptLwsorientObj(int, void *, LwsSubDef *, LayoutParam *, int, void *, int,
                                             unsigned char *, int);
extern unsigned char *initScriptLayoutObj(void *, LayoutSubDef *, LayoutParam *, int, int, unsigned char *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *GetTwoWayLinkNext(void *);
extern void *GetTwoWayLinkData(void *);
extern void *AddCollMan(void *, void *, int);
extern void *AddGlLightMan(void *, void *, int);
extern void *AddGaLightMan(void *, void *, int);
extern void ForceFogColFlagEnvelope(void *);
extern void ForceGlobalLightFlagEnvelope(void *);
extern void ForceGameLightFlagEnvelope(void *);
extern void EntryScriptAnimationObjJudgeVolumeGroup(unsigned char *, void *);
extern void GlobalLightConsistencyWorkGrp();
extern int PlayScriptAnimationSequence(unsigned char *, int, int, int);
extern void func_00087E40(unsigned char *);
extern void func_00088258(unsigned char *);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

static inline ScriptAnimClass *scriptClass(unsigned char *object)
{
    return object[8] == 0xD ? (ScriptAnimClass *)(object + 0x20) : 0;
}

/* The empty asm keeps cse from folding the float conversion's shift into this one (as in GetMotionStretchRatio). */
static inline float stretchRatio(ObjectAnimation *animation)
{
    float ratio = 1.0f;
    unsigned int stretch = animation->frames >> 20;

    __asm__("" : "+r"(stretch));
    if (stretch != 0)
        ratio = stretch * (1.0f / 4096.0f);
    return ratio;
}

static inline void setRatio(AnimClass *anim, ObjectAnimation *animation)
{
    float ratio = stretchRatio(animation);

    anim->ratio = ratio;
    anim->inverseRatio = 1.0f / ratio;
}

static inline void vecMul(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* updateLayoutGeo without its path for other nodes, whose locals m, q and p still take up the frame. */
static inline void updateLayoutGeo(LayoutObjClass *layout, unsigned char *target, int node, ObjectFrame *frame,
                                   float dt)
{
    LayoutMatrix m;
    LayoutVec q;
    LayoutVec p;
    LayoutVec s;
    LayoutVec *pos;
    LayoutVec *quat;
    s128 *rot;
    LayoutVec *out;
    LayoutObjClass *l;
    s128 *nq;
    LayoutMatrix *mtx;

    UpdateLayoutClassPastSimpleGeometry(layout);
    rot = layout->quat;
    pos = &frame->pos;
    out = layout->worldPos;
    quat = &frame->quat;
    l = GetLayoutClass(target);
    nq = l->nodeQuats + node;
    mtx = l->nodes + node;
    vu0_quatMul(rot, nq, quat);
    vu0_normalize4(rot);
    vu0_apply(out, mtx, pos);
    vecMul(&s, &GetLayoutClass(target)->scale, &frame->scale);
    SetLayoutClassScaleElem(layout, &s, 1);
    UpdateLayoutClassSimpleGeometry(layout, dt);
}

static inline void setParam(LayoutParam *p, GeometryPointer *geo, int x2C)
{
    p->x0 = 0;
    p->x4 = 0;
    p->x8 = 0;
    p->xC = 0;
    p->x10 = 0;
    p->x14 = 0;
    p->geo = geo;
    p->x1C = 1;
    p->x18 = 0.0f;
    p->x24 = 0;
    p->x28 = 0;
    p->x2C = x2C;
    p->x30 = 0;
    p->x34 = 2;
    p->x38 = 0;
}

static inline void startEffect(void *heap, unsigned char *obj, int *effect, ScriptAnimClass *cls)
{
    if (effect != 0 && dldElement(effect) != 0) {
        char *playMode = &cls->playMode;

        fsEffectCreateSetScriptWithPlayMode(heap, obj, dldElement(effect), playMode);
    }
}

static void func_0008A6A8(ScriptAnimParam *def, unsigned char *obj, void *heap)
{
    ScriptAnimClass *cls = scriptClass(obj);
    AnimHeader *hdr;
    LayoutObjClass *layout;
    int n;
    ObjectAnimation *animation;
    void *volume;
    int i;
    int *ref;
    void *judge;
    int j;
    int mode;
    GeometryPointer geo;
    LayoutParam param;

    hdr = GetAnimationDefClass(initAnimDefSegOneElement(def->def));
    cls->header = hdr;
    layout = GetLayoutClass(obj);
    n = hdr->n;
    ref = &def->def->volume;
    judge = dldElement(ref);
    animation = initAnimationObjResource(&hdr->res->animation)->animation;
    cls->holder = initAnimationObjResource(&hdr->res->animation);
    cls->animation = animation;
    cls->x340 = 0;
    cls->x365 = def->xBC;
    if (judge != 0) {
        cls->volume = iosMallocAlign(*(void **)obj, 0xC, 4);
        InitJudgeVolumeClass(cls->volume, ref, *(void **)obj);
    } else {
        cls->volume = 0;
    }
    cls->subs = iosMallocAlign(*(void **)obj, n * 8, 4);
    cls->def = def->def;
    InitAnimationClass(&cls->anim, 0);
    setRatio(&cls->anim, animation);
    cls->x344 = def->xA8;
    cls->x348 = 0;
    cls->clothCount = 0;
    cls->x358 = 0;
    cls->x35C = 0;
    cls->x360 = 0;
    cls->x367 = (def->def->flags >> 13) & 1;
    cls->x350 = -1;
    startEffect(heap, obj, &cls->def->effect, cls);
    volume = cls->volume;
    SetGeometryPointerNodePosState(&geo, obj, 0, &IdentityQuaternion, &ZeroPoint);
    setParam(&param, &geo, 0);
    for (i = 0; i < n; i++) {
        unsigned char *child = 0;
        ObjectFrame frame;
        int type = hdr->subs[i].type;

        GetObjectAnimationFloatFrame(&frame, animation, i, 0.0f, 0.0f);
        cls->subs[i].sub = 0;
        switch (type) {
        case 1:
        case 5:
            if (hdr->subs[i].param != 0) {
                int id = hdr->subs[i].param;

                if (id & 0x80000000) {
                    LwsSubDef *lws = (LwsSubDef *)(id & 0x3FFFFFFF);
                    ObjectFrame f;

                    GetObjectAnimationFloatFrame(&f, animation, i, 0.0f, 0.0f);
                    child = initLayoutObj("scranim_lwsori_parent", heap, 0, &param);
                    updateObjectGeo(child, obj, 0, &f, 0, 0, 0.0f, 0);
                    {
                        LayoutParam p;
                        GeometryPointer g;
                        unsigned char *sub;
                        LayoutSubDef *e;

                        SetGeometryPointerNodePosState(&g, child, 0, &IdentityQuaternion, &ZeroPoint);
                        setParam(&p, &g, 1);
                        sub = initScriptLwsorientObj(info.x10, heap, lws, &p, info.x1C, info.x4, info.x18, obj, 1);
                        isysAddGroupWithLinkParam(sub, info.lwsGroup, 0, 0);
                        e = dldElement(&lws->def);
                        if (e->group != 5)
                            isysAddGroupWithLinkParam(sub, &info.groups[e->group], 0, 0);
                        if (lws->flags & 1)
                            info.initLws(sub);
                        GetLayoutClass(child)->collisionGroup =
                            GetTwoWayLinkData(GetTwoWayLinkNext(&GetLayoutClass(child)->childLink));
                    }
                } else if (id & 0x40000000) {
                    LayoutSubDef *lay = (LayoutSubDef *)(id & 0x3FFFFFFF);
                    ObjectFrame f;

                    GetObjectAnimationFloatFrame(&f, animation, i, 0.0f, 0.0f);
                    child = initLayoutObj("scranim_sclay_parent", heap, 0, &param);
                    updateObjectGeo(child, obj, 0, &f, 0, 0, 0.0f, 0);
                    {
                        LayoutParam p;
                        GeometryPointer g;
                        unsigned char *sub;

                        SetGeometryPointerNodePosState(&g, child, 0, &IdentityQuaternion, &ZeroPoint);
                        setParam(&p, &g, 1);
                        sub = initScriptLayoutObj(heap, lay, &p, 0, info.x1C, obj, 1);
                        if (lay->group != 5)
                            isysAddGroupWithLinkParam(sub, &info.groups[lay->group], 0, 0);
                    }
                } else {
                    child = initLayoutObj("scranim_subobj", heap, (void *)id, &param);
                }
                if (child != 0) {
                    LayoutObjClass *l = GetLayoutClass(child);

                    if (l->collision != 0) {
                        updateLayoutGeo(l, obj, 0, &frame, 0.0f);
                        updateLayoutGeo(l, obj, 0, &frame, 0.0f);
                    }
                    if (l->hasCloth != 0)
                        cls->clothCount++;
                }
            }
            break;
        case 14:
            child = initLayoutObj("scranim_subobj_root", heap, 0, &param);
            break;
        case 9:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_other", heap, 0, &param);
                GetLayoutClass(child)->scale.q = layout->scale.q;
            }
            break;
        case 2:
        case 3:
        case 4:
        case 6:
        case 7:
        case 10:
        case 11:
        case 12:
        case 13:
        case 39:
        case 40:
        case 41:
        case 42:
        case 43:
        case 44:
        case 45:
        case 46:
        case 47:
        case 48:
            if (hdr->subs[i].param != 0)
                child = initLayoutObj("scranim_subobj", heap, 0, &param);
            break;
        case 30:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_waterenter", heap, 0, &param);
                GetLayoutClass(child)->scale.q = All1Vector.q;
            }
            break;
        case 29:
        case 31:
            if (hdr->subs[i].param != 0) {
                child = initLayoutObj("scranim_subobj_waterrel/col", heap, 0, &param);
                GetLayoutClass(child)->scale.q = ZeroVector.q;
            }
            break;
        case 15:
        case 16:
        case 18:
        case 19:
        case 20:
        case 21:
        case 32:
            cls->subs[i].sub = AddCollMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].sub != 0)
                ForceFogColFlagEnvelope(cls->subs[i].sub);
            break;
        case 17:
            vu0_quatMul(&frame.quat, layout->quat, &frame.quat);
            vu0_apply(&frame.pos, layout->matrices, &frame.pos);
            cls->subs[i].sub = AddCollMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].sub != 0)
                ForceFogColFlagEnvelope(cls->subs[i].sub);
            break;
        case 24:
            vu0_quatMul(&frame.quat, layout->quat, &frame.quat);
            vu0_apply(&frame.pos, layout->matrices, &frame.pos);
            /* fall through */
        case 22:
        case 23:
        case 25:
        case 26:
            cls->subs[i].sub = AddGlLightMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].sub != 0)
                ForceGlobalLightFlagEnvelope(cls->subs[i].sub);
            break;
        case 27:
        case 28:
        case 33:
        case 34:
        case 35:
            cls->subs[i].sub = AddGaLightMan(&animation->nodes[i], &frame, hdr->subs[i].param);
            if (layout->hasParent != 0 && cls->subs[i].sub != 0)
                ForceGameLightFlagEnvelope(cls->subs[i].sub);
            break;
        }
        if (child != 0 && def->group != 0)
            isysAddGroupWithLinkParam(child, def->group, 0, 0);
        cls->subs[i].child = child;
    }
    if (volume != 0)
        EntryScriptAnimationObjJudgeVolumeGroup(obj, volume);
    GlobalLightConsistencyWorkGrp();
    if (cls->clothCount != 0) {
        unsigned char **out = cls->cloths = iosMallocAlign(heap, cls->clothCount * 4, 4);
        int k = 0;

        for (j = 0; j < n; j++) {
            unsigned char *child = cls->subs[j].child;

            if (child != 0 && GetLayoutClass(child)->hasCloth != 0)
                out[k++] = child;
        }
    } else {
        cls->cloths = 0;
    }
    mode = def->second != 0 ? hdr->playMode2 : hdr->playMode;
    if (def->play != 0) {
        /* Pinned: loads hdr into $a0 before the test, whose delay slot it fills. */
        register AnimHeader *h asm("$4") = hdr;

        if (mode != 1) {
            PlayScriptAnimationSequence(obj, def->playArg, h->start != 0 ? h->start - h->sequences : -1, mode);
            return;
        }
    }
    func_00087E40(obj);
    func_00088258(obj);
}
