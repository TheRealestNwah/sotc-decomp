#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "skeleton.h"
#include "dld.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/cerberus_script.h"

typedef float EyeVec[4] __attribute__((aligned(16)));

extern void *SCRGetFirstObj(void *);
extern void scrRun(void);
extern void iosInverseMatrix(float *, float *);
extern float SCRGetXZAngle(float *);
extern float SCRGetYZAngle(float *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void SCRSetLWSGeometryWithNoParentChange(void *, void *, float *);
extern char IdentityQuaternion[];
extern char YUnitVector[];
extern char XUnitVector[];

typedef struct {
    int pad0;
    unsigned int bits;
    int node;
} NodeDef;

extern char rootPtn[];
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_HEAD;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_NECK1;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_NECK2;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_BACK;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_L;
extern int ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_R;
extern int SkelFocusDef_LEO_HEAD;
extern int SkelFocusDef_LEO_NECK_B;
extern int SkelFocusDef_LEO_NECK_A;
extern int SkelFocusDef_LEO_CHEST;
extern int SkelFocusDef_LEO_F_MOMO_L;
extern int SkelFocusDef_LEO_F_MOMO_R;
extern Vec ZeroPoint;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT;
extern NodeDef *MotRootHeightAdjustNodeDef_LEO_REAR_LEFT;
extern SkelFocusDef *SkelFocusDef_LEOBone_B_HIP_B_L;
extern SkelFocusDef *SkelFocusDef_LEOBone_B_HIP_B_R;
extern SkelFocusDef *SkelFocusDef_LEOBone_F_JOWAN_L;
extern SkelFocusDef *SkelFocusDef_LEOBone_F_JOWAN_R;
extern void *isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern ScriptCharacter *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int SCRGetSizeOfBossWork(void *);
extern int SCRCharaInitBossWork(int, void *);
extern void SCRReleaseBossWork(void);
extern void SetScriptCharacterObjReleaseCallBackFunc(void *, void (*)(void), int);
extern ScriptClass *GetScriptClass(void *);
extern void initScriptDataSystem(void *, int);
extern int _SCRSetupLWSWithTargetNodeParent(int, void *, int);
extern void _SCRStartLWS(int, int, int, int);
extern void SetCharacterObjParentPlaneDiscontinuousJudgeFunc(void *, int (*)(void *));
extern ObjLayout *GetLayoutClass(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, int, int);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern void *GetGeometryPointerObject(void *);
extern void SendCharaAttackMsg(void *, void *, void *, int, float);
extern float iosGetCosf(float);
extern char *GetSCRCharaAIWorkPtr(); /* unprototyped: attack_hit_by_table passes nothing */
extern Vec4 *GetGeometryPointerSurfacePlane(void *);
extern int execCondition(void *, void *);
extern ObjCharacter *GetCharacterClass(); /* unprototyped: SCRConditionSendDamageToCollisionObject passes nothing */
extern float getexpressiondatapoint(int, int);
extern void _setRootXYZHPB(int, int, void *, void *, float, float, float, float, float, float, void *);
#ifdef TARGET_PC
#define _setRootXYZHPB(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10) \
    ((void (*)(int, int, int, int, int, float, float, float, float, float, float))_setRootXYZHPB)(a0, a1, a2, a3, a10, a4, a5, a6, a7, a8, a9)
#endif
extern void _setNodeHPBIllegal(int, float, float, float, int, int, void *);
#ifdef TARGET_PC
#define _setNodeHPBIllegal(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, float, float, float))_setNodeHPBIllegal)(a0, a4, a5, a6, a1, a2, a3)
#endif
extern EE_LONG charrootdyn_getCollisionAttribute(void *geometry);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern void setEventLineAttr(void *, int, int);
extern void RequestCharacterMotionShiftFunc(void *character, void (*func)(void *character));
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void MakeGeometryPointerCollisionInfo(void *, void *, void *, float, float);
extern void *getPlayerColCont2(void *);

static int attack_hit_by_table(void *obj, Hit *geo, EE_LONG mask, EE_LONG match, float angle, unsigned int *h);
static int judge_parent_plane(void *geometry);
static void cerberus_thread(int *boss);
static int clip_accept_other(int a, int b);
static void falldown_shift_callback(void);

static inline void quatPosMatrix(void *m0, void *q, void *p)
{
    void *m = m0;

#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(m);
        EeReg o1 = EE_REG(q);
        EeReg o2 = EE_REG(p);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
        vu0_load(4, EE_ADDR(o2, 0x0));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store(EE_ADDR(o0, 0x30), 4);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(p) : "memory");
#endif
}

