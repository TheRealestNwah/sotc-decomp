/* The GAMECORE Minotaur A boss Source group (SCRSetupWeaponMinotaur .. nico_BossMinotaurCStart), weapon included. */

#include "port.h"
#include "skeleton.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "gamecore/minotaur_a.h"

#include "vu0.h"

typedef struct { int a, b, c, d, e, f, g, h, i, j, k, l, m, n, o; } MParam;

extern int ScriptLayoutObjDef_MINOTAUR_WEAPON;
extern char ZeroPoint[], IdentityQuaternion[], XUnitVector[];
extern void *initScriptLayoutObj(void *, int, MParam *, int, int, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern void GetMotionNodeQuaternionPosToolCoord(float *, float *, void *, int, int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, void *);
extern void UpdateLayoutClassPastSimpleGeometry(void *);
extern void UpdateLayoutClassParentGeometry(void *, int, int);
extern void UpdateLayoutClassSimpleGeometry(void *, float);
extern void scrRun(void);

extern char rootPtn[];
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
extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int getNearPointPosUserPathWork(void *, void *, void *, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
static inline void rotQuatX(float *d, float *a)
{
    float r[4] __attribute__((aligned(16)));

    SetQuaternionByAxisRotateVWithNoRegularize(r, -0x8000, XUnitVector);
    vu0_quatMul(d, a, r);
}

void *SCRSetupWeaponMinotaur(void *obj)
{
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    char geo[0x40] __attribute__((aligned(16)));
    void *o;

    SetGeometryPointerNodePosState(geo, obj, 0x10000, IdentityQuaternion, ZeroPoint);
    GetMotionNodeQuaternionPosToolCoord(q, pos, obj, 0x10000, 0);
    rotQuatX(q, q);
    {
        MParam s;

        s.a = 0;
        s.b = (int)ZeroPoint;
        s.c = (int)IdentityQuaternion;
        s.d = 0;
        s.e = 0;
        s.f = 0;
        s.g = 0;
        s.h = 1;
        s.i = (int)geo;
        s.j = 0;
        s.k = 0;
        s.l = 1;
        s.m = 0;
        s.n = 0;
        s.o = 0;
        o = initScriptLayoutObj(rootPtn, ScriptLayoutObjDef_MINOTAUR_WEAPON, &s, 0, 4, obj, 0);
    }
    if (o != 0)
        isysAddGroupWithLinkParam(o, &gcGlobalVar.grp280, 0, 0);
    return o;
}

void nico_minotaur_weaponstart(void)
{
    void *l = GetLayoutClass(isysGetThisSubThread());
    GcGlobalVar *g = &gcGlobalVar;

    for (;;) {
        UpdateLayoutClassPastSimpleGeometry(l);
        UpdateLayoutClassParentGeometry(l, 0, 0);
        UpdateLayoutClassSimpleGeometry(l, g->gameRate);
        scrRun();
    }
}

extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void isysRequestDeleteObj(int);
extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, void *, int, int);
extern void StabilizeToYRotQuaternion(Vec4 *);
extern void ForceUnparentLayoutObj(int);
extern void SCRSetLWSGeometryWithZY(int, int, Vec4 *, Vec4 *, Vec4 *);
extern void _SCRStartLWS(int, int, int, int);
extern SkelFocusDef *SkelFocusDef_MINOTAUR_SWORD;
extern Vec4 YUnitVector;
extern int ScriptAnimationObjDef_MINO_C_WEAPON_DEFAULT;
extern int ScriptAnimationObjDef_MINO_C_WEAPON_FALL;
extern int _gameFlagChk(int);
extern int _SCRSetupLWSWithTargetNodeParent(int, void *, int *);

static void minotaurAMain(int *boss);
static int minotaurAWeaponColJudge(void *p);

void nico_BossMinotaurAStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4213);
    ScriptCharacter *c;
    int *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (int *)_SCRMallocAlign(part, 0x41E0, 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    *w = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    isysJumpSubThread(minotaurAMain, w);
}

