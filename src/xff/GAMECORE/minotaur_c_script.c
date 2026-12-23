#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* Script functions for Minotaur C (the parthenon boss): its temporary attack target on the
 * corridor walls, the bridge ray checks, the attack count and add/corridor flags, and the
 * weapon drop. Followed by the type-1 missile (the BUDDHA/TTS/PSD/YAMORI shots): its setup,
 * start, launch and flight threads and their collision filters. */

#include "port.h"
#include "game_object.h"
#include "camera_class.h"
#include "dld.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0_ext.h"
#include "gamecore/minotaur_c_script.h"

extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int getNearPointPosUserPathWork(void *, void *, void *, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, void *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
extern EE_LONG GetGeometryPointerCharColAttr(void *);
extern GameObject *GameObject_PARTHENON_BRIDGE_1;
extern GameObject *GameObject_PARTHENON_BRIDGE_2;
extern ObjCharacter *GetCharacterClass(void *);
extern void RequestCharacterMotionShiftFunc(void *, void *);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern int _gameFlagChk(int);
extern void _gameFlagSet(int);
extern int SCRGetFirstObj(void *);
extern void *GetScriptAnimationObjChildObjWithName(void *, const char *);
extern void ChangeCollisionResourceAttribute(void *, int, int, int, int, int, int);
#ifdef TARGET_PC
#define ChangeCollisionResourceAttribute(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, long long, long long, long long, long long, long long, long long))ChangeCollisionResourceAttribute)(a0, a1, a2, a3, a4, a5, a6)
#endif
extern CameraContext *iosgluGetCameraContext(void);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void glLoadMatrixf(float *);
extern void glEnable(int);
extern void glBegin(int);
extern void glEnd(void);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glVertex3f(float, float, float);
extern int ZeroPoint[];
extern int IdentityQuaternion[];
extern int RotX90Quaternion[];
extern int YUnitVector[];
extern int D_0017AD34;
extern int D_0017AD38;
extern int DamageDef_BUDDHA_EXPLODE_IMPACT;
extern int ScriptAnimationObjDef_BUDDHA_EXPLODE_NO_DAMAGE;
extern int ScriptAnimationObjDef_BUDDHA_SHOOT;
extern int ScriptAnimationObjDef_PSD_PLS_HIT;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_GROUND;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_PILLAR;
extern int ScriptAnimationObjDef_PSD_PLS_HIT_WATER;
extern int ScriptAnimationObjDef_PSD_PLS_SHOOT;
extern int ScriptAnimationObjDef_TTS_PLS_HIT;
extern int ScriptAnimationObjDef_TTS_PLS_HIT_GROUND;
extern int ScriptAnimationObjDef_TTS_PLS_HIT_WATER;
extern int ScriptAnimationObjDef_TTS_PLS_SHOOT;
extern int ScriptAnimationObjDef_YAMORI_B_BREATH_BALL;
extern int ScriptAnimationObjDef_YAMORI_B_BREATH_HIT;
extern void *isysGetThisSubThread(void);
extern void isysJumpSubThread(void *, void *);
extern int _SCRSetupLWS(int, void *, void *, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void UpdateLayoutClassPastGeometry(char *);
extern void UpdateLayoutClassGeometry(char *);
extern int nico_returnPlayerRidingFlag(int);
extern int GetGeometryPointerObject(void *);
extern void isysRequestDeleteObj(int);
extern void ConvertGeometryPointerZNormalMode(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void DivQuaternion(void *, void *, void *);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern int getPlayerLastAttrStatus(void);
extern int SCRGetCollisionCallBack(void *, void *, void *, void *, int (*)(), int);
extern char *GetScriptAnimationGlobalBaseInfo(int);
extern void SendDamageLetter(int, int, int, void *);
extern void SCRSetLWSGeometry(int, int, void *, void *);
extern void scrRunM(int);
extern char rootPtn[];
extern int ScriptLayoutObjDef_MISSILE_TYPE1;
extern void *initScriptLayoutObj(void *, int, MParam *, int, int, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern int arrowFilter(void *surface);
extern int iosCreatePartition(void *, int);
extern ScriptLayout *GetScriptLayoutClass(void *);
extern void SetScriptLayoutObjLetterProcMode(void *, int);
extern char *_SCRMallocAlign(int, int, int);

static int minotaurCAttrColJudge(void *, EE_LONG *);
static void minotaurCDropWeaponShiftCallBack(void *);
static void minotaurCWeaponFlagShiftCallBack(void);
static void minotaurCAddFlagSetShiftCallBack(void);
static void minotaurCAddFlagClearShiftCallBack(void);
static void minotaurCWeaponCameraFlagShiftCallBack(void *);
static int missileObjJudge(int);
static int missileSightColJudge(void *);
static int missileHitColJudge(void *);
static void missileEndWait(void);

#define GC ((char *)&gcGlobalVar)
#define V(p, o) (*(char **)((char *)(p) + (o)))

static inline float distXZ2(void *a, void *b)
{
    float d;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_X | VU0_Z, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(d, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
#endif
    return d;
}

void SCRFuncMinoCSetTemporaryTarget(void *obj, int u1, int u2, long long ex, long long ey, float a, float b, float c)
{
    char buf[0x50];
    Pair held;
    char pt[0x10] __attribute__((aligned(16)));
    struct { Vec4s v80; Vec4s nrm; Vec4s vA0; Vec4s vB0; } L;
    MinotaurCWork *work;
    char *attain;
    SCRDataCtrlWork *ctrl;
    char *grp;
    float scale;

    work = (MinotaurCWork *)GetSCRCharaAIWorkPtr(obj);
    ctrl = getSCRDataCtrlWork(obj);
    attain = (char *)&work->script;
    *(s128 *)&L.v80 = *(s128 *)ctrl->playerLayout->worldPos;
    held.x = ex;
    held.y = ey;
    getNearPointPosUserPathWork(attain, pt, &L.v80, 1, -1);
    grp = GC + 0x238;
    if (ClipCollisionDirectCallBack(buf, pt, &L.v80, grp, 0, 0, 0, minotaurCAttrColJudge, &held) == 0)
        goto fail;
    *(volatile s128 *)&L.nrm = *(s128 *)GetGeometryPointerSurfacePlane(buf);
    *(volatile float *)&L.nrm.y = 0.0f;
    vu0_unit3(&L.nrm);
    vu0_scale3(&L.vA0, &L.nrm, 30.0f);
    vu0_add3(&L.vA0, &L.v80, &L.vA0);
    L.vA0.w = 1.0f;
    if (ClipCollisionDirectCallBack(buf, &L.vA0, &L.v80, grp, 0, 0, 0, minotaurCAttrColJudge, &held) == 0)
        goto fail;
    *(volatile s128 *)&L.nrm = *(s128 *)GetGeometryPointerSurfacePlane(buf);
    *(volatile float *)&L.nrm.y = 0.0f;
    vu0_unit3(&L.nrm);
    {
        long long attr = GetGeometryPointerCharColAttr(buf);
        if ((attr & 0x3F800000000000LL) == 0x2000000000000LL) {
            vu0_scale3(&L.vA0, &L.nrm, c);
            if (work->wallKind != 2) {
                work->wallKind = 2;
                if (work->wallChanged == 0)
                    work->wallChanged = 1;
            }
            goto done;
        } else if ((attr & 0x3F800000000000LL) == 0x1800000000000LL) {
            vu0_scale3(&L.vA0, &L.nrm, b);
            if (work->wallKind != 2) {
                work->wallKind = 2;
                if (work->wallChanged == 0)
                    work->wallChanged = 1;
            }
            goto done;
        }
    weak:
        vu0_scale3(&L.vA0, &L.nrm, a);
        if (work->wallKind != 1) {
            work->wallKind = 1;
            if (work->wallChanged == 0)
                work->wallChanged = 1;
        }
    done:;
    }
    vu0_add3(&L.vA0, buf + 0x40, &L.vA0);
    L.vA0.w = 1.0f;
    vu0_scale3(&L.vB0, &L.nrm, -1.0f);
    L.vB0.w = 1.0f;
    setAttainmentPosAndDir(attain, &L.vA0, &L.vB0);
    work->wallTarget = 1;
    return;
fail:
    work->wallTarget = 0;
}

int SCRConditionMinoCBridgeRayChack(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2)
{
    struct { s128 q; char buf[0x50]; Vec4 p70; Vec4 p80; Vec4 p90; Vec4 pa0; Pair held; } L;
    int cnt;
    char *c1;
    char *c2;
    char *r1;
    char *r2;
    char *chr;
    register long long e0 REGPIN("$18") = ex0;
    
    
    

    c1 = (char *)GetCharacterClass(GameObject_PARTHENON_BRIDGE_1->obj) + 0x1C0;
    r1 = dldResolve(key);
    cnt = r1 != *(char **)c1;
    c2 = (char *)GetCharacterClass(GameObject_PARTHENON_BRIDGE_2->obj) + 0x1C0;
    r2 = dldResolve(key);
    if (r2 != *(char **)c2)
        cnt += 2;
    if (cnt == 3)
        return 1;
    L.held.x = e0;
    L.held.y = ex1;
    {
    void *lp;
    register float *pa REGPIN("$18");

    L.q = *(s128 *)GetCharacterClass(obj)->motionQuat;
    pa = L.pa0;
    vu0_axisY(pa, &L.q);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f1);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f1) : "memory");
#endif
    lp = (void *)GetLayoutClass(obj)->worldPos;
    vu0_add3(L.p70, lp, L.p90);
    chr = (char *)GetCharacterClass(obj) + 0x470;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(pa);
        EeReg o1 = EE_REG(chr);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
        vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
        vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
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
                         : : "r"(pa), "r"(chr) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f2);
        EeReg o3 = EE_REG(L.p70);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
        vu0_load(5, EE_ADDR(o3, 0x0));
        vu0_load(6, EE_ADDR(o0, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o3, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f2), "r"(L.p70) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f0);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f0) : "memory");
#endif
    vu0_add3(L.p80, L.p70, L.p90);
    return ClipCollisionDirectCallBack(L.buf, L.p70, L.p80, GC + 0x238, 0, 0, 0, minotaurCAttrColJudge, &L.held) == 0;
    }
}

