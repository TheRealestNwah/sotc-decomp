#include "port.h"
#include "common.h"
#include "vu0.h"
#include "manager/anime_table_info.h"
#include "manager/geometry_pointer.h"
#include "manager/layoutobj.h"

/* aligned(8): the position is copied as two doublewords. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Pos;

extern DldTable *DldSysUndefSymbol;
extern DldDefinition _SeList[], _RandomSE[], _SECondKind[], _PackageSE[], _EffKind[], _RandomEffKind[];
extern DldDefinition _PackageEFF[], _EffCondKind[], _ShockList[], _ScriptAnimationObjDef[], _ControlDef[];
extern char *ControlDef_ELSE_ALWAYS;
extern char *SeList_dummy;
extern int *GPConditionCheckType_UNDERWATER;

/* The current object, its character class and geometry pointer, and the kick arguments. */
extern int D_00139F70;
extern unsigned char D_00139F74[];
extern unsigned char *D_00139F78;
extern AnimeCharacter *D_00139F7C;
extern GeometryPointer *D_00139F80;
extern int D_00139F84;
extern void *D_00139F88;
extern Vec4 D_00139F90;
extern Vec4 B_0015E420; /* scale */
extern Vec4 B_0015E430; /* position */
extern Vec4 B_0015E440; /* quaternion */
extern float IdentityQuaternion[];
extern char ZeroPoint[];
extern char XUnitVector[], YUnitVector[], ZUnitVector[];
extern s128 All1Vector;
extern unsigned char RO_00141E70[];

extern int rand(void);
extern void iosJumpRecoverPoint(void *, ...);
extern AnimeCharacter *GetCharacterClass(unsigned char *);
extern void GetControlCheckStatusFromGP(void *, GeometryPointer *);
extern int CheckControlDefByStatus(void *, void *);
extern int CheckControlDef(unsigned char *, AnimeCharacter *, char *, void *);
extern int execCondition(unsigned char *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SetGeometryPointerNodePosState(GeometryPointer *, unsigned char *, int, void *, void *);
extern void SetGeometryPointerNodePosStateGlobalRot(GeometryPointer *, unsigned char *, int, void *, void *);
extern int charrootdyn_checkUnderWater(Vec4 *, Vec4 *, int *, void *, float);
extern int SequenceKickSE(char *, GeometryPointer *);
extern int SequenceKickParticle(char *, GeometryPointer *);
extern int kickLWS(char *, unsigned char *, int, int, void *, GeometryPointer *);
extern void shockRequestCalcVol(char *, Vec4 *);

static int func_000EC410(DldRef *list, void *ctx);
static int func_000EC698(DldRef *list, void *ctx);
static void func_000EC988(GeometryPointer *geo, EffKindDef *def);
static int func_000ECCF8(EffKindDef *def, void *ctx);
static DldRef *func_000ED160(DldRef *ref);
static DldRef *func_000ED3C0(DldRef *ref);
static int func_000ED618(DldRef *ref, void *ctx);

/* The table a reference belongs to, or 0 while it is unresolved. */
static inline DldTable *dldTable(DldRef *ref)
{
    int off = *ref & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)ref - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t : 0;
}

/* Resolves a reference to its target address. */
static inline char *dldEntry(DldRef *ref)
{
    DldRef v = *ref;
    int off = v & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)ref - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t->data + ((v >> 18) & 0xFFF) * t->definition->size : 0;
}

/* p, count and unset are initialised as statements before the first walk and the walk advances p before count (init
 * move order). The second walk indexes first[i] so the giv fills the blez delay slot. The no-op w++/w-- pair moves the
 * giv init ahead of the two hoisted lui. */