static inline void rotQuat(float *d, float *a, int ang, void *axis)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, ang, axis);
    vu0_quatMul(d, a, r);
}

static inline int negAngle(float angle)
{
    /* Negate in the high half, then sign-extend the 16-bit angle. */
    return (int)-((unsigned int)(int)angle << 16) >> 16;
}

#define ABSF(x) ((x) < 0 ? -(x) : (x))

/* Turns the eye toward the first player object. The pins and empty asm keep the Original's registers. */
void nico_cerberusEye(void)
{
    EyeVec d;
    EyeVec v;
    EyeVec q;
    EyeVec m[4];
    EyeVec inv[4];
    register float *mp REGPIN("$22");
    void *obj = isysGetThisSubThread();
    void *first = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    ObjLayout *lay = GetLayoutClass(obj);
    ObjLayout *tlay = GetLayoutClass(first);
    register char *glay REGPIN("$18");
    void *geo;
    float curX = 0.0f;
    float curY = 0.0f;
    float ax;
    float ay;
    float dx;
    float dy;
    float t;
    float limX = 60.0f;
    float limY = 60.0f;
    float spd = 60.0f;
    register float scale REGPIN("$f28");

    do {
        geo = GetGeometryPointerObject(lay->parentPoint);
        scrRun();
    } while (geo == 0);
    glay = GetLayoutClass(geo);
    mp = m[0];
    scale = 32768.0f;
    ASM_BARRIER("" : "+f"(scale));

    for (;;) {
        {
            register void *dst REGPIN("$2");
            float *qq;
            float *pp;

            dst = mp;
            ASM_BARRIER("" : "+r"(dst));
            pp = ((ObjLayout *)glay)->worldPos;
            qq = ((ObjLayout *)glay)->worldQuat;
            ASM_BARRIER("" : "+r"(qq));
            quatPosMatrix(dst, qq, pp);
        }
        iosInverseMatrix(inv[0], m[0]);
        mp = m[0];
        vu0_sub4(d, tlay->worldPos, ((ObjLayout *)glay)->worldPos);
        vu0_apply(v, inv[0], d);
        ax = SCRGetXZAngle(v) * 180.0f / 3.1415926f;
        ay = SCRGetYZAngle(v) * 180.0f / 3.1415926f;
        if (ABSF(ax) > limX)
            ax = ax < 0 ? -limX : limX;
        if (ABSF(ay) > limY)
            ay = ay < 0 ? -limY : limY;
        dx = ax - curX;
        if (ABSF(dx) < spd * gcGlobalVar.gameDelta)
            curX = ax;
        else {
            t = curX + (dx < 0 ? -limX : limX) * gcGlobalVar.gameDelta;
            curX = t;
        }
        dy = ay - curY;
        if (ABSF(dy) < spd * gcGlobalVar.gameDelta)
            curY = ay;
        else {
            t = curY + (dy < 0 ? -limY : limY) * gcGlobalVar.gameDelta;
            curY = t;
        }
        rotQuat(q, (float *)IdentityQuaternion, negAngle(curX * scale / 180.0f), YUnitVector);
        rotQuat(q, q, negAngle(-curY * scale / 180.0f), XUnitVector);
        SCRSetLWSGeometryWithNoParentChange(obj, &ZeroPoint, q);
        scrRun();
    }
}

static inline void quatToMatrix(float *out, float *quat)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(quat);
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, EE_ADDR(o1, 0x0));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), VU0_Y | VU0_Z, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store(EE_ADDR(o0, 0x0), 14);
        vu0_store(EE_ADDR(o0, 0x10), 15);
        vu0_store(EE_ADDR(o0, 0x20), 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(out), "r"(quat), "r"(quat));