int SCRConditionMinoCBridgeRayChack2(void *obj, int u1, int u2, int u3, long long ex0, long long ex1, int u4, int u5, unsigned int *key, float f0, float f1, float f2)
{
    struct { s128 q; char buf[0x50]; Vec4 p70; Vec4 p80; Vec4 p90; Vec4 pa0; Pair held; } L;
    int cnt;
    char *c1;
    char *c2;
    char *r1;
    char *r2;
    char *chr;
    register long long e0 REGPIN("$18") = ex0;
    
    
    

    c1 = (char *)GetCharacterClass(GameObject_PARTHENON_BRIDGE_1->obj) + 0x1C0;
    r1 = dldResolve(key);
    cnt = r1 != *(char **)c1;
    c2 = (char *)GetCharacterClass(GameObject_PARTHENON_BRIDGE_2->obj) + 0x1C0;
    r2 = dldResolve(key);
    if (r2 != *(char **)c2)
        cnt += 2;
    if (cnt == 3)
        return 1;
    L.held.x = e0;
    L.held.y = ex1;
    {
    void *lp;
    register float *pa REGPIN("$18");

    L.q = *(s128 *)GetCharacterClass(obj)->motionQuat;
    pa = L.pa0;
    vu0_axisY(pa, &L.q);
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f1);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f1) : "memory");
#endif
    lp = (void *)GetLayoutClass(obj)->worldPos;
    vu0_add3(L.p70, lp, L.p90);
    chr = (char *)GetCharacterClass(obj) + 0x470;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(pa);
        EeReg o1 = EE_REG(chr);
        vu0_load(4, EE_ADDR(o1, 0x0));
        vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(4));
        vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
        vu0_mr32(&VF(6), VU0_XYZW, VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
        vu0_sub(&VF(6), VU0_X, VF(7), vu0_bc(VF(7), 2));
        vu0_add(&VF(6), VU0_Y, VF(0), vu0_bc(VF(6), 0));
        vu0_sub(&VF(6), VU0_X, VF(0), vu0_bc(VF(5), 1));
        vu0_sub(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 2));
        vu0_add(&VF(6), VU0_Z, VF(8), vu0_bc(VF(8), 3));
        vu0_sub(&VF(6), VU0_W, VF(6), VF(6));
        vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
        vu0_add(&VF(5), VU0_W, VF(0), VF(0));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(0), 3));
        vu0_store(EE_ADDR(o0, 0x0), 6);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z
