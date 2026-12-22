/* GAMECORE Source group BatInitFunc .. nico_SmallKiteMinoStart (no Original file name known): the small kites,
 * their spawning, flight states, path following and script entries. Built with -fno-strict-aliasing. */
#include "common.h"
#include "vu0.h"
#include "gamecore/small_kite.h"

extern AnimalTypeTable SH_SmallAnimalTypeDEFAULT;
extern GlobalVar gcGlobalVar;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern int *DldSysUndefSymbol;
extern Vec4 ZeroVector;
extern Vec4 YUnitVectorInv;
extern ScriptDef *ScriptCtrlDef_SCRPlayerAnimalLandHit;
extern char rootPtn[];
extern Vec4 ZUnitPointInv;
extern Vec4 All1Vector;
extern int ControlMode_KITE_DEFAULT;
extern int ControlMode_KITE_TAKEOFF;
extern int ControlMode_KITE_FLY;
extern int ControlMode_KITE_SURFING;
extern int ControlMode_KITE_LANDING;
extern int ControlMode_KITE_DEATH;
extern ScriptDef *ScriptCtrlDef_SCRJump;
extern ScriptDef *ScriptCtrlDef_SCRFlapWing;
extern ScriptDef *ScriptCtrlDef_SCRFly;
extern ScriptDef *ScriptCtrlDef_SCRGlide;
extern ScriptDef *ScriptCtrlDef_SCRStop;
extern ScriptDef *ScriptCtrlDef_SCRDeath;
extern s128 ZeroPoint;
extern int ControlMode_MINOTOUR_DEATH;
extern int ControlMode_MINOTOUR_KITE_SURFING;
extern int ControlMode_MINOTOUR_KITE_FLY;
extern Vec4 IdentityQuaternion;
extern void AI_GetRandomCylinderOfs(float *, float, float, float, float);
extern void *isysGetThisSubThread(void);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void SCRCharaTurnDirectInput(void *, float);
extern void Kite_ResetEventFrameCheck(void *work);
extern int Kite_CmpPathPoint(void *, void *);
extern void AI_UpdateLeaderPathWork(void *a, void *b);
extern void AI_UpdateChildPathWork(void *work);
extern void setDataHeaderFromAreaIdx(void *work);
extern char *GetLayoutClass(void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void AI_GetYRotQuaternion(void *, void *);
extern char *GetScriptClass(void *);
extern int AI_GetCurMotionKind(int);
extern int AI_CheckDamage_Impact(void *, void *);
extern int AI_CheckNearArrow(void *, void *, void *);
extern int getSelectWeapon(void);
extern void *isysGroupForFirst(void *, int);
extern void *isysGroupForNext(void *, int);
extern void isysGroupForExit(void *, int);
extern char *GetScriptCharacterClass(void *);
extern int AI_CheckSightOn(int, float);
extern void *memset(void *, int, unsigned int);
extern void memset_Viii(void *, int, int) __asm__("memset");
extern int AI_CheckNormZero(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, void *);
extern char *GetGeometryPointerCollisionDB(void *);
extern float *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern int AI_CheckInAnimalLayout(void *, void *);
extern char *GetCharacterClass(void *);
extern int AI_CheckHorseParent(void *);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern int AI_CheckPathPoint(void *, void *, float, float);
extern float iosGetRandom(void);
extern void KiteSpecial_SetNewPathPoint(void *, void *, void *, void *);
extern float iosGetACosfExact(float);
extern void iosRotMatrixY(void *, float);
extern int AI_UpdateVelocity(void *, float, float);
extern void AI_UpdateVelocity_Viff(void *, float, float) __asm__("AI_UpdateVelocity");
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float AI_GetTimeFromAccelC3(float, float, float, float);
extern float iosGetASinfExact(float);
extern void AI_GetAccelA3XYZ(float *out, float *a, float *b, float *c, float *d, float t, float *e);
extern void AI_GetAccelB3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
extern void AI_GetAccelC3XYZ(float *out, float *a, float *b, float *c, float *d, float *e, float t);
extern float AI_GetAccelA3(float, float, float, float, float, float);
extern float AI_GetAccelB3(float, float, float, float, float, float);
extern float AI_GetAccelC3(float, float, float, float, float, float);
extern int AI_CheckDamage_Bow(int, void *);
extern int AI_CheckDamage_Sword(int, void *);
extern int AI_CheckDamage_SoundBow(int, void *);
extern void Kite_SetEventIDList(void *, int, int);
extern void AI_GetRandomCircleOfsXZ(Vec4 *, float, float);
extern float AI_GetAreaDistScale(float, float);
extern float iosGetTableSin(short);
extern float iosGetTableCos(short);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern float AI_GetRotVelocity(float, float, float, float);
extern float AI_GetInterRatio(float, float, float, float, float);
extern void AI_GetRandomVelocity(void *, void *, void *, float, float, float, float);
extern void AI_GetHitPosPerpendicular(void *, void *, void *, void *, int);
extern float AI_GetAreaDistScale2(float, float);
extern void AI_GetTrgDir(float *, float *, float);
extern void AI_GetVelocity3XYZ(float *, float *, float *, float *, float *, float);
extern void AI_GetPosition3XYZ(float *, float *, float *, float *, float *, float *, float);
extern float AI_GetVelocity3(float, float, float, float, float);
extern float AI_GetPosition3(float, float, float, float, float, float);
extern void Kite_StartEventCheck(void *, int);
extern void AI_GetSmallAnimalAIParam(void *, void *, void *, void *, void *, void *);
extern void Kite_EndEventCheck(void *);
extern float AI_UpdateVelocity2(float, float, float, float);
extern float AI_GetRandomRange(float, float);
extern void CharaCtrlSetOutsideScriptCtrlStatus(int, int);
extern void Kite_SetPathOfs(void *, void *);
extern void Kite_SetSpecialPathLayout(void *, void *, float, float);
extern void Kite_GetPassageWork(int, int, void *, void *, int);
extern void *iosMallocAlign(void *, int, int);
extern void createUserPathWork(void *, void *, int, float, float);
extern void createUserPathWork_Viiffi(void *, void *, float, float, int) __asm__("createUserPathWork");
extern void setStabilizeYPathWork(void *, int);
extern void setUserPathMode(void *, int);
extern void Kite_InitKitePathWork(void *, void *, float, float);
extern void Kite_SetAnimalID_KitePathWork(void *, int);
extern void iosFree(void *);
extern int AI_PlayerParentFlag(int, int);
extern char *getSObjNode(void *);
extern void setSObjNodeLock(void *, int);
extern void Kite_SucceedKitePathWork(void *, void *);
extern void SCRSetCharaMotionPlaySpeedRatioDirect(void *, float);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void *SCRGetFirstObj(void *);
extern void scrRun(void);
extern void scrRunM(int);
extern void SetLayoutObjAccessSwitch(int, int);
extern void SetCharacterObjCollisionProcFlag(void *, int);
extern void AI_OptFloatFrameSample(int, void *);
extern int GetMotionResourceFrames(void *);
extern void AI_SetSurprisedArea(void *, float);
extern void AI_SetAnimalLayout(void *, void *, float, float);
extern void Kite_SetAnimalLayout(void *, void *, float, float, float);
extern void AI_InitAnimalOptimize(void *);
extern void Kite_InitKitePathPoint(void *);
extern void Kite_InitEventCheck(void *);
extern int iosCreatePartition(void *, int);
extern void CharaCtrlResetCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern char *getEditWorkInitData(int);
extern void AI_InitAnimalWork(void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), void *);
extern void Kite_InitKiteAdvertisePathWork(void *, void *, float, float);
extern void setForceRouteAttrPathWork(void *, int);
extern void setRouteColCheckPathWork(void *, int);
extern void setSearchRouteMaxAngle(void *, float);
extern void setRouteMinAngle(void *, float);
extern void *AI_GetGeometryPointerOfLayout(void *, GroundParam *, GeomArg *, float, float, float);
extern void AI_GetMotionBasicVelocity(Vec4 *, void *, float);
extern int AI_CheckViewInCameraClipVolume(void *, void *);
extern int iosgluGetCameraContext(void);
extern float GetScreenRadius(int, void *, float);

static void func_000AABE8(void *obj, char *work);

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define ZERO(p) __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory")
#define CLIP(geo, from, to) ClipCollisionDirectCallBack(geo, from, to, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)
#define ANGLE(x) ((short)((x) * 32768.0f / 3.1415927f))

#define QMATRIX                                                 \
    "vaddw.xyz vf12, vf0, vf0w\n"                               \
    "lqc2 vf11, 0x0(%1)\n"                                      \
    "vmr32.w vf14, vf0\n"                                       \
    "vmr32.w vf15, vf0\n"                                       \
    "vmr32.w vf16, vf0\n"                                       \
    "vopmula.xyz ACC, vf11, vf12\n"                             \
    "vmadd.xyz vf11, vf0, vf0\n"                                \
    "vmadd.xyz vf10, vf11, vf12\n"                              \
    "vmul.xyz vf13, vf11, vf10\n"                               \
    "vopmula.xyz ACC, vf11, vf10\n"                             \
    "vmaddw.xyz vf15, vf10, vf11w\n"                            \
    "vmsubw.xyz vf16, vf10, vf11w\n"                            \
    "vopmula.xyz ACC, vf13, vf12\n"                             \
    "vmadd.xyz vf17, vf13, vf12\n"                              \
    "vopmula.xyz ACC, vf15, vf12\n"                             \
    "vmadd.xyz vf15, vf0, vf0\n"                                \
    "vsub.xyz vf14, vf12, vf17\n"                               \
    "vmove.yz vf17, vf14\n"                                     \
    "vmove.y vf14, vf16\n"                                      \
    "vmove.y vf16, vf15\n"                                      \
    "vmove.y vf15, vf17\n"                                      \
    "vmove.z vf14, vf15\n"                                      \
    "vmove.z vf15, vf16\n"                                      \
    "vmove.z vf16, vf17\n"

#define ROTATE(v, quat)                                         \
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n" QMATRIX          \
                         "vmulax.xyzw ACC, vf14, vf8x\n"        \
                         "vmadday.xyzw ACC, vf15, vf8y\n"       \
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"       \
                         "vmaddw.xyzw vf10, vf0, vf8w\n"        \
                         "sqc2 vf10, 0x0(%0)\n"                 \
                         :                                      \
                         : "r"(v), "r"(quat)                    \
                         : "memory")

#define NORM(v)                                        \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"         \
                         "vmul.xyz vf7, vf5, vf5\n"    \
                         "vmulax.w ACC, vf0, vf7x\n"   \
                         "vmadday.w ACC, vf0, vf7y\n"  \
                         "vmaddz.w vf7, vf0, vf7z\n"   \
                         "vrsqrt Q, vf0w, vf7w\n"      \
                         "vwaitq\n"                    \
                         "vmulq.xyz vf5, vf5, Q\n"     \
                         "sqc2 vf5, 0x0(%0)\n"         \
                         :                             \
                         : "r"(v)                      \
                         : "memory")

#define IU(p, o) (((FloatOrInt *)((char *)(p) + (o)))->i)
#define PP (*(float **)(o + 0x34))

static inline void vecAddXYZ(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Spawns a small animal at a random point of a cylinder around pos, or keeps the previous spot; the radius
 * comes from the type table. */
int BatInitFunc(float *pos, void *a1, void *a2, SpawnParam *p, int force)
{
    AnimalType *types = SH_SmallAnimalTypeDEFAULT.types;
    float ofs[4];
    float rmin, rmax, s;
    int ret = 0;

    if (p == 0)
        return ret;
    if (types == 0)
        return ret;
    if ((p->flags & 1) && !force) {
        rmax = 0.0f;
        rmin = rmax;
    } else {
        float r = types[p->type].radius;
        float a = p->minRadius;
        float b = p->maxRadius;

        rmin = r < a ? r : a;
        rmax = r < b ? r : b;
    }
    s = types[p->type].scale;
    AI_GetRandomCylinderOfs(ofs, rmin * s, rmin, rmax * s, rmax);
    vecAddXYZ(pos, pos, ofs);
    return ret;
}

static inline int leaderActive(char *w)
{
    int s;

    if (*(int *)(w + 0x26C) == 0x12)
        return 0;
    s = *(int *)(w + 0x274);
    if (s == 0xE)
        return 0;
    if (*(int *)(w + 0x3C) == 0x24)
        return 1;
    if (*(int *)(w + 0x38) == 0)
        return 0;
    if (*(int *)(w + 0x288) == 0)
        return 0;
    if (s == 9 || s == 0xB || s == 0xC || s == 0xD || Kite_CmpPathPoint(w + 0x600, w + 0x620))
        return 1;
    return 0;
}

static inline int childActive(char *w)
{
    int s;

    if (*(int *)(w + 0x26C) == 0x12)
        return 0;
    if (*(int *)(w + 0x38) != 0 || *(int *)(w + 0x3C) == 0x24)
        return 0;
    if (*(int *)(w + 0x288) == 0)
        return 0;
    s = *(int *)(w + 0x274);
    if (s == 9 || s == 0xB || s == 0xC || s == 0xD || Kite_CmpPathPoint(w + 0x600, w + 0x620))
        return 1;
    return 0;
}

/* Per frame path following for a flock: resets the script control and updates the leader or a child on its
 * path. */
static void func_0009EB78(char *w)
{
    void *thread = isysGetThisSubThread();
    char *layout;
    char *pos;

    CharaCtrlResetAllScriptCtrlStatus(thread);
    SCRCharaTurnDirectInput(thread, 0.0f);
    Kite_ResetEventFrameCheck(w + 0x6A0);

    if (leaderActive(w)) {
        AI_UpdateLeaderPathWork(*(void **)(w + 0x360), w + 0x370);
    } else if (*(int *)(w + 0x360) != 0) {
        setDataHeaderFromAreaIdx(*(void **)(w + 0x360));
    }

    if (childActive(w))
        AI_UpdateChildPathWork(w + 0x370);

    layout = GetLayoutClass(thread);
    pos = *(char **)(layout + 0x134);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(pos), "r"(w + 0x8E0) : "memory");
}

static inline void quatMul(void *dst, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

/* Builds an orientation from a yaw and two tilt angles (degrees in a and c, radians in b). */
static int func_0009ED08(float a, float c, float b)
{
    float q0[4] __attribute__((aligned(16)));
    float q1[4] __attribute__((aligned(16)));
    float q2[4] __attribute__((aligned(16)));
    float q3[4] __attribute__((aligned(16)));
    float q4[4] __attribute__((aligned(16)));
    char *lay = GetLayoutClass((int)isysGetThisSubThread());

    a *= 90.0f;
    a *= *(float *)(((char *)&gcGlobalVar) + 0x190);
    if (a < 0.0f ? a < -170.0f : a > 170.0f)
        a = a < 0.0f ? -170.0f : 170.0f;
    SetQuaternionByAxisRotateVWithNoRegularize(q0, (short)(int)(a * 32768.0f / 180.0f), &YUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(q1, (short)(int)(b * 32768.0f / 3.1415927f), &ZUnitVector);
    quatMul(q2, q0, *(void **)(lay + 0x13C));
    AI_GetYRotQuaternion(q3, q2);
    if (c != 0.0f) {
        SetQuaternionByAxisRotateVWithNoRegularize(q4, (short)(int)(c * 32768.0f / 3.1415927f), &XUnitVector);
        quatMul(q2, q4, q1);
    } else {
        *(s128 *)q2 = *(s128 *)q1;
    }
    quatMul(q2, q3, q2);
    **(s128 **)(lay + 0x13C) = *(s128 *)q2;
    return 1;
}

static inline float distXYZ(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Decides whether a creature is close enough, by its state, height and distance thresholds. */
static int func_0009EF98(char *c)
{
    float f0;
    float f4;
    int mode = *(int *)c;

    if (mode == 8) {
        if (*(float *)(c + 0x290) > 5.0f)
            return 1;
        if (*(float *)(c + 0x150) < 15.0f)
            return 1;
        if (!(*(float *)(c + 0x158) < (*(Lim **)(c + 0x20))->v8))
            goto zero;
        return 1;
    }
    if (mode == 6) {
        f0 = *(float *)(c + 0x58C);
        if (f0 > 0.0f)
            f0 = 0.0f;
        if (*(float *)(c + 0x218) < (*(Lim **)(c + 0x20))->v8 * (1.0f - f0))
            return 1;
        if (!(*(float *)(c + 0x2F0) < 0.5f))
            goto zero;
        return 1;
    }
    if (*(int *)(c + 0x580) != 0) {
        f4 = *(float *)(c + 0x1B0);
        if (f4 < 50.0f) {
            float d = distXYZ(c + 0x5B0, c + 0x590);
            float h = 0.5f;
            int v = (*(float *)(c + 0x5B4) - *(float *)(c + 0x594)) / d > h;

            if (v != 0)
                return 1;
        }
        if (*(float *)(c + 0x2E8) < 5.0f)
            return 1;
        if (*(float *)(c + 0x218) < (*(Lim **)(c + 0x20))->v8)
            return 1;
        if (*(float *)(c + 0x1B8) < 0.0f)
            return 1;
        if (f4 < 15.0f)
            return 1;
        if (!(*(float *)(c + 0x2F0) < 0.5f))
            goto zero;
        return 1;
    }
    if (*(float *)(c + 0x158) < (*(Lim **)(c + 0x20))->v8)
        return 1;
zero:
    return 0;
}

static inline float creatureDist(const float *a, const float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Decides whether a creature is out of reach, by its state, height and distance thresholds. The type 8/6
 * compare leaves through the shared `return 0` (goto zero); a `return 0` of its own would be hoisted above
 * the branch. */
static int func_0009F170(Creature *c)
{
    float limit;
    float *p;
    float *q;

    if (c->type == 8) {
        if ((unsigned)(c->mode - 12) < 2) return 0;
        limit = c->range158;
        q = c->param;
        goto compare;
    }
    if (c->type == 6) {
        register float r __asm__("$f1") = c->range218;
        register float s __asm__("$f2") = c->scale588;
        limit = r * s;
        q = c->param;
    compare:
        if (q[1] < limit) return 1;
        goto zero;
    }
    if (c->flag580) {
        int steep;
        limit = c->range218;
        p = c->param;
        if (limit < p[1]) return 0;
        if (c->f1B8 < 0.0f) return 0;
        if (c->f1B0 < 15.0f) return 0;
        if (c->f298 < 3.0f) return 0;
        if (c->f2F0 < 0.5f) return 0;
        if (c->f2E8 < 5.0f) return 0;
        if (c->f1B0 < 50.0f) {
            steep = 0.5f < (c->posB[1] - c->posA[1]) / creatureDist(c->posB, c->posA);
            if (steep) return 0;
        }
        return 1;
    }
    limit = c->range158;
    p = c->param;
    if (p[1] < limit) return 1;
zero:
    return 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

/* 1 when the motion named by the script data sheet is the current one. */
static int func_0009F308(void)
{
    int th = isysGetThisSubThread();
    unsigned int *a = *(unsigned int **)(GetScriptClass(th) + 0x48);
    unsigned int v = *a;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)a - off) : 0;
    unsigned int *x = (t != 0 && t != DldSysUndefSymbol) ? (unsigned int *)t[4] : 0;
    char *y;
    int s;

    if (x != 0 && (y = dldResolve(x)) != 0) {
        s = (int)dldResolve((unsigned int *)(y + 4));
        if (s == AI_GetCurMotionKind(th))
            return 1;
    }
    return 0;
}

static inline int sightCheck(char *o)
{
    int w, found;
    unsigned char *ent;
    SysGroup *e;

    w = getSelectWeapon();
    if (w < 8)
        if (w >= 4) {
            found = 0;
            ent = 0;
            e = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0);
            while (e) {
                char *c, *t;
                ent = e->obj;
                c = GetScriptCharacterClass(ent);
                t = *(char **)(c + 0x1200);
                if (t != 0 && *(int *)t == 1 && *(int *)(t + 8) == *(int *)(o + 8) && *(int *)(t + 4) == *(int *)(o + 4)
                    && *(int *)(t + 0x26C) != 0x12 && *(int *)(t + 0x260) == 0x1C
                    && AI_CheckSightOn((int)ent, *(float *)(o + 0x7C0)) != 0) {
                    found = 1;
                    break;
                }
                e = isysGroupForNext(e, 0);
            }
            if (ent != 0)
                isysGroupForExit(ent, 0);
            if (found)
                return 1;
            __asm__ volatile("");
            return 0;
        }
    return 0;
}

/* Damage and arrow checks against the creature, then its partners in sight. */
static int func_0009F470(char *o)
{
    char buf[16] __attribute__((aligned(16)));
    char *pos;
    float f1, dist;
    register int sight_result asm("$2");

    if (*(int *)(o + 0x288) != 0)
        return 1;
    if (*(int *)(o + 0x38) == 0)
        goto tail;
    pos = o + 0x470;
    f1 = *(float *)(o + 0x324);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(pos), "r"(o + 0x50) : "$2");
    if (50.0f < f1) {
        if (dist < 20.0f)
            return 1;
    }
    if (2.0f < f1) {
        if (dist < 4.0f)
            return 1;
    }
    if (f1 <= 2.0f) {
        if (dist < 3.0f)
            return 1;
    }
    {
        void *thr = isysGetThisSubThread();
        void *a1 = pos;
        int hit;
        if (*(int *)(o + 0x7C4) == 0 && AI_CheckDamage_Impact(0, thr) != 0)
            hit = 1;
        else
            hit = AI_CheckNearArrow((int)buf, (int)a1, (float *)(o + 0x7C8));
        if (hit)
            return 1;
    }
    /* Keep the inlined 0/1 result materialized for the second test. */
    sight_result = sightCheck(o);
    __asm__("" : "+r"(sight_result));
    if (sight_result == 0)
        goto zero;
    return 1;
tail:
    if (*(int *)(*(char **)(o + 0x2C) + 0x288))
        return 1;
zero:
    __asm__ volatile("");
    return 0;
}

/* Tests the creature state against its partner. The if/return with barriers keeps the Original bnez/li 1/li
 * 0 form. */
static int func_0009F6E8(char *c)
{
    float f1;
    float dist;
    int st;
    int a0;
    int v1;

    if (*(int *)(c + 0x288) == 0)
        return 0;
    st = *(int *)(c + 0x274);
    if (st != 2 && st != 4 && st != 8 && st != 6)
        return 1;
    {
        register int t __asm__("$2") = *(int *)(c + 0x38);
        if (t != 0)
            return 0;
    }
    f1 = *(float *)(c + 0x324);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(c + 0x600), "r"(c + 0x50) : "$2", "memory");
    if (f1 > 10.0f && dist < (*(Range **)(c + 0x20))->d8)
        a0 = 1;
    else if (f1 > 2.0f && dist < (*(Range **)(c + 0x20))->d4)
        a0 = 1;
    else if (f1 <= 2.0f && (v1 = dist < (*(Range **)(c + 0x20))->d0) != 0)
        a0 = 1;
    else {
        a0 = 0;
        if (st == 8 && *(int *)(c + 0x798) == 0)
            a0 = *(float *)(c + 0x90) < 50.0f;
    }
    __asm__("" : "+r"(a0));
    if (a0 != 0)
        return 1;
    __asm__("");
    return 0;
}

static inline void subV(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalizeXYZ(void *output, void *input)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%1)\n"
        "vmul.xyz vf7, vf5, vf5\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vrsqrt Q, vf0w, vf7w\n"
        "vwaitq\n"
        "vmulq.xyz vf5, vf5, Q\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(output), "r"(input) : "memory");
}

static inline void crossV(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float dotXYZ(void *a, void *b)
{
    float dot;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(a), "r"(b) : "$2");
    return dot;
}

/* Compares the flight direction and the other group members to choose a side to turn to. */
static int func_0009F830(char *w)
{
    FVec dir, side, up;
    int th = isysGetThisSubThread();
    int *g;
    int id;
    int res;
    char *o;

    memset(&up, 0, 0x10);
    up.y = *(int *)(w + 0x794) < 0 ? -1.0f : 1.0f;
    side = up;
    subV(&dir, w + 0x5B0, w + 0x590);
    dir.y = 0.0f;
    if (AI_CheckNormZero(&dir) != 0) {
        normalizeXYZ(&dir, &dir);
        crossV(&side, &side, &dir);
        if (dotXYZ(w + 0x240, &side) <= 0.0f)
            return 0;
    }
    if (*(int *)(w + 0x38) != 0) {
        if (AI_CheckNormZero(&dir) != 0) {
            subV(&up, *(void **)(GetLayoutClass(th) + 0x134), w + 0x590);
            up.y = 0.0f;
            normalizeXYZ(&up, &up);
            if (dotXYZ(&dir, &up) > 0.0f)
                return 0;
            if (dotXYZ(&side, &up) >= 0.0f)
                return 0;
        }
        if (*(float *)(w + 0x298) < *(float *)(w + 0x294))
            return 0;
        res = 1;
        id = 0;
        for (g = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); g != 0; g = isysGroupForNext(g, 0)) {
            id = *g;
            o = *(char **)(GetScriptCharacterClass(id) + 0x1200);
            if (o != 0 && *(int *)o == 1 && *(int *)(o + 8) == *(int *)(w + 8)
                && *(int *)(o + 4) == *(int *)(w + 4) && *(int *)(o + 8) != -1
                && *(int *)(o + 0x26C) != 0x12) {
                if (Kite_CmpPathPoint(w + 0x640, o + 0x600) != 0)
                    res = -1;
                else if (Kite_CmpPathPoint(w + 0x660, o + 0x600) != 0)
                    res = -1;
                else {
                    if (*(int *)(w + 0x274) != *(int *)(o + 0x274))
                        res = 0;
                    if (Kite_CmpPathPoint(w + 0x600, o + 0x600) == 0)
                        res = 0;
                }
            }
        }
        if (id != 0)
            isysGroupForExit(id, 0);
        if (res == 0)
            return 0;
    } else {
        if (Kite_CmpPathPoint(*(char **)(w + 0x2C) + 0x600, w + 0x600) != 0)
            return 0;
        if (Kite_CmpPathPoint(*(char **)(w + 0x2C) + 0x600, w + 0x600) != 0
            && *(int *)(*(char **)(w + 0x2C) + 0x274) == 1)
            return 0;
    }
    return 1;
}