static int func_000EC410(DldRef *list, void *ctx)
{
    RandomEntry *first = (RandomEntry *)dldEntry(list);
    RandomEntry *p;
    float remaining = 100.0f;
    float share;
    float acc;
    float r;
    int count;
    int unset;
    int i;

    p = first;
    count = 0;
    unset = 0;
    for (; dldEntry(&p->ref) != 0;) {
        if (p->weight < 0.0f)
            unset++;
        else
            remaining -= p->weight;
        p++;
        count++;
    }
    r = (float)(rand() & 0xFFFF) * 0.0000152587890625f;
    acc = 0.0f;
    share = 0.0f;
    if (remaining >= 0.0f && unset != 0 && !(remaining < 0.0f))
        share = remaining / (float)unset;
    for (i = 0; i < count; i++) {
        float w = share;
        if (!(first[i].weight < 0.0f))
            w = first[i].weight;
        acc += w * 0.01f;
        if (r < acc) {
            w++;
            w--;
            if (dldEntry(&first[i].ref) == (char *)first)
                iosJumpRecoverPoint(RO_00141E70);
#ifdef TARGET_PC
            return func_000ED618(&first[i].ref, ctx); /* the sound's handle, which the PS2 leaves in $v0 */
#else
            func_000ED618(&first[i].ref, ctx);
            return;
#endif
        }
    }
#ifdef TARGET_PC
    return func_000ED618(&first->ref, ctx);
#else
    func_000ED618(&first->ref, ctx);
#endif
}

/* Runs the first entry of a SECondKind list whose condition holds (or is ELSE_ALWAYS) and that starts something.
   Both loops share i, set once at the top; the first has to be a while loop with i++ in the body (a for loop
   changes which address gets strength-reduced). */
static int func_000EC698(DldRef *list, void *ctx)
{
    CondEntry *first = (CondEntry *)dldEntry(list);
    char *elseAlways = ControlDef_ELSE_ALWAYS;
    char *e;
    int r;
    int i = 0;

    if (D_00139F7C) {
        while ((e = dldEntry(&first[i].condition)) != 0) {
            CondEntry *ent = &first[i];

            if (e != elseAlways) {
                if (dldTable(&ent->condition)->definition == _ControlDef) {
                    if (CheckControlDef(D_00139F78, D_00139F7C, D_00139F7C->x760, ent) <= 0)
                        goto next;
                } else {
                    if (!execCondition(D_00139F78, ent))
                        goto next;
                }
            }
            r = func_000ED618(&first[i].kick, ctx);
            if (r)
                return r;
        next:;
            i++;
        }
    } else {
        int status[8];
        GeometryPointer *gp;
        GeometryPointer *lgp = 0;
        LayoutObjClass *lc;

        if (D_00139F78) {
            lc = GetLayoutClass(D_00139F78);
            if (lc && lc->hasParent)
                lgp = (GeometryPointer *)lc->geometryPointer;
        }
        if (!lgp)
            gp = D_00139F80;
        else
            gp = lgp;
        if (gp)
            GetControlCheckStatusFromGP(status, gp);
        for (; (e = dldEntry(&first[i].condition)) != 0; i++) {
            if (e != elseAlways) {
                if (!gp)
                    continue;
                if (CheckControlDefByStatus(status, &first[i]) <= 0)
                    continue;
            }
            r = func_000ED618(&first[i].kick, ctx);
            if (r)
                return r;
        }
    }
    return 0;
}

/* dst = src * (rotation by ang about axis). */
static inline void rotQuat(float *dst, float *src, int ang, char *axis)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(r.f, ang, axis);
    vu0_quatMul(dst, src, r.f);
}

static void func_000EC988(GeometryPointer *geo, EffKindDef *def)
{
    Pos pos;
    Vec4 q;
    EffNode *node;
    int idx;

    q.f[0] = -def->x;
    q.f[1] = def->y;
    q.f[2] = -def->z;
    q.f[3] = 1.0f;
    pos = *(Pos *)q.f;
    if (D_00139F80 == 0) {
        node = (EffNode *)dldEntry(&def->node);
        if (node == 0) {
            SetGeometryPointerNodePosState(geo, D_00139F78, -2, IdentityQuaternion, &pos);
        } else {
            rotQuat(q.f, IdentityQuaternion, -(short)(int)(def->rotY * 32768.0f / 180.0f), YUnitVector);
            rotQuat(q.f, q.f, -(short)(int)(def->rotX * 32768.0f / 180.0f), XUnitVector);
            rotQuat(q.f, q.f, (int)(def->rotZ * 32768.0f / 180.0f), ZUnitVector);
            idx = node->id;
            if (def->global != 0) {
                vu0_quatMul(q.f, B_0015E440.f, q.f);
                SetGeometryPointerNodePosStateGlobalRot(geo, D_00139F78, idx, q.f, &pos);
            } else {
                vu0_quatMul(q.f, D_00139F90.f, q.f);
                SetGeometryPointerNodePosState(geo, D_00139F78, idx, q.f, &pos);
            }
        }
    } else {
        CopyGeometryPointer(geo, D_00139F80);
    }
}