"
                         "vaddx.y vf6, vf0, vf6x
"
                         "vsuby.x vf6, vf0, vf5y
"
                         "vsubz.x vf6, vf6, vf5z
"
                         "vaddw.z vf6, vf8, vf8w
"
                         "vsub.w vf6, vf6, vf6
"
                         "vsub.w vf6, vf0, vf0
"
                         "vadd.w vf5, vf0, vf0
"
                         "vmulw.xyz vf6, vf6, vf5w
"
                         "vaddw.x vf6, vf6, vf0w
"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(pa), "r"(chr) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f2);
        EeReg o3 = EE_REG(L.p70);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
        vu0_load(5, EE_ADDR(o3, 0x0));
        vu0_load(6, EE_ADDR(o0, 0x0));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o3, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf6, 0x0(%0)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f2), "r"(L.p70) : "memory");
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(L.p90);
        EeReg o1 = EE_REG(pa);
        EeReg o2 = EE_REG(f0);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_qmtc2(6, o2);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.p90), "r"(pa), "r"(f0) : "memory");
#endif
    vu0_add3(L.p80, L.p70, L.p90);
    return ClipCollisionDirectCallBack(L.buf, L.p70, L.p80, GC + 0x238, 0, 0, 0, minotaurCAttrColJudge, &L.held) == 0;
    }
}