static inline int inRange(char *w, float h, float d)
{
    if (h > 10.0f && d < *(float *)(*(char **)(w + 0x20) + 0xD8))
        return 1;
    if (h > 2.0f && d < *(float *)(*(char **)(w + 0x20) + 0xD4))
        return 1;
    if (h <= 2.0f) {
        int r = d < *(float *)(*(char **)(w + 0x20) + 0xD0);
        if (r)
            return 1;
    }
    if (*(int *)(w + 0x274) == 8 && *(int *)(w + 0x798) == 0 && *(float *)(w + 0x90) < 50.0f)
        return 1;
    return 0;
}

static inline int arrowNear(char *w, char *pos)
{
    char buf[16] __attribute__((aligned(16)));
    int th = isysGetThisSubThread();

    if (*(int *)(w + 0x7C4) == 0 && AI_CheckDamage_Impact(0, th) != 0)
        return 1;
    return AI_CheckNearArrow(buf, pos, w + 0x7C8);
}

static inline int partnerSees(char *w)
{
    int wp = getSelectWeapon();
    int *g;
    int id;
    int found;
    char *o;

    if (wp < 8) if (wp >= 4) {
        found = 0;
        id = 0;
        for (g = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); g != 0; g = isysGroupForNext(g, 0)) {
            id = *g;
            o = *(char **)(GetScriptCharacterClass(id) + 0x1200);
            if (o != 0 && *(int *)o == 1 && *(int *)(o + 8) == *(int *)(w + 8)
                && *(int *)(o + 4) == *(int *)(w + 4) && *(int *)(o + 0x26C) != 0x12
                && *(int *)(o + 0x260) == 0x1C && AI_CheckSightOn(id, *(float *)(w + 0x7C0)) != 0) {
                found = 1;
                break;
            }
        }
        if (id != 0)
            isysGroupForExit(id, 0);
        if (found)
            return 1;
    }
    return 0;
}

/* Looks through the other group members for a partner to react to. */
static int func_0009FB88(char *w)
{
    int *g;
    int id;
    int res;
    char *o;
    char *pos;
    char *k;
    float h;

    if (*(int *)(w + 0x38) != 0) {
        if (*(int *)(w + 0x260) != 0x1C)
            goto ret0;
        res = 1;
        id = 0;
        for (g = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); g != 0; g = isysGroupForNext(g, 0)) {
            id = *g;
            o = *(char **)(GetScriptCharacterClass(id) + 0x1200);
            if (o != 0 && *(int *)o == 1 && *(int *)(o + 8) == *(int *)(w + 8)
                && *(int *)(o + 4) == *(int *)(w + 4) && *(int *)(o + 8) != -1
                && *(int *)(o + 0x26C) != 0x12) {
                if (Kite_CmpPathPoint(w + 0x640, o + 0x600) != 0)
                    res = -1;
                else if (Kite_CmpPathPoint(w + 0x660, o + 0x600) != 0)
                    res = -1;
                else {
                    if (*(int *)(w + 0x274) != *(int *)(o + 0x274))
                        res = 0;
                    if (Kite_CmpPathPoint(w + 0x600, o + 0x600) == 0)
                        res = 0;
                }
            }
        }
        if (id != 0)
            isysGroupForExit(id, 0);
        h = *(float *)(w + 0x324);
        if (inRange(w, h, distXYZ(w + 0x600, w + 0x50)))
            return 1;
        if (arrowNear(w, w + 0x600))
            return 1;
        if (res == -1)
            return 1;
        if (partnerSees(w))
            return 1;
        return *(float *)(w + 0x298) < *(float *)(w + 0x294) ? 0 : res != 0;
    }
    if (*(int *)(w + 0x28) == 0)
        goto ret0;
    k = *(char **)(w + 0x2C);
    if (k == 0)
        goto ret0;
    if (*(int *)(w + 0x278) == 0xE)
        goto ret0;
    if (*(int *)(w + 0x260) == 0x20)
        goto ret0;
    pos = w + 0x600;
    if (*(int *)(w + 0x26C) == 0xE)
        goto ret0;
    if (Kite_CmpPathPoint(k + 0x680, pos) != 0) {
        if (*(int *)(w + 0x260) == 0x1C) {
            if (*(int *)(*(char **)(w + 0x2C) + 0x6AC) != 0)
                *(float *)(w + 0x2CC) = 0.0f;
            if (!(*(float *)(w + 0x2CC) > *(float *)(w + 0x2BC)))
                goto ret0;
        }
        return 1;
    }
    if (*(int *)(w + 0x260) != 0x1C)
        goto ret0;
    if (Kite_CmpPathPoint(*(char **)(w + 0x2C) + 0x600, pos) != 0)
        goto ret0;
    if (Kite_CmpPathPoint(*(char **)(w + 0x2C) + 0x640, pos) != 0)
        goto ret0;
    return Kite_CmpPathPoint(*(char **)(w + 0x2C) + 0x660, pos) == 0;
ret0:
    return 0;
}

static inline int probe(Geo *g, void *from, void *to, s128 *res)
{
    if (ClipCollisionDirectCallBack(g, from, to, ((char *)&gcGlobalVar) + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)) {
        float *pl = GetCollisionDBPlane(GetGeometryPointerCollisionDB(g));
        register float y __asm__("$f1") = pl[1];
        if (0.70710665f < y) {
            *res = g->pos;
            return 1;
        }
    }
    return 0;
}

/* Probes the ground under the actor, updates w+0x7A0 and returns whether it is above ground. */
static int func_000A0058(char *w)
{
    char *l0;
    char *l1;
    int hit;
    struct {
        s128 from;
        s128 to;
        V8 res30;
        V8 a;
    } L;
    Geo g;
    int state = *(int *)(w + 0x274);

    if (state == 0xD)
        return 0;
    if (state == 0xC)
        return 0;
    if (*(int *)(w + 0x40) == 0)
        return 0;
    l0 = GetLayoutClass(isysGetThisSubThread());
    l1 = GetLayoutClass(isysGetThisSubThread());
    memset(&L.a, 0, 0x10);
    L.a.y = *(float *)(w + 0x7A0);
    L.res30 = L.a;
    L.from = L.to = **(s128 **)(l1 + 0x134);
    ((float *)&L.to)[1] -= *(float *)(*(char **)(w + 0x20) + 0xF8);
    hit = probe(&g, &L.from, &L.to, (s128 *)&L.res30);
    if (hit)
        *(float *)(w + 0x7A0) = L.res30.y;
    {
        char *a = *(char **)(w + 0x20);

        if (*(float *)(a + 0xF4) < *(float *)(*(char **)(l0 + 0x134) + 4) - L.res30.y && *(int *)(a + 0x108) != 0)
            return 0;
        return 1;
    }
}

/* Tests whether the animal can attack the target from the layout it is in. */
static int func_000A01D0(Animal *a, Target *t)
{
    float r;
    char *lay;
    char *ch;
    int ok;

    r = a->f98 / a->f90;
    if (a->state != 7) {
        return 0;
    }
    if (3.0f < a->f324) {
        return 0;
    }
    if (a->fA0 < 0.1736481f) {
        return 0;
    }
    if (r < 0.1736481f) {
        return 0;
    }
    if (0.7071066498756409f < r) {
        return 0;
    }
    ok = AI_CheckInAnimalLayout(t->pos, a->pos);
    if (!ok) {
        return 0;
    }
    if (a->f94 < 20.0f) {
        return 0;
    }
    if (t->fC < t->f10 * 0.5f) {
        return 0;
    }
    lay = GetLayoutClass(a->id);
    ch = GetCharacterClass(a->id);
    ok = 0;
    if (*(int *)(lay + 0x124) != 0 && ch[0x362] == 0) {
        if (ABS(a->f344) > ABS(a->f340) && ABS(a->f344) > ABS(a->f348)) {
            ok = 0;
        } else {
            ok = 1;
        }
    }
    return ok != 0;
}

/* Tests the horse parent and the target position along the dominant axis. */
static int func_000A0390(char *w, char *t)
{
    char *layout;
    char *chara;
    int r;
    float y;

    if (!AI_CheckHorseParent(*(int *)(w + 0x24)))
        return 0;
    if (*(float *)(t + 0x1C) <= 7.0f)
        return 0;
    r = AI_CheckInAnimalLayout(t + 0x30, w + 0x50);
    if (!r)
        return 0;
    layout = GetLayoutClass(*(int *)(w + 0x24));
    chara = GetCharacterClass(*(int *)(w + 0x24));
    r = 0;
    if (*(int *)(layout + 0x124) != 0) {
        if (*(signed char *)(chara + 0x362) == 0) {
            y = *(float *)(w + 0x344);
            if (ABS(y) > ABS(*(float *)(w + 0x340)) && ABS(y) > ABS(*(float *)(w + 0x348)))
                r = 0;
            else
                r = 1;
        }
    }
    return r != 0;
}

/* Variant of the previous test for a second kind of target. */
static int func_000A04C8(char *ai, char *target)
{
    int side = AI_CheckHorseParent(*(void **)(ai + 0x24));
    char *layout;
    char *chara;

    if (!side)
        return 1;
    if (*(float *)(target + 0x1C) < 6.0f)
        return 1;
    if (!AI_CheckInAnimalLayout(target + 0x30, ai + 0x50))
        return 1;
    layout = GetLayoutClass(*(void **)(ai + 0x24));
    chara = GetCharacterClass(*(void **)(ai + 0x24));
    side = 0;
    if (*(int *)(layout + 0x124) && !*(signed char *)(chara + 0x362)) {
        if (ABS(*(float *)(ai + 0x344)) > ABS(*(float *)(ai + 0x340))) {
            if (ABS(*(float *)(ai + 0x344)) > ABS(*(float *)(ai + 0x348)))
                side = 0;
            else
                side = 1;
        } else {
            side = 1;
        }
    }
    return !side;
}

static inline void quatRotateVector(Vec4 *out0, float *quat0, char *vec0)
{
    register char *vec __asm__("$4") = vec0;
    register Vec4 *out __asm__("$2") = out0;
    register float *quat __asm__("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* Heading of b relative to a. x is a zero pinned to $f2 behind an empty asm so the later z zero is built
 * fresh. */
static float func_000A0600(char *a, char *b)
{
    Vec4 v __attribute__((aligned(16)));
    float z, dist, d, x, r1, r2, r3;
    float one = 1.0f;
    char *thr, *la, *lt;

    if (*(int *)a != 8)
        return one;
    if (*(int *)b != 5)
        return one;
    {
    thr = (char *)isysGetThisSubThread();
    la = GetLayoutClass(*(int *)(a + 0x24));
    lt = GetLayoutClass((int)thr);
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dist) : "r"(*(char **)(lt + 0x134)), "r"(b + 0x50) : "$2", "$4");
    quatRotateVector(&v, *(float **)(la + 0x13C), &ZUnitVector);
    v.f[1] = 0.0f;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(&v) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(&v), "r"(a + 0x240) : "$2");
    { register float z0 __asm__("$f2") = 0.0f; register float x0 __asm__("$f12"); char *p; __asm__ __volatile__("" : "+f"(z0)); p = a + 0x2E0; __asm__("" : : "r"(p));
    if (d > z0) {
        float len;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             ".word 0x4BA703BD\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(len) : "r"(p) : "$2");
        { register float t __asm__("$f0") = *(float *)(b + 0x1C) - len; x0 = d * t; }
    } else x0 = z0;
    z = 0.0f;
    r1 = AI_GetInterRatioOutCut(x0, z, 2.0f, z, 1.0f);
    }
    x = d * dist * *(float *)(a + 0xA0);
    if (x < z)
        x = z;
    r2 = AI_GetInterRatioOutCut(x, 1.0f, 10.0f, z, 3.0f);
    r3 = AI_GetInterRatioOutCut(*(float *)(b + 0x1C), 5.0f, 10.0f, z, 1.0f);
    return one + r1 + r2 * r3;
    }
}

static inline float xzDist2(void *a, void *b)
{
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(f)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
    return f;
}

static inline float xzDist(void *a, void *b)
{
    float f;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(f)
                         : "r"(a), "r"(b)
                         : "$2", "memory");
    return f;
}

static inline int atPoint(int *w)
{
    return AI_CheckPathPoint(isysGetThisSubThread(), (char *)w + 0x50, 3.0f, 100.0f);
}

/* Approach state machine: switches on w[0] and moves between waiting, attacking and following. */
static void func_000A0888(char *obj, int *w)
{
    char *s1;
    char *lay;
    float d1;
    float d2;
    float d3;
    int v;
    int r;

    switch (w[0]) {
    case 1:
        if (func_000A01D0(obj, (char *)w)) {
            w[0] = 2;
            break;
        }
        if (func_000A0390(obj, (char *)w)) {
            w[0] = 5;
            break;
        }
        s1 = obj + 0x560;
        lay = GetLayoutClass(isysGetThisSubThread());
        {
            char *p = *(char **)(lay + 0x134);
            d1 = xzDist2(p, s1);
            d2 = xzDist2((char *)w + 0x30, s1);
            d3 = xzDist(p, (char *)w + 0x30);
        }
        if (!AI_CheckInAnimalLayout((char *)w + 0x30, obj + 0x50))
            v = 1;
        else if (AI_CheckInAnimalLayout(s1, *(char **)(lay + 0x134)))
            v = 0;
        else if (d2 < d1)
            v = 1;
        else
            v = (100.0f < *(float *)(w + 0x10) - d3) ? 1 : 0;
        if (v != 0) {
            w[2] = 1;
            break;
        }
        if (*(float *)(w + 3) > *(float *)(w + 4))
            w[2] = 1;
        break;
    case 2:
        if (atPoint(w) == 0) {
            __asm__("" ::: "$2");
            if (func_000A0390(obj, (char *)w)) {
                w[0] = 5;
                break;
            }
            if (3.0f < *(float *)(w + 7))
                r = 1;
            else
                r = w[10] == 0;
            if (r == 0)
                break;
        }
        w[0] = 3;
        break;
    case 3:
        r = AI_CheckPathPoint(isysGetThisSubThread(), (char *)w + 0x70, 5.0f, 100.0f);
        if (r == 0)
            break;
        w[0] = 6;
        break;
    case 5:
        r = func_000A04C8(obj, (char *)w);
        if (r == 0)
            break;
        w[0] = 6;
        break;
    case 6:
        if (func_000A0390(obj, (char *)w)) {
            w[0] = 5;
            break;
        }
        if (AI_CheckPathPoint(isysGetThisSubThread(), (char *)w + 0x70, 5.0f, 100.0f) == 0)
            break;
        w[0] = 0;
        w[2] = 1;
        break;
    }
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize3(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline float distXZ(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Starts the next stretch from where the animal is, but no lower than its flying height. */
static inline void startHere(char *w, char *s)
{
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float y;

    Q(s, 0x80) = *(s128 *)P(layout, 0x134);
    F(s, 0x14) = 0.0f;
    y = F(w, 0x54) + F(s, 0x64);
    if (F(s, 0x84) < y)
        F(s, 0x84) = y;
}

/* Puts the goal `dist` away from the target along `dir`, led by the target's own movement. */
static inline void setGoal(Vec4 *goal, Vec4 *dir, char *w, char *s, float dist, float height)
{
    int target = I(w, 0x24);
    char *layout = GetLayoutClass(isysGetThisSubThread());
    char *targetLayout = GetLayoutClass(target);
    Vec4 off;
    Vec4 lead;
    Vec4 pos;
    float t;
    float *own;

    vscale4(&off, dir, dist);
    off.f[1] = height;
    pos.q = off.q;
    vadd3(&pos, P(targetLayout, 0x134), &pos);
    t = AI_GetInterRatioOutCut(F(s, 0x1C), 3.0f, 15.0f, 0.0f, 10.0f);
    lead.q = Q(w, 0x340);
    lead.f[1] = 0.0f;
    normalize3(&lead);
    vscale4(&lead, &lead, t);
    vadd3(&pos, &pos, &lead);
    goal->q = pos.q;
    own = P(layout, 0x134);
    t = distXZ(goal, own);
    if (own[1] - goal->f[1] > t)
        goal->f[1] = own[1] - t;
    dir->f[1] = goal->f[1] - F(P(targetLayout, 0x134), 4);
}

static inline void randomDir(Vec4 *dir)
{
    dir->f[0] = iosGetRandom() * 2.0f - 1.0f;
    dir->f[1] = 0.0f;
    dir->f[2] = iosGetRandom();
    dir->f[3] = 0.0f;
    normalize3(dir);
}

/* Sets up the flight when its state (0x4 of the flight work) changes. */
static void func_000A0B40(char *w, char *s)
{
    int me = isysGetThisSubThread();

    if (I(s, 4) == I(s, 0))
        return;
    F(s, 0xC) = 0.0f;
    switch (I(s, 0)) {
    case 1:
        F(s, 0x10) = F(P(w, 0x20), 0x124) + F(P(w, 0x20), 0x128) * iosGetRandom();
        break;
    case 2:
    {
        randomDir((Vec4 *)(s + 0x60));
        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 2.0f, 0.0f);
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x50);
        I(s, 0x28) = 1;
        F(s, 0x24) = 0.0f;
        ZERO(s + 0xA0);
        ZERO(s + 0xB0);
        break;
    }
    case 3:
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x90);
        Q(s, 0x90) = Q(w, 0x600);
        break;
    case 5:
    {
        float height = AI_GetInterRatioOutCut(distXZ(s + 0x50, P(GetLayoutClass(me), 0x134)), 10.0f, 30.0f, 0.0f, 3.0f) + 2.0f;

        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 5.0f, height);
        startHere(w, s);
        Q(s, 0x70) = Q(s, 0x50);
        F(s, 0x20) = 0.0f;
        break;
    }
    case 6:
    {
        Vec4 point;

        Q(s, 0x80) = Q(s, 0x70);
        KiteSpecial_SetNewPathPoint(&point, w + 0x560, w + 0x370, s + 0x80);
        Q(s, 0x70) = point.q;
        break;
    }
    }
}

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vdot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(m) : "memory");
}

/* How fast the target turns away from the bat's heading, in degrees per second. */
static inline void updateTurn(char *w, char *s)
{
    char *layout = GetLayoutClass(I(w, 0x24));
    char *heading = w + 0x350;
    Vec4 own;
    Vec4 other;
    float angle;
    float dt;

    rotateTo(&own, &ZUnitVector, heading);
    rotateTo(&other, &ZUnitVector, P(layout, 0x13C));
    own.f[1] = 0.0f;
    other.f[1] = 0.0f;
    normalize3(&own);
    normalize3(&other);
    angle = iosGetACosfExact(vdot(&own, &other)) * 57.29578f;
    dt = gcGlobalVar.dt;
    if (dt > 0.0f)
        angle /= dt;
    else
        angle = 0.0f;
    AI_UpdateVelocity(s + 0x20, angle, 100.0f);
}

static inline void scaleAndLift(Vec4 *v, float dist, float height)
{
    vscale4(v, v, dist);
    v->f[1] += height;
}

/* A step from the start back past the goal: 20 along and 5 up, turned around. */
static inline void stepBack(Vec4 *back, void *start, void *goal)
{
    Matrix turn;

    vsub3(back, start, goal);
    back->f[1] = 0.0f;
    normalize3(back);
    scaleAndLift(back, 20.0f, 5.0f);
    iosRotMatrixY(&turn, 3.1415927f);
    transform(back, &turn, back);
}

/* Runs one frame of the flight state. */
static void func_000A1080(char *w, char *s)
{
    int me = isysGetThisSubThread();

    F(s, 0x18) = func_000A0600(w, s);
    switch (I(s, 0)) {
    case 0:
        I(s, 8) = 1;
        break;
    case 1:
        Q(s, 0x90) = Q(w, 0x50);
        break;
    case 2: {
        Vec4 ahead;
        char *layout = GetLayoutClass(me);

        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 2.0f, 0.0f);
        Q(s, 0x70) = Q(s, 0x50);
        {
            Vec4 back;

            stepBack(&back, s + 0x80, s + 0x70);
            vadd3(&ahead, s + 0x70, &back);
            vadd3(s + 0x90, P(layout, 0x134), &back);
            if (I(s, 0x24) == 0) {
                Geometry first;
                Geometry second;

                if (!CLIP(&first, s + 0x80, s + 0x70) && !CLIP(&second, s + 0x70, &ahead))
                    I(s, 0x28) = 1;
                else
                    I(s, 0x28) = 0;
                Q(s, 0xA0) = first.hit;
                Q(s, 0xB0) = second.hit;
                I(s, 0x24) = 1;
            }
        }
        if (F(s, 0x14) > 5.0f)
            startHere(w, s);
        break;
    }
    case 5: {
        float dist = distXZ(s + 0x50, P(GetLayoutClass(me), 0x134));
        float height = AI_GetInterRatioOutCut(dist, 30.0f, 50.0f, 0.0f, 3.0f);
        float turn;

        updateTurn(w, s);
        turn = AI_GetInterRatioOutCut(F(s, 0x20), 20.0f, 90.0f, 0.0f, 5.0f);
        turn *= AI_GetInterRatioOutCut(dist, 5.0f, 20.0f, 1.0f, 0.5f);
        height += turn;
        setGoal((Vec4 *)(s + 0x50), (Vec4 *)(s + 0x60), w, s, 5.0f, height + 2.0f);
        Q(s, 0x70) = Q(s, 0x50);
        if (F(s, 0x14) > 5.0f)
            startHere(w, s);
        if (F(s, 0x14) == 0.0f) {
            F(s, 0x60) = iosGetRandom() * 2.0f - 1.0f;
            F(s, 0x68) = iosGetRandom() * 2.0f - 1.0f;
        }
        break;
    }
    }
}

static inline float distXZSq(float *a, float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Tests whether the kite has reached its next path point. */
static int func_000A1950(char *k)
{
    if (*(int *)(k + 0x38) != 0) {
        if (!Kite_CmpPathPoint(k + 0x600, k + 0x620)) {
            char *path = k + 0x7D0;
            char *lay = GetLayoutClass(isysGetThisSubThread());
            float *pos = (float *)(k + 0x560);
            float dPlayer = distXZSq(*(float **)(lay + 0x134), pos);
            float dTarget = distXZSq((float *)(k + 0x800), pos);
            float dist = distXZ(*(float **)(lay + 0x134), (float *)(k + 0x800));
            int far;

            if (!AI_CheckInAnimalLayout((float *)(k + 0x800), k + 0x50))
                far = 1;
            else if (AI_CheckInAnimalLayout(pos, *(void **)(lay + 0x134)))
                far = 0;
            else if (dTarget < dPlayer)
                far = 1;
            else
                far = 100.0f < *(float *)(path + 0x40) - dist;
            if (!far)
                return 1;
        }
        if (8.0f < *(float *)(k + 0x324) && AI_CheckInAnimalLayout((float *)(k + 0x800), k + 0x50))
            return 1;
    }
    return 0;
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalizeInto(Vec4 *v0, Vec4 *v1)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v0), "r"(v1) : "memory");
}