static inline int underWater(GeometryPointer *geo)
{
    Vec4 pos;
    Vec4 out;
    int *p;
    AnimeCharacter *c;
    AnimeCharacter *c2;

    GetGeometryPointerPosition(&pos, geo);
    c = GetCharacterClass(D_00139F78);
    c2 = GetCharacterClass(D_00139F78);
    p = c->xE38 + c2->x370;
    return charrootdyn_checkUnderWater(&out, &pos, p, GetCharacterClass(D_00139F78)->xE20, 0.0f);
}

/* Kicks the sound, LWS animation, shock or particle a definition targets, if its condition (underwater check) passes.
 * ok is pinned to v1 and the empty asm in the else arm keeps the bnez/li 1/li 0 form instead of sltu. Returning a zero
 * local (set just before the ok test) fixes the beqz delay slot and the branch layout; the outer return passes it to
 * an empty asm so it compiles to move v0,zero. */
static int func_000ECCF8(EffKindDef *def, void *ctx)
{
    GeometryPointer geo;
    char *cond;
    register unsigned EE_LONG ok REGPIN("$3");
    int zero;

    if (dldEntry(&def->target) != 0) {
        func_000EC988(&geo, def);
        cond = dldEntry(&def->condition);
        ok = 1;
        if (cond != 0) {
            if ((int *)cond == GPConditionCheckType_UNDERWATER) {
                if (underWater(&geo)) {
                    ok = 1;
                } else {
                    ASM_BARRIER("");
                    ok = 0;
                }
            } else {
                ok = 0;
            }
        }
        zero = 0;
        if (ok) {
            if (dldTable(&def->target)->definition == _SeList) {
                return SequenceKickSE(dldEntry(&def->target), &geo);
            }
            if (dldTable(&def->target)->definition == _ScriptAnimationObjDef) {
                return kickLWS(dldEntry(&def->target), D_00139F78, D_00139F84, zero, D_00139F88, &geo);
            }
            if (dldTable(&def->target)->definition == _ShockList) {
                Vec4 pos2;

                GetGeometryPointerPosition(&pos2, &geo);
                shockRequestCalcVol(dldEntry(&def->target), &pos2);
                return zero;
            }
            return SequenceKickParticle(dldEntry(&def->target), &geo);
        }
        return zero;
    }
    zero = 0;
    ASM_BARRIER("" :: "r"(zero));
    return zero;
}

static DldRef *func_000ED160(DldRef *ref)
{
    CondEntry *arr = (CondEntry *)dldEntry(ref);
    char *elseAlways = ControlDef_ELSE_ALWAYS;
    int j = 0;
    char *def;
    LayoutObjClass *lc;
    GeometryPointer *lgp;
    GeometryPointer *gp;
    int status[8];

    if (D_00139F7C != 0) {
        int i = 0;
        for (; (def = dldEntry(&arr[i].condition)) != 0; i++) {
            if (def != elseAlways) {
                if (CheckControlDef(D_00139F78, D_00139F7C, D_00139F7C->x760, &arr[i].condition) <= 0)
                    continue;
            }
            return &arr[i].kick;
        }
        return 0;
    }
    lgp = 0;
    if (D_00139F78 != 0) {
        lc = GetLayoutClass(D_00139F78);
        if (lc != 0 && lc->hasParent != 0)
            lgp = (GeometryPointer *)lc->geometryPointer;
    }
    if (!lgp)
        gp = D_00139F80;
    else
        gp = lgp;
    if (gp != 0)
        GetControlCheckStatusFromGP(status, gp);
    for (; (def = dldEntry(&arr[j].condition)) != 0; j++) {
        if (def != elseAlways) {
            if (!gp)
                continue;
            if (CheckControlDefByStatus(status, &arr[j].condition) <= 0)
                continue;
        }
        return &arr[j].kick;
    }
    return 0;
}