void SCRFuncMinoASetTemporaryTarget(void *obj, float a, float b)
{
    char buf[0x50];
    char pt[0x10] __attribute__((aligned(16)));
    Vec4 v70;
    Vec4 v80;
    Vec4 v90;
    Vec4 nrm;
    int hit = 0;
    MinotaurCWork *work = (MinotaurCWork *)GetSCRCharaAIWorkPtr(obj);
    char *attain;
    SCRDataCtrlWork *ctrl;

    ctrl = getSCRDataCtrlWork(obj);
    attain = (char *)&work->script;
    *(s128 *)&v70 = *(s128 *)ctrl->playerLayout->worldPos;
    if (getNearPointPosUserPathWork(attain, pt, &v70, 1, -1) != 0) {
        char *grp = &gcGlobalVar.collisionGroups[OBJ_BOSS];
        if (ClipCollisionDirectCallBack(buf, pt, &v70, grp, 0, 0, 0, minotaurAWeaponColJudge, 0) != 0) {
            *(volatile s128 *)&nrm = *GetGeometryPointerSurfacePlane(buf);
            *(volatile float *)&nrm.y = 0.0f;
            vu0_unit3(&nrm);
            vu0_scale3(&v80, &nrm, 30.0f);
            vu0_add3(&v80, &v70, &v80);
            v80.w = 1.0f;
            if (ClipCollisionDirectCallBack(buf, &v80, &v70, grp, 0, 0, 0, minotaurAWeaponColJudge, 0) != 0)
                hit = 1;
        }
    } else {
        hit = ClipCollisionDirectCallBack(buf, (void *)GetLayoutClass(obj)->worldPos, &v70,
                                          &gcGlobalVar.collisionGroups[OBJ_BOSS], 0, 0, 0,
                                          minotaurAWeaponColJudge, 0) != 0;
    }
    if (hit != 0) {
        *(volatile s128 *)&nrm = *GetGeometryPointerSurfacePlane(buf);
        *(volatile float *)&nrm.y = 0.0f;
        vu0_unit3(&nrm);
        vu0_scale3(&v80, &nrm, a);
        vu0_add3(&v80, buf + 0x40, &v80);
        v80.y += b;
        v80.w = 1.0f;
        vu0_scale3(&v90, &nrm, -1.0f);
        v90.w = 1.0f;
        setAttainmentPosAndDir(attain, &v80, &v90);
    }
}

static void minotaurAMain(int *boss)
{
    void *th;

    isysGetThisSubThread();
    for (;;) {
        th = isysGetThisSubThread();
        SCRExecBossPreProcess(*boss);
        CharaCtrlResetAllScriptCtrlStatus(th);
        updateScriptDataSystem(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(*boss);
        scrRunM(1);
    }
}

static int minotaurAWeaponColJudge(void *p)
{
    return (*GetCollisionDBAttributeAdr(p) & 0x7C000000) == 0x64000000;
}

static void minotaurCMain(MinotaurCWork *w)
{
    void *th = isysGetThisSubThread();
    Vec4 pos;
    Vec4 dir;
    Vec4 q;

    while (1) {
        void *t = isysGetThisSubThread();
        SCRExecBossPreProcess(w->boss);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        if (w->dropWeapon != 0) {
            isysRequestDeleteObj(w->weapon);
            GetMotionNodeQuaternionPos(&q, &pos, th, SkelFocusDef_MINOTAUR_SWORD->node, 1);
            StabilizeToYRotQuaternion(&q);
            vu0_axisZ(&dir, &q);
            ForceUnparentLayoutObj(w->fallingWeapon);
            SCRSetLWSGeometryWithZY(w->fallingWeapon, 0, &pos, &dir, &YUnitVector);
            _SCRStartLWS(w->fallingWeapon, -1, 4, 0);
            w->dropWeapon = 0;
        }
        isysGetThisSubThread();
        SCRExecBossPostProcess(w->boss);
        scrRunM(1);
    }
}

void nico_BossMinotaurCStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4243);
    ScriptCharacter *c;
    MinotaurCWork *w;
    int r;
    int lws;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (MinotaurCWork *)_SCRMallocAlign(part, sizeof(MinotaurCWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    w->attackCount = 0;
    w->addFlag = 0;
    w->wallTarget = 0;
    w->playerInCorridor = 0;
    w->wallChanged = 1;
    w->wallKind = 0;
    w->dropWeapon = 0;
    if (!_gameFlagChk(0x13F)) {
        lws = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_MINO_C_WEAPON_DEFAULT, th, (*(int * *)&SkelFocusDef_MINOTAUR_SWORD));
        w->weapon = lws;
        _SCRStartLWS(lws, -1, 2, 0);
        lws = _SCRSetupLWSWithTargetNodeParent(ScriptAnimationObjDef_MINO_C_WEAPON_FALL, th, (*(int * *)&SkelFocusDef_MINOTAUR_SWORD));
        w->fallingWeapon = lws;
        _SCRStartLWS(lws, -1, 1, 0);
    } else {
        w->fallingWeapon = 0;
        w->weapon = 0;
    }
    isysJumpSubThread(minotaurCMain, w);
}