static inline void conjugate(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatRotateMem(void *out, void *quat, void *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void quatRotateVectorV1(Vec4 *out, Vec4 *quat0, Vec4 *vec)
{
    register Vec4 *quat __asm__("$3") = quat0;

    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

/* Aims the animal along the direction to its target, h above it. */
static void func_000A1AC0(char *obj, Vec4 *out, Vec4 *add, float h)
{
    Vec4 b;
    Vec4 a;
    Vec4 dir;
    Vec4 tmp;
    Vec4 q;
    Vec4 iq;
    char *lay;

    lay = GetLayoutClass(isysGetThisSubThread());
    subXYZ(&a, (Vec4 *)(obj + 0x600), (Vec4 *)(obj + 0x680));
    subXYZ(&b, *(Vec4 **)(lay + 0x134), (Vec4 *)(obj + 0x680));
    if (AI_CheckNormZero(&a) != 0) {
        normalizeInto(&dir, &a);
    } else {
        addXYZ(out, (Vec4 *)(obj + 0x600), add);
        return;
    }
    GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, &dir, &YUnitVector);
    conjugate(&iq, &q);
    quatRotateVectorV1(&a, &q, &a);
    quatRotateMem(&b, &q, &b);
    {
        float z = 0.0f;

        /* the Original sets up the 0.0f before loading b.f[2] */
        __asm__ __volatile__("" : "+f"(z));
        tmp.q = add->q;
        if (z < b.f[2])
            tmp.f[2] += b.f[2] + h;
        else
            tmp.f[2] += h;
    }
    if (tmp.f[2] > a.f[2])
        tmp.f[2] = a.f[2] + add->f[2];
    tmp.f[3] = 1.0f;
    quatRotateMem(&tmp, &iq, &tmp);
    addXYZ(&tmp, &tmp, (Vec4 *)(obj + 0x680));
    out->q = tmp.q;
}

static inline void quatRotatePinned(void *out, void *quat0, void *vec0)
{
    Vec4 *vec = vec0;
    register Vec4 *quat asm("$2") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline float lengthXYZ(void *v)
{
    float len;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(v) : "$2");
    return len;
}

static inline float calcTime(Work *w, float a)
{
    Vec4 n1;
    Vec4 n2;
    Vec4 d;
    float dist;

    subV(&d, &w->to, &w->from);
    dist = lengthXYZ(&d);
    normalizeXYZ(&d, &d);
    normalizeXYZ(&n1, &w->vel);
    normalizeXYZ(&n2, &w->acc);
    return AI_GetTimeFromAccelC3(lengthXYZ(&w->vel) * dotXYZ(&n1, &d),
                                 lengthXYZ(&w->acc) * dotXYZ(&n2, &d), dist, a);
}

/* Plans an accelerated flight to the target and stores its duration. */
static void func_000A1DD0(Obj *obj, PlanTarget *tgt, Work *w)
{
    Vec4 q;
    Layout *l = GetLayoutClass(isysGetThisSubThread());
    float one;
    Vec4 *z;

    AI_GetYRotQuaternion(q.f, l->rot);
    quatRotatePinned(&w->vel, &q, &obj->vel);
    z = &ZeroVector;
    one = 1.0f;
    /* the Original loads 1.0f before the ZeroVector copies */
    __asm__ __volatile__("" : "+f"(one));
    w->acc.q = z->q;
    w->from.q = l->pos->q;
    w->to.q = tgt->pos.q;
    w->x70.q = z->q;
    w->scale = one;
    if (tgt->accel > 0.0f)
        w->time = calcTime(w, 0.0f);
    else
        w->time = calcTime(w, 10.0f);
}

static inline void quatRotateBothPinned(Vec4 *out, Vec4 *quat0, Vec4 *vec0)
{
    register Vec4 *vec asm("$2") = vec0;
    register Vec4 *quat asm("$3") = quat0;
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline float calcTimeDir(PlanWorkDir *w, float a)
{
    Vec4 n1;
    Vec4 n2;
    Vec4 d;
    float dist;

    subV(&d, &w->to, &w->from);
    dist = lengthXYZ(&d);
    normalizeXYZ(&d, &d);
    normalizeXYZ(&n1, &w->vel);
    normalizeXYZ(&n2, &w->acc);
    return AI_GetTimeFromAccelC3(lengthXYZ(&w->vel) * dotXYZ(&n1, &d),
                                 lengthXYZ(&w->acc) * dotXYZ(&n2, &d), dist, a);
}

/* Plans an accelerated flight that also arrives along a given direction. */
static void func_000A21B0(PlanObjDir *obj, PlanTargetDir *tgt, PlanWorkDir *w)
{
    Vec4 q;
    Vec4 d;
    float len;
    Layout *l = GetLayoutClass(isysGetThisSubThread());

    AI_GetYRotQuaternion(q.f, l->rot);
    quatRotateBothPinned(&w->vel, &q, &obj->vel);
    w->acc.q = tgt->dir.q;
    w->acc.f[1] = 0.0f;
    normalizeXYZ(&w->acc, &w->acc);
    len = lengthXYZ(&obj->vel);
    subV(&d, &obj->a, &obj->b);
    normalizeXYZ(&d, &d);
    vscale4(&w->acc, &w->acc, len + (-iosGetASinfExact(d.f[1]) * obj->k / (3.14159265f * 5.0f) + 1.0f));
    w->from.q = l->pos->q;
    w->to.q = tgt->pos.q;
    w->x70.q = ZeroVector.q;
    w->x94 = 0.0f;
    if (w->x94 < tgt->accel)
        w->time = calcTimeDir(w, w->x94);
    else
        w->time = calcTimeDir(w, 10.0f);
}

/* Steps the planned flight: position, velocity and acceleration. */
static void func_000A2678(void *u, char *w)
{
    float zero = 0.0f;

    AI_GetAccelC3XYZ((float *)(w + 0x20), (float *)(w + 0x30), (float *)(w + 0x40), (float *)(w + 0x50), (float *)(w + 0x60), (float *)(w + 0x70), *(float *)(w + 0x90));
    AI_GetAccelA3XYZ((float *)w, (float *)(w + 0x30), (float *)(w + 0x50), (float *)(w + 0x60), (float *)(w + 0x70), *(float *)(w + 0x90), (float *)(w + 0x20));
    AI_GetAccelB3XYZ((float *)(w + 0x10), (float *)(w + 0x30), (float *)(w + 0x40), (float *)(w + 0x50), (float *)(w + 0x60), (float *)(w + 0x20), *(float *)(w + 0x90));
    if (*(float *)(w + 0x94) != zero) {
        *(float *)(w + 0xA0) = AI_GetAccelC3(zero, zero, zero, zero, *(float *)(w + 0x94), *(float *)(w + 0x90));
        *(float *)(w + 0x98) = AI_GetAccelA3(zero, zero, zero, *(float *)(w + 0x94), *(float *)(w + 0x90), *(float *)(w + 0xA0));
        *(float *)(w + 0x9C) = AI_GetAccelB3(zero, zero, zero, zero, *(float *)(w + 0x90), *(float *)(w + 0xA0));
    } else {
        *(float *)(w + 0x98) = zero;
        *(float *)(w + 0x9C) = zero;
        *(float *)(w + 0xA0) = zero;
    }
}

static inline float distSq(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline int isAir(int st)
{
    if (st == 2 || st == 4 || st == 6 || st == 3 || st == 5 || st == 8)
        return 1;
    return 0;
}

static inline int isLanding(int st, int *p)
{
    return st == 7 && *p == 1;
}

static inline int isFree(int st, int *p)
{
    int r = 1;

    if (st == 7)
        r = *p != 1;
    return r;
}

static inline int isWalk(char *w)
{
    return I(w, 0x274) == 7;
}

static inline int isNear(char *w, int *p)
{
    char *lc = GetLayoutClass(isysGetThisSubThread());
    register int k __asm__("$2") = 7;

    if (I(w, 0x274) != k)
        return 0;
    if (*p != 2)
        return 0;
    if (25.0f < distSq(w + 0x820, *(char **)(lc + 0x134)))
        return 0;
    return 1;
}

static inline int isWait(char *w, int *p)
{
    if (I(w, 0x274) != 7 || I(w, 0x26C) != 15)
        return 0;
    return *p == 3;
}

static inline int isGround(int st)
{
    return !isAir(st);
}

static inline int canDive(char *w, char *q)
{
    int st = I(w, 0x274);

    if (15.0f < *(float *)(q + 0x40))
        return 0;
    if (!(st == 2 || st == 4 || st == 6 || st == 8))
        return 0;
    if (10.0f < F(w, 0x290))
        return 1;
    if (F(w, 0x31C) < ((float (*)(char *, char *, char *))func_000A1DD0)(w, q, w + 0x6B0))
        return 0;
    return 1;
}

static inline int canGlide(char *w, char *q)
{
    int st = I(w, 0x274);

    if (st == 7 && *(float *)(q + 0x40) < 10.0f)
        return 1;
    if (st != 3 && st != 5)
        return 0;
    if (15.0f < *(float *)(q + 0x40))
        return 0;
    return 1;
}

static inline int canLand(char *w)
{
    int st = I(w, 0x274);

    if (isWait(w, (int *)(w + 0x7D0)))
        return 1;
    if (st == 3 || st == 5)
        return 0;
    return 1;
}

/* Picks a flying creature's next state (0x27C) from the current one (0x268), its height, its speed and the
 * player's position. The checks it calls are defined above: gcc only emits the Original branches when it
 * has seen their bodies. */
static void func_000A27C8(char *w)
{
    int *p;
    int st;

    isysGetThisSubThread();
    switch (I(w, 0x268)) {
    case 0:
        if (I(w, 0x288) == 0)
            I(w, 0x288) = func_0009F470(w);
        if (((int (*)(char *, char *))func_0009F6E8)(w, w + 0xB0))
            I(w, 0x27C) = 2;
        break;
    case 4:
        st = I(w, 0x274);
        if (isAir(st)) {
            I(w, 0x27C) = 9;
        } else if (p = (int *)(w + 0x7D0), isLanding(st, p)) {
            I(w, 0x27C) = 5;
        } else if (isNear(w, p)) {
            I(w, 0x27C) = 7;
        } else if (func_0009F170((Creature *)w)) {
            I(w, 0x27C) = 6;
        } else if (I(w, 0x274) == 1 && 5.0f < F(w, 0x290)) {
            I(w, 0x27C) = 5;
        }
        break;
    case 6:
        if (I(w, 0x40)) {
            I(w, 0x27C) = 4;
        } else if (st = I(w, 0x274), isAir(st)) {
            I(w, 0x27C) = 9;
        } else if (p = (int *)(w + 0x7D0), isLanding(st, p)) {
            I(w, 0x27C) = 5;
        } else if (isNear(w, p)) {
            I(w, 0x27C) = 7;
        } else if (func_0009EF98(w)) {
            I(w, 0x27C) = 4;
        } else if (I(w, 0x274) == 1 && F(w, 0x298) < 5.0f) {
            I(w, 0x27C) = 5;
        }
        break;
    case 7:
        if (isWalk(w))
            I(w, 0x27C) = 4;
        break;
    case 5:
        if (I(w, 0) == 8) {
            if (isFree(I(w, 0x274), (int *)(w + 0x7D0)))
                I(w, 0x27C) = 6;
        } else {
            register int now __asm__("$2") = I(w, 0x274);

            if (now != 1 || func_0009EF98(w)) {
                I(w, 0x27C) = 4;
            } else if (func_0009F170((Creature *)w)) {
                if (I(w, 0x274) != 1 || 5.0f < F(w, 0x298))
                    I(w, 0x27C) = 6;
            }
        }
        break;
    case 9:
        if (isGround(I(w, 0x274))) {
            I(w, 0x27C) = 13;
        } else if (canDive(w, w + 0xB0)) {
            I(w, 0x27C) = 14;
        } else if (canGlide(w, w + 0xB0)) {
            I(w, 0x27C) = 15;
        }
        break;
    case 14:
        if (F(w, 0x290) >= F(w, 0x740))
            I(w, 0x27C) = 0;
        break;
    case 15:
        if (canLand(w))
            I(w, 0x27C) = 16;
        break;
    case 18:
        if (((int (*)(char *))func_0009F308)(w))
            I(w, 0x27C) = 19;
        break;
    case 20:
        if (F(w, 0x290) > F(w, 0x28C) || I(w, 0x40))
            I(w, 0x27C) = 4;
        break;
    case 2:
    case 13:
    case 16:
        I(w, 0x27C) = 4;
        break;
    }
}

static inline void setMode(Kite *k, int mode)
{
    k->mode = mode;
    k->changed = 1;
}

/* Reacts to damage from the bow, the sword or an impact by switching mode. */
static void func_000A2D50(Kite *k)
{
    void *th = isysGetThisSubThread();

    k->changed = 0;
    switch (k->state) {
    case 2:
        if (k->event == 0x1D)
            setMode(k, 2);
        break;
    case 4:
        if (k->event == 0x1E)
            setMode(k, 4);
        break;
    case 6:
        if (k->event == 0x1F)
            setMode(k, 6);
        break;
    case 5:
        if (k->event == 0x1F)
            setMode(k, 5);
        break;
    case 20:
        if (k->event == 0x1E)
            setMode(k, 20);
        break;
    }
    switch (k->sub) {
    case 0:
        setMode(k, 0);
        break;
    case 7:
        setMode(k, 7);
        break;
    case 9:
        setMode(k, 9);
        break;
    case 13:
        setMode(k, 13);
        break;
    case 14:
        setMode(k, 14);
        break;
    case 15:
        setMode(k, 15);
        break;
    case 16:
        setMode(k, 16);
        break;
    case 19:
        setMode(k, 19);
        break;
    }
    if (k->mode < 18 && k->event == 0x21) {
        setMode(k, 18);
        k->damaged = 0;
    }
    if (k->mode < 18) {
        if (AI_CheckDamage_Bow(0, th) || AI_CheckDamage_Sword(0, th) || AI_CheckDamage_SoundBow(0, th)
            || (k->impact && AI_CheckDamage_Impact(0, th)))
            k->damaged = 1;
    }
}

static inline float length3(void *a)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a) : "$2");
    return d;
}

static inline void randomAround(void *out, void *center, float rmin, float rmax)
{
    Vec4 ofs;

    AI_GetRandomCircleOfsXZ(&ofs, rmin, rmax);
    vadd3(out, center, &ofs);
}

/* Sets up the state being entered: its event list, target point and flight plan. */
static void func_000A2F48(char *w)
{
    int i;
    int t;
    char *k;
    float len;
    ColResult res;
    Vec4 tmp;
    Vec4 pos;

    isysGetThisSubThread();
    if (I(w, 0x268) == I(w, 0x26C))
        return;
    I(w, 0x290) = 0;
    I(w, 0x2B8) = 0;
    I(w, 0x2C8) = 0;
    I(w, 0x320) = 0;
    I(w, 0x2E0) = 0;
    I(w, 0x300) = 0;
    switch (I(w, 0x26C)) {
    case 0:
        Q(w, 0x2E0) = ZeroVector.q;
        F(w, 0x28C) = 10.0f;
        F(w, 0x304) = 0.0f;
        F(w, 0x30C) = 1.0f;
        I(w, 0x318) = 0;
        I(w, 0x2FC) = 0;
        I(w, 0x2F8) = 0;
        I(w, 0x2F4) = 0;
        F(w, 0x314) = 1.0f;
        break;
    case 2:
        F(w, 0x30C) = 1.0f;
        F(w, 0x314) = 1.0f;
        I(w, 0x764) = 0;
        I(w, 0x318) = 0;
        I(w, 0x2FC) = 0;
        k = *(char **)(w + 0x20);
        F(w, 0x304) = iosGetASinfExact(F(k, 0xC4) / length3(k + 0xC0));
        Q(w, 0x2E0) = Q(*(char **)(w + 0x20), 0xC0);
        break;
    case 4:
        I(w, 0x584) = 1;
        F(w, 0x28C) = 0.0f;
        I(w, 0x300) = 0;
        if (I(w, 0) == 8)
            return;
        for (i = 0; i < 2; i++)
            Kite_SetEventIDList(w + 0x370, 1, i);
        break;
    case 5:
        F(w, 0x28C) = 5.0f;
        break;
    case 6:
        F(w, 0x28C) = 5.0f;
        break;
    case 7:
        F(w, 0x28C) = 5.0f;
        break;
    case 9:
        t = I(w, 0x274);
        if (t == 4 || t == 6 || t == 8) {
            char *dst = w + 0x770;
            char *base = w + 0x590;
            Vec4 *pp = &pos;
            float r = F(*(char **)(w + 0x20), 0xE8) * 0.9f;

            randomAround(pp, base, r * 0.19999999f, r);
            tmp.q = pos.q;
            tmp.f[1] -= 2.0f;
            pos.f[1] += 2.0f;
            if (ClipCollisionDirectCallBack(&res, pp, &tmp, ((char *)&gcGlobalVar) + 0x230, AI_JudgeNotCharaObjFunc, 0, 0,
                                            AI_JudgeColAttrFunc, 0) != 0) {
                if (GetCollisionDBPlane(GetGeometryPointerCollisionDB(&res))[1] > 0.785398126f) {
                    I(w, 0x798) = 1;
                    Q(dst, 0) = res.hit.q;
                } else {
                    I(w, 0x798) = 0;
                    /* Through the union, so the load may alias the int store above and stays after it. */
                    Q(dst, 0) = ((Vec4 *)base)->q;
                }
            } else {
                float y = F(base, 4);

                I(w, 0x798) = 0;
                pos.f[1] = y;
                Q(dst, 0) = pos.q;
            }
            I(w, 0x764) = 1;
        } else if (t == 5) {
            char *dst = w + 0x770;
            char *base = w + 0x590;

            AI_GetRandomCircleOfsXZ(&res.start, 1.0f, F(*(char **)(w + 0x20), 0xE8) * 0.9f);
            vadd3(dst, base, &res.start);
            I(w, 0x764) = 1;
        } else {
            I(w, 0x764) = 0;
        }
        break;
    case 0xE:
        func_000A1DD0(w, w + 0xB0, w + 0x6B0);
        func_000A2678(w, w + 0x6B0);
        F(w, 0x28C) = F(w, 0x740);
        break;
    case 0xF:
        func_000A21B0(w, w + 0xB0, w + 0x6B0);
        func_000A2678(w, w + 0x6B0);
        break;
    case 0x10:
        len = length3(w + 0x730);
        I(w, 0x764) = 0;
        quatRotateMem((Vec4 *)(w + 0x2E0), (float *)(w + 0x250), (Vec4 *)(w + 0x730));
        I(w, 0x2E0) = 0;
        normalizeXYZ(w + 0x2E0, w + 0x2E0);
        vscale4(w + 0x2E0, w + 0x2E0, len);
        I(w, 0x2F8) = 0;
        I(w, 0x2F4) = 0;
        break;
    case 0x14:
        F(w, 0x28C) = 10.0f;
        break;
    }
}

static inline void lerp(void *out, void *a, void *b, float t)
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

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

/* Direction of the path between two of its points, weighted by the distance to go. */
static inline void pathDir(Vec4 *out, char *from, char *to, float dist, float area)
{
    lerp(out, to + 0x30, from + 0x30, AI_GetAreaDistScale(dist, area));
    normalize3(out);
}

static inline void pathSlope(Vec4 *out, char *from, char *to, float dist, float area)
{
    lerp(out, to + 0x20, from + 0x20, AI_GetAreaDistScale(dist, area));
    normalize3(out);
}

/* Turns the pitch towards the slope of the flight direction. */
static inline void updatePitch(char *w, float y, float *angle, float offset, float *velocity, float scale)
{
    float a = iosGetASinfExact(y) + offset;

    if (a > 1.5707963f)
        a = 1.5707963f;
    else if (a < -1.5707963f)
        a = -1.5707963f;
    F(w, 0x300) = a;
    F(w, 0x2F8) = AI_GetRotVelocity(F(w, 0x2F8), a - *angle, 3.0f, 0.1f);
    *angle += F(w, 0x2F8) * gcGlobalVar.dt;
    AI_UpdateVelocity(velocity, *angle * scale, 0.1f);
}

/* Lift from the wings: the steady part follows the pitch, the other grows with the square of the speed. */
static inline float updateLift(char *w, char *spec, float *p, float speed, float amount, float wind, float rate)
{
    float base = p[8];
    float size;
    float *steady = (float *)(w + 0x314);
    float *extra = (float *)(w + 0x318);
    float t;

    AI_UpdateVelocity(steady, p[2] + F(w, 0x300) / 1.5707963f * p[4], p[3]);
    size = F(spec, 0x18);
    t = speed / (F(P(w, 0x20), 0x28) * size);
    AI_UpdateVelocity(extra, amount * (t * t) * wind, rate);
    return *steady + *extra + base;
}

/* One step of the flight: heading, pitch, speed and lift. */
static void func_000A33F8(char *w, char *from, char *to, float *p, Vec4 *blow)
{
    Vec4 wind;
    Vec4 dir;
    Vec4 slope;
    char *spec = w + 0x7D0;
    char *near;
    float c;
    float ang;
    float drop;
    float speed;
    float drag;
    float s;
    float rate;
    float limit;
    float lift;

    wind.q = blow->q;
    wind.f[2] *= F(spec, 0x18);
    pathDir(&dir, from, to, F(P(w, 0x20), 0xC), F(to, 0x44));
    limit = F(P(w, 0x20), 0xA4);
    rate = F(P(w, 0x20), 0xA8);
    c = vdot(&dir, w + 0x240);
    ang = iosGetACosfExact(c);
    ang *= (float)AI_GetSideSignalFromDirLev(w + 0x240, &dir);
    drop = 1.0f - (c + 1.0f) * 0.5f;
    F(w, 0x2F0) = c;
    F(w, 0x2F4) = AI_GetRotVelocity(F(w, 0x2F4) * 90.0f * 3.1415927f / 180.0f, ang, limit, rate) * 180.0f / (90.0f * 3.1415927f);
    if (I(w, 0x40))
        pathSlope(&slope, from, to, F(P(w, 0x20), 0xFC), F(to, 0x48));
    else
        pathSlope(&slope, from, to, F(P(w, 0x20), 0x10), F(to, 0x48));
    near = from + 0x20;
    if (I(w, 0x26C) == 2 || I(w, 0x26C) == 16)
        updatePitch(w, F(near, 4), (float *)(w + 0x304), p[0], (float *)(w + 0x2FC), p[1]);
    else
        updatePitch(w, slope.f[1], (float *)(w + 0x304), p[0], (float *)(w + 0x2FC), p[1]);
    lift = p[7];
    speed = vlen(w + 0x2E0);
    drag = -speed * F(P(w, 0x20), 0x20);
    if (F(w, 0x2E8) < 0.0f)
        drag = -drag;
    s = iosGetTableSin(ANGLE(F(w, 0x300)));
    {
        float mass = F(P(w, 0x20), 0x1C);
        float force = wind.f[2] * lift * (F(w, 0x314) - F(w, 0x318));

        force += -F(P(w, 0x20), 0x24) * mass * s * wind.f[1];
        speed += (force + drag) / mass * gcGlobalVar.dt;
    }
    F(w, 0x2E4) = speed * iosGetTableSin(ANGLE(F(w, 0x304)));
    F(w, 0x2E8) = speed * iosGetTableCos(ANGLE(F(w, 0x304)));
    if (I(w, 0x274) == 0 || I(w, 0x274) == 10) {
        float turn = F(w, 0x760);
        float gust = wind.f[3] + wind.f[0];
        float amount;

        if (turn < 0.0f)
            amount = -turn / 3.1415927f + drop;
        else
            amount = turn / 3.1415927f + drop;
        F(w, 0x30C) = updateLift(w, spec, p, speed, amount, gust, 10.0f);
    } else
        F(w, 0x30C) = updateLift(w, spec, p, speed, drop, wind.f[0], 2.0f);
}

static inline float distXYZPath(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

/* Steers towards the current path point; returns the interpolation ratio. */
static float func_000A3AA0(char *w, float max)
{
    Vec4 d, q, a, b;
    char *me, *other;
    int sign;
    float dist, r;

    if (*(int *)(w + 0x38) != 0 || *(int *)(w + 0x40) != 0 || *(int *)(w + 0x28) == 0
        || *(int *)(w + 0x2C) == 0)
        return 0.0f;
    me = GetLayoutClass(isysGetThisSubThread());
    other = GetLayoutClass(*(int *)(w + 0x28));
    if (Kite_CmpPathPoint(w + 0x600, *(char **)(w + 0x2C) + 0x640) != 0) {
        dist = distXYZPath(*(void **)(me + 0x134), *(void **)(other + 0x134));
        sign = -1;
    } else if (Kite_CmpPathPoint(w + 0x600, *(char **)(w + 0x2C) + 0x680) != 0) {
        dist = distXYZPath(*(void **)(me + 0x134), *(void **)(other + 0x134));
        sign = 1;
    } else {
        subV(&d, w + 0x600, w + 0x680);
        if (length3(&d) == 0.0f)
            return 0.0f;
        subV(&a, *(void **)(me + 0x134), w + 0x680);
        subV(&b, *(void **)(other + 0x134), w + 0x680);
        normalizeXYZ(&d, &d);
        GetDifferencialQuaternionWithNoRegularize(q.f, ZUnitVector.f, &d, &YUnitVector);
        quatRotateMem(&a, q.f, &a);
        quatRotateMem(&b, q.f, &b);
        {
            /* The zero is pinned to $f2 and set before the loads, as in the Original. */
            register float z __asm__("$f2");
            z = 0.0f;
            __asm__ __volatile__("" : "+f"(z) : : "memory");
            dist = b.f[2] - a.f[2];
            sign = dist < z ? -1 : 1;
        }
    }
    r = AI_GetInterRatio(dist < 0.0f ? -dist : dist, *(float *)(*(char **)(w + 0x20) + 0x14),
                         *(float *)(*(char **)(w + 0x20) + 0x14) * 2.0f, 0.0f, max);
    if (max < r)
        r = max;
    if (r < 0.0f)
        r = 0.0f;
    return r * (float)sign;
}

static inline void vecSubW(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float vecLen(float *v)
{
    float d;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

/* Ratio of the distance to the path point, limited by max. */
static float func_000A3E08(char *k, float max)
{
    char *pl;
    char *tg;
    Vec4 d;
    float r;
    float len;
    float y;
    float near;

    if (*(int *)(k + 0x38) != 0 || *(int *)(k + 0x40) != 0 || *(int *)(k + 0x28) == 0 || *(int *)(k + 0x2C) == 0)
        return 0.0f;
    pl = GetLayoutClass(isysGetThisSubThread());
    tg = GetLayoutClass(*(void **)(k + 0x28));
    vecSubW(d.f, *(float **)(tg + 0x134), *(float **)(pl + 0x134));
    quatRotateMem(d.f, (float *)(k + 0x250), d.f);
    d.f[1] = 0.0f;
    len = vecLen(d.f);
    y = d.f[1];
    near = *(float *)(*(char **)(k + 0x20) + 0x14);
    r = AI_GetInterRatio(len, near, near + near, y, max);
    if (max < r)
        r = max;
    if (r < y)
        r = y;
    if (d.f[2] < y)
        r = -r;
    return r;
}

/* Steers along the path and flies one step. */
static void func_000A3FA8(ObjA3FA8 *obj)
{
    MoveParamA3FA8 param;
    float t = func_000A3AA0(obj, obj->def->f8C);
    DefA3FA8 *def;

    if (t != 0.0f) {
        obj->speed = 1.0f;
    } else {
        float r = obj->def->range;

        AI_GetRandomVelocity(&obj->speed, obj->vel0, obj->vel1, 1.0f - r, r + 1.0f, 1.0f, 5.0f);
    }
    def = obj->def;
    param.f04 = def->f84;
    param.f08 = obj->speed + t;
    param.f0C = 2.0f;
    param.f10 = def->f88;
    if (((ObjA3FA8U *)obj)->s.mode != 0) {
        param.angle = def->angle100 * 0.017453293f;
        param.f1C = def->fF0;
        param.f20 = def->fEC;
    } else {
        param.angle = def->angle80 * 0.017453293f;
        param.f20 = 0.0f;
        param.f1C = 1.0f;
    }
    func_000A33F8(obj, obj->pos, obj->rot, &param, def->sub40);
}

static inline void scale4to(float *dst, float *v, float s)
{
    int si;
    __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(s));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(v), "r"(si), "r"(dst) : "memory");
}

static inline void cross3(float *dst, char *x, float *y)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vopmula.xyz ACC, vf5, vf6
"
                         "vopmsub.xyz vf7, vf6, vf5
"
                         "vsub.w vf7, vf7, vf7
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(dst), "r"(x), "r"(y) : "memory");
}