/* Weighted random pick from a list of RandomEntry ending at a null reference: non-negative weights are subtracted
 * from 100, negative ones share the rest; returns the entry the random number falls in (assert if it resolves to the
 * list itself). The assert test goes through an unsigned short temp and the return recomputes the address: together
 * they place the assert string's lui after p = arr. */
static DldRef *func_000ED3C0(DldRef *ref)
{
    char *arr = dldEntry(ref);
    RandomEntry *p;
    RandomEntry *q;
    float rest = 100.0f;
    int n;
    int neg;
    int i;
    unsigned short hit;

    q = (RandomEntry *)arr;
    n = 0;
    neg = 0;
    for (; dldEntry(&q->ref) != 0; q++, n++) {
        float w = q->weight;

        if (w < 0.0f)
            neg++;
        else
            rest -= w;
    }
    {
        float r = (float)(rand() & 0xFFFF) * (1.0f / 65536.0f);
        float share = 0.0f;
        float acc = 0.0f;

        if (0.0f <= rest && neg != 0 && !(rest < 0.0f))
            share = rest / (float)neg;
        for (i = 0; i < n; i++) {
            float w;
            float x;

            p = (RandomEntry *)arr + i;
            w = p->weight;
            x = share;
            if (!(w < 0.0f))
                x = w;
            acc += x * 0.01f;
            if (r < acc) {
                if (hit = dldEntry(&p->ref) == arr)
                    iosJumpRecoverPoint("\274\253\270\312\273\262\276\310\244\362\244\267\244\306\244\353\n");
                return &((RandomEntry *)arr + i)->ref;
            }
        }
    }
    return (DldRef *)arr;
}

/* dldEntry returning through one variable; its empty asms reproduce the Original's branch delay slots. */
static inline char *dldEntry2(DldRef *ref)
{
    DldRef v = *ref;
    unsigned int off = v & 0x3FFFF;
    DldTable *table;
    char *entry;

    if (off)
        table = *(DldTable **)((char *)ref - off);
    else
        table = 0;
    if (table != 0) {
        ASM_BARRIER("");
        if (table != DldSysUndefSymbol) {
            ASM_BARRIER("");
            entry = table->data + ((v >> 18) & 0xFFF) * table->definition->size;
            goto out;
        }
    }
    entry = 0;
out:
    return entry;
}

/* Dispatches a reference by its definition type to the matching kick routine. The $2 clobber before func_000ED160
 * reproduces a branch delay slot. */
static int func_000ED618(DldRef *ref, void *ctx)
{
    union {
        GeometryPointer gp;
        Vec4 v;
    } buf;

    if (dldTable(ref)->definition == _SeList) {
        char *se = dldEntry(ref);
        int ret = 0;
        if (se != SeList_dummy) {
            if (D_00139F80 == 0)
                SetGeometryPointerNodePosState(&buf.gp, D_00139F78, 0, IdentityQuaternion, ZeroPoint);
            else
                CopyGeometryPointer(&buf.gp, D_00139F80);
            ret = SequenceKickSE(se, &buf.gp);
        }
        return ret;
    }
    if (dldTable(ref)->definition == _RandomSE)
        return func_000EC410(ref, ctx);
    if (dldTable(ref)->definition == _SECondKind)
        return func_000EC698(ref, ctx);
    if (dldTable(ref)->definition == _PackageSE) {
        DldRef *list = (DldRef *)dldEntry(ref);
        DldRef *p = list;

        while (dldEntry(p))
            func_000ED618(p++, ctx);
        return 0;
    }
    if (dldTable(ref)->definition == _EffKind)
        return func_000ECCF8((EffKindDef *)dldEntry2(ref), ctx);
    if (dldTable(ref)->definition == _RandomEffKind)
        return func_000ED618(func_000ED3C0(ref), ctx);
    if (dldTable(ref)->definition == _PackageEFF) {
        DldRef *list = (DldRef *)dldEntry(ref);
        DldRef *p = list;

        while (dldEntry(p))
            func_000ED618(p++, ctx);
        return 0;
    }
    if (dldTable(ref)->definition == _EffCondKind) {
        ASM_BARRIER("" : : : "$2");
        return func_000ED618(func_000ED160(ref), ctx);
    }
    if (dldTable(ref)->definition == _ShockList) {
        if (D_00139F80)
            GetGeometryPointerPosition(&buf.v, D_00139F80);
        else
            buf.v.q = B_0015E430.q;
        shockRequestCalcVol(dldEntry(ref), &buf.v);
        return 0;
    }
    if (dldTable(ref)->definition == _ScriptAnimationObjDef)
        return kickLWS(dldEntry(ref), D_00139F78, D_00139F84, 0, D_00139F88, D_00139F80);
    return 0;
}