void SCRMinotourCFallWeapon(void *character)
{
    RequestCharacterMotionShiftFunc(character, &minotaurCDropWeaponShiftCallBack);
}

void SCRMinotourCSetFallWeaponFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &minotaurCWeaponFlagShiftCallBack);
}

static int minotaurCAttrColJudge(void *collision, EE_LONG *mask)
{
    return mask[1] == (*(EE_LONG *)GetCollisionDBAttributeAdr(collision) & mask[0]);
}

int SCRConditionMinoCTargetWallChangeChack(void *actor)
{
    return ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->wallChanged;
}

void SCRFuncMinoCTargetWallReset(void *actor)
{
    ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->wallChanged = 0;
}

void SCRFuncMinoCAtkCountInit(void *actor)
{
    ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->attackCount = 0;
}

void SCRFuncMinoCAddAtkCount(void *actor)
{
    MinotaurCWork *temp_v0;

    temp_v0 = (MinotaurCWork *)GetSCRCharaAIWorkPtr(actor);
    temp_v0->attackCount = temp_v0->attackCount + 1;
}

int SCRConditionMinoCAtkCountChack(int a, int n)
{
    return n < ((MinotaurCWork *)GetSCRCharaAIWorkPtr((void *)a))->attackCount;
}

void SCRMinoCSetAddFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &minotaurCAddFlagSetShiftCallBack);
}

void SCRMinoCResetAddFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &minotaurCAddFlagClearShiftCallBack);
}

int SCRConditionMinoCAddFlagChack(void *actor)
{
    return ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->addFlag;
}

int SCRConditionMinoCWallCaseFlagChack(void *actor)
{
    return ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->wallTarget;
}

void SCRFuncMinoCSetPlayerInCorridorFlag(void *actor)
{
    ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->playerInCorridor = 1;
}

void SCRFuncMinoCResetPlayerInCorridorFlag(void *actor)
{
    ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->playerInCorridor = 0;
}

int SCRFuncMinoCPlayerInCorridorFlagChack(void *actor)
{
    return ((MinotaurCWork *)GetSCRCharaAIWorkPtr(actor))->playerInCorridor;
}

void SCRMinotourCResetWeaponCameraFlag(void *character)
{
    RequestCharacterMotionShiftFunc(character, &minotaurCWeaponCameraFlagShiftCallBack);
}