/* Target velocity around a hit position, r away. */
static void func_000A40D0(float r, char *o, float *out0, char *obj0, int sign)
{
    register float *out __asm__("$19") = out0;
    register char *obj __asm__("$20") = obj0;
    float a[4] __attribute__((aligned(16)));
    float b[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float f[4] __attribute__((aligned(16)));
    float g[4] __attribute__((aligned(16)));
    float e[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float diff, t, s, k;
    char *lay, *axis;
    void *thr = isysGetThisSubThread();

    diff = *(float *)(obj + 0x44) - r;
    *(s128 *)a = *(s128 *)(obj + 0x30);
    if (diff < 0.0f) {
        if (*(float *)(o + 0x298) < 3.0f) {
            char *q = o + 0x240;
            lay = GetLayoutClass(thr);
            *(volatile s128 *)f = **(volatile s128 *volatile *)(lay + 0x134);
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vadd.xyz vf5, vf5, vf6\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(g), "r"(*(char *volatile *)(lay + 0x134)), "r"(q) : "memory");
            *(s128 *)e = *(s128 *)obj;
            AI_GetHitPosPerpendicular(c, e, f, g, 0);
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "vmul.xyz vf7, vf7, vf7\n"
                                 "vaddy.x vf7, vf7, vf7y\n"
                                 "vaddz.x vf7, vf7, vf7z\n"
                                 "qmfc2.ni $2, vf7\n"
                                 "mtc1 $2, %0\n"
                                 : "=f"(t) : "r"(c), "r"(e) : "$2");
            {
                register float kk __asm__("$f0") = r * r - t;
                __asm__ __volatile__("sqrt.s %0, %1" : "=f"(kk) : "f"(kk));
                scale4to(d, (float *)q, kk);
            }
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vadd.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%1)\n"
                                 : : "r"(c), "r"(d) : "memory");
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "lqc2 vf6, 0x0(%2)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%0)\n"
                                 : : "r"(a), "r"(obj), "r"(d) : "memory");
            a[1] = 0.0f;
            normalize3(a);
            *(s128 *)a = *(s128 *)q;
        } else {
            {
                int si;
                float m = -1.0f;
                __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(m));
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                                     "qmtc2.ni %1, vf6
"
                                     "vmulx.xyzw vf5, vf5, vf6x
"
                                     "sqc2 vf5, 0x0(%0)
"
                                     : : "r"(a), "r"(si) : "memory");
            }
        }
    }
    if ((diff < 0.0f ? -sign : sign) >= 0)
        cross3(b, &YUnitVector, a);
    else
        cross3(b, &YUnitVectorInv, a);
    k = *(float *)(*(char **)(o + 0x20) + 0xC);
    s = diff;
    if (s < 0.0f)
        s = -s;
    t = AI_GetAreaDistScale2(k, s);
    {
        register int ti __asm__("$8");
        __asm__ __volatile__("mfc1 %0, %1" : "=r"(ti) : "f"(t));
        __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsubx.w vf8, vf0, vf7x\n"
                             "vmulax.xyzw ACC, vf5, vf7x\n"
                             "vmaddw.xyzw vf9, vf6, vf8w\n"
                             "sqc2 vf9, 0x0(%0)\n"
                             : : "r"(out), "r"(a), "r"(b), "r"(ti) : "memory");
    }
    if (AI_CheckNormZero(out))
        normalize3(out);
    else
        *(s128 *)out = *(s128 *)(o + 0x240);
}

/* Flight step with a random velocity and banking. */
static void func_000A4370(char *w, char *p)
{
    float dir[4] __attribute__((aligned(16)));
    Vec4 v;
    Vec4 lay;
    float lo, hi;
    float dot, ang, side;
    Vec4 *vp; float rt, kmax, lim, zero, pitch; char *vel;
    float s, a, t, len, push, spd, base, r;
    float *yaw;
    float u;
    char *k, *k1, *k3;
    char *q;

    if (*(int *)(w + 0x38) == 0) {
        lo = *(float *)(*(char **)(w + 0x20) + 0x12C);
        hi = *(float *)(*(char **)(w + 0x20) + 0x130);
        AI_GetRandomVelocity(w + 0x2D0, w + 0x2B0, w + 0x2C0, lo - hi, lo + hi, 1.0f, 5.0f);
    }
    func_000A40D0(*(float *)(w + 0x2D0), w, dir, p, *(int *)(w + 0x794));
    k1 = *(char **)(w + 0x20);
    a = *(float *)(k1 + 0xAC);
    s = *(float *)(k1 + 0xB0);
    dot = dotXYZ(dir, w + 0x240);
    ang = iosGetACosfExact(dot);
    side = AI_GetSideSignalFromDirLev(w + 0x240, dir);
    base = 1.0f - (dot + 1.0f) * 0.5f;
    *(float *)(w + 0x2F0) = dot;
    *(float *)(w + 0x2F4) =
        AI_GetRotVelocity(*(float *)(w + 0x2F4) * 90.0f * 3.14159265f / 180.0f, ang * side, a, s) * 180.0f /
        282.74332f;
    vp = &v;
    lay.q = **(s128 **)(GetLayoutClass(isysGetThisSubThread()) + 0x134);
    kmax = 0.34202012f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(vp) : "memory");
    v.f[1] = -*(float *)(p + 0x48) / *(float *)(p + 0x40);
    if ((v.f[1] < 0.0f ? -v.f[1] : v.f[1]) > kmax) {
        lim = 0.34202012f;
        if (v.f[1] < 0.0f)
            lim = -lim;
        v.f[1] = lim;
    }
    yaw = (float *)(w + 0x304);
    vel = w + 0x2FC;
    zero = 0.0f;
    pitch = iosGetASinfExact(v.f[1]) + zero;
    if (pitch > 1.5707963f)
        pitch = 1.5707963f;
    else if (pitch < -1.5707963f)
        pitch = -1.5707963f;
    *(float *)(w + 0x300) = pitch;
    {
        register float c __asm__("$f15");
        register float d __asm__("$f14");
        register float b __asm__("$f13");
        register float a __asm__("$f12");
        a = *(float *)(w + 0x2F8);
        b = *yaw;
        d = 3.0f;
        c = 0.1f;
        t = AI_GetRotVelocity(a, pitch - b, d, c);
    }
    *(float *)(w + 0x2F8) = t;
    *yaw = *yaw + t * gcGlobalVar.dt;
    AI_UpdateVelocity_Viff(vel, *yaw, 0.1f);
    k = *(char **)(w + 0x20);
    q = k + 0x60;
    len = length3(w + 0x2E0);
    push = -len * *(float *)(k + 0x20);
    if (*(float *)(w + 0x2E8) < 0.0f)
        push = -push;
    s = iosGetTableSin((short)(int)(*(float *)(w + 0x300) * 32768.0f / 3.14159265f));
    k3 = *(char **)(w + 0x20);
    len = len + ((*(float *)(q + 8) * (*(float *)(w + 0x314) - *(float *)(w + 0x318)) +
            -*(float *)(k3 + 0x24) * *(float *)(k3 + 0x1C) * s * *(float *)(q + 4) + push) /
           *(float *)(k3 + 0x1C)) * gcGlobalVar.dt;
    spd = len;
    *(float *)(w + 0x2E4) = spd * iosGetTableSin((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    *(float *)(w + 0x2E8) = spd * iosGetTableCos((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    u = func_000A3E08(w, *(float *)(*(char **)(w + 0x20) + 0xA0)) + 1.0f;
    *(float *)(w + 0x310) = 1.0f;
    r = *(float *)(*(char **)(w + 0x20) + 0x60);
    AI_UpdateVelocity_Viff(w + 0x314, u + *(float *)(w + 0x300) / 1.5707963f, 2.0f);
    {
        register float lim __asm__("$f1") = *(float *)(w + 0x7E8);
        spd = spd / (*(float *)(*(char **)(w + 0x20) + 0x28) * lim);
    }
    AI_UpdateVelocity_Viff(w + 0x318, base * (spd * spd) * r, 2.0f);
    *(float *)(w + 0x30C) = *(float *)(w + 0x314) + *(float *)(w + 0x318) + 0.0f;
}

/* Variant of the flight step used while circling. */
static void func_000A4858(char *w, char *p)
{
    float dir[4] __attribute__((aligned(16)));
    Vec4 v;
    Vec4 lay;
    float lo, hi;
    float dot, ang, side;
    Vec4 *vp; float off, mul, rt, kmax, lim, zero, pitch; char *vel;
    float s, a, t, len, push, spd, base, r;
    float *yaw;
    float u;
    char *k, *k1, *k2, *k3;
    char *q;

    if (*(int *)(w + 0x38) == 0) {
        lo = *(float *)(*(char **)(w + 0x20) + 0x12C);
        hi = *(float *)(*(char **)(w + 0x20) + 0x130);
        AI_GetRandomVelocity(w + 0x2D0, w + 0x2B0, w + 0x2C0, lo - hi, lo + hi, 1.0f, 5.0f);
    }
    func_000A40D0(*(float *)(w + 0x2D0), w, dir, p, *(int *)(w + 0x794));
    k1 = *(char **)(w + 0x20);
    a = *(float *)(k1 + 0xAC);
    s = *(float *)(k1 + 0xB0);
    dot = dotXYZ(dir, w + 0x240);
    ang = iosGetACosfExact(dot);
    side = AI_GetSideSignalFromDirLev(w + 0x240, dir);
    base = 1.0f - (dot + 1.0f) * 0.5f;
    *(float *)(w + 0x2F0) = dot;
    *(float *)(w + 0x2F4) =
        AI_GetRotVelocity(*(float *)(w + 0x2F4) * 90.0f * 3.14159265f / 180.0f, ang * side, a, s) * 180.0f /
        282.74332f;
    vp = &v;
    lay.q = **(s128 **)(GetLayoutClass(isysGetThisSubThread()) + 0x134);
    kmax = 0.34202012f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(vp) : "memory");
    v.f[1] = -*(float *)(p + 0x48) / *(float *)(p + 0x40);
    if ((v.f[1] < 0.0f ? -v.f[1] : v.f[1]) > kmax) {
        lim = 0.34202012f;
        if (v.f[1] < 0.0f)
            lim = -lim;
        v.f[1] = lim;
    }
    yaw = (float *)(w + 0x304);
    vel = w + 0x2FC;
    k2 = *(char **)(w + 0x20);
    off = *(float *)(k2 + 0x80) * 0.017453293f;
    mul = *(float *)(k2 + 0x84);
    pitch = iosGetASinfExact(v.f[1]) + off;
    if (pitch > 1.5707963f)
        pitch = 1.5707963f;
    else if (pitch < -1.5707963f)
        pitch = -1.5707963f;
    *(float *)(w + 0x300) = pitch;
    {
        register float c __asm__("$f15");
        register float d __asm__("$f14");
        register float b __asm__("$f13");
        register float a __asm__("$f12");
        a = *(float *)(w + 0x2F8);
        b = *yaw;
        d = 3.0f;
        c = 0.1f;
        t = AI_GetRotVelocity(a, pitch - b, d, c);
    }
    *(float *)(w + 0x2F8) = t;
    AI_UpdateVelocity_Viff(vel, (*yaw = *yaw + t * gcGlobalVar.dt) * mul, 0.1f);
    k = *(char **)(w + 0x20);
    q = k + 0x40;
    len = length3(w + 0x2E0);
    push = -len * *(float *)(k + 0x20);
    zero = 0.0f;
    if (*(float *)(w + 0x2E8) < zero)
        push = -push;
    s = iosGetTableSin((short)(int)(*(float *)(w + 0x300) * 32768.0f / 3.14159265f));
    k3 = *(char **)(w + 0x20);
    len = len + ((*(float *)(q + 8) * (*(float *)(w + 0x314) - *(float *)(w + 0x318)) +
            -*(float *)(k3 + 0x24) * *(float *)(k3 + 0x1C) * s * *(float *)(q + 4) + push) /
           *(float *)(k3 + 0x1C)) * gcGlobalVar.dt;
    spd = len;
    *(float *)(w + 0x2E4) = spd * iosGetTableSin((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    *(float *)(w + 0x2E8) = spd * iosGetTableCos((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    u = func_000A3E08(w, *(float *)(*(char **)(w + 0x20) + 0xA0)) + 1.0f;
    *(float *)(w + 0x310) = 1.0f;
    r = *(float *)(*(char **)(w + 0x20) + 0x40);
    AI_UpdateVelocity_Viff(w + 0x314, u + *(float *)(w + 0x300) / 1.5707963f, 2.0f);
    {
        register float lim __asm__("$f1") = *(float *)(w + 0x7E8);
        spd = spd / (*(float *)(*(char **)(w + 0x20) + 0x28) * lim);
    }
    AI_UpdateVelocity_Viff(w + 0x318, base * (spd * spd) * r, 2.0f);
    *(float *)(w + 0x30C) = *(float *)(w + 0x314) + *(float *)(w + 0x318) + zero;
}

/* Variant of the flight step used while chasing. */
static void func_000A4D58(char *w, char *p)
{
    float dir[4] __attribute__((aligned(16)));
    Vec4 v;
    Vec4 lay;
    float lo, hi;
    float dot, ang, side;
    Vec4 *vp; float off, mul, rt, kmax, lim, zero, pitch; char *vel;
    float s, a, t, len, push, spd, base, r;
    float *yaw;
    float u;
    char *k, *k1, *k2, *k3;
    char *q;

    if (*(int *)(w + 0x38) == 0) {
        lo = *(float *)(*(char **)(w + 0x20) + 0x12C);
        hi = *(float *)(*(char **)(w + 0x20) + 0x130);
        AI_GetRandomVelocity(w + 0x2D0, w + 0x2B0, w + 0x2C0, lo - hi, lo + hi, 1.0f, 5.0f);
    }
    func_000A40D0(*(float *)(w + 0x2D0), w, dir, p, *(int *)(w + 0x794));
    k1 = *(char **)(w + 0x20);
    a = *(float *)(k1 + 0xAC);
    s = *(float *)(k1 + 0xB0);
    dot = dotXYZ(dir, w + 0x240);
    ang = iosGetACosfExact(dot);
    side = AI_GetSideSignalFromDirLev(w + 0x240, dir);
    base = 1.0f - (dot + 1.0f) * 0.5f;
    *(float *)(w + 0x2F0) = dot;
    *(float *)(w + 0x2F4) =
        AI_GetRotVelocity(*(float *)(w + 0x2F4) * 90.0f * 3.14159265f / 180.0f, ang * side, a, s) * 180.0f /
        282.74332f;
    vp = &v;
    lay.q = **(s128 **)(GetLayoutClass(isysGetThisSubThread()) + 0x134);
    kmax = 0.34202012f;
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(vp) : "memory");
    v.f[1] = -*(float *)(p + 0x48) / *(float *)(p + 0x40);
    if ((v.f[1] < 0.0f ? -v.f[1] : v.f[1]) > kmax) {
        lim = 0.34202012f;
        if (v.f[1] < 0.0f)
            lim = -lim;
        v.f[1] = lim;
    }
    yaw = (float *)(w + 0x304);
    vel = w + 0x2FC;
    k2 = *(char **)(w + 0x20);
    off = *(float *)(k2 + 0x90) * 0.017453293f;
    mul = *(float *)(k2 + 0x94);
    pitch = iosGetASinfExact(v.f[1]) + off;
    if (pitch > 1.5707963f)
        pitch = 1.5707963f;
    else if (pitch < -1.5707963f)
        pitch = -1.5707963f;
    *(float *)(w + 0x300) = pitch;
    {
        register float c __asm__("$f15");
        register float d __asm__("$f14");
        register float b __asm__("$f13");
        register float a __asm__("$f12");
        a = *(float *)(w + 0x2F8);
        b = *yaw;
        d = 3.0f;
        c = 0.1f;
        t = AI_GetRotVelocity(a, pitch - b, d, c);
    }
    *(float *)(w + 0x2F8) = t;
    AI_UpdateVelocity_Viff(vel, (*yaw = *yaw + t * gcGlobalVar.dt) * mul, 0.1f);
    k = *(char **)(w + 0x20);
    q = k + 0x50;
    len = length3(w + 0x2E0);
    push = -len * *(float *)(k + 0x20);
    zero = 0.0f;
    if (*(float *)(w + 0x2E8) < zero)
        push = -push;
    s = iosGetTableSin((short)(int)(*(float *)(w + 0x300) * 32768.0f / 3.14159265f));
    k3 = *(char **)(w + 0x20);
    len = len + ((*(float *)(q + 8) * (*(float *)(w + 0x314) - *(float *)(w + 0x318)) +
            -*(float *)(k3 + 0x24) * *(float *)(k3 + 0x1C) * s * *(float *)(q + 4) + push) /
           *(float *)(k3 + 0x1C)) * gcGlobalVar.dt;
    spd = len;
    *(float *)(w + 0x2E4) = spd * iosGetTableSin((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    *(float *)(w + 0x2E8) = spd * iosGetTableCos((short)(int)(*(float *)(w + 0x304) * 32768.0f / 3.14159265f));
    u = func_000A3E08(w, *(float *)(*(char **)(w + 0x20) + 0xA0)) + 1.0f;
    r = *(float *)(*(char **)(w + 0x20) + 0x50);
    AI_UpdateVelocity_Viff(w + 0x314, u + *(float *)(w + 0x300) / 1.5707963f, 2.0f);
    {
        register float lim __asm__("$f1") = *(float *)(w + 0x7E8);
        spd = spd / (*(float *)(*(char **)(w + 0x20) + 0x28) * lim);
    }
    AI_UpdateVelocity_Viff(w + 0x318, base * (spd * spd) * r, 2.0f);
    *(float *)(w + 0x30C) = *(float *)(w + 0x314) + *(float *)(w + 0x318) + zero;
    *(float *)(w + 0x310) = 1.0f;
}

static inline float vecLength(void *a)
{
    float len;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(a) : "$2");
    return len;
}

static inline float rotv(float a, float b, float c, float d)
{
    return AI_GetRotVelocity(a, b, c, d);
}

/* Flies towards a target point. The second AI_GetRotVelocity call goes through an inline wrapper so 0.1f is
 * rebuilt like the Original. */
static void func_000A5260(char *p, char *trg)
{
    float dir[4];
    float rot, d, ang, a, len, v, spd, r, k, sn;
    char *o, *o2;
    float *s3, *ry, *rv, *u1, *u2;
    float w, k2;

    isysGetThisSubThread();
    rot = F(*(char **)(p + 0x20), 0xB4);
    d = dotXYZ(trg + 0x30, p + 0x240);
    ang = iosGetACosfExact(d);
    ang = ang * (float)AI_GetSideSignalFromDirLev(p + 0x240, trg + 0x30);
    w = 1.0f - (d + 1.0f) * 0.5f;
    F(p, 0x2F0) = d;
    F(p, 0x2F4) = AI_GetRotVelocity(F(p, 0x2F4) * 90.0f * 3.1415926f / 180.0f, ang, rot, 0.1f) * 180.0f / 282.74332f;
    k = F(*(char **)(p + 0x20), 0xE0);
    if (F(trg, 0x48) < 0.0f)
        k = 0.0f;
    AI_GetTrgDir(dir, (float *)trg, k);
    ry = (float *)(p + 0x304);
    rv = (float *)(p + 0x2FC);
    a = iosGetASinfExact(dir[1]) + 0.0f;
    if (a > 1.5707963f)
        a = 1.5707963f;
    else if (a < -1.5707963f)
        a = -1.5707963f;
    F(p, 0x300) = a;
    F(p, 0x2F8) = rotv(F(p, 0x2F8), a - *ry, 3.0f, 0.1f);
    *ry = *ry + F(p, 0x2F8) * gcGlobalVar.dt;
    AI_UpdateVelocity_Viff(rv, *ry, 0.1f);
    o = *(char **)(p + 0x20);
    s3 = (float *)(o + 0x70);
    len = vecLength(p + 0x2E0);
    v = -len * F(o, 0x20);
    if (F(p, 0x2E8) < 0.0f)
        v = -v;
    sn = iosGetTableSin((short)(int)(F(p, 0x300) * 32768.0f / 3.1415926f));
    o2 = *(char **)(p + 0x20);
    spd = len + ((s3[2] * (F(p, 0x314) - F(p, 0x318)) + -F(o2, 0x24) * F(o2, 0x1C) * sn * s3[1] + v) / F(o2, 0x1C)) * gcGlobalVar.dt;
    F(p, 0x2E4) = spd * iosGetTableSin((short)(int)(F(p, 0x304) * 32768.0f / 3.1415926f));
    F(p, 0x2E8) = spd * iosGetTableCos((short)(int)(F(p, 0x304) * 32768.0f / 3.1415926f));
    k2 = F(*(char **)(p + 0x20), 0x70);
    u1 = (float *)(p + 0x314);
    u2 = (float *)(p + 0x318);
    AI_UpdateVelocity_Viff(u1, F(p, 0x300) / 1.5707963f + 1.0f, 1.0f);
    { float m = F(p, 0x7E8); r = spd / (F(*(char **)(p + 0x20), 0x28) * m); }
    AI_UpdateVelocity_Viff(u2, w * (r * r) * k2, 2.0f);
    F(p, 0x30C) = *u1 + *u2 + 0.0f;
}

static inline void normalize3to(float *o, float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(o), "r"(v) : "$2", "memory");
}

/* Flies along the accelerated plan. The thread lookup comes first, t is read before GetLayoutClass and lim
 * after it. */
static void func_000A5660(char *p)
{
    Vec4 vel, pos, dir, nv;
    float d, ang, side_f;
    float t, one, z2;
    register float zero __asm__("$f21");
    char *obj;

    {
    float lim;
    void *th = isysGetThisSubThread();
    t = *(float *)(p + 0x290);
    obj = GetLayoutClass((int)th);
    lim = *(float *)(p + 0x740);
    zero = 0.0f;
    z2 = zero;
    __asm__("" : "+f"(zero) : "r"(obj));
    one = 1.0f;
    *(float *)(p + 0x30C) = one;
    if (t <= lim) {
        AI_GetVelocity3XYZ(vel.f, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x6E0), t);
        AI_GetPosition3XYZ(pos.f, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x700), (float *)(p + 0x6E0), t);
        AI_GetVelocity3(*(float *)(p + 0x748), *(float *)(p + 0x74C), *(float *)(p + 0x750), zero, t);
        pos.f[1] += AI_GetPosition3(*(float *)(p + 0x748), *(float *)(p + 0x74C), *(float *)(p + 0x750), z2, z2, t);
        pos.f[3] = one;
        (*(Vec4 **)(obj + 0x134))->q = pos.q;
        *(s128 *)(p + 0x730) = vel.q;
        dir.q = vel.q;
        dir.f[1] = zero;
        normalize3(dir.f);
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                             "lqc2 vf6, 0x0(%2)
"
                             "vaddw.x vf7, vf0, vf0w
"
                             "vmul.xyz vf6, vf5, vf6
"
                             "vaddax.x ACC, vf0, vf6x
"
                             "vmadday.x ACC, vf7, vf6y
"
                             "vmaddz.x vf6, vf7, vf6z
"
                             "qmfc2.ni %0, vf6
"
                             : "=r"(d) : "r"(dir.f), "r"(p + 0x240));
        ang = iosGetACosfExact(d);
        {
            int side = AI_GetSideSignalFromDirLev(p + 0x240, dir.f);
            *(float *)(p + 0x2F0) = d;
            side_f = (float)side;
            *(float *)(p + 0x2F4) =
                AI_GetRotVelocity(*(float *)(p + 0x2F4) * 90.0f * 3.1415927f / 180.0f, ang * side_f, 1.0f, 0.1f) * 180.0f / (90.0f * 3.1415927f);
        }
        *(float *)(p + 0x300) = zero;
        AI_UpdateVelocity_Viff((float *)(p + 0x2FC), zero, one);
        normalize3to(nv.f, vel.f);
        *(float *)(p + 0x304) = iosGetASinfExact(nv.f[1]);
    } else {
        AI_UpdateVelocity_Viff((float *)(p + 0x2F4), zero, one);
    }
    }
    *(s128 *)(p + 0x2E0) = ZeroVector.q;
}

static inline void normalize3toUnclobbered(float *dst, float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(v) : "memory");
}

/* Flies along the second kind of accelerated plan. */
static void func_000A5900(char *p_)
{
    register char *p __asm__("$18") = p_;
    float vel[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float nv[4] __attribute__((aligned(16)));
    float nw[4] __attribute__((aligned(16)));
    float t, d, ang, as;
    char *obj;
    char *q;

    {
        void *th = isysGetThisSubThread();
        t = *(float *)(p + 0x290);
        obj = GetLayoutClass((int)th);
    }
    AI_GetVelocity3XYZ(vel, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x6E0), t);
    AI_GetPosition3XYZ(pos, (float *)(p + 0x6B0), (float *)(p + 0x6C0), (float *)(p + 0x6D0), (float *)(p + 0x700), (float *)(p + 0x6E0), t);
    pos[3] = 1.0f;
    {
        s128 *dst = *(s128 **)(obj + 0x134);
        /* Form the direction pointer before copying position and velocity. */
        __asm__ volatile("" : : "r"(dir) : "memory");
        *dst = *(s128 *)pos;
        *(s128 *)dir = *(s128 *)vel;
    }
    do {
        dir[1] = 0.0f;
        normalize3(dir);
        q = p + 0x240;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vaddw.x vf7, vf0, vf0w\n"
                             "vmul.xyz vf6, vf5, vf6\n"
                             "vaddax.x ACC, vf0, vf6x\n"
                             "vmadday.x ACC, vf7, vf6y\n"
                             "vmaddz.x vf6, vf7, vf6z\n"
                             "qmfc2.ni %0, vf6\n"
                             : "=r"(d) : "r"(dir), "r"(q));
        ang = iosGetACosfExact(d);
        {
            int side = AI_GetSideSignalFromDirLev(q, dir);
            *(float *)(p + 0x2F0) = d;
            *(float *)(p + 0x2F4) =
                AI_GetRotVelocity(*(float *)(p + 0x2F4) * 90.0f * 3.1415927f / 180.0f, ang * (float)side, 1.0f, 0.1f) * 180.0f / 282.74332f;
        }
        normalize3toUnclobbered(nv, vel);
        as = iosGetASinfExact(nv[1]);
        AI_UpdateVelocity_Viff((float *)(p + 0x304), as, 1.0f);
    } while (0);
    AI_UpdateVelocity_Viff((float *)(p + 0x2FC), as, 1.0f);
    *(s128 *)(p + 0x730) = *(s128 *)vel;
    *(s128 *)(p + 0x2E0) = ZeroVector.q;
    normalize3toUnclobbered(nw, (float *)(p + 0x730));
    *(float *)(p + 0x304) = iosGetASinfExact(nw[1]);
    *(float *)(p + 0x314) = 1.0f;
    *(float *)(p + 0x30C) = 1.0f;
    *(float *)(p + 0x318) = 0.0f;
}