static inline void setCurrent(unsigned char *object)
{
    LayoutObjClass *layout = GetLayoutClass(object);
    D_00139F78 = object;
    D_00139F7C = GetCharacterClass(object);
    B_0015E430.q = layout->worldPos->q;
    B_0015E440.q = *layout->quat;
    B_0015E420.q = layout->scale.q;
    D_00139F84 = (int)object;
    D_00139F88 = 0;
    D_00139F80 = 0;
}

/* Advances both anime tables of info up to time, running each entry whose time has passed. */
void ExecAnimeTableInfo(AnimeTableInfo *info, unsigned char *object, float time)
{
    AnimeEntry *p;

    if (info->flag0 != 0) {
        setCurrent(object);
        p = info->entries0;
        if (p != 0) {
            while (dldEntry(&p->ref) != 0) {
                if (time < p->time) {
                    info->entries0 = p;
                    goto next;
                }
                func_000ED618(&p->ref, 0);
                p++;
            }
            info->entries0 = 0;
        }
    }
next:
    if (info->flag1 != 0) {
        setCurrent(object);
        p = info->entries1;
        if (p != 0) {
            while (dldEntry(&p->ref) != 0) {
                if (time < p->time) {
                    info->entries1 = p;
                    return;
                }
                func_000ED618(&p->ref, 0);
                p++;
            }
            info->entries1 = 0;
        }
    }
}

static inline char *resolveNullable(DldRef *h)
{
    if (h != 0) {
        return dldEntry(h);
    }
    return 0;
}

/* Points the frame table at its two lists and their first entries. */
void ResetAnimeFrameTableInfo(AnimeFrameTable *table, DldRef *frames, DldRef *entries)
{
    table->frames = frames;
    table->frameData = resolveNullable(frames);
    table->entries = entries;
    table->entryData = resolveNullable(entries);
}

/* Sets the current object (or, without one, the geometry pointer's position and rotation) and runs ref. */
void ExecEff(DldRef *ref, unsigned char *obj, int arg, void *group, GeometryPointer *geom)
{
    if (obj != 0) {
        LayoutObjClass *l = GetLayoutClass(obj);

        D_00139F78 = obj;
        D_00139F7C = GetCharacterClass(obj);
        B_0015E430.q = l->worldPos->q;
        B_0015E440.q = *l->quat;
        B_0015E420.q = l->scale.q;
        D_00139F84 = arg;
        D_00139F88 = group;
        D_00139F80 = geom;
    } else {
        QuatPos qp;

        GetGeometryPointerQuatPos(&qp, geom);
        B_0015E430.q = qp.pos.q;
        B_0015E440.q = qp.quat.q;
        B_0015E420.q = All1Vector;
        D_00139F78 = 0;
        D_00139F7C = 0;
        D_00139F84 = arg;
        D_00139F88 = group;
        D_00139F80 = geom;
    }
    func_000ED618(ref, 0);
}

void *getSETriggerTestMode(void)
{
    return D_00139F74;
}

void AnimeTableInfoDebugMode(int mode)
{
    D_00139F70 = mode;
}