static void minotaurCDropWeaponShiftCallBack(void *obj)
{
    MinotaurCWork *w;

    w = (MinotaurCWork *)GetSCRCharaAIWorkPtr(obj);
    if (!_gameFlagChk(0x13F)) {
        w->dropWeapon = 1;
    }
}

static void minotaurCWeaponFlagShiftCallBack(void)
{
    if (!_gameFlagChk(0x13F)) {
        _gameFlagSet(0x13F);
    }
}

static void minotaurCAddFlagSetShiftCallBack(void)
{
    void *obj;

    obj = (void *)SCRGetFirstObj(GC + 0x2B8);
    if (obj != 0) {
        ((MinotaurCWork *)GetSCRCharaAIWorkPtr(obj))->addFlag = 1;
    }
}

static void minotaurCAddFlagClearShiftCallBack(void)
{
    void *obj;

    obj = (void *)SCRGetFirstObj(GC + 0x2B8);
    if (obj != 0) {
        ((MinotaurCWork *)GetSCRCharaAIWorkPtr(obj))->addFlag = 0;
    }
}

static void minotaurCWeaponCameraFlagShiftCallBack(void *character)
{
    void *obj = *(void **)(GetSCRCharaAIWorkPtr(character) + 0x41E4);

    if (obj) {
        LayoutClass *l = (LayoutClass *)GetLayoutClass(GetScriptAnimationObjChildObjWithName(obj, "minotaur_C_weapon"));

        ChangeCollisionResourceAttribute(l->col->res, 1, 1, 1, 1, 1, 0);
    }
}

/* Debug draw of a layout's two-point segment (positions at 0x134/0x138): builds a matrix
   looking from the camera along the segment (GetQuaternionByAxisDirZY, quatPosToMatrix) and
   draws a fading two-colour strip. Same shape as func_00033680 without the layer push and the
   mode-5 offset. */
static void func_0006BFB0(void *layout)
{
    Vec4 m[4];
    Vec4 axis;
    Vec4 quat;
    Vec4 inv[4];
    Vec4 dir;
    Vec4 inv2[4];
    Vec4 lp;
    ObjLayout *lc;

    lc = GetLayoutClass(layout);
    vu0_invert(inv[0], (float *)iosgluGetCameraContext()->view);
    vu0_sub3(dir, inv[3], lc->worldPos);
    vu0_normalize3(dir, dir);
    vu0_sub4(axis, lc->worldPos, lc->lastWorldPos);
    vu0_scale4(axis, axis, 1.0f / vu0_length3b(axis));
    GetQuaternionByAxisDirZY(quat, axis, dir);
    vu0_quatPosMatrix(m[0], quat, lc->lastWorldPos);
    glLoadMatrixf(m[0]);
    glEnable(3);
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(5);
    vu0_invert(inv2[0], m[0]);
    vu0_apply(lp, inv2[0], lc->worldPos);
    glColor4f(0.7f, 0.7f, 0.7f, 0.0f);
    glVertex3f(-0.01f, 0.0f, 0.0f);
    glVertex3f(0.01f, 0.0f, 0.0f);
    glColor4f(0.7f, 0.7f, 0.7f, 1.0f);
    glVertex3f(-0.01f, 0.0f, lp[2]);
    glVertex3f(0.01f, 0.0f, lp[2]);
    glEnd();
}

/* bossShotThread: projectile thread for the BUDDHA/TTS/PSD/YAMORI shots: sets up the shot LWS, homes the type-2
   shot toward the player, moves it by the frame time, clips against the player and the world, then plays the hit
   LWS and sends the buddha explode damage. The lws argument of GetScriptAnimationGlobalBaseInfo is pinned to $a0
   behind an empty asm so reorg fills the collision-result branch with the $a0 move as a plain bnez, as in the
   Original. The 4.3f store goes through an int/float union so gcc keeps the info+8 load after it. */
