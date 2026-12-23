/* The GAMECORE Minotaur B boss Source group (nico_BossMinotaurStart .. SCRFuncMinoBCanossaWallBreak). */

#include "port.h"
#include "skeleton.h"
#include "script_ctrl_def.h"
#include "game_object.h"
#include "dld.h"
#include "gc_global.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/minotaur_b.h"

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
extern void setRealColJudgeFunc(void *, void (*)(void));
extern char *GetSCRCharaAIWorkPtr(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int getNearPointPosUserPathWork(void *, void *, void *, int, int);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern s128 *GetGeometryPointerSurfacePlane(void *);
extern void setAttainmentPosAndDir(void *, void *, void *);
extern ObjCharacter *GetCharacterClass(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern int CheckPositionInsideOfJudgeVolumeObject(void *, void *, void *, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern GameObject *GameObject_CANOSSA_ENV;
extern ScriptCtrlDef *ScriptCtrlDef_SCRCanossaWallBreak;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandR_Front;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandR_Back;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandR_Right;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandL_Front;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandL_Back;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_HandL_Left;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootR_Front;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootR_Back;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootR_Right;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootL_Front;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootL_Back;
extern SkelFocusDef *SkelFocusDef_MINO_B_Opt_FootL_Left;
extern unsigned EE_LONG *GetCollisionDBAttributeAdr(void *surface);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void updateScriptDataSystem(void *);
extern void scrRunM(int);

static int minotaurBRealColJudge(void *surface);
static void minotaurBMain(int *boss);
static int minotaurBAttrColJudge(void *p, unsigned EE_LONG *m);

void nico_BossMinotaurStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x4223);
    ScriptCharacter *c;
    MinotaurBWork *w;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (MinotaurBWork *)_SCRMallocAlign(part, sizeof(MinotaurBWork), 0x10);
    c->work = w;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    setRealColJudgeFunc(&w->script, minotaurBRealColJudge);
    w->breakingWalls = 0;
    isysJumpSubThread(minotaurBMain, w);
}

void SCRFuncMinoBSetTemporaryTarget(void *obj, int u1, int u2, long long ex, long long ey, float a, float b)
{
    char buf[0x50];
    Pair held;
    char pt[0x10] __attribute__((aligned(16)));
    Vec4 v70;
    Vec4 v80;
    Vec4 v90;
    Vec4 nrm;
    int hit = 0;
    MinotaurBWork *work;
    char *attain;
    SCRDataCtrlWork *ctrl;

    work = (MinotaurBWork *)GetSCRCharaAIWorkPtr(obj);
    ctrl = getSCRDataCtrlWork(obj);
    attain = (char *)&work->script;
    *(s128 *)&v70 = *(s128 *)ctrl->playerLayout->worldPos;
    held.x = ex;
    held.y = ey;
    if (getNearPointPosUserPathWork(attain, pt, &v70, 1, -1) != 0) {
        char *grp = &gcGlobalVar.collisionGroups[OBJ_BOSS];
        if (ClipCollisionDirectCallBack(buf, pt, &v70, grp, 0, 0, 0, minotaurBAttrColJudge, &held) != 0) {
            *(volatile s128 *)&nrm = *GetGeometryPointerSurfacePlane(buf);
            *(volatile float *)&nrm.y = 0.0f;
            vu0_unit3(&nrm);
            vu0_scale3(&v80, &nrm, 30.0f);
            vu0_add3(&v80, &v70, &v80);
            v80.w = 1.0f;
            if (ClipCollisionDirectCallBack(buf, &v80, &v70, grp, 0, 0, 0, minotaurBAttrColJudge, &held) != 0)
                hit = 1;
        }
    } else {
        hit = ClipCollisionDirectCallBack(buf, (void *)GetLayoutClass(obj)->worldPos, &v70,
                                          &gcGlobalVar.collisionGroups[OBJ_BOSS], 0, 0, 0,
                                          minotaurBAttrColJudge, &held) != 0;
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

void SCRFuncMinoBCanossaWallBreak(void *self, int a1, int a2, int a3, int a4, unsigned int *h, void *vh,
                                  unsigned int *bone, float dist)
{
    char buf[0x60];
    float q[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    MinotaurBWork *work = (MinotaurBWork *)GetSCRCharaAIWorkPtr(self);
    char *obj = dldData(h);
    ObjLayout *lay;
    int i;

    if (work->breakingWalls < 4 && obj != 0 && ((GameObject *)obj)->obj != 0 &&
        GetCharacterClass(((GameObject *)obj)->obj) != 0) {
        char **slot = (char **)(GetCharacterClass(((GameObject *)obj)->obj)->anim);

        if (dldResolve(bone) == *slot) {
            bone = 0;
            lay = GetLayoutClass(((GameObject *)obj)->obj);
            if (__builtin_fabsf(vu0_distXZ(lay->worldPos, GetLayoutClass(self)->worldPos)) < dist) {
                for (i = 0; i < 12; i++) {
                    switch (i) {
                    case 0:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandR_Front->node, 1);
                        break;
                    case 1:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandR_Back->node, 1);
                        break;
                    case 2:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandR_Right->node, 1);
                        break;
                    case 3:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandL_Front->node, 1);
                        break;
                    case 4:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandL_Back->node, 1);
                        break;
                    case 5:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_HandL_Left->node, 1);
                        break;
                    case 6:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootR_Front->node, 1);
                        break;
                    case 7:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootR_Back->node, 1);
                        break;
                    case 8:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootR_Right->node, 1);
                        break;
                    case 9:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootL_Front->node, 1);
                        break;
                    case 10:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootL_Back->node, 1);
                        break;
                    case 11:
                        GetMotionNodeQuaternionPos(q, pos, self, SkelFocusDef_MINO_B_Opt_FootL_Left->node, 1);
                        break;
                    }
                    if (GameObject_CANOSSA_ENV->obj != 0)
                        bone = (unsigned int *)CheckPositionInsideOfJudgeVolumeObject(
                            buf, GameObject_CANOSSA_ENV->obj, vh, pos);
                    if (bone) {
                        CharaCtrlSetScriptCtrlStatus(((GameObject *)obj)->obj,
                                                     ScriptCtrlDef_SCRCanossaWallBreak->status);
                        work->breakingWalls++;
                        break;
                    }
                }
            }
        }
    }
}

static int minotaurBRealColJudge(void *surface)
{
    if (*GetCollisionDBAttributeAdr(surface) & 0x2000000000000000) {
        return 0;
    }
    return 1;
}

static void minotaurBMain(int *boss)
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

static int minotaurBAttrColJudge(void *p, unsigned EE_LONG *m)
{
    return m[1] == (*GetCollisionDBAttributeAdr(p) & m[0]);
}
