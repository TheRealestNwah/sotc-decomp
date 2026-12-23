#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The GAMECORE Narga boss Source group (nico_nargaBossStart .. SCRConditionNaragaBodyRot). */

#include "port.h"
#include "script_ctrl_def.h"
#include "game_object.h"
#include "dld.h"
#include "gamecore/boss_ai_work.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/narga_boss.h"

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
extern void setRotColCheckWormCtrlWork(void *, int);
extern void setObstacleWormCtrlWork(void *, int);
extern void setTypeWormCtrlWork(void *, int);
extern void setColOffsetJudgeFunc(void *, void (*)(void));
extern void *getWormIKWork(void *);
extern float iosGetCosf(float);
extern void GetMotionNodeQuaternionPos(void *, void *, int, int, int);
extern ObjLayout *GetLayoutClass(void *);
extern void *GAMEUTIL_get_player_obj(void);
extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int SkelFocusDef_WORM_HEAD1;
extern int GetSkeletonFocusNodeDirect(int);
extern void GAMEUTIL_get_node_posi_by_id(float *, void *, int);
extern void GAMEUTIL_get_local_directionZ(float *, void *);
static inline float distXZ2(float *a, float *b)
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
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
#endif
    return d;
}
extern EE_LONG *GetCollisionDBAttributeAdr(void *);
extern void *GetCollisionDBPlane(void *);
extern float GetPlaneSlopeDegree(void *);
extern void SCRExecBossPreProcess(int);
extern void SCRExecBossPostProcess(int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void updateScriptDataSystem(void *);
extern SCRDataCtrlWork *getSCRDataCtrlWork(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern void scrRunM(int);
extern GameObject *GameObject_NARGA_HEAD;
extern ScriptCtrlDef *ScriptCtrlDef_SCRNargaMouthClose;

static int nargaRealColJudge(void *collision);
static int nargaColOffsetJudge(void *col);
static void nargaMain(NargaWork *w);

void nico_nargaBossStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, SCRGetSizeOfBossWork(th) + 0x5AF3);
    ScriptCharacter *c;
    NargaWork *w;
    char *worm;
    int r;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = (NargaWork *)_SCRMallocAlign(part, sizeof(NargaWork), 0x10);
    c->work = w;
    worm = (char *)w + 0x3D20;
    r = SCRCharaInitBossWork(part, th);
    w->boss = r;
    SetScriptCharacterObjReleaseCallBackFunc(th, SCRReleaseBossWork, r);
    CharaCtrlResetCtrlStatus(th);
    w->wayAttr = 0;
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    setRealColJudgeFunc(&w->script, nargaRealColJudge);
    setRotColCheckWormCtrlWork(worm, 1);
    setObstacleWormCtrlWork(worm, 1);
    setTypeWormCtrlWork(worm, 1);
    setColOffsetJudgeFunc(worm, nargaColOffsetJudge);
    getWormIKWork(th);
    isysJumpSubThread(nargaMain, w);
}

int SCRConditionNaragaBodyRot(int a0, int a1, int a2, int a3, int t0, int t1, int t2, unsigned int *ref)
{
    Vec4 base;
    Vec4 q;
    Vec4 pos;
    Vec4 dir;
    unsigned int *list;
    int n;
    int i;
    int j;
    float c1;
    float c2;

    list = (unsigned int *)dldResolve(ref);
    n = dldCount(ref);
    c1 = iosGetCosf(0x1.4f1a6cp+1f);
    c2 = iosGetCosf(0x1.921fb4p-1f);
    GetMotionNodeQuaternionPos(q, pos, a0, *(int *)(dldResolve(list) + 8), 1);
    vu0_axisZ(base, q);
    base[1] = 0.0f;
    vu0_normalize3(base, base);
    for (i = 1; i < n; i++) {
        GetMotionNodeQuaternionPos(q, pos, a0, *(int *)(dldResolve(&list[i]) + 8), 1);
        vu0_axisZ(dir, q);
        dir[1] = 0.0f;
        vu0_normalize3(dir, dir);
        if (vu0_dot3(dir, base) < c1) {
            for (j = i + 1; j < n; j++) {
                GetMotionNodeQuaternionPos(q, pos, a0, *(int *)(dldResolve(&list[j]) + 8), 1);
                vu0_axisZ(dir, q);
                dir[1] = 0.0f;
                vu0_normalize3(dir, dir);
                if (c2 < vu0_dot3(dir, base))
                    return 1;
            }
            return 0;
        }
    }
    return 0;
}

static void nargaUpdateCamera(void *obj)
{
    Vec4 pos;
    Vec4 dir;
    ObjLayout *layout = GetLayoutClass(obj);
    void *player = GAMEUTIL_get_player_obj();
    float range;
    float offset;
    int state;

    if (player == 0) {
        layout->cameraId = 0;
        return;
    }
    offset = 10.0f;
    state = layout->cameraId;
    if (GAMEUTIL_get_riding_horse_object(player) == 0) {
        range = 30.0f;
        if (state == 10)
            range = 45.0f;
    } else {
        range = 20.0f;
        if (state == 10)
            range = 25.0f;
    }
    GAMEUTIL_get_node_posi_by_id(pos, obj, GetSkeletonFocusNodeDirect(SkelFocusDef_WORM_HEAD1));
    GAMEUTIL_get_local_directionZ(dir, obj);
    vu0_mulBy3(dir, offset);
    vu0_add3(pos, pos, dir);
    if (distXZ2(pos, GetLayoutClass(player)->worldPos) <= range * range)
        layout->cameraId = 10;
    else
        layout->cameraId = 0;
}

static int nargaRealColJudge(void *collision)
{
    return (*GetCollisionDBAttributeAdr(collision) & 0x7C000000) != 0x34000000;
}

static int nargaColOffsetJudge(void *col)
{
    unsigned EE_LONG attr = *GetCollisionDBAttributeAdr(col) & 0x7C000000;

    if (70.0f < __builtin_fabsf(GetPlaneSlopeDegree(GetCollisionDBPlane(col))))
        return 0;
    return attr == 0x34000000;
}

static void nargaMain(NargaWork *w)
{
    void *th = isysGetThisSubThread();

    while (1) {
        void *t = isysGetThisSubThread();
        SCRDataCtrlWork *work;

        SCRExecBossPreProcess(w->boss);
        CharaCtrlResetAllScriptCtrlStatus(t);
        updateScriptDataSystem(t);
        work = getSCRDataCtrlWork(th);
        if (GetCharacterClass(th)->controlMode != work->deathControlMode) {
            CharaCtrlSetOutsideScriptCtrlStatus(GameObject_NARGA_HEAD->obj,
                                                ScriptCtrlDef_SCRNargaMouthClose->status);
        } else {
            CharaCtrlResetAllScriptCtrlStatus(GameObject_NARGA_HEAD->obj);
        }
        nargaUpdateCamera(th);
        isysGetThisSubThread();
        SCRExecBossPostProcess(w->boss);
        scrRunM(1);
    }
}
