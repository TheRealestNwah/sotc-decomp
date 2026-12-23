#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Script functions and conditions of the Narga boss: the wall checks, attain targets and the way volume. */
#include "port.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "common.h"
#include "vu0.h"

typedef union {
    u128 q;
    float f[4];
} VecQ;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

extern int DldSysUndefSymbol;

extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int getPassageNum(void *);
extern float iosGetCosf(float);
extern void *getColiGroupByUserPathWork(void *);
extern void *getRealColJudgeFunc(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern void setAttainmentPos(void *, void *);
extern void setAttainmentPosAndLock(char *, void *);
extern void setOffsetParamWormCtrlWork(void *, void *, int, float, float);
extern void CheckCollisionInsideOfSurfaceXZ(void *, void *, void *);

/* Casts a ray toward the target when the boss faces it within the angle, and keeps the wall it hits
 * (1: wall within range, 2: too close, 3: no hit) with the hit position and direction. */
void SCRFuncNargaWallCheckMain(void *obj, float f23, float f22, float f20, float f21)
{
    Vec4 *new_var;
    struct {
        Vec4 v10;
        Vec4 v20;
        Vec4 v30;
        char hit[0x50];
    } L;
    NargaWork *ai;
    SCRDataCtrlWork *data;
    ObjLayout *lay;
    float cs;
    float dot;
    float d;
    int bits;
    int grp;
    char *s0;
    char *s1;
    char *s2;

    ai = (NargaWork *)((char *(*)(PS2_VOID()))GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(obj));
    data = getSCRDataCtrlWork(obj);
    lay = GetLayoutClass(obj);
    ai->wallState = 0;
    if (getPassageNum(data) < 2) {
        s0 = (char *)&L.v20;
        vu0_axisZ(s0, (char *)lay->worldQuat);
        L.v20.y = 0.0f;
        vu0_normalize3(s0, s0);
        s1 = (char *)&L.v10;
        new_var = &L.v30;
        vu0_sub4(s1, (char *)data->playerLayout->worldPos, (char *)lay->worldPos);
        L.v10.y = 0.0f;
        vu0_normalize3(s1, s1);
        cs = iosGetCosf(f21 * 0.017453294f);
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(s0);
            EeReg o2 = EE_REG(s1);
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_load(6, EE_ADDR(o2, 0x0));
            vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
            vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
            vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
            vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
            vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
            o0 = vu0_qmfc2(6);
            EE_OUT(bits, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vaddw.x vf7, vf0, vf0w\n"
                             "vmul.xyz vf6, vf5, vf6\n"
                             "vaddax.x ACC, vf0, vf6x\n"
                             "vmadday.x ACC, vf7, vf6y\n"
                             "vmaddz.x vf6, vf7, vf6z\n"
                             "qmfc2.ni %0, vf6\n"
                             : "=&r"(bits) : "r"(s0), "r"(s1) : "memory");
#endif
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(bits);
            o0 = o1;
            EE_OUT(dot, o0);
        }
#else
        __asm__("mtc1 %1, %0" : "=f"(dot) : "r"(bits));
#endif
        if (cs < dot) {
            s2 = (char *)new_var;
#ifdef TARGET_PC
            {
                EeReg o0 = {{0}};
                EeReg o1 = EE_REG((float)(f20));
                o0 = o1;
                EE_OUT(bits, o0);
            }
#else
            __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f20));
#endif
#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(s1);
                EeReg o1 = EE_REG(bits);
                EeReg o2 = EE_REG(s2);
                vu0_load(5, EE_ADDR(o0, 0x0));
                vu0_qmtc2(6, o1);
                vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
                vu0_store(EE_ADDR(o2, 0x0), 5);
            }
#else
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "qmtc2.ni %1, vf6\n"
                                 "vmulx.xyz vf5, vf5, vf6x\n"
                                 "sqc2 vf5, 0x0(%2)\n"
                                 : : "r"(s1), "r"(bits), "r"(s2) : "memory");