static inline float vdist(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void setState(char *k, int state, int event)
{
    I(k, 0x274) = state;
    Kite_StartEventCheck(k + 0x6A0, event);
}

/* Enters `state` with the current path point's event. */
static inline void enter(char *k, int state)
{
    I(k, 0x274) = state;
    Kite_StartEventCheck(k + 0x6A0, I(k, 0x610));
}

static inline int isGripped(char *k)
{
    if (!I(k, 0x40))
        return 0;
    if (I(k, 0x274) == 13)
        return 0;
    if (!I(P(k, 0x20), 0x108))
        return 0;
    if (F(k, 0x218) < 0.0f)
        return 0;
    return 1;
}

/* 1 when the way ahead turns more than 45 degrees or lies behind. */
static inline int mustTurn(char *k)
{
    int turn = 0;
    float side;
    float ahead;

    if (!((unsigned int)(I(k, 0x274) - 12) < 2))
        return 0;
    if (I(k, 0x40))
        return 0;
    AI_GetSmallAnimalAIParam(k + 0x170, k + 0x600, P(GetLayoutClass(isysGetThisSubThread()), 0x134), k + 0x250, k + 0x230, k + 0x240);
    side = F(k, 0x1B8);
    ahead = F(k, 0x1B0);
    if ((side < 0.0f ? -side : side) / ahead > 0.70710665f)
        turn = 1;
    if (F(k, 0x1BC) < 0.0f)
        turn = 1;
    return turn;
}

/* The empty asm statements keep each result in its own branch, as in the Original. */
static inline int hasArrived(char *k)
{
    if (I(k, 0x38)) {
        if (!Kite_CmpPathPoint(k + 0x600, k + 0x620)) {
            __asm__("");
            return 1;
        }
        return 0;
    }
    if (I(k, 0x45C))
        return 1;
    __asm__("");
    return 0;
}

static inline int isClose(char *k)
{
    if (vdist(k + 0x600, k + 0x50) < F(P(k, 0x20), 0xD0))
        return 1;
    return 0;
}

static inline int canLandClose(char *k)
{
    if (isClose(k))
        return 1;
    return 0;
}

static inline int canPass(char *k, char *way)
{
    if (I(k, 0x260) == 28)
        return 0;
    if (I(k, 0x44))
        return 0;
    if (I(k, 0x580)) {
        if (!((unsigned int)(I(k, 0x614) - 2) < 2 || I(k, 0x614) == 5 || I(k, 0x614) == 4 || I(k, 0x614) == 6))
            return 0;
        if (I(k, 0x38) && I(k, 0x610) == I(k, 0x7B8))
            return 0;
    } else {
        if ((F(way, 0x40) < 0.0f ? -F(way, 0x40) : F(way, 0x40)) < 2.0f)
            return 0;
    }
    if (F(way, 0x40) > F(P(k, 0x20), 0x114))
        return 0;
    return 1;
}

static inline int isOutOfReach(char *k)
{
    char *layout = GetLayoutClass(isysGetThisSubThread());
    float range = F(P(k, 0x20), 0x118) + 10.0f;

    if (I(k, 0) == 6 && distSq(P(layout, 0x134), k + 0x600) > range * range)
        return 1;
    return 0;
}

/* Moves on to the next flight state (0x274) once the current one is done. */
static void func_000A5B80(char *k)
{
    int me = isysGetThisSubThread();

    if (func_000A0058(k))
        setState(k, 12, 12);
    else if (isGripped(k))
        setState(k, 13, 12);
    else if (mustTurn(k))
        setState(k, 14, 14);
    if (I(k, 0x274) != 9 || I(k, 0x40) || I(k, 0x3C) == 36)
        return;
    switch (I(k, 0x614)) {
    case 1:
        if (hasArrived(k))
            enter(k, I(k, 0x614));
        break;
    case 0:
    {
        float range = F(P(k, 0x20), 0x118);
        Vec4 point;

        range *= range;
        vadd3(&point, k + 0x600, k + 0x5D0);
        if (distSq(P(GetLayoutClass(me), 0x134), &point) < range)
            enter(k, I(k, 0x614));
        break;
    }
    case 6:
        if (canLandClose(k)) {
            I(k, 0x274) = 10;
            F(k, 0x604) = F(P(GetLayoutClass(me), 0x134), 4);
            Kite_StartEventCheck(k + 0x6A0, I(k, 0x610));
        } else if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 2:
    case 4:
        if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 3:
    case 5:
        if (canPass(k, k + 0x170))
            enter(k, I(k, 0x614));
        break;
    case 7:
        if (func_000A1950(k))
            enter(k, I(k, 0x614));
        break;
    case 9:
        I(k, 0x274) = I(k, 0x634);
        break;
    }
    if (I(k, 0x274) == 9 && isOutOfReach(k))
        enter(k, 11);
}

static inline void endCheck(PathKite *k)
{
    k->next = 9;
    Kite_EndEventCheck(k->check);
}

static inline int timeUp(PathKite *k)
{
    if (k->time >= k->limit && k->mode == 15)
        return 1;
    return 0;
}

static inline int inReach(PathKite *k)
{
    char *lay = GetLayoutClass(isysGetThisSubThread());
    float r = k->param->reach + 10.0f;
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vsub.xyzw vf7, vf5, vf6
"
                         "vmul.xyz vf7, vf7, vf7
"
                         "vaddy.x vf7, vf7, vf7y
"
                         "vaddz.x vf7, vf7, vf7z
"
                         "qmfc2.ni $2, vf7
"
                         "mtc1 $2, %0
"
                         : "=f"(d) : "r"(*(float **)(lay + 0x134)), "r"(&k->pos) : "$2");
    return d < r * r;
}

/* Follows the path: ends the run on events, timeouts or arrival. */
static void func_000A6260(PathKite *k)
{
    if (k->state != k->next)
        return;
    switch (k->state) {
    case 1:
        if (func_0009F830(k))
            endCheck(k);
        break;
    case 0:
    case 10:
        if (!Kite_CmpPathPoint(&k->pos, &k->target))
            endCheck(k);
        break;
    case 2:
    case 4:
    case 6:
        if (k->event == 0x1C) {
            k->next = 8;
            Kite_StartEventCheck(k->check, k->eventArg);
        }
        break;
    case 3:
    case 5:
        if (timeUp(k))
            endCheck(k);
        break;
    case 7:
        if (k->done)
            endCheck(k);
        break;
    case 11:
        if (inReach(k))
            endCheck(k);
        break;
    case 8:
        if (func_0009FB88(k))
            endCheck(k);
        break;
    case 12:
    case 13:
        if (k->busy == 0)
            endCheck(k);
        break;
    case 14:
        if (AI_CheckPathPoint(isysGetThisSubThread(), k->path, k->param->pathHeight, k->param->pathWidth))
            endCheck(k);
        break;
    }
}

static inline void clearQuat(void *q)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(q) : "memory");
}

static inline float absf(float x)
{
    if (x < 0.0f)
        x = -x;
    return x;
}

static inline float randomSpeed(void)
{
    float r = iosGetRandom() + 2.0f;

    return iosGetRandom() - 0.5f < 0.0f ? -r : r;
}

static inline void copyPair(Pair *out, Pair *in)
{
    out->x = in->x;
    out->y = in->y;
}

static inline int findGround(Vec4 *hit, Vec4 *pos, HoverWork *w)
{
    Vec4 from;
    Vec4 to;
    HoverGeo res;

    to.q = from.q = pos->q;
    to.f[1] -= w->def->f0F8;
    if (ClipCollisionDirectCallBack(&res, &from, &to, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0) != 0) {
        Vec4 *plane = GetCollisionDBPlane(GetGeometryPointerCollisionDB(&res));
        register float y __asm__("$f1") = plane->f[1];

        if (y > 0.70710665f) {
            hit->q = res.pos.q;
            return 1;
        }
    }
    return 0;
}

/* Swings a hovering actor around its path: in state 11 it picks random side and height speeds and rises
 * near the ground, then a spring pulls it back. */
static void func_000A6450(HoverWork *w)
{
    Vec4 hit;
    Vec4 pos;
    HoverLayout *lc = GetLayoutClass(isysGetThisSubThread());

    if (w->state == 11) {
        if (w->timer.x > w->limit.x) {
            if (w->moving[0] != 0)
                w->target.x = randomSpeed();
            else
                w->target.x = 0.0f;
            w->timer.x = 0.0f;
            w->limit.x = iosGetRandom() * 0.5f + 1.0f;
            w->moving[0] = w->moving[0] == 0;
        }
        addXYZ(&pos, lc->pos, &w->ofs);
        if (findGround(&hit, &pos, w) && pos.f[1] - hit.f[1] < w->def->f0F4) {
            w->target.y = 2.0f;
        } else if (w->timer.y > w->limit.y) {
            if (w->moving[1] != 0)
                w->target.y = randomSpeed();
            else
                w->target.y = 0.0f;
            w->timer.y = 0.0f;
            w->limit.y = iosGetRandom() * 1.5f;
            w->moving[1] = w->moving[1] == 0;
        }
    }
    {
        PV ratio;
        PV next;
        Pair old;
        float roll;
        float d;
        float lo;
        float span;
        float range;
        float f;

        AI_UpdateVelocity_Viff(&w->vel.x, w->target.x, 3.0f);
        AI_UpdateVelocity_Viff(&w->vel.y, w->target.y, 3.0f);
        ratio.x = AI_GetInterRatioOutCut(absf(w->angle.x), 0.0f, 3.0f, 3.0f, 1.0f);
        ratio.y = AI_GetInterRatioOutCut(absf(w->angle.y), 0.0f, 3.0f, 3.0f, 1.0f);
        lo = 0.79999999f;
        range = 0.78539815f;
        w->speed.x += w->vel.x * gcGlobalVar.dt;
        next.x = w->speed.x + w->spring.x;
        w->speed.y += w->vel.y * gcGlobalVar.dt;
        next.y = w->speed.y + w->spring.y;
        copyPair(&old, &w->spring);
        w->spring.x = AI_UpdateVelocity2(next.x, 0.0f, -w->angle.x, ratio.x) - w->speed.x;
        w->spring.y = AI_UpdateVelocity2(next.y, 0.0f, -w->angle.y, ratio.y) - w->speed.y;
        w->accel.x = (w->spring.x - old.x) / gcGlobalVar.dt;
        w->accel.y = (w->spring.y - old.y) / gcGlobalVar.dt;
        w->angle.x += (w->spring.x + w->speed.x) * gcGlobalVar.dt;
        w->angle.y += (w->spring.y + w->speed.y) * gcGlobalVar.dt;
        ratio.x = w->vel.x + w->accel.x;
        ratio.y = w->vel.y + w->accel.y;
        f = AI_GetInterRatio(absf(ratio.x), 0.0f, 2.0f, 0.0f, range);
        if (ratio.x < 0.0f)
            f = -f;
        next.x = f;
        f = AI_GetInterRatio(absf(ratio.y), 0.0f, 2.0f, 0.0f, range);
        if (ratio.y < 0.0f)
            f = -f;
        next.y = f;
        span = 0.20000005f;
        __asm__("" : "+f"(span) : "m"(next.y));
        roll = next.x * ((f < 0.0f ? 1.0f - -f / range : 1.0f - f / range) * span + lo);
        d = roll - w->roll;
        if (d < 0.0f)
            d = -d * 10.0f;
        else
            d = d * 10.0f;
        AI_UpdateVelocity_Viff(&w->roll, roll, d);
    }
    {
        Vec4 v;
        Vec4 q;

        clearQuat(&v);
        v.f[0] = w->angle.x;
        AI_GetYRotQuaternion(&q, lc->rot);
        quatRotateMem(&w->ofs, &q, &v);
        w->ofs.f[1] = w->angle.y;
    }
}

static inline void normalizeTo(void *out, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
}

static inline void scaleV(Vec4 *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void matApply(Vec4 *out, void *m, Vec4 *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "lqc2 vf15, 0x10(%2)\n"
                         "lqc2 vf16, 0x20(%2)\n"
                         "lqc2 vf17, 0x30(%2)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(m) : "memory");
}

static inline void clearPair(volatile Pair *p)
{
    p->y = 0.0f;
    p->x = 0.0f;
}

static inline void setBoth(int *p)
{
    p[14] = 1;
    p[15] = 1;
}

static inline float absfEarlyReturn(float x)
{
    if (x < 0.0f)
        return -x;
    return x;
}

static inline float copySign(float x, float y)
{
    x = absfEarlyReturn(x);
    if (y < 0.0f)
        x = -x;
    return x;
}

static inline void clearAll(int *n, Pair *p)
{
    clearPair(&p[0]);
    clearPair(&p[1]);
    clearPair(&p[2]);
    setBoth(n);
}

/* Sets up the state about to be entered (f274): timer, target angle, target point or path. */
static void func_000A6A68(StateWork *w)
{
    Vec4 a;
    Vec4 b;
    Vec4 q;
    Vec4 m[4];

    if (w->f270 == w->f274)
        return;
    w->f298 = 0;
    w->f580 = 1;
    clearQuat(&w->f2B0);
    clearQuat(&w->f2C0);
    switch (w->f274) {
    case 0:
    case 10: {
        PosLayout *lc = GetLayoutClass(isysGetThisSubThread());
        float d;
        float ang;

        w->f780.q = lc->pos->q;
        w->f790 = w->f150;
        w->f294 = 0.0f;
        subV(&a, &w->f5A0, &w->f590);
        subV(&b, &w->f5B0, &w->f590);
        a.f[1] = 0.0f;
        b.f[1] = 0.0f;
        normalizeTo(&a, &a);
        normalizeTo(&b, &b);
        d = dotXYZ(&a, &b);
        GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, &a, &YUnitVector);
        quatRotateMem(&b, &q, &b);
        ang = 3.1415926f - iosGetACosfExact(d);
        if (b.f[0] < 0.0f)
            ang = -ang;
        w->f760 = ang;
        break;
    }
    case 1: {
        float lo = w->def->f12C - w->def->f130;
        float hi = w->def->f12C + w->def->f130;

        w->f294 = w->def->f124 + w->def->f128 * iosGetRandom();
        w->f5D0.q = ZeroVector.q;
        if (w->f038 != 0) {
            w->f2D0 = w->def->f12C;
        } else {
            w->f2D0 = AI_GetRandomRange(lo, hi);
            w->f5D0.f[1] = AI_GetRandomRange(-w->def->f004, w->def->f004);
        }
        break;
    }
    case 2:
    case 4:
    case 6:
        w->f294 = 10.0f;
        w->f5D0.q = ZeroVector.q;
        break;
    case 8:
        w->f294 = w->def->f11C + w->def->f120 * iosGetRandom();
        w->f2B0.f[3] = iosGetRandom();
        break;
    case 3:
    case 5:
        w->f294 = 3.0f;
        w->f5D0.q = ZeroVector.q;
        break;
    case 7:
        a.f[0] = 2.0f * iosGetRandom() - 1.0f;
        a.f[1] = 0.0f;
        a.f[2] = 2.0f * iosGetRandom() - 1.0f;
        a.f[3] = 0.0f;
        normalizeTo(&w->f830, &a);
        w->f7D0 = 1;
        w->f7EC = w->f324;
        w->f850.q = w->f680.q;
        w->f840.q = w->f600.q;
        w->f860.q = w->f050.q;
        w->f7D4 = 0;
        w->f7D8 = 0;
        w->f7DC = 0;
        w->f7E0 = 0;
        w->f2D0 = w->def->f12C;
        break;
    case 11:
        clearAll(w->f890, w->f8B0);
        break;
    case 13: {
        PosLayout *lc = GetLayoutClass(isysGetThisSubThread());

        w->f7A8 = 0.0f;
        w->f7B0 = 0.0f;
        w->f7AC = lc->pos->f[1];
        break;
    }
    case 14: {
        void *th = isysGetThisSubThread();
        float step = 20.0f;
        float lim = -20.0f;
        PosLayout *lc = GetLayoutClass(th);
        float dy;
        float r;
        float l;
        float ang;

        {
            /* y is the height and then the zero it is compared with; the empty asm keep the loads in order. */
            register float y __asm__("$f1");
            float h;

            __asm__ __volatile__("");
            h = w->f600.f[1];
            __asm__ __volatile__("");
            y = lc->pos->f[1];
            h -= y;
            y = 0.0f;
            dy = h * 0.5f;
            r = w->f1B4;
            if (!(dy < y))
                lim = step;
        }
        if (r > 40.0f)
            r = 40.0f;
        ang = iosGetACosfExact(r * r / (r * 40.0f));
        if (w->f1C0 < 0.0f ? w->f1C0 > -0.99f : w->f1C0 < 0.99f)
            ang *= AI_GetSideSignalFromDirLev(&w->f240, &w->f1A0);
        l = lim < 0.0f ? -lim : lim;
        if (dy < 0.0f ? -dy < l : dy < l)
            lim = copySign(dy, lim);
        scaleV(&b, &w->f240, step);
        b.f[1] += lim;
        {
            Vec4 *mp = m;
            register float fa __asm__("$f12") = ang;

            __asm__("" : "+r"(mp) : "f"(fa));
            iosRotMatrixY(mp, fa);
        }
        matApply(&b, m, &b);
        vadd3(&w->f590, lc->pos, &b);
        w->f5A0.q = lc->pos->q;
        break;
    }
    case 9: {
        void *th = isysGetThisSubThread();

        w->f294 = 0.0f;
        w->f590.q = ((PosLayout *)GetLayoutClass(th))->pos->q;
        break;
    }
    case 12:
        w->f294 = 0.0f;
        break;
    default:
        w->f294 = 0.0f;
        break;
    }
}

/* Falls after being hit: random velocity, orientation and the landing check. */
static void func_000A70A0(char *w)
{
    struct {
        float d1[4];
        float d2[4];
        float q[4];
    } L __attribute__((aligned(16)));
    char *cc;
    char *x;
    int v;
    float f;

    *(int *)(w + 0x7B8) = -1;
    switch (*(unsigned int *)(w + 0x274)) {
    case 0:
        break;
    case 1:
        if (*(int *)(w + 0x38) == 0) {
            f = *(float *)(*(char **)(w + 0x20) + 0x14);
            AI_GetRandomVelocity(w + 0x5D4, w + 0x2B4, w + 0x2C4, -f, f, 1.0f, 5.0f);
        }
        break;
    case 2:
    case 4:
    case 6:
        if (*(int *)(w + 0x260) != 0x1C)
            *(int *)(w + 0x298) = 0;
        break;
    case 13:
        cc = GetCharacterClass(isysGetThisSubThread());
        if (*(int *)(cc + 0xFF0) != 0)
            CharaCtrlSetOutsideScriptCtrlStatus(*(int *)(w + 0x24), ScriptCtrlDef_SCRPlayerAnimalLandHit->status);
        /* fall through */
    case 12:
        *(int *)(w + 0x7B4) = 0;
        *(int *)(w + 0x7B8) = *(int *)(w + 0x610);
        break;
    case 9:
        if (*(int *)(w + 0x38) != 0) {
            register float *d2p __asm__("$16");
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%2)\n"
                                 : : "r"(w + 0x590), "r"(w + 0x5A0), "r"(L.d1) : "memory");
            d2p = L.d2;
            __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                 "lqc2 vf6, 0x0(%1)\n"
                                 "vsub.xyzw vf7, vf5, vf6\n"
                                 "sqc2 vf7, 0x0(%2)\n"
                                 : : "r"(w + 0x5B0), "r"(w + 0x590), "r"(d2p) : "memory");
            *(int *)&L.d1[1] = 0;
            *(int *)&L.d2[1] = 0;
            NORM(L.d1);
            NORM(d2p);
            GetDifferencialQuaternionWithNoRegularize(L.q, &ZUnitVector, L.d1, &YUnitVector);
            ROTATE(d2p, L.q);
            if (0.0f < L.d2[0])
                *(int *)(w + 0x794) = -1;
            else
                *(int *)(w + 0x794) = 1;
        } else {
            x = *(char **)(w + 0x2C);
            if (x == 0)
                break;
            *(int *)(w + 0x794) = *(int *)(x + 0x794);
        }
        break;
    }
    if (*(int *)w == 6)
        func_000A6450(w);
    cc = GetCharacterClass(isysGetThisSubThread());
    if ((unsigned int)(*(int *)(w + 0x274) - 0xC) >= 2 && *(float *)(w + 0x7B4) < 1.0f)
        goto one;
    if (*(int *)(w + 0x26C) >= 0x12) {
one:
        *(char *)(cc + 0x53C) = 1;
    } else
        *(char *)(cc + 0x53C) = 0;
}

/* Path update: refreshes the path offsets, the special layout for state 8 and the passage work, then copies
 * the next path points. The pinned registers keep the 32 byte copies alternating $v0/$v1. */
static void func_000A7360(char *o)
{
    Vec4 sp;
    char *s1;
    char *s2;
    int thr = isysGetThisSubThread();
    char *a0, *a1, *t1, *p1, *p2;
    int kind;
    int st;

    s2 = o + 0x5D0;
    s1 = o + 0x370;
    Kite_SetPathOfs(s1, s2);
    if (*(int *)o == 8) {
        sp.q = **(s128 **)(GetLayoutClass(*(int *)(o + 0x24)) + 0x134);
        sp.f[1] += 20.0f;
        Kite_SetSpecialPathLayout(s1, &sp, 80.0f, 5.0f);
        if (*(int *)(o + 0x274) == 7)
            *(int *)(o + 0x528) = 1;
    }
    if (*(int *)(o + 0x38) != 0 || *(int *)(o + 0x3C) == 0x24) {
        Kite_GetPassageWork(thr, *(int *)(o + 0x360), s1, s1, 1);
    } else {
        t1 = *(char **)(o + 0x2C);
        kind = *(int *)(t1 + 0x360);
        { register long long t __asm__("$2") = *(long long *)(t1 + 0x600); *(long long *)(o + 0x400) = t; }
        *(long long *)(o + 0x408) = *(long long *)(t1 + 0x608);
        *(long long *)(o + 0x410) = *(long long *)(t1 + 0x610);
        *(long long *)(o + 0x418) = *(long long *)(t1 + 0x618);
        *(P32 *)(o + 0x420) = *(P32 *)(t1 + 0x640);
        Kite_GetPassageWork(thr, kind, t1 + 0x370, s1, 0);
    }
    a0 = o + 0x3A0;
    a1 = o + 0x380;
    if (*(int *)(a0 + 0x10) != -1)
        *(P32 *)(o + 0x660) = *(P32 *)a0;
    if (*(int *)(a1 + 0x10) != -1) {
        register char *arg __asm__("$4") = o;
        { register int one __asm__("$3") = 1; *(int *)(o + 0x580) = one; }
        __asm__ __volatile__("" : : "r"(arg) : "memory");
        { register long long t __asm__("$2") = *(long long *)(a1 + 0x0); *(long long *)(o + 0x620) = t; }
        { register long long t __asm__("$3") = *(long long *)(a1 + 0x8); *(long long *)(o + 0x628) = t; }
        { register long long t __asm__("$2") = *(long long *)(a1 + 0x10); *(long long *)(o + 0x630) = t; }
        { register long long t __asm__("$3") = *(long long *)(a1 + 0x18); *(long long *)(o + 0x638) = t; }
        func_000A5B80(arg);
        func_000A6260(o);
        func_000A6A68(o);
        func_000A70A0(o);
        st = *(int *)(o + 0x274);
        if (st == 9 || st == 12 || st == 13) {
            p1 = o + 0x600;
            p2 = o + 0x620;
            if (Kite_CmpPathPoint(p1, p2) == 0) {
                *(P32 *)(o + 0x680) = *(P32 *)(o + 0x600);
                *(int *)(o + 0x764) = 0;
            }
            *(long long *)p1 = *(long long *)p2;
            *(long long *)(o + 0x608) = *(long long *)(o + 0x628);
            *(long long *)(o + 0x610) = *(long long *)(o + 0x630);
            *(long long *)(o + 0x618) = *(long long *)(o + 0x638);
            *(P32 *)(o + 0x640) = *(P32 *)(o + 0x660);
        } else {
            p1 = o + 0x600;
            p2 = o + 0x620;
        }
        if (Kite_CmpPathPoint(p1, p2) != 0) {
            p2 = o + 0x640;
            p1 = o + 0x660;
            if (Kite_CmpPathPoint(p2, p1) == 0) {
                *(long long *)p2 = *(long long *)p1;
                *(long long *)(o + 0x648) = *(long long *)(o + 0x668);
                *(long long *)(o + 0x650) = *(long long *)(o + 0x670);
                *(long long *)(o + 0x658) = *(long long *)(o + 0x678);
            }
        }
    } else {
        *(int *)(o + 0x580) = 0;
        *(int *)(o + 0x614) = 0;
    }
}