#endif
}

static inline void makeMatrix(float (*m)[4], float *q, void *pos)
{
    quatToMatrix(m[0], q);
    vu0_setTrans(m[0], pos);
}

static inline int clipLocal(void *obj, Hit *hit, Vec *from, Vec *to)
{
    float m[4][4] __attribute__((aligned(16)));
    Vec a;
    Vec b;
    ObjLayout *layout;

    layout = GetLayoutClass(obj);
    makeMatrix(m, layout->worldQuat, layout->worldPos);
    vu0_apply(&a, m, from);
    vu0_apply(&b, m, to);
    return ClipCollisionDirectCallBack(hit, &a, &b, &gcGlobalVar.collisionGroups[OBJ_BOSS], clip_accept_other, 0, 0, 0, (int)getSCRDataCtrlWork(obj)->player);
}

static inline int attack(void *obj, Hit *hit, EE_LONG mask, EE_LONG match, float angle)
{
    EE_LONG attr = nico_GetGeometryPointerAttr(hit);
    int ok = 1;
    ObjLayout *layout;
    Vec up;
    Vec dir;
    float c;

    if (mask != -1) {
        if (match != -1)
            ok = (match == (attr & mask));
        else
            ok = ((attr & mask) != 0);
        ASM_BARRIER("" : : "r"(attr)); /* keeps attr in $v1 */
    }
    if (ok) {
        layout = GetLayoutClass(obj);
        vu0_axisZ(&up, layout->worldQuat);
        vu0_sub4(&dir, &hit->at, layout->worldPos);
        vu0_unit3(&dir);
        c = iosGetCosf(angle * 0.0174532925f);
        if (c < vu0_dot3(&up, &dir)) {
            SendCharaAttackMsg(obj, GetGeometryPointerObject(hit), hit, -1, 0.0f);
            return 1;
        }
    }
    return 0;
}

/* Cerberus boss start script: sets up the boss work and the six armor pieces, then starts the boss thread. */
void nico_cerberusRStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4203);
    ScriptCharacter *c;
    CerberusWork *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (CerberusWork *)_SCRMallocAlign(part, sizeof(CerberusWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    w->playerParent = 0;
    w->armorHead = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_HEAD, th, SkelFocusDef_LEO_HEAD);
    _SCRStartLWS(w->armorHead, -1, 2, 0);
    w->armorNeck1 = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_NECK1, th, SkelFocusDef_LEO_NECK_B);
    _SCRStartLWS(w->armorNeck1, -1, 2, 0);
    w->armorNeck2 = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_NECK2, th, SkelFocusDef_LEO_NECK_A);
    _SCRStartLWS(w->armorNeck2, -1, 2, 0);
    w->armorBack = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_BACK, th, SkelFocusDef_LEO_CHEST);
    _SCRStartLWS(w->armorBack, -1, 2, 0);
    w->armorShoulderL = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_L, th, SkelFocusDef_LEO_F_MOMO_L);
    _SCRStartLWS(w->armorShoulderL, -1, 2, 0);
    w->armorShoulderR = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_CERBERUS_ARMOR_KATA_R, th, SkelFocusDef_LEO_F_MOMO_R);
    _SCRStartLWS(w->armorShoulderR, -1, 2, 0);
    _SCRStartLWS(w->armorHead, -1, 2, 0);
    _SCRStartLWS(w->armorNeck1, -1, 2, 0);
    _SCRStartLWS(w->armorNeck2, -1, 2, 0);
    _SCRStartLWS(w->armorBack, -1, 2, 0);
    _SCRStartLWS(w->armorShoulderL, -1, 2, 0);
    _SCRStartLWS(w->armorShoulderR, -1, 2, 0);
    SetCharacterObjParentPlaneDiscontinuousJudgeFunc(th, judge_parent_plane);
    isysJumpSubThread((void (*)(void))cerberus_thread, w);
}