static void bossShotThread(int *arg0)
{
    struct {
        float v10[4];
        float v20[4];
        float v30[4];
        char geo[0x40];
        float v80[4];
        float v90[4];
        char col[0x40];
        float vE0[4];
        float vF0[4];
    } L __attribute__((aligned(16)));
    int self;
    int hitPlayer;
    int hit;
    char *pl;
    register char *s4 REGPIN("s4");
    float *vel;
    float t;
    int lws;

    lws = 0;
    self = (int)isysGetThisSubThread();
    s4 = GetLayoutClass((void *)self);
    t = 0.0f;
    GetLayoutClass((void *)self);
    if (arg0[4] == -1)
        isysJumpSubThread(missileEndWait, arg0);
    switch (arg0[4]) {
    case 2:
    case 3:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_BUDDHA_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 0:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 1:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_SHOOT, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    case 4:
        lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_BALL, 0, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
        break;
    }
    if (lws != 0)
        _SCRStartLWS(lws, -1, 4, 0);
    vel = (float *)(((ObjLayout *)s4)->vel);
    for (;;) {
        UpdateLayoutClassPastGeometry(s4);
        if (arg0[4] == 2) {
            int o1 = SCRGetFirstObj(GC + 0x2B0);
            int o0 = SCRGetFirstObj(GC + 0x2B8);
            if (o1 != 0 && o0 != 0) {
                char *l1 = GetLayoutClass((void *)o1);
                char *l0 = GetLayoutClass((void *)o0);
                float len = vu0_length3(vel);
                float k = 3.0f;
                if (((float *)V(l1, 0x134))[1] < ((float *)V(s4, 0x134))[1]
                    && distXZ2(V(l0, 0x134), V(l1, 0x134)) > distXZ2(V(l0, 0x134), V(s4, 0x134))
                    && vu0_distSq(V(l1, 0x134), V(s4, 0x134)) > 25.0f) {
                    vu0_sub4(L.v20, V(l0, 0x134), V(l1, 0x134));
                    L.v20[1] = 0.0f;
                    vu0_normalize3(L.v20, L.v20);
                    vu0_scale3(L.v20, L.v20, k);
                    vu0_add3(L.v30, V(l1, 0x134), L.v20);
                    vu0_sub3(vel, L.v30, V(s4, 0x134));
                    vu0_normalize3(vel, vel);
                    vu0_scale3(vel, vel, len);
                    ((ObjLayout *)s4)->vel[3] = 1.0f;
                }
            }
        }
        vu0_scale3(L.v20, vel, gcGlobalVar.gameDelta);
        vu0_add3(V(s4, 0x134), V(s4, 0x138), L.v20);
        hitPlayer = 0;
        hit = 0;
        {
            int o = SCRGetFirstObj(GC + 0x2B0);
            if (nico_returnPlayerRidingFlag(SCRGetFirstObj(GC + 0x2B0)))
                o = SCRGetFirstObj(GC + 0x2B4);
            pl = GetLayoutClass((void *)o);
        }
        if ((unsigned)arg0[4] < 2) {
            if (ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, 0, 0, 0,
                                            missileHitColJudge, 0)) {
                hit = 1;
                if (SCRGetFirstObj(GC + 0x2B0) == GetGeometryPointerObject(L.geo)
                    || SCRGetFirstObj(GC + 0x2B4) == GetGeometryPointerObject(L.geo))
                    hitPlayer = 1;
                if (*(int *)((char *)GetCharacterClass((void *)SCRGetFirstObj(GC + 0x2B8)) + 0x5B4) == GetGeometryPointerObject(L.geo)) {
                    isysRequestDeleteObj(lws);
                    switch (arg0[4]) {
                    case 0:
                        lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT, L.geo, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                        break;
                    case 1:
                        lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT, L.geo, ZeroPoint, IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                        break;
                    }
                    _SCRStartLWS(lws, -1, 3, 0);
                    isysJumpSubThread(missileEndWait, arg0);
                }
            }
        } else if (arg0[4] == 4) {
            if (ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, 0, 0, 0,
                                            missileHitColJudge, 0)) {
                hit = 1;
                if (SCRGetFirstObj(GC + 0x2B0) == GetGeometryPointerObject(L.geo)
                    || SCRGetFirstObj(GC + 0x2B4) == GetGeometryPointerObject(L.geo))
                    hitPlayer = 1;
            }
        } else {
            D_0017AD34 = SCRGetFirstObj(GC + 0x2B0);
            D_0017AD38 = SCRGetFirstObj(GC + 0x2B4);
            hit = ClipCollisionDirectCallBack(L.geo, V(s4, 0x138), V(s4, 0x134), GC + 0x240, missileObjJudge, 0, 0,
                                              missileHitColJudge, 0) != 0;
        }
        if (hitPlayer) {
            isysRequestDeleteObj(lws);
            switch (arg0[4]) {
            case 0:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT, 0, V(pl, 0x134), IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 1:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT, 0, V(pl, 0x134), IdentityQuaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 4:
                vu0_sub3(L.v20, V(s4, 0x134), V(s4, 0x138));
                L.v20[1] = 0.0f;
                vu0_normalize3(L.v20, L.v20);
                L.v20[3] = 1.0f;
                GetQuaternionByAxisDirZY(L.v30, L.v20, YUnitVector);
                lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_HIT, 0, V(pl, 0x134), L.v30, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            _SCRStartLWS(lws, -1, 3, 0);
            isysJumpSubThread(missileEndWait, arg0);
        } else if (hit) {
            ConvertGeometryPointerZNormalMode(L.geo, L.geo);
            GetGeometryPointerQuaternion(L.v30, L.geo);
            GetGeometryPointerPosition(L.v90, L.geo);
            DivQuaternion(L.v20, arg0, L.v30);
            isysRequestDeleteObj(lws);
            switch (arg0[4]) {
            case 0:
                if ((nico_GetGeometryPointerAttr(L.geo) & 0x7C00) == 0x3C00)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT_WATER, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_TTS_PLS_HIT_GROUND, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            case 1: {
                int attr = nico_GetGeometryPointerAttr(L.geo) & 0x7C00;
                if (attr == 0x3C00)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_WATER, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else if (attr == 0x400)
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_PILLAR, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                else
                    lws = _SCRSetupLWS(ScriptAnimationObjDef_PSD_PLS_HIT_GROUND, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            case 2:
            case 3:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_BUDDHA_EXPLODE_NO_DAMAGE, L.geo, ZeroPoint, RotX90Quaternion, SCRGetFirstObj(GC + 0x2B8));
                if ((getPlayerLastAttrStatus() & 0x1E00000) != 0x1A00000) {
                    int o0 = SCRGetFirstObj(GC + 0x2B0);
                    int o1 = SCRGetFirstObj(GC + 0x2B8);
                    if (o0 != 0 && o1 != 0) {
                        char *l0 = GetLayoutClass((void *)o0);
                        char *l1 = GetLayoutClass((void *)o1);
                        vu0_scale4(L.vE0, GetGeometryPointerSurfacePlane(L.geo), 0.0499999985f);
                        vu0_add4(L.vE0, L.vE0, L.v80);
                        if (vu0_distSq(V(l0, 0x134), L.v80) <= 18.489996f
                            && SCRGetCollisionCallBack(L.col, L.vE0, V(l0, 0x134), GC + 0x230, missileSightColJudge,
                                                       0) == 0) {
                            char *info; { register int a REGPIN("$4") = lws; ASM_BARRIER_VOLATILE("" : : "r"(a)); info = GetScriptAnimationGlobalBaseInfo(a); }
                            vu0_sub4(L.vF0, V(l1, 0x134), V(l0, 0x134));
                            L.vF0[1] = 0.0f;
                            vu0_normalize3(L.vF0, L.vF0);
                            vu0_scale4(L.vF0, L.vF0, 0.5f);
                            vu0_add4(L.vF0, L.vF0, V(l0, 0x134));
                            ((union { int i; float f; } *)&L.vF0[3])->f = 4.2999997138977051f;
                            SendDamageLetter(0, *(int *)(info + 8), DamageDef_BUDDHA_EXPLODE_IMPACT, L.vF0);
                        }
                    }
                }
                break;
            case 4:
                lws = _SCRSetupLWS(ScriptAnimationObjDef_YAMORI_B_BREATH_HIT, L.geo, ZeroPoint, L.v20, SCRGetFirstObj(GC + 0x2B8));
                break;
            }
            _SCRStartLWS(lws, -1, 3, 0);
            isysJumpSubThread(missileEndWait, arg0);
        }
        vu0_normalize3(L.v10, vel);
        GetQuaternionByAxisDirZY(arg0, L.v10, YUnitVector);
        if (lws != 0)
            SCRSetLWSGeometry(lws, 0, V(s4, 0x134), arg0);
        {
            ObjLayout *me = GetLayoutClass((void *)self);
            vu0_normalize3(L.v20, me->vel);
            GetQuaternionByAxisDirZY(V(me, 0x13C), L.v20, YUnitVector);
        }
        UpdateLayoutClassGeometry(s4);
        t += gcGlobalVar.gameDelta;
        if (t > 20.0f)
            isysRequestDeleteObj(self);
        scrRunM(1);
    }
}