/* Allocates and initialises the path work of one kite. */
static void func_000A7630(PathOwner *o)
{
    void *kite = o->kite;
    void *th = isysGetThisSubThread();

    if (o->route >= 0) {
        if (o->path == 0) {
            o->path = iosMallocAlign(rootPtn, 0x3C60, 0x10);
        }
        createUserPathWork(th, o->path, 2, o->pos->x, o->pos->z);
        setStabilizeYPathWork(o->path, 1);
        setUserPathMode(o->path, 1);
    }
    Kite_InitKitePathWork(kite, th, o->pos->x, o->pos->z);
    Kite_SetAnimalID_KitePathWork(kite, o->id);
}

/* Binds the kite to a character: the current thread for types 6 and 8, otherwise a matching live group
 * member; then activates or drops it. */
static void func_000A76F0(char *a0)
{
    int type;
    int self = isysGetThisSubThread();
    register int prev __asm__("$20") = *(int *)(a0 + 0x38);
    int target;
    char *cls;

    type = *(int *)a0;
    if (type == 8 || type == 6) {
        int one = 1;
        *(int *)(a0 + 0x3C) = 0x22;
        *(int *)(a0 + 0x38) = one;
        *(int *)(a0 + 0x28) = self;
        *(char **)(a0 + 0x2C) = a0;
        return;
    }
    target = isysGetThisSubThread();
    if (*(int *)(a0 + 8) != -1) {
        int found = 0;
        int *g;
        for (g = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); g != 0; g = isysGroupForNext(g, 0)) {
            char *o;
            found = *g;
            o = *(char **)(GetScriptCharacterClass(found) + 0x1200);
            if (o != 0 && *(int *)o == 1 && *(int *)(o + 8) == *(int *)(a0 + 8) && *(int *)(o + 4) == *(int *)(a0 + 4)
                && *(int *)(o + 0x3C) != 0x24 && *(int *)(o + 0x26C) < 0x12) {
                target = found;
                break;
            }
        }
        if (found != 0) {
            isysGroupForExit(found, 0);
        }
    }
    *(int *)(a0 + 0x28) = target;
    cls = *(char **)(GetScriptCharacterClass(target) + 0x1200);
    *(char **)(a0 + 0x2C) = cls;
    if (*(int *)(a0 + 0x26C) < 0x12) {
        if (*(int *)(a0 + 0x3C) == 0x24) {
            *(int *)(a0 + 0x38) = 0;
        } else if (*(int *)(a0 + 0x28) == self || *(int *)(a0 + 0x28) == 0 || cls == 0) {
            *(int *)(a0 + 0x3C) = 0x22;
            *(int *)(a0 + 0x38) = 1;
            *(int *)(a0 + 0x584) = 1;
            if (prev == 0) {
                func_000A7630(a0);
            }
        } else {
            goto drop;
        }
    } else {
drop:
        *(int *)(a0 + 0x38) = 0;
        *(int *)(a0 + 0x3C) = 0x23;
        if (prev != 0 && *(int *)(a0 + 0x374) >= 0) {
            int h = *(int *)(a0 + 0x360);
            if (h != 0) {
                iosFree(h);
                *(int *)(a0 + 0x360) = 0;
            }
        }
    }
}

/* Attaches to or detaches from the node or partner the kite is perched on. */
static void func_000A7908(char *o)
{
    static const float farthest __asm__("noHeight") = 3.4028234663852886e+38f; /* FLT_MAX */
    extern float noHeight; /* the same word; gcc folds loads through the static */
    int thr = (int)isysGetThisSubThread();
    char *lay, *chr, *node, *a0, *a2, *t;
    int s4, s2, *e;

    if (*(int *)o == 6)
        return;
    if (*(int *)(o + 0x26C) < 0x12 && AI_PlayerParentFlag(thr, *(int *)(o + 0x24))) {
        if (*(int *)(o + 0x40) == 0) {
            lay = GetLayoutClass(thr);
            node = getSObjNode(thr);
            if (node)
                setSObjNodeLock(node, 1);
            if (*(long long *)(o + 0x38) == (0x8C00LL << 22))
                func_000A7630((PathOwner *)o);
            *(int *)(o + 0x3C) = 0x24;
            *(float *)(o + 0x7A0) = *(float *)(*(char **)(lay + 0x134) + 4) - *(float *)(*(char **)(o + 0x20) + 0xF4);
            *(float *)(o + 0x79C) = *(float *)(*(char **)(lay + 0x134) + 4);
        }
        *(int *)(o + 0x40) = 1;
        *(int *)(o + 0x44) = 1;
    } else {
        chr = GetCharacterClass(thr);
        if (*(int *)(o + 0x40) != 0) {
            node = getSObjNode(thr);
            if (node)
                setSObjNodeLock(node, 0);
        }
        {
            float r = noHeight;
            *(int *)(o + 0x40) = 0;
            *(float *)(o + 0x79C) = r;
        }
        if (*(int *)(o + 0x44) != 0 && *(int *)(chr + 0xE20) == 0)
            *(int *)(o + 0x44) = 0;
        if (*(int *)(o + 0x3C) == 0x24) {
            if (*(int *)(o + 0x28) != 0 && (a0 = *(char **)(o + 0x2C)) != 0) {
                if (Kite_CmpPathPoint(a0 + 0x600, o + 0x600)) {
                    *(P32 *)(o + 0x620) = *(P32 *)(*(char **)(o + 0x2C) + 0x620);
                    *(P32 *)(o + 0x660) = *(P32 *)(*(char **)(o + 0x2C) + 0x660);
                    *(int *)(o + 0x3C) = 0x23;
                    s4 = (int)isysGetThisSubThread();
                    if (*(int *)(o + 8) != -1) {
                        s2 = 0;
                        for (e = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); e; e = isysGroupForNext(e, 0)) {
                            s2 = *e;
                            t = *(char **)(GetScriptCharacterClass(s2) + 0x1200);
                            if (t == 0)
                                continue;
                            if (*(int *)t != 1)
                                continue;
                            if (*(int *)(t + 8) != *(int *)(o + 8))
                                continue;
                            if (*(int *)(t + 4) != *(int *)(o + 4))
                                continue;
                            if (*(int *)(t + 0x3C) == 0x24)
                                continue;
                            if (*(int *)(t + 0x26C) >= 0x12)
                                continue;
                            s4 = s2;
                            break;
                        }
                        if (s2 != 0)
                            isysGroupForExit((int *)s2, 0);
                    }
                    if (s4 == thr) {
                        *(int *)(o + 0x28) = thr;
                        *(int *)(o + 0x3C) = 0x22;
                        *(int *)(o + 0x38) = 1;
                        *(char **)(o + 0x2C) = o;
                    } else {
                        Kite_SucceedKitePathWork(o + 0x370, *(char **)(o + 0x2C) + 0x370);
                        if (*(int *)(o + 0x374) >= 0 && *(int *)(o + 0x360) != 0) {
                            iosFree(*(int *)(o + 0x360));
                            *(int *)(o + 0x360) = 0;
                        }
                    }
                }
            } else {
                *(int *)(o + 0x3C) = 0x22;
            }
        }
    }
    if (*(int *)o != 8 && *(int *)(o + 0x584) == 0) {
        a2 = *(char **)(o + 0x2C);
        if (a2 != 0) {
            *(P32 *)(o + 0x620) = *(P32 *)(a2 + 0x620);
            *(P32 *)(o + 0x660) = *(P32 *)(a2 + 0x660);
            Kite_SucceedKitePathWork(o + 0x370, a2 + 0x370);
        }
    }
}

static inline float distanceXYZ(Vec4 *a, Vec4 *b)
{
    float len;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(a), "r"(b) : "$2");
    return len;
}

static inline char conjugateChar(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatRotateSelf(Vec4 *vec0, Vec4 *quat0)
{
    register Vec4 *vec __asm__("$3") = vec0;
    register Vec4 *quat __asm__("$2") = quat0;

    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(vec) : "memory");
}

static inline void applyMatrix(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v));
}

/* Turns the body so that point follows the target around origin. */
static int func_000A7C90(Vec4 *out, Vec4 *last, Vec4 *target, Vec4 *origin, Vec4 *point)
{
    Vec4 p;
    Vec4 a;
    Vec4 b;
    Vec4 q;
    Vec4 iq;
    Vec4 org;
    Vec4 m[4];
    float dist;
    float dist2;
    float d;
    float ang;
    Vec4 *piq;

    dist = distanceXYZ(target, origin);
    dist2 = dist;
    org.q = origin->q;
    subXYZ(&a, target, origin);
    subXYZ(&b, point, origin);
    a.f[1] = 0.0f;
    b.f[1] = 0.0f;
    normalize3(&a);
    normalize3(&b);
    d = dotXYZ(&a, &b);
    if (d < -0.9848077f)
        return 0;
    GetDifferencialQuaternionWithNoRegularize(&q, &ZUnitVector, &a, &YUnitVector);
    piq = &iq;
    conjugateChar(piq, &q);
    quatRotateSelf(&b, &q);
    vscale4(&p, &ZUnitPointInv, dist2);
    p.f[3] = 1.0f;
    ang = ((3.1415926f - iosGetACosfExact(d)) / 3.1415926f) * 20.0f;
    iosRotMatrixY(m, (b.f[0] < 0.0f ? -ang : ang) * 0.017453293f);
    applyMatrix(&p, m, &p);
    *(int *)&out->f[1] = 0;
    out->f[3] = 1.0f;
    *(int *)&out->f[2] = 0;
    out->f[0] = p.f[0] * dist / -p.f[2];
    quatRotatePinned(out, piq, out);
    addXYZ(out, &org, out);
    last->q = target->q;
    return 1;
}

static inline void quatRotateVecTwice(Vec4 *out, Vec4 *quat, Vec4 *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         : : "r"(vec), "r"(quat), "r"(vec));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void vecScale(Vec4 *out, Vec4 *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline float dist3(Vec4 *a, Vec4 *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline float xzDistSq(Vec4 *a, Vec4 *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float slope(Vec4 *a, Vec4 *b)
{
    float d = dist3(a, b);

    return (a->f[1] - b->f[1]) / d;
}

static inline int probeGround(Vec4 *out, Vec4 *from, Vec4 *to, float minSlope)
{
    GroundGeo hit;

    if (ClipCollisionDirectCallBack(&hit, from, to, gcGlobalVar.collision, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)
        && GetCollisionDBPlane(GetGeometryPointerCollisionDB(&hit))[1] > minSlope) {
        out->q = hit.pos.q;
        return 1;
    }
    return 0;
}

static inline void setTargets(MoveKite *w)
{
    addXYZ(&w->x590, &w->x600, &w->x5D0);
    addXYZ(&w->x5A0, &w->x680, &w->x5E0);
    addXYZ(&w->x5B0, &w->x640, &w->x5D0);
}

/* Puts pos on the line from a to b as seen from above, at the height the line has there. */
static inline void projectOnLine(Vec4 *out, Vec4 *pos, Vec4 *a, Vec4 *b, float y)
{
    Vec4 flatA;
    Vec4 flatB;
    Vec4 hit;
    float height;
    float whole;
    float part;

    flatA.q = a->q;
    flatB.q = b->q;
    pos->f[1] = y;
    height = pos->f[1];
    flatA.f[1] = height;
    flatB.f[1] = height;
    AI_GetHitPosPerpendicular(&hit, pos, &flatA, &flatB, 1);
    whole = dist3(&flatA, &flatB);
    part = dist3(&hit, &flatB);
    hit.f[1] = AI_GetInterRatio(part, height, whole, b->f[1], a->f[1]);
    out->q = hit.q;
}

/* Main movement of the large state machine: velocity, orientation, ground and path handling. */
static void func_000A8018(MoveKite *w)
{
    static const float farthest __asm__("farthestHeight") = 3.4028234663852886e+38f; /* FLT_MAX */
    extern const float farthestHeight; /* the same word; gcc folds loads through the static */
    Vec4 s10;
    Vec4 s20;
    Vec4 s30;
    Vec4 s40;
    Vec4 s50;
    Vec4 s60;
    LayoutPose *tgt;
    LayoutPose *me;
    void *th;
    int mode;
    int sel;
    float len;
    float v;

    th = isysGetThisSubThread();
    tgt = GetLayoutClass(w->x24);
    me = GetLayoutClass(th);
    mode = ((Chr *)GetCharacterClass(isysGetThisSubThread()))->mode;
    if (mode == ControlMode_KITE_DEFAULT)
        sel = 0x1C;
    else if (mode == ControlMode_KITE_TAKEOFF)
        sel = 0x1D;
    else if (mode == ControlMode_KITE_FLY)
        sel = 0x1E;
    else if (mode == ControlMode_KITE_SURFING)
        sel = 0x1F;
    else if (mode == ControlMode_KITE_LANDING)
        sel = 0x20;
    else if (mode == ControlMode_KITE_DEATH)
        sel = 0x21;
    else
        sel = 0x1C;
    w->x260 = sel;
    quatRotateVecTwice(&w->x230, me->quat, &ZUnitVector);
    w->x240.q = w->x230.q;
    w->x240.f[1] = 0.0f;
    normalizeInto(&w->x240, &w->x240);
    conjugate(&w->x250, me->quat);
    subXYZ(&w->x340, tgt->pos, &w->x330);
    if (gcGlobalVar.dt > 0.0f)
        vecScale(&w->x340, &w->x340, 1.0f / gcGlobalVar.dt);
    else
        clearQuat(&w->x340);
    len = length3(&w->x340);
    w->x324 = len;
    if (len > 50.0f) {
        clearQuat(&w->x340);
        w->x324 = 0.0f;
    }
    func_000A7360(w);
    if (w->x274 == 7) {
        Vec4 *a = &w->x590;
        Vec4 *b = &w->x5A0;
        Vec4 *c = &w->x5B0;

        AI_UpdateVelocity(&w->x7EC, w->x324, 5.0f);
        func_000A0888(w, &w->x7D0);
        func_000A0B40(w, &w->x7D0);
        func_000A1080(w, &w->x7D0);
        a->q = w->x840.q;
        b->q = w->x850.q;
        c->q = w->x860.q;
    } else if (w->x274 == 9 && w->x38 == 0 && w->x3C != 0x24) {
        void *self = isysGetThisSubThread();
        Vec4 *a = &w->x590;
        Vec4 *b = &w->x5A0;
        Vec4 *c = &w->x5B0;

        if (AI_CheckPathPoint(self, a, 5.0f, 100.0f)) {
            float r = iosGetRandom() * 10.0f + 10.0f;

            w->x5E0.q = w->x5D0.q;
            w->x5D0.f[0] = iosGetRandom();
            w->x5D0.f[1] = iosGetRandom();
            w->x5D0.f[2] = iosGetRandom();
            vecScale(&w->x5D0, &w->x5D0, 2.0f);
            subXYZ(&w->x5D0, &w->x5D0, &All1Vector);
            normalizeInto(&w->x5D0, &w->x5D0);
            vecScale(&w->x5D0, &w->x5D0, w->x20->x14);
            w->x5D0.f[3] = iosGetRandom();
            b->q = ((LayoutPose *)GetLayoutClass(self))->pos->q;
            func_000A1AC0(w, a, &w->x5D0, r);
            addXYZ(c, &w->x640, &w->x5D0);
            w->x2A0 = 0;
            w->x29C = 3.0f;
        }
    } else if (w->x274 == 0 || w->x274 == 10) {
        setTargets(w);
        {
        void *self = isysGetThisSubThread();
        float range = w->x790 * 0.5f;
        LayoutPose *obj = GetLayoutClass(self);

        range *= range;
        if (!(xzDistSq(&w->x590, obj->pos) <= range))
            ((void (*)(Vec4 *, Vec4 *, void *, Vec4 *, Vec4 *))func_000A7C90)(&w->x590, &w->x5A0, &w->x780, &w->x590, &w->x5B0);
        }
    } else if (w->x274 == 12) {
        float minSlope = 0.70710665f;

        setTargets(w);
        if (w->x20->xF4 > 0.0f) {
            LayoutPose *obj;
            Chr *chr;
            void *self;
            float ground;
            float lim;
            float top;
            Vec4 pos;
            Vec4 start;
            int found;

            obj = GetLayoutClass(isysGetThisSubThread());
            memset(&start, 0, 0x10);
            start.f[1] = w->x7A0;
            pos = start;
            s50.q = s60.q = obj->pos->q;
            s60.f[1] -= w->x20->xF8;
            found = probeGround(&pos, &s50, &s60, minSlope);
            ground = pos.f[1];
            if (found)
                w->x7A0 = ground;
            self = isysGetThisSubThread();
            chr = GetCharacterClass(self);
            obj = GetLayoutClass(self);
            if (chr->xFF0 != 0 && GetCollisionDBPlane(chr->xFF8)[1] < minSlope) {
                w->x2E4 = 0;
                if (w->x7A4 == 0)
                    w->x79C = obj->pos->f[1];
                w->x7A4 = 1;
            } else {
                w->x7A4 = 0;
                w->x79C = farthestHeight;
            }
            v = ground + w->x20->xF4;
            top = me->pos->f[1];
            lim = w->x20->xFC * 0.7f;
            if (lim < top - v)
                v = top - lim;
            w->x5B0.f[1] = w->x590.f[1] = w->x5A0.f[1] = v;
        }
    } else if (w->x274 == 13) {
        float *speed;
        float accel;

        setTargets(w);
        s60.q = me->pos->q;
        projectOnLine(&s50, &s60, &w->x600, &w->x680, 0.0f);
        if (s50.f[1] < w->x7AC)
            w->x7AC = s50.f[1];
        if (w->x20->xF4 > 0.0f)
            w->x5B0.f[1] = w->x590.f[1] = w->x5A0.f[1] = w->x7AC;
        speed = &w->x7A8;
        v = w->x20->x10C;
        accel = -w->x20->x110;
        if (v < 0.0f)
            v = -v;
        AI_UpdateVelocity(speed, accel, v);
        w->x7B0 += *speed * gcGlobalVar.dt;
        w->x5A0.f[1] += w->x7B0;
        w->x590.f[1] += w->x7B0;
        w->x5B0.f[1] += w->x7B0;
    } else if (w->x274 != 14) {
        setTargets(w);
    }
    addXYZ(&s40, &w->x600, &w->x5D0);
    if (w->x40 == 0 || !(w->x20->xF4 > 0.0f)) {
        if (w->x0 == 6) {
            w->x79C = farthestHeight;
        } else {
            w->x7A4 = 0;
            w->x79C = farthestHeight;
        }
    }
    s10.q = w->x590.q;
    if (w->x580 != 0 && w->x614 >= 0) {
        Vec4 flat;
        float y = 0.0f;

        flat.q = me->pos->q;
        projectOnLine(&s60, &flat, &w->x590, &w->x5A0, y);
        w->x5C0.q = s60.q;
        s30.q = s60.q;
    }
    if (w->x764 != 0)
        s20.q = w->x770.q;
    else
        s20.q = w->x590.q;
    AI_GetSmallAnimalAIParam(&w->x50, tgt->pos, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x1D0, &s30, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->xB0, &s20, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x110, &s10, me->pos, &w->x250, &w->x230, &w->x240);
    AI_GetSmallAnimalAIParam(&w->x170, &s40, me->pos, &w->x250, &w->x230, &w->x240);
    w->x58C = slope(&w->x590, &w->x5A0);
    {
        float t = slope(&w->x590, &w->x5A0);

        w->x588 = fsqrt(1.0f - t * t);
    }
}

/* Picks and runs the flight step of the current state. Defined after its callees so the I580 test gets the
 * Original beqz; the flag at 0x40 is read through a union. */
static void func_000A8C48(char *w)
{
    void *th = isysGetThisSubThread();
    MoveParam p;
    int v;

    switch (I(w, 0x26C)) {
    case 0:
        if (I(w, 0x27C) == 2)
            I(w, 0x284) = 0x16;
        else
            I(w, 0x284) = 0x1A;
        break;
    case 2:
        p.f0C = 2.0f;
        F(w, 0x310) = 1.0f;
        p.angle = 0.0f;
        p.f04 = 1.0f;
        p.f08 = 1.0f;
        p.f10 = 0.0f;
        if (IU(w, 0x40))
            p.f1C = F(P(w, 0x20), 0xF0);
        else
            p.f1C = 1.0f;
        p.f20 = 0.0f;
        func_000A33F8(w, w + 0x110, w + 0x1D0, &p, P(w, 0x20) + 0x30);
        F(w, 0x30C) = 1.0f;
        I(w, 0x284) = 0x17;
        break;
    case 4:
        if (I(w, 0x274) == 1)
            func_000A4858(w, w + 0x170);
        else if (I(w, 0x580))
            func_000A3FA8((ObjA3FA8 *)w);
        else
            func_000A4858(w, w + 0x170);
        v = I(w, 0x27C);
        if (v == 6)
            I(w, 0x284) = 0x19;
        else if (v == 5)
            I(w, 0x284) = 0x19;
        else if (v == 9)
            I(w, 0x284) = 0x19;
        else
            I(w, 0x284) = 0x18;
        break;
    case 6:
        if (I(w, 0x274) == 1)
            func_000A4858(w, w + 0x170);
        else if (I(w, 0x580)) {
            F(w, 0x310) = 1.0f;
            p.f04 = F(P(w, 0x20), 0x94);
            p.f08 = F(w, 0x310) + func_000A3AA0(w, F(P(w, 0x20), 0x9C));
            p.f0C = 0.5f;
            p.f10 = F(P(w, 0x20), 0x98);
            if (IU(w, 0x40)) {
                p.angle = F(P(w, 0x20), 0x104) * 0.01745329252f;
                p.f1C = F(P(w, 0x20), 0xF0);
                p.f20 = F(P(w, 0x20), 0xEC);
            } else {
                p.angle = F(P(w, 0x20), 0x90) * 0.01745329252f;
                p.f1C = 1.0f;
                p.f20 = 0.0f;
            }
            func_000A33F8(w, w + 0x110, w + 0x1D0, &p, P(w, 0x20) + 0x50);
        } else
            func_000A4D58(w, w + 0x170);
        v = I(w, 0x27C);
        if (v == 4)
            I(w, 0x284) = 0x18;
        else if (v == 5)
            I(w, 0x284) = 0x19;
        else if (v == 9)
            I(w, 0x284) = 0x19;
        else
            I(w, 0x284) = 0x19;
        break;
    case 7:
        F(w, 0x310) = 1.0f;
        p.f04 = 1.0f;
        p.f08 = F(w, 0x310) + func_000A3AA0(w, F(P(w, 0x20), 0x9C));
        p.f0C = 2.0f;
        p.f10 = F(P(w, 0x20), 0x88);
        if (IU(w, 0x40)) {
            p.angle = F(P(w, 0x20), 0x100) * 0.01745329252f;
            p.f1C = F(P(w, 0x20), 0xF0);
            p.f20 = F(P(w, 0x20), 0xEC);
        } else {
            p.f1C = 1.0f;
            p.angle = 0.0f;
            p.f20 = 0.0f;
        }
        func_000A33F8(w, w + 0x110, w + 0x1D0, &p, P(w, 0x20) + 0x40);
        if (I(w, 0x27C) == 4)
            I(w, 0x284) = 0x18;
        break;
    case 5:
        func_000A4370(w, w + 0x170);
        v = I(w, 0x27C);
        if (v == 4)
            I(w, 0x284) = 0x18;
        else if (v == 6)
            I(w, 0x284) = 0x19;
        else if (v == 9)
            I(w, 0x284) = 0x19;
        else
            I(w, 0x284) = 0x19;
        break;
    case 9:
        func_000A5260(w, w + 0xB0);
        v = I(w, 0x27C);
        if (v == 10)
            I(w, 0x284) = 0x19;
        else if (v == 4)
            I(w, 0x284) = 0x18;
        else if (v == 14)
            I(w, 0x284) = 0x1A;
        else if (v == 15)
            I(w, 0x284) = 0x19;
        else if (v == 13)
            I(w, 0x284) = 0x18;
        else if (F(w, 0x2F4) < 0.0f ? F(w, 0x2F4) < -0.5f : 0.5f < F(w, 0x2F4))
            I(w, 0x284) = 0x18;
        else
            I(w, 0x284) = 0x19;
        break;
    case 13:
        func_000A3FA8((ObjA3FA8 *)w);
        v = I(w, 0x27C);
        if (v == 4)
            I(w, 0x284) = 0x18;
        else if (v == 9)
            I(w, 0x284) = 0x19;
        else if (v == 14)
            I(w, 0x284) = 0x1A;
        else
            I(w, 0x284) = 0x18;
        break;
    case 14:
        ((void (*)(char *, char *))func_000A5660)(w, w + 0xB0);
        if (I(w, 0x27C) == 0)
            I(w, 0x284) = 0x15;
        else
            I(w, 0x284) = 0x1A;
        break;
    case 15:
        ((void (*)(char *, char *))func_000A5900)(w, w + 0xB0);
        if (I(w, 0x27C) == 16)
            I(w, 0x284) = 0x19;
        else
            I(w, 0x284) = 0x19;
        break;
    case 16:
        F(w, 0x310) = 1.0f;
        p.f0C = 2.0f;
        p.f04 = 1.0f;
        p.f08 = 1.0f;
        p.f10 = 1.0f;
        if (IU(w, 0x40)) {
            p.angle = 0.0f;
            p.f1C = F(P(w, 0x20), 0xF0);
            p.f20 = F(P(w, 0x20), 0xEC);
        } else {
            p.f1C = 1.0f;
            p.angle = 0.1745329252f;
            p.f20 = 0.0f;
        }
        func_000A33F8(w, w + 0x110, w + 0x1D0, &p, P(w, 0x20) + 0x40);
        if (I(w, 0x27C) == 4)
            I(w, 0x284) = 0x18;
        else
            I(w, 0x284) = 0x18;
        break;
    case 18:
        SCRSetCharaMotionPlaySpeedRatioDirect(th, 1.0f);
        I(w, 0x284) = 0x1B;
        break;
    case 19:
        CharaCtrlSetOutsideScriptCtrlStatus(I(w, 0x24), ScriptCtrlDef_SCRPlayerAnimalLandHit->status);
        SCRSetCharaMotionPlaySpeedRatioDirect(th, 1.0f);
        I(w, 0x284) = 0x1B;
        break;
    case 20:
        if (I(w, 0x27C) == 4)
            I(w, 0x284) = 0x18;
        break;
    }
    v = I(w, 0x7BC);
    if (v >= 2)
        I(w, 0x284) = 0x1B;
    if (v > 0)
        I(w, 0x7BC) = v + 1;
    switch (I(w, 0x284)) {
    case 0x15:
        break;
    case 0x16:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRJump->status);
        break;
    case 0x17:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRFlapWing->status);
        break;
    case 0x18:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRFly->status);
        break;
    case 0x19:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGlide->status);
        break;
    case 0x1A:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRStop->status);
        break;
    case 0x1B:
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRDeath->status);
        break;
    }
}

