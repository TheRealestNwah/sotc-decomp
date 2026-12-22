/* Thread that runs every arrow in flight: moves it, tests for hits, plays the effect for what it struck, and handles sinking and floating in water. State: 0 flying, 1 bounced, 2/5 stuck, 4 exploded, 6 rising to the surface, 8 falling off, 9 finished. */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef union {
    struct { float x, y, z, w; } v;
    float f[4];
    s128 q;
} Vec4;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

typedef struct Arrow {
    Vec4 rot;
    Vec4 hitRot;
    Vec4 x20;
    Vec4 vel;
    float time;
    float x44;
    int kind;
    int result;
    char geom[0x40];
    int bubble;
    void *obj;
    float timer;
    int bubbleKeep;
    short state;
    short xA2;
    short xA4;
    short inWater;
    short xA8;
    short xAA;
    int turning;
    float xB0;
    float waterY;
    float startY;
    float spin;
    struct Arrow *next;
    char padC4[0xC];
} Arrow;

typedef struct { int count; Arrow *head; Arrow *tail; } ArrowList;
typedef struct { Arrow pool[25]; ArrowList active; ArrowList free; int expHit; } ArrowMgr;

typedef struct {
    char pad0[0x30];
    Vec4 vel;
    char pad40[0x124 - 0x40];
    int x124;
    char pad128[0x134 - 0x128];
    Vec4 *pos;
    Vec4 *old;
    Vec4 *rot;
    char pad140[0x158 - 0x140];
    float *mtx;
} Layout;

typedef struct {
    char pad0[0x180];
    float dt;
    float rate;
    char pad188[8];
    float x190;
    char pad194[0x260 - 0x194];
    int x260[20];
    int x2B0[4];
} GcGlobal;