/* Sends damage to the first object hit by one of three rays (ahead, right, left) whose attribute and direction pass the test. */
int SCRConditionSendDamageToCollisionObject2(void *obj, int a1, int a2, int a3, float angle, float side, float far, EE_LONG mask, EE_LONG match)
{
    Hit hit __attribute__((aligned(16)));
    Vec4 p0 = { 0.0f, 0.0f, far, 1.0f };
    Vec4 p1 = { side, 0.0f, far, 1.0f };
    Vec4 p2 = { -side, 0.0f, far, 1.0f };

    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p0)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p1)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p2)) {
        if (attack(obj, &hit, mask, match, angle))
            return 1;
    }
    return 0;
}

/* Sends damage if the hit passes the attribute and angle tests and a table entry matches the two parts. */
static int attack_hit_by_table(void *obj, Hit *geo, EE_LONG mask, EE_LONG match, float angle, unsigned int *h)
{
    CerberusWork *aiw;
    EE_LONG attr;
    int ok;
    ObjLayout *lc;
    Vec4 up;
    Vec u;
    float c;
    float d;
    void *go;
    unsigned int *e;
    int cnt;
    int i;
    char *a;
    char *b;

    aiw = (CerberusWork *)GetSCRCharaAIWorkPtr(PS2_IMPLICIT(obj));
    attr = nico_GetGeometryPointerAttr(geo);
    ok = 1;
    if (mask != -1) {
        EE_LONG m = attr & mask;
        if (match != -1)
            ok = (match == m);
        else
            ok = (m != 0);
    }
    if (ok != 0) {
        lc = GetLayoutClass(obj);
        u.q = *(s128 *)GetGeometryPointerSurfacePlane(geo);
        u.v.y = 0.0f;
        vu0_unit3(&u.v);

        vu0_mulBy3(&u.v, -1.0f);
        u.v.w = -1.0f;
        vu0_axisZ(&up, lc->worldQuat);
        c = iosGetCosf(angle * 0.0174532925f);
        d = vu0_dot3(&up, &u.v);
        if (!(c < d))
            return 0;
        go = GetGeometryPointerObject(geo);
        e = (unsigned int *)dldData(h);
        if (e != 0) {
            cnt = dldCount(h);
            for (i = 0; i < cnt; i++, e += 3) {
                a = dldResolve(&e[0]);
                b = dldResolve(&e[1]);
                if (a == 0 || b == 0)
                    continue;
                if (GetLayoutClass(go) == 0 || (char *)GetLayoutClass(go)->releaseArg != b)
                    continue;
                if (GetLayoutClass((void *)aiw->playerParent) == 0 || (char *)GetLayoutClass((void *)aiw->playerParent)->releaseArg != a)
                    continue;
                if (execCondition(obj, &e[2])) {
                    SendCharaAttackMsg(obj, go, geo, -1, 0.0f);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* Like ...Object2, but filtered by the table of part pairs. */
int SCRConditionSendDamageToCollisionObject3(void *obj, int a1, int a2, int a3, float angle, float side, float far, EE_LONG mask, EE_LONG match, int t2, int table)
{
    Hit hit __attribute__((aligned(16)));
    Vec4 p0 = { 0.0f, 0.0f, far, 1.0f };
    Vec4 p1 = { side, 0.0f, far, 1.0f };
    Vec4 p2 = { -side, 0.0f, far, 1.0f };

    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p0) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p1) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    if (clipLocal(obj, &hit, &ZeroPoint, (Vec *)&p2) && attack_hit_by_table(obj, &hit, mask, match, angle, (unsigned int *)table))
        return 1;
    return 0;
}

/* Bends the root, hips and front upper arms from the four feet's expression data. */
void nico_leoBodyExpression(void *obj)
{
    ObjCharacter *c = GetCharacterClass(obj);
    void *pp = (char *)c + 0x470;
    int exp = (int)c->positionMemory;
    int a0 = (int)c->skeleton;
    int a1 = (int)c->localQuats;
    float k = 12.0f;
    float fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_RIGHT->bits >> 18) & 0xFFF);
    float fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_FRONT_LEFT->bits >> 18) & 0xFFF);
    float rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_RIGHT->bits >> 18) & 0xFFF);
    float rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_LEO_REAR_LEFT->bits >> 18) & 0xFFF);
    float front = fr + fl;
    float hip = front * k;

    _setRootXYZHPB(a0, a1, pp, c->position, ((fl + rl) - fr - rr) * -0.1f, ((fl + rl) + fr + rr) * 0.2f, (front - rr - rl) * 0.4f, 0.0f, (front - rr - rl) * k, ((fl + rl) - fr - rr) * -3.0f, c->scale);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_L->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_B_HIP_B_R->node, 0.0f, hip, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_L->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
    _setNodeHPBIllegal(SkelFocusDef_LEOBone_F_JOWAN_R->node, 0.0f, front * 5.0f, 0.0f, a0, a1, pp);
}