/* Leans the bat into its turn. */
static inline void updateBank(char *w, float speed, float *bank, float accel, float turn)
{
    float roll = 0.0f;
    float lean;
    float limit;
    float d;

    if (I(w, 0x274) == 0 || I(w, 0x274) == 10) {
        roll = -F(w, 0x760) * speed / F(P(w, 0x20), 0x28);
        limit = 1.2566369f;
        if (roll < 0.0f ? limit < -roll : limit < roll) {
            float clip = 1.2566369f;

            if (roll < 0.0f)
                clip = -clip;
            roll = clip;
        }
    }
    lean = -turn * 3.1415927f * speed / F(P(w, 0x20), 0x28);
    if (lean > 1.0995573f)
        lean = 1.0995573f;
    else if (lean < -1.0995573f)
        lean = -1.0995573f;
    roll += lean;
    if (roll < 0.0f ? roll < -1.0995573f : roll > 1.0995573f)
        roll = roll < 0.0f ? -1.0995573f : 1.0995573f;
    d = *bank - roll;
    d = (d < 0.0f ? -d : d) + 1.0f;
    AI_UpdateVelocity(bank, roll, accel * d);
}

/* How far the current motion moves in one frame at the given speed. */
static inline void motionStep(Vec4 *out, float rate)
{
    int me = isysGetThisSubThread();
    float scale;
    float one = 1.0f;

    if (rate < 0.1f)
        rate = 0.1f;
    /* Both arms are the same once the two scale factors are 1; the Original still makes the comparison. */
    if (rate >= one)
        scale = one / ((rate - one) * 1.0f + one);
    else
        scale = one / ((rate - one) * 1.0f + one);
    vscale4(out, GetCharacterClass(me) + 0x9E0, scale);
}

/* Moves an object by a velocity, its own velocity and the motion's step, no higher than `top`. */
static inline void moveObject(char *layout, Vec4 *own, Vec4 *velocity, Vec4 *motion, float top)
{
    Vec4 fly;
    Vec4 step;
    Vec4 walk;

    vscale4(&step, own, gcGlobalVar.dt);
    vscale4(&fly, velocity, gcGlobalVar.dt);
    rotateTo(&step, &step, P(layout, 0x13C));
    rotateTo(&walk, motion, P(layout, 0x13C));
    vadd3(&step, &step, &walk);
    vadd3(&step, &step, &fly);
    vadd3(P(layout, 0x134), P(layout, 0x134), &step);
    if (F(P(layout, 0x134), 4) >= top)
        F(P(layout, 0x134), 4) = top;
}

/* Adds to the bank angle in proportion to the room left below the limit. */
static inline float withRoom(float limit, float bank, char *w)
{
    float room = (bank < 0.0f ? bank + limit : limit - bank) / limit;

    return bank + F(w, 0x8D0) * room;
}

/* Moves the animal for one frame. */
static void func_000A92A0(char *w)
{
    Vec4 motion;
    int me = isysGetThisSubThread();
    char *layout;
    float rate;
    float bank;
    void *pos;

    if (I(w, 0x26C) >= 18)
        return;
    rate = (F(w, 0x30C) - 1.0f) * F(P(w, 0x20), 0) + 1.0f;
    if (rate < 0.1f)
        rate = 0.1f;
    SCRSetCharaMotionPlaySpeedRatioDirect(me, rate);
    updateBank(w, vlen(w + 0x2E0), (float *)(w + 0x308), F(P(w, 0x20), 0xB8), F(w, 0x2F4));
    bank = withRoom(1.0995573f, F(w, 0x308), w);
    if (I(w, 0) == 6) {
        F(w, 0x8D4) += (bank - F(w, 0x8D4)) * 3.0f * gcGlobalVar.dt;
        ((void (*)(char *, float, float, float))func_0009ED08)(w, F(w, 0x2F4), F(w, 0x2FC), F(w, 0x8D4));
    } else
        ((void (*)(char *, float, float, float))func_0009ED08)(w, F(w, 0x2F4), F(w, 0x2FC), bank);
    layout = GetLayoutClass(me);
    motionStep(&motion, rate);
    if ((unsigned int)(I(w, 0x26C) - 14) < 2) {
        moveObject(layout, &ZeroVector, &ZeroVector, &motion, F(w, 0x79C));
    } else if (I(w, 0x26C) != 20) {
        Vec4 velocity;
        Vec4 yaw;

        AI_GetYRotQuaternion(&yaw, P(layout, 0x13C));
        rotateTo(&velocity, w + 0x2E0, &yaw);
        moveObject(layout, &ZeroVector, &velocity, &motion, F(w, 0x79C));
    }
    pos = P(GetLayoutClass(me), 0x134);
    vadd3(pos, pos, w + 0x8E0);
}

/* Main loop of the kite actor. */
static void func_000A9A10(KiteWork *w)
{
    Timer7D0 *t = &w->t7D0;
    Timer890 *u = &w->t890;
    GlobalVar *g = &gcGlobalVar;
    int th;
    int st;
    CharClass *cls;
    LayoutClass *lc;

    for (;;) {
        th = isysGetThisSubThread();
        while ((w->obj = SCRGetFirstObj(gcGlobalVar.objs)) == 0) {
            scrRun();
        }
        if (((float *)((LayoutClass *)GetLayoutClass(th))->pos)[1] < -1000.0f) {
            SetLayoutObjAccessSwitch(th, 0);
            for (;;) {
                scrRunM(1);
            }
        }
        while (g->dt >= 1.0f || g->dt == 0.0f) {
            scrRunM(1);
        }
        func_0009EB78(w);
        func_000A76F0(w);
        func_000A7908(w);
        func_000A8018(w);
        func_000A27C8(w);
        func_000A2D50(w);
        ((void (*)(KiteWork *, int))func_000A2F48)(w, 0);
        st = w->x26C;
        if ((st == 4 || st == 6 || st == 5) && w->x260 == 0x1C) {
            w->x26C = 0;
            w->x27C = 2;
        }
        func_000A8C48(w);
        func_000A92A0(w);
        th = isysGetThisSubThread();
        cls = GetCharacterClass(th);
        AI_OptFloatFrameSample(th, w->frame);
        st = w->type;
        if (st != 6) {
            st = w->x26C;
            if (w->x44 != 0 && st < 0x12) {
            on:
                SetCharacterObjCollisionProcFlag(th, 1);
                cls->col = 0;
            } else if (st == 0x12) {
                goto on;
            } else if (st != 0x13 && w->x7BC > 0) {
                goto on;
            } else {
                SetCharacterObjCollisionProcFlag(th, 0);
                if (w->x90 > 80.0f) {
                    cls->col = 1;
                } else {
                    cls->col = 0;
                }
            }
        }
        lc = GetLayoutClass(w->obj);
        { s128 *p = lc->pos; w->x330 = *p; }
        { s128 *p = lc->rot; w->x350 = *p; }
        isysGetThisSubThread();
        scrRunM(1);
        w->x290 += g->dt;
        w->x298 += g->dt;
        w->x2A0 += g->dt;
        w->x2C0 += g->dt;
        w->x2C4 += g->dt;
        w->x2C8 += g->dt;
        w->x2CC += g->dt;
        w->x7B4 += g->dt;
        w->x268 = w->x26C;
        w->x270 = w->x274;
        w->x278 = w->x27C;
        w->x264 = w->x260;
        t->x4 = t->x0;
        t->xC += g->dt;
        t->x14 += g->dt;
        t->x18 = 1.0f;
        u->x28 += g->dt;
        u->x2C += g->dt;
    }
}

/* Applies the script data sheet: surprised area, animal layout for type 8 and the motion speed ratio. */
static int func_000A9D40(SheetKiteWork *w)
{
    int th = isysGetThisSubThread();
    unsigned int *h = ((ScriptClass *)GetScriptClass(th))->sheet;
    int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    BaseSheet *base = (t != 0 && t != (char *)DldSysUndefSymbol) ? *(BaseSheet **)(t + 0x10) : 0;
    LayoutSheet *ls;
    MotionResource *res;

    if (base != 0) {
        ls = (LayoutSheet *)dldResolve(&base->h);
        w->x18 = base->x4;
        if (ls != 0) {
            res = (MotionResource *)dldResolve(&ls->h);
            AI_SetSurprisedArea(w->surprised, ls->x8);
            w->x7C0 = ls->x14;
            if (w->type == 8) {
                float b = ls->x10;
                float a = ls->xC;
                s128 v = w->pos;

                AI_SetAnimalLayout(w->layout, &v, a, b);
                b *= 0.5f;
                ((float *)&v)[1] += b * 0.5f;
                Kite_SetAnimalLayout(w->kite_layout, &v, a, b, w->param->x14);
            }
            if (res != 0) {
                MotionClass *cls = GetCharacterClass(th);
                float speed = cls->ctrl->speed;
                MotionState *m = &cls->motion;
                float frames = GetMotionResourceFrames(res->frames);
                float rate = m->rate;
                float k = w->param->xDC;
                float lim = k > 1.0f ? 1.0f : k;

                w->x31C = frames * rate / (res->fps * speed) * lim;
                return 1;
            }
        }
    }
    return 0;
}

/* Places the kite in its animal layout. */
static void func_000A9FA8(char *o)
{
    VecQ p;
    VecQ p2;
    float r;
    float h;
    AnimalType *ty;
    void *t = isysGetThisSubThread();
    SObjNode *n = getSObjNode(t);

    if (n != 0) {
        if (*(int *)o == 8) {
            h = n->f40;
            r = n->f30;
            p.q = n->pos;
            AI_SetAnimalLayout(o + 0x800, &p, r, h);
            h = h * 0.5f;
            p.f[1] += h * 0.5f;
        } else {
            r = n->f30;
            h = n->f40;
            p.q = n->pos;
        }
        Kite_SetAnimalLayout(o + 0x470, &p, r, h, *(float *)(*(char **)(o + 0x20) + 0x14));
        ((IS *)(o + 0x8))->i = n->s52;
        ((IS *)(o + 0x4))->i = n->s50;
        ty = SH_SmallAnimalTypeDEFAULT.types;
        if (ty != 0) {
            if (ty[n->type].f1C != 0) {
                ((IS *)(o + 0x288))->i = 0;
            }
            *(int *)(o + 0x7C4) = ty[n->type].layout;
        }
    } else {
        char *l = GetLayoutClass(t);

        if (*(int *)o != 8) {
            p2.q = **(s128 **)(l + 0x134);
            Kite_SetAnimalLayout(o + 0x470, &p2, 20.0f, 10.0f, *(float *)(*(char **)(o + 0x20) + 0x14));
        }
        *(int *)(o + 0x8) = 0;
        *(int *)(o + 0x4) = -1;
    }
}

static inline void clearInts(int *v)
{
    v[0] = 0;
    v[1] = 0;
}

static inline void initLayout(char *q, s128 *pos)
{
    F(q, 0x18) = 1.0f;
    I(q, 0x8) = 0;
    I(q, 0x4) = 0;
    I(q, 0x0) = 0;
    I(q, 0xC) = 0;
    I(q, 0x10) = 0;
    I(q, 0x14) = 0;
    I(q, 0x1C) = 0;
    I(q, 0x20) = 0;
    I(q, 0x24) = 0;
    I(q, 0x28) = 1;
    Q(q, 0x50) = *pos;
    clearQuat(q + 0x60);
    clearQuat(q + 0x70);
    clearQuat(q + 0x80);
    clearQuat(q + 0x90);
    AI_SetAnimalLayout(q + 0x30, pos, 420.0f, 40.0f);
}

/* Initialises the kite work: script object, optimisation, path points and events. */
static void func_000AA150(char *p)
{
    void *th;
    char *lay;
    char *w;
    char *q;
    int mode;
    int sel;
    s128 v;

    th = isysGetThisSubThread();
    lay = GetLayoutClass(th);
    while ((I(p, 0x24) = (int)SCRGetFirstObj(((char *)&gcGlobalVar) + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalOptimize(p + 0x14);
    I(p, 0x268) = -1;
    I(p, 0x270) = -1;
    I(p, 0x274) = 9;
    I(p, 0x284) = 0x15;
    I(p, 0x3C) = 0x23;
    I(p, 0x7B8) = -1;
    I(p, 0x26C) = 0;
    I(p, 0x278) = 0;
    I(p, 0x27C) = 0;
    I(p, 0x288) = 1;
    I(p, 0x38) = 0;
    I(p, 0x40) = 0;
    I(p, 0x44) = 0;
    I(p, 0x798) = 1;
    I(p, 0x7A4) = 0;
    I(p, 0x7A8) = 0;
    I(p, 0x7B0) = 0;
    I(p, 0x2F4) = 0;
    I(p, 0x2F8) = 0;
    I(p, 0x2FC) = 0;
    I(p, 0x300) = 0;
    I(p, 0x320) = 0;
    I(p, 0x308) = 0;
    I(p, 0x304) = 0;
    I(p, 0x28C) = 0;
    I(p, 0x290) = 0;
    I(p, 0x294) = 0;
    I(p, 0x298) = 0;
    I(p, 0x29C) = 0;
    I(p, 0x2A0) = 0;
    I(p, 0x7B4) = 0;
    clearQuat(p + 0x2B0);
    clearQuat(p + 0x2C0);
    clearQuat(p + 0x2D0);
    I(p, 0x7C0) = 0;
    F(p, 0x30C) = 1.0f;
    F(p, 0x310) = 1.0f;
    F(p, 0x314) = 1.0f;
    F(p, 0x318) = 1.0f;
    w = GetLayoutClass((void *)I(p, 0x24));
    Q(p, 0x350) = **(s128 **)(w + 0x13C);
    Q(p, 0x330) = **(s128 **)(w + 0x134);
    clearQuat(p + 0x340);
    I(p, 0x324) = 0;
    I(p, 0x360) = 0;
    Kite_InitKitePathPoint(p + 0x600);
    Kite_InitKitePathPoint(p + 0x640);
    Kite_InitKitePathPoint(p + 0x680);
    Kite_InitKitePathPoint(p + 0x620);
    Kite_InitKitePathPoint(p + 0x660);
    Kite_InitEventCheck(p + 0x6A0);
    I(p, 0x580) = 0;
    I(p, 0x794) = 1;
    F(p, 0x588) = 1.0f;
    I(p, 0x584) = 0;
    I(p, 0x764) = 0;
    I(p, 0x790) = 0;
    I(p, 0x760) = 0;
    I(p, 0x58C) = 0;
    mode = I(GetCharacterClass(isysGetThisSubThread()), 0x750);
    if (mode == ControlMode_KITE_DEFAULT)
        sel = 0x1C;
    else if (mode == ControlMode_KITE_TAKEOFF)
        sel = 0x1D;
    else if (mode == ControlMode_KITE_FLY)
        sel = 0x1E;
    else if (mode == ControlMode_KITE_SURFING)
        sel = 0x1F;
    else if (mode == ControlMode_KITE_LANDING)
        sel = 0x20;
    else if (mode == ControlMode_KITE_DEATH)
        sel = 0x21;
    else
        sel = 0x1C;
    I(p, 0x260) = sel;
    Q(p, 0x230) = ZUnitVector.q;
    Q(p, 0x2E0) = ZeroVector.q;
    Q(p, 0x5D0) = ZeroVector.q;
    Q(p, 0x5E0) = ZeroVector.q;
    I(p, 0x7C4) = 1;
    I(p, 0x7BC) = 0;
    I(GetCharacterClass(th), 0x1170) = 0;
    v = **(s128 **)(lay + 0x134);
    Q(p, 0x5F0) = v;
    Q(p, 0x5A0) = v;
    Q(p, 0x5B0) = v;
    Q(p, 0x590) = v;
    Q(p, 0x620) = v;
    Q(p, 0x660) = v;
    Q(p, 0x600) = v;
    Q(p, 0x680) = v;
    Q(p, 0x780) = v;
    GetCharacterClass(th)[0xA25] = 1;
    initLayout(p + 0x7D0, (s128 *)(p + 0x5F0));
    q = p + 0x890;
    clearInts((int *)(q + 0x00));
    clearInts((int *)(q + 0x08));
    clearInts((int *)(q + 0x10));
    clearInts((int *)(q + 0x18));
    clearInts((int *)(q + 0x20));
    clearInts((int *)(q + 0x28));
    clearInts((int *)(q + 0x30));
    clearInts((int *)(q + 0x60));
    clearInts((int *)(q + 0x68));
    clearInts((int *)(q + 0x70));
    I(q, 0x38) = 1;
    I(q, 0x40) = 0;
    I(q, 0x3C) = 1;
    I(q, 0x44) = 0;
    clearQuat(q + 0x50);
    I(p, 0x48) = (int)th;
}

/* Script entry: creates the kite work and starts its main loop. */
void nico_SmallKiteStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x943);
    char *c;
    char *w;
    char *path;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x910, 0x10);
    *(char **)(c + 0x1200) = w;
    path = w + 0x370;
    CharaCtrlResetCtrlStatus(th);
    *(char **)(w + 0x20) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    AI_InitAnimalWork(w, 1);
    func_000AA150(w);
    Kite_InitKitePathWork(path, th, *(float *)(*(char **)(w + 0x20) + 0xE8), *(float *)(*(char **)(w + 0x20) + 0xE4));
    Kite_SetAnimalID_KitePathWork(path, 1);
    ((void (*)(void *))func_000A9D40)(w);
    func_000A9FA8(w);
    SetScriptObjDeleteCallBackFunc(isysGetThisSubThread(), func_000AABE8, w);
    isysJumpSubThread(func_000A9A10, w);
}

/* Script entry for a special kite with its own event list. */
void nico_SmallKiteSpecialStart(void)
{
    int i = 0;
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x943);
    register char *c __asm__("$18");
    char *w;
    char *path;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x910, 0x10);
    *(char **)(c + 0x1200) = w;
    path = w + 0x370;
    c = path;
    CharaCtrlResetCtrlStatus(th);
    *(char **)(w + 0x20) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    AI_InitAnimalWork(w, 8);
    func_000AA150(w);
    Kite_InitKitePathWork(path, isysGetThisSubThread(), *(float *)(*(char **)(w + 0x20) + 0xE8), *(float *)(*(char **)(w + 0x20) + 0xE4));

    Kite_SetAnimalID_KitePathWork(path, 8);
    ((void (*)(void *))func_000A9D40)(w);
    *(int *)(w + 0x360) = 0;
    func_000A9FA8(w);
    for (i = 0; i < 10; i++)
        Kite_SetEventIDList(c, 7, i);
    SetScriptObjDeleteCallBackFunc(isysGetThisSubThread(), func_000AABE8, w);
    isysJumpSubThread(func_000A9A10, w);
}

/* Script entry for the kite of the attract demo. */
void nico_SmallKiteAdvertiseStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x943);
    char *c;
    char *w;
    char *path;
    void *p;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x910, 0x10);
    *(char **)(c + 0x1200) = w;
    path = w + 0x370;
    CharaCtrlResetCtrlStatus(th);
    *(char **)(w + 0x20) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    AI_InitAnimalWork(w, 6);
    func_000AA150(w);
    Kite_InitKiteAdvertisePathWork(path, th, *(float *)(*(char **)(w + 0x20) + 0xE8), *(float *)(*(char **)(w + 0x20) + 0xE4));
    Kite_SetAnimalID_KitePathWork(path, 6);
    ((void (*)(void *))func_000A9D40)(w);
    SetCharacterObjCollisionProcFlag(th, 0);
    p = iosMallocAlign(rootPtn, 0x3C60, 0x10);
    *(void **)(w + 0x360) = p;
    createUserPathWork_Viiffi(th, p, *(float *)(*(char **)(w + 0x20) + 0xE8), *(float *)(*(char **)(w + 0x20) + 0xE4), 3);
    setForceRouteAttrPathWork(*(void **)(w + 0x360), 1);
    setStabilizeYPathWork(*(void **)(w + 0x360), 1);
    setUserPathMode(*(void **)(w + 0x360), 1);
    setRouteColCheckPathWork(*(void **)(w + 0x360), 0);
    setSearchRouteMaxAngle(*(void **)(w + 0x360), 3.14159274f);
    setRouteMinAngle(*(void **)(w + 0x360), 0.34906587f);
    func_000A9FA8(w);
    SetScriptObjDeleteCallBackFunc(isysGetThisSubThread(), func_000AABE8, w);
    isysJumpSubThread(func_000A9A10, w);
}

/* Spawns a small animal on the ground geometry with a random yaw. */
void *KiteGroundInitFunc(s128 *pos, float *rot, void *layout, GroundParam *p, int flag)
{
    GeomArg arg;
    AnimalType *types;
    float scale;
    void *g;

    memset_Viii(&arg, 0, sizeof(arg));
    arg.b = -1.0f;
    types = SH_SmallAnimalTypeDEFAULT.types;
    if (types == 0)
        return 0;
    if (p == 0)
        return 0;
    if ((unsigned short)(p->flags & 1) && !flag)
        scale = 0.0f;
    else
        scale = types[p->type].radius;
    g = AI_GetGeometryPointerOfLayout(layout, p, &arg, scale * types[p->type].scale, scale, p->height);
    if (g == 0)
        return 0;
    *pos = ZeroPoint;
    SetQuaternionByAxisRotateVWithNoRegularize(rot, iosGetRandom() * 3.1415926f * 2.0f * 32768.0f / 3.1415926f, &YUnitVector);
    return g;
}

/* Spawns a small animal in the air around pos. */
int KiteInitFunc(float *pos, void *a1, void *a2, SpawnParam *p, int force)
{
    AnimalType *types = SH_SmallAnimalTypeDEFAULT.types;
    float ofs[4];
    float rmin, rmax, s;
    int ret = 0;

    if (types == 0)
        return ret;
    if (p == 0)
        return ret;
    if ((p->flags & 1) && !force) {
        rmax = 0.0f;
        rmin = rmax;
    } else {
        float r = types[p->type].radius;
        float a = p->minRadius;
        float b = p->maxRadius;

        rmin = r < a ? r : a;
        rmax = r < b ? r : b;
    }
    s = types[p->type].scale;
    AI_GetRandomCylinderOfs(ofs, rmin * s, rmin, rmax * s, rmax);
    vecAddXYZ(pos, pos, ofs);
    return ret;
}

/* Delete callback: frees the kite work. */
static void func_000AABE8(void *obj, char *work)
{
    if (work != 0 && *(void **)(work + 0x360) != 0) {
        iosFree(*(void **)(work + 0x360));
    }
}

/* Builds an orientation from a yaw and two tilt angles, for the special kite. */
static int func_000AAC20(char *w, float a, float c, float b)
{
    float q0[4] __attribute__((aligned(16)));
    float q1[4] __attribute__((aligned(16)));
    float q2[4] __attribute__((aligned(16)));
    float q3[4] __attribute__((aligned(16)));
    float q4[4] __attribute__((aligned(16)));
    float r, y;
    char *lay = GetLayoutClass((int)isysGetThisSubThread());

    if (a < 0.0f ? a < -4.0f : a > 4.0f)
        a = a < 0.0f ? -4.0f : 4.0f;
    r = -a * 0.78539813f * b;
    if (r > 1.0995573f)
        r = 1.0995573f;
    else if (r < -1.0995573f)
        r = -1.0995573f;
    y = a * *(float *)(*(char **)(w + 0x34) + 0x10) * *(float *)(((char *)&gcGlobalVar) + 0x190);
    if (y < 0.0f ? y < -170.0f : y > 170.0f)
        y = y < 0.0f ? -170.0f : 170.0f;
    SetQuaternionByAxisRotateVWithNoRegularize(q0, (short)(int)(y * 32768.0f / 180.0f), &YUnitVector);
    SetQuaternionByAxisRotateVWithNoRegularize(q1, (short)(int)(r * 32768.0f / 3.1415926f), &ZUnitVector);
    quatMul(q2, q0, w + 0x2A0);
    AI_GetYRotQuaternion(q3, q2);
    if (c != 0.0f) {
        SetQuaternionByAxisRotateVWithNoRegularize(q4, (short)(int)(c * 32768.0f / 3.1415926f), &XUnitVector);
        quatMul(q2, q4, q1);
    } else {
        *(s128 *)q2 = *(s128 *)q1;
    }
    quatMul(q2, q3, q2);
    *(s128 *)(w + 0x2A0) = *(s128 *)q2;
    **(s128 **)(lay + 0x13C) = *(s128 *)(w + 0x2A0);
    return 1;
}

static inline int isDead(char *o)
{
    if (I(o, 0x30) == 0)
        return 0;
    if (I(GetCharacterClass(P(o, 0x24)), 0x750) == ControlMode_MINOTOUR_DEATH) {
        F(o, 0x290) += F(((char *)&gcGlobalVar), 0x190);
        return 1;
    }
    return 0;
}

static inline int isBelowRange(char *o)
{
    char *range = P(o, 0x34);
    char *target = P(o, 0x220);

    if (F(target, 0x48) - F(range, 0) < -F(range, 4))
        return 1;
    return 0;
}