extern GcGlobal gcGlobalVar;
extern ArrowMgr B_001889A0;
extern Vec4 YUnitVector, XUnitVector, IdentityQuaternion;
extern char ZeroPoint[];
extern int ScriptRequestEffectDef_BOWHIT, ScriptRequestEffectDef_HARPOONHIT;
extern int ScriptAnimationObjDef_ARROW_REBOUND, ScriptAnimationObjDef_ARROW_HIT;
extern int ScriptAnimationObjDef_HARPOON_REBOUND, ScriptAnimationObjDef_HARPOON_HIT;
extern int ScriptAnimationObjDef_ARROW_SOUND_REBOUND;
extern void *isysGetThisSubThread(void);
extern Layout *GetLayoutClass(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void *SCRGetFirstObj(void *);
extern void getArrowPos(void *, void *);
extern void getArrowInfo(void *, int);
extern int SCRGetCollisionCallBack(void *, void *, void *, void *, int (*)(void *), int);
extern int arrowFilter(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void ExecEff(int, int, void *, int, void *);
extern void ConvertGeometryPointerZNormalMode(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern void isysRequestDeleteObj(int);
extern unsigned long nico_GetGeometryPointerAttr(void *);
extern void *GetGeometryPointerObject(void *);
extern int SendCharaAttackMsg(void *, void *, void *, int, float);
extern int _SCRSetupLWS(int, void *, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int *);
extern char *GetScriptAnimationClass(int);
extern void SCRSetLWSGeometry(int, int, void *, void *);
extern void SetLayoutObjAccessSwitchThisObjOnly(void *, int);
extern float iosGetRandom(void);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetStabYRotQuaternion(void *, void *);
extern void EnableArrowWater(void *);
extern int memcmp(const void *, const void *, unsigned int);
extern void GetScaleQuaternion(void *, void *, float);
extern void GetLimitationQuaternion(void *, void *, float);
extern void GetAdjustQuaternion(void *, void *, float);
extern float iosGetACosfExact(float);
extern float getValueInterp(float, float, float, float);
extern float getRatioFromInterp(float, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void scrRunM(int);
static void func_000347C8(Arrow *a);
static void func_000346D8(void *obj, Arrow *a);
static void func_000347E8(Arrow *a);
static void func_000346C8(Arrow *a);
static int func_00034880(void *geometry, void *a, void *b, void *c);
static void func_00033B10(Arrow *a, void *geometry);
static void func_000348C0(Arrow *a);
static void func_00033C48(Arrow *a);
static void func_000317C8(Arrow *a);

static inline void vecMove(void *d, void *v, void *b, float s)
{
    __asm__ __volatile__("lqc2 vf7, 0x0(%2)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf5\n"
                         "vmulx.xyzw vf6, vf4, vf5x\n"
                         "vadd.xyzw vf5, vf6, vf7\n"
                         "vmove.w vf5, vf0\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(v), "r"(b), "f"(s) : "$8", "memory");
}

static inline void quatToMatrix(void *out, void *quat, void *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quat), "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%1)\n"
                         : : "r"(pos), "r"(out) : "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void quatRotY(void *dst, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
}

static inline void quatIdentity(void *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
}

static inline void quatNormalize(void *dst, void *src)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void lerpNorm(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    lerp4(out, a, b, t);
    quatNormalize(out, out);
}

/* out = normalize(lerp(b, a, t)) the short way round. TMP is a scratch copy of b, negated when it points away from a.
   A macro because the Original addresses the scratch vector directly here but through a pointer in the final step. */
#define BLEND(out, a, b, t, tmp) \
    { \
        union { float f; int i; } d_; \
        Vec4 *to_ = &(tmp); \
        Vec4 *from_ = a; \
        Vec4 *out_ = out; \
        (tmp).q = (b)->q; \
        d_.f = dot4(from_, &(tmp)); \
        if (d_.i < 0) \
            vu0_scale4(&(tmp), &(tmp), -1.0f); \
        lerpNorm(out_, from_, to_, t); \
    }

static inline unsigned long flag(unsigned long b) { return b; }

static inline void setRot(void *q, short angle, void *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(q, -angle, axis);
}
/* All bits of b set in the surface attribute of g? */
#define attrHas(g, b) (at = nico_GetGeometryPointerAttr(g) & flag(b), at == flag(b))

static inline void clearBubble(Arrow *a)
{
    if (a->bubble != 0 && a->bubbleKeep == 0)
        isysRequestDeleteObj(a->bubble);
    a->bubble = 0;
    a->bubbleKeep = 0;
}

static void func_000318E0(void)
{
    Arrow *a;
    unsigned long at;
    Vec4 dir;
    union { char geom[0x40]; Vec4 v[4]; } u;
    Vec4 p;
    Vec4 w;
    Vec4 c;
    void *thread = isysGetThisSubThread();
    Arrow *next;

    for (;;) {
        for (a = B_001889A0.active.head; a != 0; a = next) {
            Layout *lay = GetLayoutClass(a->obj);

            next = a->next;
            a->time += gcGlobalVar.x190;
            if (gcGlobalVar.x190 == 0.0f) {
                if (a->state == 0)
                    func_000346C8(a);
                continue;
            }
        again:
            switch (a->state) {
            case 0: {
                int hit;

                func_000347C8(a);
                if (a->inWater == 0) {
                    float dt = gcGlobalVar.dt;
                    vecMove(lay->pos, &a->vel, lay->old, dt);
                    if (a->x44 * a->xB0 < a->time) {
                        a->xA4 = 1;
                        a->vel.v.y += dt * -14.699999f;
                    }
                    vu0_normalize3(&dir, &a->vel);
                    GetQuaternionByAxisDirZY(a, &dir, &YUnitVector);
                } else {
                    vu0_scale3(&a->vel, &a->vel, 0.3f);
                    vecMove(lay->pos, &a->vel, lay->old, gcGlobalVar.dt);
                }
                getArrowPos(SCRGetFirstObj(gcGlobalVar.x2B0), lay->pos);
                getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 1);
                hit = SCRGetCollisionCallBack(a->geom, lay->old, lay->pos, gcGlobalVar.x260, arrowFilter, 0);
                if (a->inWater == 0) {
                    if (hit != 0)
                        GetGeometryPointerPosition(&p, a->geom);
                    else
                        p.q = lay->pos->q;
                    if (func_00034880(u.geom, lay->old, &p, gcGlobalVar.x260) != 0) {
                        if (a->kind == 5)
                            ExecEff(ScriptRequestEffectDef_HARPOONHIT, 0, thread, 0, u.geom);
                        else
                            ExecEff(ScriptRequestEffectDef_BOWHIT, 0, thread, 0, u.geom);
                        func_00033B10(a, u.geom);
                    }
                }
                if (hit != 0) {

                    ConvertGeometryPointerZNormalMode(a->geom, a->geom);
                    if (a->kind == 5)
                        ExecEff(ScriptRequestEffectDef_HARPOONHIT, 0, thread, 0, a->geom);
                    else
                        ExecEff(ScriptRequestEffectDef_BOWHIT, 0, thread, 0, a->geom);
                    a->result = 0;
                    GetGeometryPointerQuaternion(&u.v[0], a->geom);
                    GetGeometryPointerPosition(&u.v[1], a->geom);
                    DivQuaternion(&a->hitRot, a, &u.v[0]);
                    quatNormalize(&a->hitRot, &a->hitRot);
                    clearBubble(a);
                    if (attrHas(a->geom, 1)) {
                        if (a->inWater == 0) {
                            if (a->kind == 4 || a->kind == 6) {
                                if ((at = nico_GetGeometryPointerAttr(a->geom) & flag(0xF800UL << 20)) != flag(0xB000UL << 19)) {
                                    if (a->kind == 4)
                                        SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 1, a->xA4);
                                    else
                                        SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 3, a->xA4);
                                    if (attrHas(a->geom, 8))
                                        a->result = 1;
                                }
                            } else if (a->kind == 5 || a->kind == 7) {
                                if (a->kind == 5)
                                    SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 2, -1.0f);
                                else
                                    SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 4, -1.0f);
                                if (attrHas(a->geom, 8))
                                    a->result = 1;
                            }
                        }
                    } else if (attrHas(a->geom, 8)) {
                        if (a->kind == 4)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 1, -1.0f);
                        else if (a->kind == 6)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 3, -1.0f);
                        else if (a->kind == 7)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 4, -1.0f);
                        else if (a->kind == 5)
                            SendCharaAttackMsg(a->obj, GetGeometryPointerObject(a->geom), a->geom, 2, -1.0f);
                        a->result = 1;
                    } else {
                        switch (nico_GetGeometryPointerAttr(a->geom) & 0x7C00) {
                        case 0x800:
                        case 0x1800:
                        case 0x1C00:
                        case 0x2000:
                        case 0x2800:
                        case 0x3800:
                        case 0x4000:
                            a->result = 1;
                            break;
                        }
                    }
                    if (a->kind == 4) {
                        switch (a->result) {
                        case 0:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_ARROW_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        case 1:
                            a->bubble = _SCRSetupLWS(ScriptAnimationObjDef_ARROW_HIT, a->geom, ZeroPoint, &a->hitRot, 0);
                            _SCRStartLWS(a->bubble, -1, 3, &a->bubbleKeep);
                            break;
                        }
                    } else if (a->kind == 5) {
                        switch (a->result) {
                        case 0:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_HARPOON_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        case 1:
                            a->bubble = _SCRSetupLWS(ScriptAnimationObjDef_HARPOON_HIT, a->geom, ZeroPoint, &a->hitRot, 0);
                            _SCRStartLWS(a->bubble, -1, 3, &a->bubbleKeep);
                            break;
                        }
                    } else if (a->kind == 7) {
                        switch (a->result) {
                        case 0:
                        case 1:
                            if (*(signed char *)(GetScriptAnimationClass(B_001889A0.expHit) + 0x364) != 1)
                                _SCRStartLWS(B_001889A0.expHit, -1, 1, 0);
                            SCRSetLWSGeometry(B_001889A0.expHit, 0, &u.v[1], a);
                            _SCRStartLWS(B_001889A0.expHit, -1, 6, 0);
                            break;
                        }
                    } else if (a->kind == 6) {
                        switch (a->result) {
                        case 0:
                        case 1:
                            _SCRStartLWS(_SCRSetupLWS(ScriptAnimationObjDef_ARROW_SOUND_REBOUND, 0, &u.v[1], a, 0), -1, 3, 0);
                            break;
                        }
                    }
                    if (a->result == 0 || a->result == 1) {
                        SetLayoutObjAccessSwitchThisObjOnly(a->obj, 0);
                        GetLayoutClass(a->obj)->pos->q = u.v[1].q;
                        func_000348C0(a);
                        func_000346D8(a->obj, a);
                        func_000347E8(a);
                        goto again;
                    }
                    getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 0);
                }
                if (20.0f < a->time) {
                    getArrowInfo(SCRGetFirstObj(gcGlobalVar.x2B0), 0);
                    a->state = 9;
                } else if (a->inWater != 0 && vu0_length3(&a->vel) < 0.1f) {

                    a->timer = 0;
                    a->state = 6;
                    a->startY = lay->pos->v.y;
                    a->spin = iosGetRandom() * 7.5f * 2.0f - 7.5f;
                    p.q = lay->pos->q;
                    p.v.y += 50.0f;
                    clearBubble(a);
                    if (func_00034880(u.geom, &p, lay->pos, gcGlobalVar.x260) != 0) {
                        GetGeometryPointerPosition(&w, u.geom);
                        a->waterY = w.v.y;
                    } else {
                        a->state = 8;
                    }
                }
                func_000346D8(a->obj, a);
                func_000347E8(a);
                if (a->inWater == 0)
                    func_000346C8(a);
                break;
            }
            case 1:
                a->timer += gcGlobalVar.dt;
                if (a->timer >= 3.0f)
                    a->state = 9;
                break;
            case 6:
                a->timer += gcGlobalVar.dt;
                if (lay->pos->v.y < a->waterY) {
                    float ratio;

                    func_000347C8(a);
                    lay->pos->v.y += gcGlobalVar.dt * 0.5f;
                    if (a->waterY < lay->pos->v.y)
                        lay->pos->v.y = a->waterY;
                    ratio = (a->waterY - lay->pos->v.y) / (a->waterY - a->startY);
                    {
                        Vec4 *r = lay->rot;
                        short ang = a->spin * gcGlobalVar.dt * 32768.0f / 180.0f;
                        setRot(&u.v[0], ang, &YUnitVector);
                        vu0_quatMul(r, r, &u.v[0]);
                    }
                    GetStabYRotQuaternion(&w, lay->rot);
                    BLEND(lay->rot, lay->rot, &w, ratio, u.v[1]);
                    quatToMatrix(lay->mtx, lay->rot, lay->pos);
                    func_000347E8(a);
                } else if (a->xA8 == 0) {
                    EnableArrowWater(a->obj);
                    a->xA8 = 1;
                }
                if (a->timer >= 180.0f)
                    a->state = 9;
                break;
            case 8: {
                Layout *l = GetLayoutClass(a->obj);

                if (a->timer == 0.0f) {
                    a->turning = 0;
                    if (GetLayoutClass(a->obj)->x124 != 0) {
                        GetGeometryPointerQuaternion(&w, a->geom);
                        if (memcmp(&a->x20, &w, 0x10) != 0) {
                            a->turning = 1;
                            DivQuaternion(&a->x20, &w, &a->x20);
                            quatNormalize(&a->x20, &a->x20);
                            GetScaleQuaternion(&a->x20, &a->x20, gcGlobalVar.rate);
                            quatNormalize(&a->x20, &a->x20);
                            GetLimitationQuaternion(&a->x20, &a->x20, 0.52359876f);
                            if (__builtin_fabsf(iosGetACosfExact(a->x20.v.w) * 2.0f) < 0.26179937f)
                                GetAdjustQuaternion(&a->x20, &a->x20, 0.26179937f);
                        } else {
                            quatIdentity(&a->x20);
                        }
                    } else {
                        quatIdentity(&a->x20);
                    }
                    if (20.0f < vu0_length3(&l->vel)) {
                        vu0_normalize3(&l->vel, &l->vel);
                        vu0_scale3(&l->vel, &l->vel, 20.0f);
                    } else if (vu0_length3(&l->vel) < 2.0f) {
                        vu0_normalize3(&l->vel, &l->vel);
                        vu0_scale3(&l->vel, &l->vel, 2.0f);
                    }
                }
                a->timer += gcGlobalVar.dt;
                func_000347C8(a);
                l->vel.v.x = getValueInterp(l->vel.v.x, 0.0f, 10.0f, gcGlobalVar.dt);
                l->vel.v.y = getValueInterp(l->vel.v.y, -15.0f, 2.0f, gcGlobalVar.dt);
                l->vel.v.z = getValueInterp(l->vel.v.z, 0.0f, 10.0f, gcGlobalVar.dt);
                vu0_scale3(&w, &l->vel, gcGlobalVar.dt);
                vu0_add3(l->pos, l->pos, &w);
                if (a->turning != 0) {
                    float r;
                    float rate;

                    r = getRatioFromInterp(5.0f, gcGlobalVar.dt);
                    BLEND(&a->x20, &IdentityQuaternion, &a->x20, r, u.v[1]);
                    rate = gcGlobalVar.dt;
                    BLEND(&u.v[0], &a->x20, &IdentityQuaternion, rate, u.v[2]);
                    vu0_quatMul(l->rot, l->rot, &a->x20);
                } else {
                    static const Vec down = { 0.0f, -1.0f, 0.0f, 1.0f };
                    float r;
                    *(Vec *)&u.v[3] = down;
                    quatRotY(&u.v[2], l->rot);
                    GetDifferencialQuaternionWithNoRegularize(&u.v[1], &u.v[3], &u.v[2], &XUnitVector);
                    vu0_quatMul(&u.v[1], &u.v[1], l->rot);
                    quatNormalize(&u.v[1], &u.v[1]);
                    r = getRatioFromInterp(1.0f, gcGlobalVar.dt);
                    BLEND(l->rot, &u.v[1], l->rot, r, c);
                }
                quatToMatrix(l->mtx, l->rot, l->pos);
                func_000347E8(a);
                if (a->timer >= 5.0f)
                    a->state = 9;
                break;
            }
            case 4:
                a->timer += gcGlobalVar.dt;
                if (a->timer >= 30.0f)
                    a->state = 9;
                break;
            case 2:
                a->timer += gcGlobalVar.dt;
                func_00033C48(a);
                if (GetLayoutClass(a->obj)->x124 != 0 ||
                    (a->bubble != 0 && GetLayoutClass((void *)a->bubble)->x124 != 0)) {
                    if (a->timer >= 180.0f) {
                        a->state = 8;
                        a->timer = 0;
                        clearBubble(a);
                    }
                } else {
                    a->state = 9;
                }
                break;
            case 5:
                a->timer += gcGlobalVar.dt;
                func_00033C48(a);
                if (GetLayoutClass(a->obj)->x124 != 0 ||
                    (a->bubble != 0 && GetLayoutClass((void *)a->bubble)->x124 != 0)) {
                    if (a->timer >= 180.0f) {
                        a->state = 8;
                        a->timer = 0;
                        clearBubble(a);
                    }
                } else {
                    a->state = 9;
                }
                break;
            case 9:
                func_000317C8(a);
                break;
            case 3:
            case 7:
                break;
            }
        }
        scrRunM(1);
    }
}