/* Parent-plane judge: false for geometry with collision attribute 2. */
static int judge_parent_plane(void *geometry)
{
    if (charrootdyn_getCollisionAttribute(geometry) & 2) return 0; return 1;
}

/* Boss thread: runs the boss script once per frame. */
static void cerberus_thread(int *boss)
{
    isysGetThisSubThread();
    for (;;) {
        void *th = isysGetThisSubThread();

        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

/* Sets attribute 4 on an event line. */
void SCRCerberusEventLineCut(void *actor, int line)
{
    setEventLineAttr((char *)GetSCRCharaAIWorkPtr(actor) + 0x10, line, 4);
}

/* Switches the armor pieces to their broken motions. */
void SCRCerberusArmorBroken(void *a)
{
    CerberusWork *ai = (CerberusWork *)GetSCRCharaAIWorkPtr(a);

    _SCRStartLWS(ai->armorHead, -1, 4, 0);
    _SCRStartLWS(ai->armorShoulderL, -1, 4, 0);
    _SCRStartLWS(ai->armorShoulderR, -1, 4, 0);
    _SCRStartLWS(ai->armorNeck1, -1, 3, 0);
    _SCRStartLWS(ai->armorNeck2, -1, 3, 0);
    _SCRStartLWS(ai->armorBack, -1, 3, 0);
}

/* Asks for a motion shift with a do-nothing callback. */
void SCRCerberusPollFalldown(void *character)
{
    RequestCharacterMotionShiftFunc(character, &falldown_shift_callback);
}

/* Sends damage to the object the character is touching if it is in front. */
int SCRConditionSendDamageToCollisionObject(void *obj, int u1, int u2, int u3, EE_LONG mask, EE_LONG match, float angle)
{
    char *cc = GetCharacterClass(PS2_IMPLICIT(obj));
    register char *coll REGPIN("$18");
    EE_LONG attr;
    int ok;
    ObjLayout *layout;
    Vec4 up;
    Vec4 dir;
    char info[0x40] __attribute__((aligned(16)));
    float c;
    char *pos;
    float len;

    coll = cc + 0xFF8;
    if (((ObjCharacter *)cc)->touching != 0) {
        ok = 1;
        attr = *GetCollisionDBAttributeAdr(coll);
        if (mask != -1) {
            if (match != -1)
                ok = (match == (attr & mask));
            else
                ok = ((attr & mask) != 0);
        }
        if (ok != 0) {
            layout = GetLayoutClass(obj);
            vu0_axisZ(&up, layout->worldQuat);
            pos = cc + 0x1000;
            vu0_sub4(&dir, pos, layout->worldPos);
            vu0_unit3(&dir);
            c = iosGetCosf(angle * 0.017453292519943295f);
            len = vu0_dot3(&up, &dir);
            if (c < len) {
                MakeGeometryPointerCollisionInfo(info, pos, coll, 0.0f, 0.0f);
                SendCharaAttackMsg(obj, (void *)*(int *)coll, info, -1, 0.0f);
                return 1;
            }
        }
    }
    return 0;
}

/* Clip callback: rejects the second argument itself. */
static int clip_accept_other(int a, int b)
{
    return b != a;
}

/* Remembers the object the player's collision is parented to. */
void SCRFuncCerberusSetPlayerParentObj(void *obj)
{
    CerberusWork *aiw = (CerberusWork *)GetSCRCharaAIWorkPtr(obj);

    aiw->playerParent = *(int *)((char *)getPlayerColCont2(getSCRDataCtrlWork(obj)->player) + 0x10);
}

/* Empty motion shift callback. */
static void falldown_shift_callback(void)
{
}