static void missileThread(MissileWork *w)
{
    void *th = isysGetThisSubThread();
    ObjLayout *lay = GetLayoutClass(th);
    float speed = 0.0f;
    Vec4u dir;
    Vec4u n;
    ObjLayout *l2;

    switch (w->mode) {
    case 0:
        speed = 200.0f;
        break;
    case 1:
        speed = 140.0f;
        break;
    case 2:
    case 3:
        speed = 160.0f;
        break;
    case 4:
        speed = 300.0f;
        break;
    default:
        w->mode = -1;
        break;
    }
    vu0_axisZ(&dir, (void *)lay->worldQuat);
    vu0_scale4(lay->vel, &dir, speed * 1000.0f / 3600.0f);
    l2 = GetLayoutClass(th);
    vu0_normalize3(&n, l2->vel);
    GetQuaternionByAxisDirZY((void *)l2->worldQuat, &n, YUnitVector);
    UpdateLayoutClassGeometry(lay);
    scrRunM(1);
    isysJumpSubThread(bossShotThread, w);
}

void SCRSetupMissile1(void *a, int b, int c, int d)
{
    MParam s;
    void *o;
    s.a = 0;
    s.b = b;
    s.c = c;
    s.d = 0;
    s.i = 0;
    s.e = 0;
    s.f = 0;
    s.g = 0;
    s.h = 1;
    s.j = 0;
    s.k = 0;
    s.l = 1;
    s.m = 0;
    s.n = 0;
    s.o = 0;
    o = initScriptLayoutObj(rootPtn, ScriptLayoutObjDef_MISSILE_TYPE1, &s, d, 4, a, 0);
    if (o != 0)
        isysAddGroupWithLinkParam(o, GC + 0x280, 0, 0);
}