static inline int isAboveRange(char *o)
{
    char *range = P(o, 0x34);
    char *target = P(o, 0x220);

    if (F(range, 4) < F(target, 0x48) - F(range, 0))
        return 1;
    return 0;
}

static inline int isTargetLow(char *o)
{
    if (F(P(o, 0x220), 0x44) < 10.0f)
        return 1;
    return 0;
}

/* Picks the next AI state (+0x264) from the current one (+0x258): target range, expired timer or a dying
 * boss. */
static void func_000AAF70(char *o)
{
    isysGetThisSubThread();
    switch (I(o, 0x258)) {
    case 0:
        if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 1;
        break;
    case 1:
        I(o, 0x264) = 2;
        break;
    case 2:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (isAboveRange(o))
            I(o, 0x264) = 4;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 3;
        break;
    case 3:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (isAboveRange(o))
            I(o, 0x264) = 4;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 2;
        break;
    case 4:
        if (isDead(o))
            I(o, 0x264) = 5;
        else if (isBelowRange(o))
            I(o, 0x264) = 2;
        else if (F(o, 0x280) > F(o, 0x270))
            I(o, 0x264) = 2;
        break;
    case 5:
        if (isTargetLow(o))
            I(o, 0x264) = 6;
        break;
    case 6:
        break;
    default:
        I(o, 0x264) = 2;
        break;
    }
}

/* Chooses the motion of the current AI state. */
static void func_000AB220(MotionWork *w)
{
    isysGetThisSubThread();
    w->ready = 0;
    switch (w->mode) {
    case 0:
        if (w->state == 13) {
            w->kind = 0;
            w->ready = 1;
        }
        break;
    case 1:
        if (w->state == 14) {
            w->kind = 1;
            w->ready = 1;
        }
        break;
    case 2:
        if (w->state == 15) {
            w->kind = 2;
            w->ready = 1;
        }
        break;
    case 3:
        if (w->state == 16) {
            w->kind = 3;
            w->ready = 1;
        }
        break;
    case 4:
        if (w->state == 16) {
            w->kind = 4;
            w->ready = 1;
        }
        break;
    case 5:
        if (w->state == 15) {
            w->kind = 5;
            w->ready = 1;
        }
        break;
    case 6:
        if (w->state == 15) {
            w->kind = 6;
            w->ready = 1;
        }
        break;
    }
}

/* Sets up the timers and flags of the state being entered. */
static void func_000AB330(EnterWork *w)
{
    float r;

    isysGetThisSubThread();
    if (w->prevKind == w->kind)
        return;
    w->x280 = 0;
    w->x278 = 0;
    w->x27C = 0;
    w->x288 = 0;
    w->x28C = 0;
    w->x2DC = 0;
    w->x2E0 = 0;
    switch (w->kind) {
    case 0:
        w->timer = iosGetRandom() * 5.0f;
        break;
    case 1:
    case 5:
        break;
    case 2:
        w->timer = iosGetRandom() * 10.0f;
        w->x31C = 0;
        break;
    case 3:
        w->timer = iosGetRandom() * 2.0f;
        break;
    case 4:
        w->timer = iosGetRandom() * 2.0f + 2.0f;
        break;
    case 6:
        r = iosGetRandom();
        if (r < 0.3f)
            w->x320 = 0;
        else if (r < 0.6f)
            w->x320 = 1;
        else
            w->x320 = 2;
        break;
    default:
        w->timer = 0.0f;
        break;
    }
}

static inline void scaleXZ(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf6\n"
                         "vmulx.xz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "f"(s) : "$8", "memory");
}

static inline float lerpf(float x, float x0, float x1, float y0, float y1)
{
    return (x - x0) * (y1 - y0) / (x1 - x0) + y0;
}

/* Steering offset from the height above the target, faded out below it. */
static void func_000AB478(char *w)
{
    Vec4 v;
    float t, f;
    register float d __asm__("$f6");
    register float cury __asm__("$f1");
    SteerParam *p;

    if (*(int *)(w + 0x2C) != 0) {
        *(s128 *)(w + 0x300) = ZeroVector.q;
        return;
    }
    p = *(SteerParam **)(w + 0x34);
    if (p->x8 < (cury = *(float *)(w + 0x1A4))) {
        float mid, cur, lo, hi, num, den;
        d = cury - p->x8;
        if (d > 5.0f) d = 5.0f;
        mid = (p->x1C - p->x20) * (p->x2C - p->x28) / (p->x24 - p->x20) + p->x28;
        cur = *(float *)(w + 0x2CC);
        t = cur <= mid ? lerpf(cur, p->x28, mid, p->x40, p->x44) : lerpf(cur, mid, p->x2C, p->x44, p->x48);
        /* keeps gcse from moving the KiteParam loads across the clamps */
        __asm__ volatile("" ::: "memory");
        if (t < p->x40) t = p->x40;
        if (p->x48 < t) t = p->x48;
        *(float *)(w + 0x2D8) = t;
        scaleXZ((float *)(w + 0x300), (float *)(w + 0x190), d);
        scaleXZ((float *)(w + 0x300), (float *)(w + 0x300), *(float *)(w + 0x2D8));
        f = (1.0f - (*(float *)(w + 0x1B0) + 1.0f) * 0.25f) * d * 3.0f * *(float *)(w + 0x2D8);
        quatRotateMem(&v, *(float **)(GetLayoutClass(*(int *)(w + 0x28)) + 0x13C), &ZUnitVector);
        v.f[1] = 0.0f;
        normalizeXYZ(v.f, v.f);
        quatRotateMem(&v, (float *)(w + 0x2B0), &v);
        __asm__ volatile("");
        t = 1.0f - (v.f[2] + (cur = 1.0f)) * 0.5f; /* 1.0f through cur (permuter find) */
        if (v.f[0] > 0.0f) t = -t;
        *(float *)(w + 0x2C0) = t * f;
    } else {
        AI_UpdateVelocity((float *)(w + 0x2C0), 0.0f, 0.5f);
        AI_UpdateVelocity((float *)(w + 0x300), 0.0f, 0.5f);
        AI_UpdateVelocity((float *)(w + 0x304), 0.0f, 0.5f);
        AI_UpdateVelocity((float *)(w + 0x308), 0.0f, 0.5f);
    }
}

/* Updates the wander speed fields: velocity, remapped ratios, motion velocity and the turn sign. */
static void func_000AB7C8(char *o, char *a3)
{
    Vec4 vel;
    char *cc;
    float *p;
    float f;
    int t;
    float *nv;

    cc = GetCharacterClass(isysGetThisSubThread());
    if (*(int *)(o + 0x2C) != 0) {
        *(float *)(o + 0x28C) = 0.0f;
        *(float *)(o + 0x27C) = 0.0f;
        *(float *)(o + 0x2C4) = PP[0x1C / 4];
    } else {
            AI_GetRandomVelocity((float *)(o + 0x2C8), o + 0x27C, o + 0x28C, PP[0x20 / 4], PP[0x24 / 4], 1.0f, PP[0x14 / 4]);
        AI_UpdateVelocity_Viff((float *)(o + 0x2C4), *(float *)(o + 0x2C8), PP[0x4C / 4]);
    }
    nv = (float *)(o + 0x2F8);
    *(float *)(o + 0x2D0) = (*(float *)(o + 0x2C8) - PP[0x20 / 4]) * (PP[0x2C / 4] - PP[0x28 / 4]) / (PP[0x24 / 4] - PP[0x20 / 4]) + PP[0x28 / 4];
    AI_GetMotionBasicVelocity(&vel, cc + 0x9E0, *(float *)(o + 0x2C4));
    (*(Vec4 *)(o + 0x330)).q = vel.q;
    *(float *)(o + 0x340) = PP[0xC / 4] * *(float *)(o + 0x2D0);
    AI_UpdateVelocity_Viff((float *)(o + 0x2E0), PP[0x54 / 4], PP[0x50 / 4]);
    AI_UpdateVelocity_Viff(nv, *(float *)(o + 0x340), *(float *)(o + 0x2E0));
    {
        register float *q __asm__("$3") = PP;
        float n = *(float *)(o + 0x2F8);
        float dd = q[0xC / 4];
        *(int *)(o + 0x2F0) = 0;
        __asm__ __volatile__("" ::: "memory");
        *(float *)(o + 0x2CC) = n / dd;
    }
    {
        register float k __asm__("$f3") = 1.0f;
        f = k - (*(float *)(a3 + 0x50) + k) * 0.5f;
    }
    if (*(float *)(o + 0x2F0) < *(float *)(a3 + 0x10))
        f = -f;
    *(float *)(o + 0x314) = f;
    AI_UpdateVelocity_Viff((float *)(o + 0x2DC), 0.5f, 0.5f);
    AI_UpdateVelocity_Viff((float *)(o + 0x2F4), 1.5f, *(float *)(o + 0x2DC));
    {
        register float *q __asm__("$3") = PP;
        t = *(float *)(a3 + 0x48) - q[0] < -q[1];
    }
    if (t) {
        *(float *)(o + 0x31C) = 0.0f;
        *(float *)(o + 0x274) = 3.0f;
        AI_UpdateVelocity_Viff((float *)(o + 0x318), *(float *)(o + 0x31C), 0.1f);
    } else {
        p = (float *)(o + 0x31C);
        AI_GetRandomVelocity(p, o + 0x274, o + 0x284, -1.0f, 1.0f, 0.2f, 3.0f);
        if (0.0f < *p)
            *p = 0.0f;
        AI_UpdateVelocity_Viff((float *)(o + 0x318), *p, 0.1f);
    }
}

/* Run update with the first turn parameters. The roll is cleared as an int and reread as a float. */
static void func_000ABA50(Runner *r, RunInput *in)
{
    char *ch = GetCharacterClass(isysGetThisSubThread());
    Vec4 vel;
    RunParam *p;
    float s;

    r->blendTarget = 1.0f;
    AI_UpdateVelocity(&r->blend, 1.0f, r->param->accel);
    AI_GetMotionBasicVelocity(&vel, ch + 0x9E0, r->blend);
    if (r->interp != 0) {
        p = r->param;
        r->yScale = (p->x - p->x0) * (p->y1 - p->y0) / (p->x1 - p->x0) + p->y0;
    } else {
        p = r->param;
        r->yScale = p->yFixed;
    }
    r->flag27C = 0.0f;
    r->flag28C = 0.0f;
    r->vel.q = vel.q;
    r->maxSpeed = p->speedScale * r->yScale;
    AI_UpdateVelocity(&r->turn, p->turnAccel, p->turnMax);
    AI_UpdateVelocity(&r->speed, r->maxSpeed, r->turn);
    p = r->param;
    r->ratio = r->speed / p->speedScale;
    r->flag31C = 0.0f;
    r->flag274 = 0.0f;
    AI_UpdateVelocity(&r->lean, 0.5f, 0.5f);
    AI_UpdateVelocity(&r->leanVel, -0.1f, r->lean);
    r->roll.i = 0;
    {
        register float t __asm__("$f1") = r->roll.f;
        s = 1.0f - (in->dot + 1.0f) * 0.5f;
        r->side = (t < in->dir ? -s : s) * 0.8f;
        AI_UpdateVelocity(&r->sideVel, t, 0.1f);
    }
}

/* Run update with the second turn parameters. */
static void func_000ABC40(Runner2 *r, RunInput *in)
{
    char *ch = GetCharacterClass(isysGetThisSubThread());
    Vec4 vel;
    RunParam *p;
    float s;

    r->blendTarget = 1.0f;
    AI_UpdateVelocity(&r->blend, 1.0f, r->param->accel);
    AI_GetMotionBasicVelocity(&vel, ch + 0x9E0, r->blend);
    if (r->interp != 0) {
        p = r->param;
        r->yScale = (p->x - p->x0) * (p->y1 - p->y0) / (p->x1 - p->x0) + p->y0;
    } else {
        p = r->param;
        r->yScale = p->yFixed2;
    }
    r->flag27C = 0.0f;
    r->flag28C = 0.0f;
    r->vel.q = vel.q;
    r->maxSpeed = p->speedScale * r->yScale;
    AI_UpdateVelocity(&r->turn, p->turnAccel2, p->turnMax2);
    AI_UpdateVelocity(&r->speed, r->maxSpeed, 0.5f);
    p = r->param;
    r->ratio = r->speed / p->speedScale;
    r->flag31C = 0.0f;
    r->flag274 = 0.0f;
    AI_UpdateVelocity(&r->lean, 0.5f, 0.5f);
    AI_UpdateVelocity(&r->leanVel, 0.0f, r->lean);
    r->roll = 0.0f;
    s = 1.0f - (in->dot + 1.0f) * 0.5f;
    r->side = (r->roll < in->dir ? -s : s) * 0.8f;
    AI_UpdateVelocity(&r->sideVel, -0.3f, 0.1f);
}

/* Finds the player or a group member and aims at it. */
static void func_000ABE28(AimWork *w)
{
    void *obj = 0;
    void *self = isysGetThisSubThread();
    AimLayout *myLayout = GetLayoutClass(w->obj);
    AimLayout *selfLayout = GetLayoutClass(self);
    void **it;
    int ctl;
    int mode;
    Vec4 tmp;

    w->found = 0;
    w->self = 1;
    for (it = isysGroupForFirst(((char *)&gcGlobalVar) + 0x2BC, 0); it != 0; it = isysGroupForNext(it, 0)) {
        int *p;
        obj = *it;
        p = *(int **)(GetScriptCharacterClass(obj) + 0x1200);
        if (p != 0 && *p == 0) {
            w->found = obj;
            break;
        }
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    if (w->found != 0 && w->found != self)
        w->self = 0;

    w->first = SCRGetFirstObj(((char *)&gcGlobalVar) + 0x2B8);
    if (w->first != 0)
        w->hasFirst = 1;
    else
        w->hasFirst = 0;

    ctl = *(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750);
    if (ctl == ControlMode_KITE_DEFAULT)
        mode = 0xD;
    else if (ctl == ControlMode_KITE_TAKEOFF)
        mode = 0xE;
    else if (ctl == ControlMode_KITE_FLY)
        mode = 0xF;
    else if (ctl == ControlMode_KITE_SURFING)
        mode = 0x10;
    else if (ctl == ControlMode_KITE_LANDING)
        mode = 0x11;
    else if (ctl == ControlMode_MINOTOUR_KITE_SURFING)
        mode = 0x10;
    else if (ctl == ControlMode_MINOTOUR_KITE_FLY)
        mode = 0xF;
    else
        mode = 0xD;
    w->mode = mode;

    quatRotateBothPinned(&w->dir, &w->quat, &ZUnitVector);
    w->flat.q = w->dir.q;
    ((int *)&w->flat)[1] = 0;
    normalizeXYZ(&w->flat, &w->flat);
    conjugate(&w->iquat, &w->quat);

    AI_GetSmallAnimalAIParam(w->p40, myLayout->pos, selfLayout->pos, &w->iquat, &w->dir, &w->flat);
    if (w->hasFirst == 0) {
        w->cur = w->p40;
    } else {
        AI_GetSmallAnimalAIParam(w->p100, ((AimLayout *)GetLayoutClass(w->first))->pos, selfLayout->pos, &w->iquat, &w->dir, &w->flat);
        w->cur = w->p100;
        if (w->kind == 5) {
            AI_GetSmallAnimalAIParam(w->p1C0, &w->tgt->base, selfLayout->pos, &w->iquat, &w->dir, &w->flat);
            w->cur = w->p1C0;
        } else if (w->kind == 6) {
            if (w->sel == 0)
                tmp.q = w->tgt->a.q;
            else if (w->sel == 1)
                tmp.q = w->tgt->b.q;
            else
                tmp.q = w->tgt->c.q;
            AI_GetSmallAnimalAIParam(w->p1C0, &tmp, selfLayout->pos, &w->iquat, &w->dir, &w->flat);
            w->cur = w->p1C0;
        }
    }
    if (w->self == 0)
        AI_GetSmallAnimalAIParam(w->p160, ((AimLayout *)GetLayoutClass(w->found))->pos, selfLayout->pos, &w->iquat, &w->dir, &w->flat);
}

/* Starts the take-off motion at the speed that moves it in one frame. */
static inline void takeOff(char *w)
{
    char *character = GetCharacterClass(isysGetThisSubThread());
    float dt = gcGlobalVar.dt;
    Vec4 step;

    dt = dt == 0.0f ? 0.03f : dt;
    vscale4(&step, character + 0x9E0, 1.0f / dt);
    Q(w, 0x2F0) = step.q;
    Q(w, 0x300) = ZeroVector.q;
    I(w, 0x26C) = 9;
    F(w, 0x2C4) = 1.0f;
    AI_UpdateVelocity(w + 0x310, 0.0f, 1.0f);
}

/* Skips the detailed motion for kites that are off screen or small on it. */
static inline void updateView(char *w)
{
    int me = isysGetThisSubThread();
    char *character = GetCharacterClass(me);
    char *layout = GetLayoutClass(me);
    Vec4 screen;

    I(w, 0x14) = AI_CheckViewInCameraClipVolume(&screen, P(layout, 0x134));
    if (I(w, 0x14) && !(GetScreenRadius(iosgluGetCameraContext(), P(layout, 0x134), 1.0f) < 30.0f))
        character[0x53A] = 0;
    else
        character[0x53A] = 1;
    character[0x53B] = 1;
}

static inline float remap(float x, float from0, float to0, float to1, float from1)
{
    float y = (x - from0) * (to1 - to0) / (from1 - from0) + to0;

    if (y < to0)
        y = to0;
    if (to1 < y)
        y = to1;
    return y;
}

/* Moves the kite by its velocity and drift, limited sideways and forwards, plus the motion's own step. */
static inline void applyMove(char *w, int me, void *velocity, void *drift)
{
    Vec4 v;
    Vec4 step;
    Vec4 walk;
    float x;
    char *motion;
    char *layout;

    ((void (*)(char *, float, float, float))func_000AAC20)(w, (F(w, 0x310) + F(w, 0x2C0)) * F(w, 0x2D4), F(w, 0x318), 2.0f);
    motion = GetCharacterClass(me) + 0x9E0;
    layout = GetLayoutClass(isysGetThisSubThread());
    rotateTo(&v, drift, w + 0x2B0);
    vadd3(&step, velocity, &v);
    if (step.f[0] < 0.0f ? step.f[0] < -1.0f : step.f[0] > 1.0f)
        step.f[0] = step.f[0] < 0.0f ? -1.0f : 1.0f;
    x = step.f[2];
    if (x < 0.0f) {
        x = 0.0f;
        step.f[2] = x;
    }
    if (x > 12.0f)
        step.f[2] = 12.0f;
    rotateTo(&step, &step, w + 0x2A0);
    rotateTo(&walk, motion, w + 0x2A0);
    vscale4(&step, &step, gcGlobalVar.dt);
    vadd3(&step, &step, &walk);
    vadd3(P(layout, 0x134), P(layout, 0x134), &step);
}

/* Main loop of the special kite. */
static void func_000AC1C0(char *w)
{
    int me = isysGetThisSubThread();

    for (;;) {
        while (1.0f <= gcGlobalVar.dt)
            scrRunM(1);
        {
            int th = isysGetThisSubThread();

            CharaCtrlResetAllScriptCtrlStatus(th);
            SCRCharaTurnDirectInput(th, 0.0f);
        }
        func_000ABE28(w);
        func_000AAF70(w);
        func_000AB220(w);
        ((void (*)(char *, int))func_000AB330)(w, 0);
        switch (I(w, 0x25C)) {
        case 0:
            if (I(w, 0x264) == 1)
                I(w, 0x26C) = 8;
            break;
        case 1:
            takeOff(w);
            break;
        case 2:
            func_000AB7C8(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            ((void (*)(char *, void *))func_000AB478)(w, w + 0x160);
            if (I(w, 0x264) == 3)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 4)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 10;
            break;
        case 3:
            func_000ABA50(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            ((void (*)(char *, void *))func_000AB478)(w, w + 0x160);
            if (I(w, 0x264) == 2)
                I(w, 0x26C) = 10;
            else if (I(w, 0x264) == 4)
                I(w, 0x26C) = 11;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 11;
            break;
        case 4:
            func_000ABC40(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            ((void (*)(char *, void *))func_000AB478)(w, w + 0x160);
            if (I(w, 0x264) == 2)
                I(w, 0x26C) = 10;
            else if (I(w, 0x264) == 5)
                I(w, 0x26C) = 10;
            else
                I(w, 0x26C) = 11;
            break;
        case 5:
        case 6:
            func_000AB7C8(w, P(w, 0x220));
            AI_UpdateVelocity(w + 0x310, F(w, 0x314), 0.5f);
            I(w, 0x26C) = 10;
            break;
        default:
            I(w, 0x26C) = 10;
            break;
        }
        switch (I(w, 0x26C)) {
        case 7:
            break;
        case 8:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRJump->status);
            break;
        case 9:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRFlapWing->status);
            break;
        case 10:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRFly->status);
            break;
        case 11:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRGlide->status);
            break;
        case 12:
            CharaCtrlSetScriptCtrlStatus(me, ScriptCtrlDef_SCRStop->status);
            break;
        }
        {
            updateView(w);
        }
        {
            float rate = F(w, 0x2C4);

            if (rate < 0.1f)
                rate = 0.1f;
            SCRSetCharaMotionPlaySpeedRatioDirect(me, rate);
        }
        {
            float value = F(w, 0x2CC);
            char *edit = P(w, 0x34);

            F(w, 0x2D4) = remap(value, F(edit, 0x28), F(edit, 0x38), F(edit, 0x3C), F(edit, 0x2C));
        }
        applyMove(w, me, w + 0x2F0, w + 0x300);
        I(w, 0x258) = I(w, 0x25C);
        I(w, 0x260) = I(w, 0x264);
        I(w, 0x254) = I(w, 0x250);
        F(w, 0x280) += gcGlobalVar.dt;
        F(w, 0x284) += gcGlobalVar.dt;
        F(w, 0x288) += gcGlobalVar.dt;
        F(w, 0x28C) += gcGlobalVar.dt;
        isysGetThisSubThread();
        scrRunM(1);
    }
}

/* Script entry for the kite that follows a minotaur. */
void nico_SmallKiteMinoStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x383);
    char *c;
    char *w;
    int mode;
    int id;

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x350, 0x10);
    *(char **)(c + 0x1200) = w;
    *(char **)(w + 0x34) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    CharaCtrlResetCtrlStatus(th);
    while ((*(void **)(w + 0x20) = SCRGetFirstObj(((char *)&gcGlobalVar) + 0x2B0)) == 0)
        scrRun();
    AI_InitAnimalWork(w, 0);
    mode = *(int *)(GetCharacterClass(isysGetThisSubThread()) + 0x750);
    if (mode == ControlMode_KITE_DEFAULT)
        id = 0xD;
    else if (mode == ControlMode_KITE_TAKEOFF)
        id = 0xE;
    else if (mode == ControlMode_KITE_FLY)
        id = 0xF;
    else if (mode == ControlMode_KITE_SURFING)
        id = 0x10;
    else if (mode == ControlMode_KITE_LANDING)
        id = 0x11;
    else if (mode == ControlMode_MINOTOUR_KITE_SURFING)
        id = 0x10;
    else
        id = mode == ControlMode_MINOTOUR_KITE_FLY ? 0xF : 0xD;
    *(int *)(w + 0x250) = id;
    *(int *)(w + 0x258) = 2;
    if (id == 0xF) {
        *(int *)(w + 0x25C) = 2;
        *(int *)(w + 0x260) = 2;
        *(int *)(w + 0x264) = 2;
    } else if (id == 0x10) {
        *(int *)(w + 0x25C) = 3;
        *(int *)(w + 0x258) = 3;
        *(int *)(w + 0x260) = 3;
        *(int *)(w + 0x264) = 3;
    } else {
        *(int *)(w + 0x25C) = 2;
        *(int *)(w + 0x258) = 2;
        *(int *)(w + 0x260) = 2;
        *(int *)(w + 0x264) = 2;
    }
    *(volatile int *)(w + 0x26C) = 10;
    *(volatile float *)(w + 0x270) = 10.0f;
    *(volatile float *)(w + 0x2D8) = 1.0f;
    *(char * volatile *)(w + 0x220) = w + 0x40;
    *(volatile int *)(w + 0x2DC) = 0;
    *(volatile int *)(w + 0x2E0) = 0;
    *(volatile int *)(w + 0x2C0) = 0;
    *(volatile int *)(w + 0x310) = 0;
    *(volatile int *)(w + 0x314) = 0;
    *(volatile int *)(w + 0x318) = 0;
    *(volatile int *)(w + 0x31C) = 0;
    *(volatile float *)(w + 0x2C4) = 1.0f;
    *(volatile float *)(w + 0x2C8) = 1.0f;
    *(volatile float *)(w + 0x2CC) = 1.0f;
    *(volatile float *)(w + 0x2D0) = 1.0f;
    *(volatile float *)(w + 0x2D4) = 1.0f;
    *(volatile int *)(w + 0x280) = 0;
    *(volatile int *)(w + 0x284) = 0;
    *(volatile int *)(w + 0x288) = 0;
    *(volatile int *)(w + 0x28C) = 0;
    *(volatile int *)(w + 0x290) = 0;
    *(volatile int *)(w + 0x274) = 0;
    *(volatile int *)(w + 0x278) = 0;
    *(volatile int *)(w + 0x27C) = 0;
    *(volatile int *)(w + 0x320) = 0;
    ((Vec4 *)(w + 0x230))->q = ZUnitVector.q;
    ((Vec4 *)(w + 0x300))->q = ZeroVector.q;
    ((Vec4 *)(w + 0x2F0))->q = ZeroVector.q;
    *(volatile float *)(w + 0x2F8) = *(float *)(*(char **)(w + 0x34) + 0xC);
    ((Vec4 *)(w + 0x2A0))->q = IdentityQuaternion.q;
    isysJumpSubThread(func_000AC1C0, w);
}