#endif
            vu0_add3(s2, s2, (char *)lay->worldPos);
            L.v30.w = 1.0f;
            grp = getColiGroupByUserPathWork(data);
            if (ClipCollisionDirectCallBack(L.hit, (char *)lay->worldPos, s2, grp, 0, 0, 0,
                                            getRealColJudgeFunc(data), 0) != 0) {
                int r;
                /* the pin keeps the hit position's register */
                register char *hp REGPIN("$3") = L.hit + 0x40;

#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG((char *)lay->worldPos);
                    EeReg o2 = EE_REG(hp);
                    vu0_load(5, EE_ADDR(o2, 0x0));
                    vu0_load(6, EE_ADDR(o1, 0x0));
                    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
                    vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
                    vu0_sqrtq(VF(7).f[0]);
                    o0 = vu0_cfc2q();
                    EE_OUT(r, o0);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%2)\n"
                                     "lqc2 vf6, 0x0(%1)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xz vf7, vf7, vf7\n"
                                     "vaddz.x vf7, vf7, vf7z\n"
                                     ".word 0x4A2703BD\n"
                                     "vwaitq\n"
                                     "cfc2.ni %0, $vi22\n"
                                     : "=&r"(r) : "r"((char *)lay->worldPos), "r"(hp) : "memory");
#endif
#ifdef TARGET_PC
                {
                    EeReg o0 = {{0}};
                    EeReg o1 = EE_REG(r);
                    o0 = o1;
                    EE_OUT(d, o0);
                }
#else
                __asm__("mtc1 %1, %0" : "=f"(d) : "r"(r));
#endif
                if (d < f22) {
                    if (d < 20.0f) {
                        ai->wallState = 2;
                    } else if ((nico_GetGeometryPointerAttr(L.hit) & 0x1E00000) != 0xA00000) {
                        if (f23 <= d) {
                            ai->wallState = 1;
                            do { /* keeps the lq after the verdict store */
                                *(s128 *)ai->wallPos = *(s128 *)(L.hit + 0x40);
                            } while (0);
                            *(s128 *)ai->wallDir = *(s128 *)&L.v10;
                        }
                    }
                }
            } else {
                int t = 3;

                *(s128 *)ai->wallPos = *(s128 *)&L.v30;
                ASM_BARRIER_VOLATILE(""); /* keeps the two store tails apart */
                ai->wallState = t;
                {
                    register s128 q REGPIN("$3") = *(s128 *)&L.v10; /* the pin keeps the quad's register */

                    *(s128 *)ai->wallDir = q;
                }
            }
        }
    }
}

int SCRConditionNargaWallCheck2(void *obj, float dist)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    Vec4 v;
    char hit[0x50];

    if (getPassageNum(w) >= 2)
        return 0;
    vu0_sub4(&v, w->path + 0x70, l->worldPos);
    v.y = 0.0f;
    vu0_normalize3(&v, &v);
    vu0_scale3(&v, &v, dist);
    vu0_add3(&v, &v, l->worldPos);
    v.w = 1.0f;
    return ClipCollisionDirectCallBack(hit, l->worldPos, &v, getColiGroupByUserPathWork(w), 0, 0, 0,
                                       getRealColJudgeFunc(w), 0);
}

void SCRFuncNargaSetWallAttainPos(void *a, float s)
{
    VecQ p;
    NargaWork *ai = (NargaWork *)GetSCRCharaAIWorkPtr(a);
    SCRDataCtrlWork *w = getSCRDataCtrlWork(a);
    ObjLayout *l = GetLayoutClass(a);
    vu0_scale3(&p, ai->wallDir, s);
    vu0_add3(&p, &p, l->worldPos);
    p.f[3] = 1.0f;
    setAttainmentPosAndLock(w, &p);
}