static int missileObjJudge(int id)
{
    if (D_0017AD34 == id || D_0017AD38 == id) {
        return 0;
    }
    return 1;
}

static int missileSightColJudge(void *surface)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG material = attribute & 0x7C000000ULL;
    unsigned EE_LONG mode = attribute & (0xF000ULL << 30);

    if (material == 0x04000000ULL || material == 0x64000000ULL || material == 0x68000000ULL ||
        material == 0x6C000000ULL)
        return 0;
    if (material == 0x24000000ULL || flags == (0x8000ULL << 18) || flags == (0xB800ULL << 20) ||
        flags == (0xC000ULL << 18) || flags == (0xA000ULL << 19) || flags == (0xE000ULL << 18) ||
        flags == (0xA000ULL << 18) || flags == (0x8000ULL << 17) || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

static int missileHitColJudge(void *surface)
{
    if (arrowFilter(surface) == 0) {
        return 0;
    }
    if (*GetCollisionDBAttributeAdr(surface) & 1) {
        return 0;
    }
    return 1;
}

static void missileEndWait(void)
{
    float t = 0.0f;

    isysGetThisSubThread();
    do {
        t += gcGlobalVar.gameDelta;
        scrRunM(1);
    } while (t < 5.0f);
}

void nico_missile1start(int arg)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x53);
    ScriptLayout *c;
    char *w;

    GetScriptLayoutClass(th)->partition = part;
    SetScriptLayoutObjLetterProcMode(th, 1);
    c = GetScriptLayoutClass(th);
    w = _SCRMallocAlign(part, 0x20, 0x10);
    c->work = w;
    *(int *)(w + 0x10) = arg;
    isysJumpSubThread(missileThread, w);
}