void SCRFuncNargaSetWallAttainDir(void *actor)
{
    NargaWork *ai = (NargaWork *)GetSCRCharaAIWorkPtr(actor);
    SCRDataCtrlWork *work = getSCRDataCtrlWork(actor);
    ObjLayout *layout = GetLayoutClass(actor);
    char *target = (char *)work->playerLayout;
    float *direction = ai->wallDir;
    vu0_sub4(direction, ((ObjLayout *)target)->worldPos, layout->worldPos);
    ai->wallDir[1] = 0.0f;
    vu0_normalize3(direction, direction);
}

void SCRFuncNargaFloatMain(void *obj, float speed, float start, float time)
{
    SCRDataCtrlWork *work = getSCRDataCtrlWork(obj);
    float t = work->modeTime;
    char *worm = work->moveCtrl;
    float v = speed;

    if (t < time)
        v = (v - start) * (t / time) + start;
    setOffsetParamWormCtrlWork(obj, worm, *(int *)(worm + 0xBC), v, *(float *)(worm + 0xC4));
}

void SCRFuncNargaSetPlayerDamage(void *actor, int value)
{
    ((NargaWork *)GetSCRCharaAIWorkPtr(actor))->playerDamage = value;
}

void SCRFuncNargaSetPlayerAttainmentPos(void *actor, float distance)
{
    VecQ result[5];
    SCRDataCtrlWork *work = getSCRDataCtrlWork(actor);
    ObjLayout *layout = GetLayoutClass(actor);
    void *group;
    void *callback;
    if (getPassageNum(work) == 1) {
        group = getColiGroupByUserPathWork(work);
        callback = getRealColJudgeFunc(work);
        if (ClipCollisionDirectCallBack(result, layout->worldPos,
                work->playerLayout->worldPos, group,
                0, 0, 0, callback, 0)) {
            if (vu0_distXZ(work->playerLayout->worldPos, result[4].f) < distance) {
                setAttainmentPos(work, &result[4]);
                return;
            }
        }
    }
    setAttainmentPos(work, work->playerLayout->worldPos);
}

int SCRConditionNargaWallCheck(void *actor, int wall)
{
    return wall == ((NargaWork *)GetSCRCharaAIWorkPtr(actor))->wallState;
}

int SCRConditionNargaPlayerDamage(void *actor)
{
    return ((NargaWork *)GetSCRCharaAIWorkPtr(actor))->playerDamage != 0;
}

void SCRFuncNargaWayVolumeMain(void *a, int b, int c, int d, int e, int *h)
{
    NargaWork *ai = (NargaWork *)GetSCRCharaAIWorkPtr(a);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int *o = (t != 0 && t != (int *)DldSysUndefSymbol) ? (int *)t[4] : 0;
    void *g;

    if (o != 0 && (g = (void *)o[2]) != 0)
        CheckCollisionInsideOfSurfaceXZ(&ai->wayAttr, g, (void *)GetLayoutClass(a)->worldPos);
}

int SCRConditionNargaWallNear(void *actor, int a, int b, int c, EE_LONG mask, EE_LONG value)
{
    return value == (((NargaWork *)GetSCRCharaAIWorkPtr(actor))->wayAttr & mask);
}

int SCRConditionNargaStruggleStart(void *obj, float dist)
{
    SCRDataCtrlWork *w = getSCRDataCtrlWork(obj);
    ObjLayout *l = GetLayoutClass(obj);
    Vec4 v;
    char buf[0x50];
    void *grp;

    vu0_axisZ(&v, l->worldQuat);
    v.y = 0.0f;
    vu0_normalize3(&v, &v);
    vu0_scale3(&v, &v, dist);
    vu0_add3(&v, &v, l->worldPos);
    v.w = 1.0f;
    grp = getColiGroupByUserPathWork(w);
    if (ClipCollisionDirectCallBack(buf, l->worldPos, &v, grp, 0, 0, 0, getRealColJudgeFunc(w), 0)) {
        if ((nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0x200000 ||
            (nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0x800000 ||
            (nico_GetGeometryPointerAttr(buf) & 0x1E00000) == 0xA00000) {
            return 1;
        }
    }
    return 0;
}

void SCRFuncNargaPlayerStop(void)
{
}
