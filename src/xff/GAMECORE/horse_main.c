#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "script_ctrl_def.h"
#include "user_path.h"
#include "control_class.h"
#include "gc_global.h"
#include "gamecore/horse_work.h"
#include "object_class.h"
#include "gamecore/horse_main.h"
#ifdef TARGET_PC
#define DebugDispRadiusIndicator(a, b, c) DebugDispRadiusIndicator(a, c, b)
#endif
#include "vu0.h"

#ifdef TARGET_PC
#define PORT_horseTurnFromWall_1(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14) \
    ((int (*)(float, float, float, float, int, int, int, int, int, int, int, int, float, int, int))horseTurnFromWall)(a8, a9, a10, a11, a0, a1, a2, a3, a4, a5, a6, a7, a12, a13, a14)
#else
#define PORT_horseTurnFromWall_1 ((WallFunc)horseTurnFromWall)
#endif
#ifdef TARGET_PC
#define PORT_horseTurnInPlace_2(a0, a1, a2, a3) ((int (*)(int, int, int, float))horseTurnInPlace)(a0, a2, a3, a1)
#else
#define PORT_horseTurnInPlace_2 ((int (*)(int, float, float *, char *))horseTurnInPlace)
#endif
#ifdef TARGET_PC
#define PORT_horseTurnInPlace_3(a0, a1, a2, a3) ((int (*)(int, int, int, float))horseTurnInPlace)(a0, a2, a3, a1)
#else
#define PORT_horseTurnInPlace_3 ((int (*)(void *, float, float *, char *))horseTurnInPlace)
#endif
#ifdef TARGET_PC
#define _setNodeHPBIllegal(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, float, float, float))_setNodeHPBIllegal)(a0, a4, a5, a6, a1, a2, a3)
#endif

/* The ridden horse's script: setup, per-frame control, wall avoidance and boss fight movement. */

static void horseUpdate(HorseWork *w);
static void horseControl(int obj, char *d);
static int horseSlowDownCheck(char *a, int *b, char *c, char *d, float f);
static int horseTurnInPlace(int obj, float *in, char *d, float ang);
static int horseStopAtWall(int obj, char *geom, u_long128 *pos, int useGeom, int flag, float *p60, char *ctrl,
                           unsigned int *scr, float thr, float *outDist, float *outAng);
static int horseTurnFromWall(float f12, float f13, float f14, float f15, void *obj, void *plane, void *tgt, int skip,
                             int flag, int *out, float *slot, char *ctrl, float f16, float *outDist, float *outAng);
static int isPadIdle(void);
static int horseWallColJudge(void *surface);
static int horseWallColJudgeNoWater(void *surface);
static int horseTurnFromNearestWall(void *ctx, Geo *g1, Quad *quad, Geo *g3, int hasA, int hasB, int hasC, Slot *slot,
                                    float f0,
                                    float f1, float f2, float f3, float f4, Owner *owner, int s7, int fp);
static void getWallDistAngle(void *obj, float *dist, float *angle, float *target, float *dir);
int nico_hydeHorseByNearClip(void *a, int b);
static void horseMain(HorseWork *w);
static int edgeFinderFilter(char *a, int *b);

/* horseTurnFromNearestWall passes horseTurnFromWall its pointers first and floats last, which sets up the
   arguments in the Original's order. */
typedef int (*WallFunc)(void *, void *, void *, int, int, State *, void *, void *, float, float, float, float, float,
                        int, int);
#define WALL PORT_horseTurnFromWall_1

extern void initInterestWork(int, char *);
extern int updateInterestWork(void *, void *, int);
#ifdef TARGET_PC
#define updateInterestWork(...) (((void (*)())updateInterestWork)(__VA_ARGS__), 0)
#endif
extern int getInterestExec(int *);
extern int IsHorseCalled_withFlgOff(void *);
extern void setWallStopHorseCtrlWork(void *, int);

/* Starts the script for this thread and plays the two stage ambiences. */
void home_sound(void)
{
    scrInit(isysGetThisSubThread());
    sePlayStageEnv(SeList_st03_air_0, 0, 0);
    sePlayStageEnv(SeList_st03_wind1_0, 0, 0);
}

/* Per-frame horse script update: stamina by animation speed, floor snap after a reset, the forced-death
   collision teleport and the user path (passage work) bookkeeping. */
#define ANIMSPD(o) (GetAnimationClass(o)->motion != 0 ? GetAnimationClass(o)->motion->hpRate : 0.0f)

static void horseUpdate(HorseWork *w)
{
    struct {
        char hit[0x50];
        V4 s, e;
    } L;
    int obj = isysGetThisSubThread();
    signed char on = ((ObjCharacter *)GetCharacterClass(obj))->stepValid;
    int found;
    char *pw;
    float v;

    CharaCtrlResetAllScriptCtrlStatus(obj);
    if (ANIMSPD(obj) > 0.0f) {
        v = w->life = w->life + gcGlobalVar.animeDelta * ANIMSPD(obj);
        if (!(v <= 100.0f))
            v = 100.0f;
        w->life = v;
    } else if (ANIMSPD(obj) < 0.0f && ((ObjCharacter *)GetCharacterClass(obj))->motionChanged != 0) {
        v = w->life = w->life + ANIMSPD(obj);
        if (!(0.0f <= v))
            v = 0.0f;
        w->life = v;
    }
    if (on == 0) {
        setExecRayChkPathWork(w->script.path, 0);
    } else {
        if (w->lastStepValid == 0 && ((ObjCharacter *)GetCharacterClass(obj))->fallDown != 0) {
            L.e.q = L.s.q = *(s128 *)((ObjLayout *)GetLayoutClass(obj))->worldPos;
            L.e.f[1] += 10.0f;
            L.s.f[1] -= 10.0f;
            if (ClipCollisionDirect(L.hit, &L.s, &L.e, &gcGlobalVar.objGroups[OBJ_HORSE]) != 0)
                SetObjectGeoAndUnparent(obj, (int)((ObjLayout *)GetLayoutClass(obj))->worldQuat, L.hit + 0x40);
        }
        setExecRayChkPathWork(w->script.path, 1);
    }
    found = 0;
    if (w->advertise == 0 && ((ObjLayout *)GetLayoutClass(obj))->hasParent != 0 &&
            StageLayout_COMPULSION_DEATH_COLI != 0 &&
        StageLayout_COMPULSION_DEATH_COLI->obj == GetGeometryPointerObject(((ObjLayout *)GetLayoutClass(obj))->parentPoint)) {
        int pl = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
        if ((w->deathAreaTime += gcGlobalVar.gameDelta) > 10.0f && pl != 0 &&
            ControlMode_PLAYER_DEATH != ((ObjCharacter *)GetCharacterClass(pl))->controlMode &&
            getNearPointPosUserPathWork(w->script.path, L.hit, ((ObjLayout *)GetLayoutClass(obj))->worldPos, 2, -1) != 0) {
            found = 1;
            DebugSetObjectGeometry(obj, (int)((ObjLayout *)GetLayoutClass(obj))->worldQuat, L.hit);
        }
    } else {
        w->deathAreaTime = 0;
    }
    if (on == 0 && found != 0 && ((PathWork *)w->script.path)->mode == 0 && ((PathWork *)w->script.path)->count != 0) {
        if (((Passage *)getPassageWork(w->script.path, 0))->last != 0 &&
            getPointDataByAreaIdx(w->script.path, ((Passage *)getPassageWork(w->script.path, 0))->point,
                    ((Passage *)getPassageWork(w->script.path, 0))->area) == 0) {
            deletePassageWork(w->script.path, 0);
            if (((PathWork *)w->script.path)->count != 0) {
                do {
                    pw = getPassageWork(w->script.path, 0);
                    if (((Passage *)pw)->last == 0)
                        break;
                    if (getPointDataByAreaIdx(w->script.path, ((Passage *)pw)->point, ((Passage *)pw)->area) != 0) {
                        SetObjectGeoAndUnparent(obj, (int)((ObjLayout *)GetLayoutClass(obj))->worldQuat,
                                            getPointDataByAreaIdx(w->script.path, ((Passage *)pw)->point,
                                                    ((Passage *)pw)->area));
                        break;
                    }
                    deletePassageWork(w->script.path, 0);
                } while (((PathWork *)w->script.path)->count != 0);
            }
        }
        if (((PathWork *)w->script.path)->count != 0 && ((Passage *)getPassageWork(w->script.path, 0))->last == 0 &&
            getPathDataAddr(w->script.path, GetStageAreaNumberByPos(getPassageWork(w->script.path, 0))) == 0)
            setFreezeHorseCtrlWork(w->script.moveCtrl, 1);
    }
    updateScriptDataSystem(obj);
    w->lastStepValid = on;
    setFreezeHorseCtrlWork(w->script.moveCtrl, 0);
}

/* Allocates and initialises the ridden horse's script work, then hands over to horseMain. */
void nico_horseRStart(void)
{
    int th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x4283);
    ScriptCharacter *c;
    HorseWork *w;
    char *cc;
    int i;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, sizeof(HorseWork), 0x10);
    c->work = w;
    *(int *)&w->param = getEditWorkInitData(GetScriptClass(th)->editData);
    w->bridle = 0;
    cc = GetCharacterClass(th);
    if ((void *)((ObjCharacter *)cc)->edgeLinkDB != 0) {
        SetCollisionEdgeLinkDBFinderCollectStatus((void *)((ObjCharacter *)cc)->edgeLinkDB, 0, 0, YUnitVector,
                (void (*)(void))edgeFinderFilter, 3.0f);
        cc[0xAA0] = 1;
        cc[0xB10] = 1;
    }
    w->advertise = 0;
    initScriptDataSystem(th, GetScriptClass(th)->scriptData);
    setSearchPointMax(w->script.path, 0xF);
    *(void (**)(void))(GetCharacterClass(th) + 0xCC0) = (void (*)(void))nico_hydeHorseByNearClip;
    D_0017ABC8 = 0;
    w->lastStepValid = 1;
    w->angleFromPlayer = -1.0f;
    w->wallHeading = RO_0017D49C;
    w->escapeTime = 500.0f;
    w->life = 100.0f;
    w->stillTime = 100.0f;
    w->semiAutomatic = 0;
    w->trotShiftUp = 0;
    w->walkShiftUp = 0;
    w->avoiding = 0;
    w->hitAttr = 0;
    w->standMotion = 0;
    w->lastTurn = 0;
    w->turn = 0;
    w->turnTime = 0.0f;
    w->yawInput = 0.0f;
    for (i = 0; i < 3; i++)
        w->accelTimes[i] = RO_0017D4A0;
    w->repeatAccelTime = 0.0f;
    w->deathAreaTime = 0.0f;
    w->forcedKeys = 0;
    SetCharacterObjControlBypassFunc(th, (void (*)(void))horseControl);
    scrRunM(1);
    isysJumpSubThread((void (*)(void))horseMain, w);
}

/* Keeps the horse circling a boss: clamps the boss-local position to the given ring and aims at it. */
void SCRFuncHorseBossCircumferenceMain(int obj, float r, float lo, float hi, float yofs)
{
    struct {
        Vec4 inv[4];
        Vec4 m[4];
        Vec4 rel;
        Vec4 v;
        Vec4 out;
        Vec4 sc;
    } L;
    int e;
    SCRDataCtrlWork *w;
    ObjLayout *l;
    float rr;
    float s;
    float half;

    e = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    w = getSCRDataCtrlWork(obj);
    if (e == 0)
        return;
    l = GetLayoutClass(e);
    rr = r * l->scale[2];
    vu0_clear(L.v);
    quatPosToMatrix(L.m[0], (float *)(((ObjCharacter *)GetCharacterClass(e))->motionQuat), l->worldPos);
    vu0_invert(L.inv[0], L.m[0]);
    vu0_apply(L.rel, L.inv[0], w->playerLayout->worldPos);
    s = l->scale[2];
    lo = lo * s;
    hi = hi * s;
    if (L.rel[2] <= lo) {
        L.v[2] = lo - rr;
    } else if (hi <= L.rel[2]) {
        L.v[2] = hi + rr;
    } else if (0.0f <= L.rel[0]) {
        L.v[0] = rr;
        L.v[2] = (lo + hi) * 0.5f;
    } else {
        L.v[0] = -rr;
        L.v[2] = (lo + hi) * 0.5f;
    }
    vu0_apply(L.out, L.m[0], L.v);
    /* The union store may alias the playerLayout load, keeping it after the store. */
    ((FU *)&L.out[1])->f += yofs;
    setAttainmentPosAndDirPosAndLock(w, L.out, w->playerLayout->worldPos);
    if (GetDebugDispType() == 6) {
        half = (hi - lo) * 0.5f;
        L.sc[0] = r;
        L.sc[1] = 1.0f;
        L.sc[2] = half;
        L.sc[3] = 1.0f;
        glLoadIdentity();
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
        DebugDispRadiusIndicator(L.out, 5, 1.0f);
        glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
        iosTransMatrixF(L.m[0], L.m[0], 0.0f, 0.0f, lo + half);
        iosScaleMatrixV(L.m[0], L.m[0], L.sc);
        DebugDispBox(L.m[0], 4);
    }
}

/* Flees a boss: picks the nearest path point inside the distance and angle window, else steps straight away. */
void SCRFuncHorseEscapeFromBossMain(int id, float minDist, float maxDist, float angle)
{
    Vec4 dir;
    Vec4 best;
    Vec4 tmp;
    int boss;
    SCRDataCtrlWork *ctrl;
    ObjLayout *lay;
    PathInfo *path;
    float bestDist;
    float c;
    float d;
    int i;
    unsigned j;

    boss = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_BOSS]);
    ctrl = getSCRDataCtrlWork(id);
    if (boss == 0)
        return;
    lay = GetLayoutClass(boss);
    vu0_sub4(dir, ctrl->playerLayout->worldPos, lay->worldPos);
    dir[1] = 0.0f;
    vu0_normalize3(dir, dir);
    dir[3] = 1.0f;
    path = getPathInfo(ctrl);
    bestDist = RO_0017D4A4;
    c = iosGetCosf(angle * 0.017453293f);
    for (i = 0; i < path->n; i++) {
        unsigned *cnt = path->a[i].cnt;
        int area = *(int *)(path->a[i].area + 0x1C);

        if (cnt != 0) {
            for (j = 0; j < *cnt; j++) {
                u_long128 *pt = getPointDataByAreaIdx(ctrl, j, area);

                vu0_sub4(tmp, pt, lay->worldPos);
                d = vu0_length3(tmp);
                tmp[1] = 0.0f;
                vu0_normalize3(tmp, tmp);
                tmp[3] = 1.0f;
                if (minDist <= d && d <= maxDist && c <= vu0_dot3(dir, tmp)) {
                    if (GetDebugDispType() == 3) {
                        glLoadIdentity();
                        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
                        DebugDispRadiusIndicator(pt, 5, 1.0f);
                    }
                    if (d < bestDist) {
                        bestDist = d;
                        *(u_long128 *)best = *pt;
                    }
                }
            }
        }
    }
    if (bestDist == RO_0017D4A4) {
        vu0_scale3(dir, dir, minDist);
        vu0_add3(best, dir, lay->worldPos);
        best[3] = 1.0f;
    }
    setAttainmentPosAndDirPos(ctrl, (u_long128 *)best, ctrl->playerLayout->worldPos);
}

/* Tilts the horse's root and bones from the four leg expression points. _setNodeHPBIllegal takes its three
   angles right after the node, as in kirin_boss.c. */
void nico_horseBodyExpression(int obj)
{
    int a1;
    int a0;
    int exp;
    ObjCharacter *c;
    float fr;
    float fl;
    float rr;
    float rl;
    c = GetCharacterClass(obj);
    exp = *((int *) ((char *)c + 0x338));
    a0 = *((int *) ((char *)c + 0x358));
    a1 = *((int *) ((char *)c + 0x2E8));
    fr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_FRONT_RIGHT->bits >> 18) & 0xFFF);
    fl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_FRONT_LEFT->bits >> 18) & 0xFFF);
    rr = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_REAR_RIGHT->bits >> 18) & 0xFFF);
    rl = getexpressiondatapoint(exp, (MotRootHeightAdjustNodeDef_HORSE_REAR_LEFT->bits >> 18) & 0xFFF);
    _setRootXYZHPB(a0, a1, c->motionQuat, c->position, c->scale, ((fr + rr) - (fl + rl)) / 10.0f, (((MIN(fl, fr) * 4.0f) +
            rr) + rl) / 6.0f, ((MIN(fl, fr) - MIN(rr, rl)) * 0.25f) + (((MAX(fl, fr) * 0.5f) - MAX(rr, rl)) / 12.0f),
            ((fl + rr) - (fr + rl)) * 10.0f, ((fr + fl) - (rr + rl)) * 11.0f, 0.0f);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KOSI->node, 0.0f, (MIN(rr, rl) * (-40.0f)) + (MIN(fr, fl) * 40.0f),
            (((rl - rr) * 20.0f) - ((fl - fr) * 5.0f)) * 0.5, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_A_L->node, rr * (-5.0f), 0.0f, 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_B_L->node, 0.0f, (((rr * 30.0f) - (rl * 40.0f)) + (fr * 15.0f)) +
            (MIN(fl, fr) * 30.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_A_R->node, rl * 5.0f, 0.0f, 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_B_HIP_B_R->node, 0.0f, (((rl * 30.0f) - (rr * 40.0f)) + (fl * 15.0f)) +
            (MIN(fl, fr) * 30.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_MUNE->node, (fr - fl) * (-2.0f), ((fr + fl) - (rr + rl)) * 10.0f,
            ((fr - fl) * 10.0f) - ((rr - rl) * 5.0f), a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_KATA_L->node, (fr - fl) * 5.0f, ((fl - (fr * 0.5f)) * 20.0f) +
            (MIN(rr, rl) * 10.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_JOWAN_L->node, 0.0f, (((fr - (fl * 3.0f)) * 10.0f) + (rr * 10.0f)) +
            (rl * 7.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_KATA_R->node, (fr - fl) * 5.0f, ((fr - (fl * 0.5f)) * 20.0f) +
            (MIN(rr, rl) * 10.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_F_JOWAN_R->node, 0.0f, (((fl - (fr * 3.0f)) * 10.0f) + (rl * 10.0f)) +
            (rr * 7.0f), 0.0f, a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KUBI_A->node, (rr - rl) * 20.0f, ((rr + rl) - (fr + fl)) * 20.0f, 0.0f,
            a0, a1, c->motionQuat);
    _setNodeHPBIllegal(SkelFocusDef_HORSEBone_KUBI_B->node, (fl - fr) * 20.0f, (rr - rl) * 5.0f, 0.0f, a0, a1,
            c->motionQuat);
}

/* Horse control: filters the script controls and the stick, looks for walls ahead (objects, animals and the edge
   list) and turns the horse away from them. */
#define PRM (w->param)
#define DT gcGlobalVar.animeDelta
#define MODE (cc->controlMode)
#define SCRIPT_BITS(control) (*(unsigned EE_LONG *)&((CharaControl *)(control))->scriptBits)
#define CTRL SCRIPT_BITS(d)
#define BIT(s) (1LL << (s)->status)

#define IS_RUN(m) (ControlMode_HORSE_RUN == (m) || ControlMode_HORSE_TURN_RUN == (m))
#define ATTR(g) (nico_GetGeometryPointerAttr(g) & 0x7C000000)

static void horseControl(int obj, char *d)
{
    Vec4 hit0[5];
    Vec4 hit1[5];
    Vec4 edge[2];
    Vec4 start[3];
    Vec4 end[3];
    Vec4 dir;
    Vec4 side;
    Vec4 quat;
    int objs[32];
    Vec4 center;
    Vec4 slope;
    Vec4 target;
    float dist;
    float ang;
    float tdist;
    float tang;
    int self;
    ObjLayout *lay;
    ObjCharacter *cc;
    char *ccw;
    int keep;
    unsigned EE_LONG flags;
    char *sel;
    int hitA;
    int hitB;
    int res;
    int running;
    float *fp;
    HorseWork *w;
    int tick;
    int on;
    float turn;
    float cur;

    tick = 0;
    fp = (float *)&((CharaControl *)d)->prev;
    self = obj;
    w = GetSCRCharaAIWorkPtr(self);
    lay = GetLayoutClass(self);
    cc = GetCharacterClass(self);
    keep = 0;
    ccw = cc->anim;
    if ((int)cc->controlSource != self) {
        int n;
        unsigned int *e;
        ObjCharacter *rider;
        int i;

        maskFlags((unsigned EE_LONG *)&((CharaControl *)d)->scriptBits,
                  BIT(ScriptCtrlDef_SCRPlayerBreakDown) | BIT(ScriptCtrlDef_SCRPlayerLifeEmpty) |
                  BIT(ScriptCtrlDef_SCRPlayerWeaponChangeExec));
        n = SH_HandleCutCtrlmodeListDEFAULT.n;
        e = SH_HandleCutCtrlmodeListDEFAULT.list;
        rider = GetCharacterClass((int)cc->controlSource);
        for (i = 0; i < n; i++, e++) {
            if (rider->controlMode == (int)dldResolve(e)) {
                fp[2] = 0.0f;
                break;
            }
        }
    }
    turn = fp[2];
    if (self == (int)cc->controlSource) {
        w->runTime = 0.0f;
        w->runStartPos = *(u_long128 *)lay->worldPos;
    } else {
        int m = MODE;

        if ((ControlMode_HORSE_WALK == m || ControlMode_HORSE_RUN_N == m || ControlMode_HORSE_TURN_RUN_N == m ||
             ControlMode_HORSE_RUN == m || ControlMode_HORSE_TURN_RUN == m) &&
            *((char *)cc + 0x530) != 0) {
            w->runTime = w->runTime + DT;
        } else {
            w->runTime = 0.0f;
            w->runStartPos = *(u_long128 *)((ObjLayout *)GetLayoutClass(self))->worldPos;
        }
    }
    w->lastTurn = w->turn;
    w->turn = 0;
    if (ControlMode_HORSE_TURN_WALK != MODE && ControlMode_HORSE_TURN != MODE) {
        w->lastTurn = 0;
        w->turnTime = 0.0f;
    }
    {
        float *t = w->accelTimes;
        float zero = 0.0f;
        float off = RO_0017D4A8;
        int i;

        for (i = 2; i >= 0; i--, t++) {
            if (*t >= zero) {
                *t = *t + DT;
                if (PRM->accelWindow < *t) {
                    *t = off;
                }
            }
        }
    }
    if (((CtrlInput *)fp)->trigger34 != 0) {
        {
            float *p = &w->accelTimes[2];

            p[0] = p[-1];
            p = &w->accelTimes[1];
            p[0] = p[-1];
        }
        *(int *)&w->accelTimes[0] = 0;
    }
    if (w->accelTimes[2] != RO_0017D4A8 && w->accelTimes[2] <= PRM->accelWindow) {
        w->repeatAccelTime = PRM->repeatAccelTime;
        CTRL |= BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
    }
    if (w->repeatAccelTime > 0.0f) {
        tick = 1;
        w->repeatAccelTime = w->repeatAccelTime - DT;
    } else {
        w->repeatAccelTime = 0.0f;
    }
    if (self != (int)cc->controlSource && isPadIdle() != 0) {
        w->slowDownTime = w->slowDownTime + DT;
        if (PRM->slowDownWait < w->slowDownTime && ControlMode_HORSE_DEFAULT != MODE) {
            CTRL |= BIT(ScriptCtrlDef_SCRSlowDown);
        }
    } else {
        w->slowDownTime = 0.0f;
    }
    {
        unsigned EE_LONG mask;
        unsigned EE_LONG f = *(unsigned EE_LONG *)&w->forcedKeys;

        if (f != 0) {
            keep = 1;
            mask = BIT(ScriptCtrlDef_SCRHorseTired) |
                   BIT(ScriptCtrlDef_SCRHorseStand1) |
                   BIT(ScriptCtrlDef_SCRHorseStand2) |
                   BIT(ScriptCtrlDef_SCRHorseStand3) |
                   BIT(ScriptCtrlDef_SCRHorseStand4) |
                   BIT(ScriptCtrlDef_SCRHorseStand5) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnRight) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnLeft) |
                   BIT(ScriptCtrlDef_SCRHorseSightOnTurnNone) |
                   BIT(ScriptCtrlDef_SCRHorseKicked) |
                   BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
            CTRL |= f;
            w->forcedKeys = 0;
            if ((CTRL & ~mask) == 0) {
                keep = 0;
            }
        }
    }
    if (self != (int)cc->controlSource) {
        if (IS_RUN(MODE)) {
            float s = fp[2];

            if (fabsf(s) > 0.3) {
                float k = 1.4285714f;
                float a = 0.0f;
                float b = 0.0f;

                if (s > 0.3)
                    a = s - 0.3;
                else if (s < -0.3)
                    a = s - -0.3;
                a = a * k;
                if (w->yawInput > 0.3)
                    b = w->yawInput - 0.3;
                else if (w->yawInput < -0.3)
                    b = w->yawInput - -0.3;
                a = getValueInterp(b * k, a, PRM->yawFilter, DT) / k;
                if (a > 0.0f)
                    a = a + 0.3;
                else if (a < 0.0f)
                    a = a + -0.3;
                turn = a;
            } else {
                turn = getValueInterp(w->yawInput, 0.0f, PRM->yawFilter, DT);
            }
            turn = maxf(turn, -1.0f);
            turn = minf(turn, 1.0f);
        }
        if (IS_RUN(MODE) && tick == 0) {
            float lim = cc->rateMax * PRM->overSpeedRate;

            if (lim < ((MotionState *)ccw)->rate) {
                CTRL |= BIT(ScriptCtrlDef_SCRSlowDown);
            } else if (((CtrlInput *)fp)->on38 != 0 && lim - 0.01f < ((MotionState *)ccw)->rate) {
                ((CtrlInput *)fp)->trigger34 = 0;
                ((CtrlInput *)fp)->on38 = 0;
                *(int *)&((CtrlInput *)fp)->hold3C = 0;
                ((CtrlInput *)fp)->release40 = 0;
                *(int *)&((CtrlInput *)fp)->last44 = 0;
                *(int *)(fp + 1) = 0;
            }
        }
    }
    {
        ObjCharacter *cc2 = GetCharacterClass(self);
        unsigned int *list = *(unsigned int **)&cc2->controlMode;
        int pass;

        if (list != 0) {
            int n = dldCount(list);
            char *e = dldResolve(list);
            int i;

            sel = 0;
            flags = CTRL | ((CharaControl *)d)->outsideBits;
            for (i = 0; i < n; i++, e += 0x10) {
                int r = CheckControlDef(self, cc2, d, e);

                if (checkScriptControlDef(flags, dldResolve((unsigned int *)(e + 4)), r,
                                          dldResolve((unsigned int *)(e + 8))) > 0) {
                    char *k = dldResolve((unsigned int *)(e + 8));

                    if (k != MotOriKind_TURN && k != MotOriKind_GLOBAL_XP && k != MotOriKind_GLOBAL_XM &&
                        k != MotOriKind_GLOBAL_ZP && k != MotOriKind_GLOBAL_ZM && k != MotOriKind_SLOPEHEAD_TURN &&
                        k != MotOriKind_WINDDIR && k != MotOriKind_WINDINVDIR && k != MotOriKind_ADD_ROOTPOS_OFFSET &&
                        k != MotOriKind_SLOPETAIL_TURN && k != MotOriKind_RADICON_TURN &&
                        k != MotOriKind_RADICON_TURN_INVERSE && k != MotOriKind_MOTPLAYSPEEDUP &&
                        k != MotOriKind_MOTPLAYSPEEDDOWN && k != MotOriKind_MOTPLAYSPEEDDOWN2 &&
                        k != MotOriKind_AIRRESIST_MOVE && k != MotOriKind_SLIP && k != MotOriKind_NOCLIMBABLESLIP &&
                        k != MotOriKind_SLIP && k != MotOriKind_CTRLCHANGE && k != MotOriKind_WALLAVOIDTURN &&
                        k != MotOriKind_WALLATTACKTURN) {
                        sel = k != MotOriKind_CURRENTOBJECTSELECTOR ? e : sel;
                    }
                }
            }
            if (ControlMode_HORSE_WALK == MODE || ControlMode_HORSE_TURN_WALK == MODE) {
                if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp) {
                    w->walkShiftUp = 1;
                } else if (w->walkShiftUp != 0) {
                    CTRL |= BIT(ScriptCtrlDef_SCRHorseShiftUp);
                }
            } else {
                w->walkShiftUp = 0;
            }
            if (ControlMode_HORSE_RUN_N == MODE || ControlMode_HORSE_TURN_RUN_N == MODE) {
                if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp) {
                    w->trotShiftUp = 1;
                } else if (w->trotShiftUp != 0) {
                    CTRL |= BIT(ScriptCtrlDef_SCRHorseShiftUp);
                }
            } else {
                w->trotShiftUp = 0;
            }
            pass = 0;
            if (w->advertise != 0) {
                char *pw = getPassageWork(w->script.path, 0);

                if (pw != 0) {
                    char *ln = getLineDataByAreaIdx(w->script.path, ((Passage *)pw)->line, ((Passage *)pw)->area);

                    if (ln != 0) {
                        if (*(short *)(ln + 0x10) == 1 || *(short *)(ln + 0x12) == 1) {
                            pass = 1;
                        } else if (*(short *)(ln + 0x10) == 2 || *(short *)(ln + 0x12) == 2) {
                            pass = 2;
                        }
                    }
                }
            }
            if (lay->hasParent != 0) {
                char *g = (char *)lay + 0xC0;

                if (ATTR(g) == 0x08000000 || pass == 1) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        horseSlowDownCheck(ccw, (int *)fp, sel, d, PRM->groundMaxSpeed[0]);
                        ((CtrlInput *)fp)->trigger34 = 0;
                        w->walkShiftUp = 0;
                        CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                        CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                    }
                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                    if (sel != 0 && dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseDash) {
                        CTRL |= BIT(ScriptCtrlDef_SCRHorseNeigh);
                    }
                } else if (ATTR(g) == 0x0C000000 || pass == 2) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        horseSlowDownCheck(ccw, (int *)fp, sel, d, PRM->groundMaxSpeed[1]);
                        if (ControlMode_HORSE_RUN_N == MODE || ControlMode_HORSE_TURN_RUN_N == MODE ||
                            ControlMode_HORSE_RUN == MODE || ControlMode_HORSE_TURN_RUN == MODE) {
                            ((CtrlInput *)fp)->trigger34 = 0;
                            w->trotShiftUp = 0;
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                            CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                        }
                    }
                } else if (ATTR(g) == 0x10000000) {
                    if (ControlMode_HORSE_DEFAULT != MODE && ControlMode_HORSE_TURN != MODE) {
                        horseSlowDownCheck(ccw, (int *)fp, sel, d, PRM->groundMaxSpeed[2]);
                    }
                }
                if ((ATTR(g) == 0x08000000 || ATTR(g) == 0x0C000000) && sel != 0) {
                    ScriptCtrlDef *k = (ScriptCtrlDef *)dldResolve((unsigned int *)(sel + 4));

                    if (k == ScriptCtrlDef_SCRDash) {
                        CTRL &= ~BIT(k);
                    }
                }
            }
            {
                if (keep != 0 || (self == (int)cc->controlSource && w->semiAutomatic == 0)) {
                    fp[2] = turn;
                    w->yawInput = turn;
                    w->avoiding = 0;
                    return;
                }
                hitA = 0;
                hitB = 0;
                res = 0;
                running = 0;
                {
                    register int m REGPIN("$5") = MODE;

                    if (IS_RUN(m))
                        running = 1;
                }
                GetMotionNodeQuaternionPos(quat, dir, self, cc->rootNode, 1);
                quatDir(dir, quat);
                if (dir[1] < 0.0f || PHMotionKind_HORSE_DASH_START == *(int *)cc->anim) {
                    dir[1] = 0.0f;
                    vu0_normalize3(dir, dir);
                }
                vu0_cross(side, dir, YUnitVector);
                vu0_normalize3(side, side);
                vu0_scale3(side, side, PRM->halfWidth);
                side[3] = 0.0f;
                *(u_long128 *)start[0] = *(u_long128 *)lay->worldPos;
                vu0_scale3(end[0], dir, PRM->runWall.avoidDist);
                vu0_add3(end[0], end[0], lay->worldPos);
                end[0][3] = 1.0f;
                *(u_long128 *)start[1] = *(u_long128 *)start[0];
                *(u_long128 *)end[1] = *(u_long128 *)end[0];
                *(u_long128 *)start[2] = *(u_long128 *)start[0];
                *(u_long128 *)end[2] = *(u_long128 *)end[0];
                vu0_add4(start[1], start[1], side);
                vu0_add4(end[1], end[1], side);
                vu0_sub4(start[2], start[2], side);
                vu0_sub4(end[2], end[2], side);
                {
                    float half = PRM->runWall.avoidDist * 0.5f;
                    float r = vu0_sqrt(PRM->halfWidth * PRM->halfWidth + half * half);
                    float rad;
                    void *cb;
                    void *cb3;
                    int cnt;
                    int i;
                    int hit;
                    int hit3;

                    vu0_scale3(center, dir, half);
                    vu0_add3(center, center, start[0]);
                    rad = r * 1.05f;
                    center[3] = 1.0f;
                    cnt = collectObjs(&gcGlobalVar.collisionGroups[OBJ_HORSE], objs, 32, center, rad);
                    cb = horseWallColJudgeNoWater;
                    cb3 = horseWallColJudge;
                    for (i = 0; i < 3; i++) {
                        hit = 0;
                        if (cnt > 0) {
                            hit = ClipCollisionDirectCallBackObjAry(hit0, start[i], end[i], objs, cnt, 0, 0, 0,
                                                                    cb, 0);
                        } else if (cnt < 0) {
                            hit = ClipCollisionDirectCallBack(hit0, start[i], end[i], &gcGlobalVar.collisionGroups[OBJ_HORSE], 0,
                                    0, 0,
                                                              cb, 0);
                        }
                        if (running && hit && (GetGeometryPointerCharColAttr(hit0) & 0x7C000000) == 0x04000000) {
                            HorseParam *pr;

                            GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(slope, hit0);
                            pr = PRM;
                            if (fabsf(GetTurnYAngleFromGlobalDir(slope, dir)) < pr->slopeAngle) {
                                hit = 0;
                            }
                        }
                        if (hit) {
                            hitA = i + 1;
                            break;
                        }
                    }
                    hit3 = ClipCollisionDirectCallBack(hit1, start[0], end[0], &gcGlobalVar.collisionGroups[OBJ_HORSE], 0, 0, 0,
                                                       cb3, 0);
                    if (running && hit3 && (GetGeometryPointerCharColAttr(hit1) & 0x7C000000) == 0x04000000) {
                        HorseParam *pr;

                        GetGeometryPointerSurfaceYTopZMinusPlaneCoordQuaternion(slope, hit1);
                        pr = PRM;
                        if (fabsf(GetTurnYAngleFromGlobalDir(slope, dir)) < pr->slopeAngle) {
                            hit3 = 0;
                        }
                    }
                    ReconstructCollisionEdgeLinkDBVWallFinder(cc->edgeLinkDB, cc->finder);
                    for (i = 0; i < 3; i++) {
                        if (ClipEdgeLinkDBFinder(edge, start[i], end[i], cc->edgeLinkDB, 3.0f) != 0) {
                            hitB = i + 1;
                            break;
                        }
                    }
                    if (hitA != 0 || hitB != 0 || hit3 != 0) {
                        int slip = 0;
                        int m;

                        if (hitA != 0 && ((nico_GetGeometryPointerAttr(hit0) & 0xF80000000LL) == 0x200000000LL ||
                                          (nico_GetGeometryPointerAttr(hit0) & 0xF80000000LL) == 0xB80000000LL)) {
                            slip = 1;
                        }
                        m = MODE;
                        if (ControlMode_HORSE_DEFAULT == m || ControlMode_HORSE_TURN == m) {
                            if (sel != 0 &&
                                (dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRAccel ||
                                 dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseShiftUp ||
                                 dldResolve((unsigned int *)(sel + 4)) == (char *)ScriptCtrlDef_SCRHorseSuperShiftUp)) {
                                if (horseStopAtWall(self, (char *)hit0, (u_long128 *)edge, hitA, hitB, fp, d,
                                        (unsigned int *)sel, PRM->standWallDist, &dist, &ang) != 0) {
                                    ((CtrlInput *)fp)->trigger34 = 0;
                                    ((CtrlInput *)fp)->on38 = 0;
                                    *(int *)&((CtrlInput *)fp)->hold3C = 0;
                                    ((CtrlInput *)fp)->release40 = 0;
                                    *(int *)&((CtrlInput *)fp)->last44 = 0;
                                    res = 1;
                                    *(int *)(fp + 1) = 0;
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                                } else if (dist < PRM->cancelDist && PRM->cancelAngle < fabsf(ang * 57.29578f)) {
                                    CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                }
                            }
                        } else if (ControlMode_HORSE_WALK == m || ControlMode_HORSE_TURN_WALK == m) {
                            if (slip != 0) {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->walkSlipWall.avoidDist, PRM->walkSlipWall.touchDist,
                                    PRM->walkSlipWall.stopDist, PRM->walkSlipWall.stopAngle, PRM->slipWallStopDist,
                                    (Owner *)d, (int)&dist, (int)&ang);
                            } else {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->walkWall.avoidDist, PRM->walkWall.touchDist,
                                    PRM->walkWall.stopDist, PRM->walkWall.stopAngle, PRM->wallStopDist, (Owner *)d,
                                    (int)&dist, (int)&ang);
                            }
                            if (sel != 0 &&
                                dldResolve((unsigned int *)(sel + 4)) != (char *)ScriptCtrlDef_SCRHorseDash &&
                                dldResolve((unsigned int *)(sel + 4)) != (char *)ScriptCtrlDef_SCRDash && res == 1 &&
                                dist < PRM->cancelDist && PRM->cancelAngle < fabsf(ang * 57.29578f)) {
                                ((CtrlInput *)fp)->trigger34 = 0;
                                ((CtrlInput *)fp)->on38 = 0;
                                *(int *)&((CtrlInput *)fp)->hold3C = 0;
                                ((CtrlInput *)fp)->release40 = 0;
                                *(int *)&((CtrlInput *)fp)->last44 = 0;
                                *(int *)(fp + 1) = 0;
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseShiftUp);
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseRepeateAccele);
                                CTRL &= ~BIT(ScriptCtrlDef_SCRHorseKicked);
                            }
                        } else if (ControlMode_HORSE_RUN_N == m || ControlMode_HORSE_TURN_RUN_N == m) {
                            if (slip != 0) {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->trotSlipWall.avoidDist, PRM->trotSlipWall.touchDist,
                                    PRM->trotSlipWall.stopDist, PRM->trotSlipWall.stopAngle, PRM->slipWallStopDist,
                                    (Owner *)d, (int)&dist, (int)&ang);
                            } else {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->trotWall.avoidDist, PRM->trotWall.touchDist,
                                    PRM->trotWall.stopDist, PRM->trotWall.stopAngle, PRM->wallStopDist, (Owner *)d,
                                    (int)&dist, (int)&ang);
                            }
                        } else if (ControlMode_HORSE_RUN == m || ControlMode_HORSE_TURN_RUN == m ||
                                   ControlMode_HORSE_RUN_STOP == m || ControlMode_HORSE_RUN_STOP_TURN == m) {
                            if (PHMotionKind_HORSE_DASH_START == *(int *)cc->anim) {
                                float *plane = 0;

                                if (hitB != 0) {
                                    plane = edge[1];
                                    *(u_long128 *)target = *(u_long128 *)edge[0];
                                } else if (hitA != 0) {
                                    *(u_long128 *)target = *(u_long128 *)hit0[4];
                                    plane = GetGeometryPointerSurfacePlane(hit0);
                                }
                                if (plane != 0) {
                                    float lim = cc->wallSlope * 57.29578f;

                                    if (lim <= fabsf(GetPlaneSlopeDegree(plane))) {
                                        HorseParam *pr;

                                        getWallDistAngle((void *)self, &tdist, &tang, target, plane);
                                        pr = PRM;
                                        if (tdist < pr->dashWallDist) {
                                            float a = pr->dashWallAngle * 0.017453293f;
                                            float lo = a + -3.1415926f;

                                            if (tang <= lo || 3.1415926f - a <= tang) {
                                                int right = 0;

                                                if (fabsf(fp[2]) <= pr->yawDeadZone) {
                                                    if (lo <= tang) {
                                                        right = 1;
                                                    }
                                                    if (right) {
                                                        CTRL |= BIT(ScriptCtrlDef_SCRFastR);
                                                        res = 1;
                                                    } else {
                                                        CTRL |= BIT(ScriptCtrlDef_SCRFastL);
                                                        res = 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                            if (res != 0) {
                                goto done;
                            }
                            if (slip != 0) {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->runSlipWall.avoidDist, PRM->runSlipWall.touchDist,
                                    PRM->runSlipWall.stopDist, PRM->runSlipWall.stopAngle, PRM->slipWallStopDist,
                                    (Owner *)d, (int)&dist, (int)&ang);
                            } else {
                                res = horseTurnFromNearestWall((void *)self, (Geo *)hit0, (Quad *)edge, (Geo *)hit1,
                                                               hitA, hitB,
                                    hit3, (Slot *)fp, PRM->runWall.avoidDist, PRM->runWall.touchDist,
                                    PRM->runWall.stopDist, PRM->runWall.stopAngle, PRM->wallStopDist, (Owner *)d,
                                    (int)&dist, (int)&ang);
                            }
                        }
                    }
                }
                if (res == 0) {
                    register float yaw REGPIN("$f3") = w->wallHeading;

                    if (yaw != RO_0017D4AC) {
                        if (PRM->yawDeadZone <= fabsf(cur = fp[2]) ||
                            (CTRL & (BIT(ScriptCtrlDef_SCRGoR) | BIT(ScriptCtrlDef_SCRGoL))) != 0) {
                            w->wallHeading = RO_0017D4AC;
                            yaw = RO_0017D4AC;
                        }
                        if (yaw != RO_0017D4AC) {
                            float da;

                            quatDir(target, cc->motionQuat);
                            target[1] = 0.0f;
                            vu0_normalize3(target, target);
                            da = adjustAnglePI(w->wallHeading - iosGetATan2fExact(target[0], target[2]));
                            if (PORT_horseTurnInPlace_2(self, da, fp, d) == 0) {
                                if (ControlMode_HORSE_TURN_WALK == MODE) {
                                    res = 3;
                                    CTRL |= BIT(ScriptCtrlDef_SCRGoF);
                                }
                            } else {
                                res = 3;
                            }
                        }
                    }
                }
                if (res != 0) {
                    goto done;
                }
                on = w->avoiding;
                if (on != 0) {
                    if (fabsf(w->yawInput) < 0.3 || PRM->yawDeadZone < fabsf(cur = fp[2])) {
                        w->avoiding = 0;
                        on = 0;
                        cur = fp[2];
                    }
                }
                if (on == 0) {
                    fp[2] = turn;
                    cur = turn;
                }
                goto end;
            done:
                w->avoiding = 1;
            }
        }
    }
    cur = fp[2];
end:
    w->yawInput = cur;
}

/* Horse slow-down script condition: below the speed threshold, cancels any accelerate/dash/shift-up request
   (zeroing the input fields and clearing the shift-up, repeat-accelerate and kicked control bits) and sets the
   slow-down bit. The 64-bit control word goes through a long/int union so it may alias the int stores before it,
   which keeps its load after them. */
static int horseSlowDownCheck(char *a, int *b, char *c, char *d, float f)
{
    unsigned int *h;

    if (f < *(float *)(a + 0x1C)) {
        if (c != 0) {
            h = (unsigned int *)(c + 4);
            if (dldResolveVolatile(h) == (char *)ScriptCtrlDef_SCRAccel ||
                    dldResolveVolatile(h) == (char *)ScriptCtrlDef_SCRHorseDash
                || dldResolveVolatile(h) == (char *)ScriptCtrlDef_SCRDash ||
                        dldResolveVolatile(h) == (char *)ScriptCtrlDef_SCRHorseShiftUp
                || dldResolveVolatile(h) == (char *)ScriptCtrlDef_SCRHorseSuperShiftUp) {
                b[13] = 0;
                b[14] = 0;
                b[15] = 0;
                b[16] = 0;
                b[17] = 0;
                b[1] = 0;
                ((LI *)&((CharaControl *)d)->scriptBits)->l &= ~(1LL << ScriptCtrlDef_SCRHorseShiftUp->status);
                ((LI *)&((CharaControl *)d)->scriptBits)->l &= ~(1LL << ScriptCtrlDef_SCRHorseRepeateAccele->status);
                ((LI *)&((CharaControl *)d)->scriptBits)->l &= ~(1LL << ScriptCtrlDef_SCRHorseKicked->status);
            }
        }
        ((LI *)&((CharaControl *)d)->scriptBits)->l |= 1LL << ScriptCtrlDef_SCRSlowDown->status;
        return 1;
    }
    return 0;
}

/* Horse turn input: picks a GoR/GoL script control bit from the turn angle, with a hold timer (turnTime) before
   reversing direction. The work fields go through an int/float union so the store of turn keeps its place before
   the gcGlobalVar float load. */
#define WU(m) (((LI *)&w->m)->i)
#define WFU(m) (((LI *)&w->m)->f)
#define CTRLU (((LI *)&((CharaControl *)d)->scriptBits)->l)

static int horseTurnInPlace(int obj, float *in, char *d, float ang)
{
    HorseWork *w;
    ObjCharacter *cc;
    char *p;
    float r;
    float thr;
    GcGlobalVar *g;
    float thr2;

    w = GetSCRCharaAIWorkPtr(obj);
    cc = GetCharacterClass(obj);
    p = *(char **)(cc->anim);
    if (!(CTRLU & (BIT(ScriptCtrlDef_SCRGoR) | BIT(ScriptCtrlDef_SCRGoL)))) {
        if ((float)((MotionDef *)p)->turnSpeed != 0.0f) {
            g = &gcGlobalVar;
            thr = 0.008726647f;
            r = calcProgRotRatio(ang, (float)((MotionDef *)p)->turnSpeed * 0.017453294f, g->animeDelta,
                                 cc->turnRate * 0.017453294f, ((MotionDef *)p)->turnTime);
            if (r != 0.0f) {
                WU(turn) = 0;
                if (thr < ang) {
                    if (fabsf(in[2]) <= w->param->yawDeadZone && in[2] <= r) {
                        if (WU(lastTurn) == 2 && WFU(turnTime) < 2.0f) {
                            WU(turn) = WU(lastTurn);
                            WFU(turnTime) = WFU(turnTime) + g->gameDelta;
                        } else {
                            WFU(turnTime) = 0.0f;
                            WU(turn) = 1;
                        }
                    }
                } else if (ang < -thr) {
                    if (fabsf(in[2]) <= w->param->yawDeadZone && -r <= in[2]) {
                        if (WU(lastTurn) == 1 && WFU(turnTime) < 2.0f) {
                            WU(turn) = WU(lastTurn);
                            WFU(turnTime) = WFU(turnTime) + g->gameDelta;
                        } else {
                            WFU(turnTime) = 0.0f;
                            WU(turn) = 2;
                        }
                    }
                }
                if (WU(turn) == 1) {
                    CTRLU |= BIT(ScriptCtrlDef_SCRGoR);
                    CTRLU &= ~BIT(ScriptCtrlDef_SCRGoL);
                    in[2] = r;
                } else if (WU(turn) == 2) {
                    CTRLU |= BIT(ScriptCtrlDef_SCRGoL);
                    CTRLU &= ~BIT(ScriptCtrlDef_SCRGoR);
                    in[2] = -r;
                }
                return 1;
            }
        } else if (ControlMode_HORSE_TURN_WALK == cc->controlMode) {
            WU(turn) = 0;
            thr2 = 0.052359876f;
            if (thr2 < ang) {
                if (fabsf(in[2]) <= w->param->yawDeadZone) {
                    if (WU(lastTurn) == 2 && WFU(turnTime) < 2.0f) {
                        WU(turn) = WU(lastTurn);
                        WFU(turnTime) = WFU(turnTime) + gcGlobalVar.gameDelta;
                    } else {
                        WFU(turnTime) = 0.0f;
                        WU(turn) = 1;
                    }
                }
            } else if (ang < -thr2) {
                if (fabsf(in[2]) <= w->param->yawDeadZone) {
                    if (WU(lastTurn) == 1 && WFU(turnTime) < 2.0f) {
                        WU(turn) = WU(lastTurn);
                        WFU(turnTime) = WFU(turnTime) + gcGlobalVar.gameDelta;
                    } else {
                        WFU(turnTime) = 0.0f;
                        WU(turn) = 2;
                    }
                }
            }
            if (WU(turn) == 1) {
                CTRLU |= BIT(ScriptCtrlDef_SCRGoR);
                CTRLU &= ~BIT(ScriptCtrlDef_SCRGoL);
                in[2] = 1.0f;
                return 1;
            }
            if (WU(turn) == 2) {
                CTRLU |= BIT(ScriptCtrlDef_SCRGoL);
                CTRLU &= ~BIT(ScriptCtrlDef_SCRGoR);
                in[2] = -1.0f;
                return 1;
            }
        }
    }
    WFU(wallHeading) = RO_0017D4E8;
    return 0;
}

/* Wall ahead while walking: if the slope is steep enough, sets StopL/StopR by the side of the wall normal (with
   the same hold timer as horseTurnInPlace) and returns 1. */
static int horseStopAtWall(int obj, char *geom, u_long128 *pos, int useGeom, int flag, float *p60, char *ctrl,
        unsigned int *scr,
                  float thr, float *outDist, float *outAng)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(obj);
    ObjCharacter *cc = GetCharacterClass(obj);
    ObjLayout *lc = GetLayoutClass(obj);
    struct {
        Vec4 p, v, m[4];
    } L;
    float *plane;
    float dist, ang, r;
    int st;

    if (flag != 0) {
        *(u_long128 *)L.p = *pos;
        plane = (float *)(pos + 1);
    } else if (useGeom != 0) {
        *(u_long128 *)L.p = *(u_long128 *)(geom + 0x40);
        plane = GetGeometryPointerSurfacePlane(geom);
    } else {
        goto ret0;
    }
    if (!(cc->wallSlope * 57.29578f <= __builtin_fabsf(GetPlaneSlopeDegree(plane))))
        return 0;
    dist = vdist(lc->worldPos, L.p);
    *(u_long128 *)L.v = *(u_long128 *)plane;
    ((FU *)&L.v[1])->f = 0;
    vecNormalizePinned(L.v, L.v);
    quatToMatrixPinned(L.m[0], (float *)(cc->motionQuat));
    {
        register float *z REGPIN("$2") = L.m[3];
#ifdef TARGET_PC
        {
            EeReg o0 = EE_REG(z);
            vu0_store(EE_ADDR(o0, 0x0), 0);
        }
#else
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(z));
#endif
    }
    matInversePinned(L.m[0], L.m[0]);
    matApplyPinned(L.v, L.m[0], L.v);
    ang = iosGetATan2fExact(L.v[0], L.v[2]);
    ((FU *)outDist)->f = dist;
    *outAng = ang;
    if (!(dist < thr))
        goto ret0;
    ai->turn = 0;
    if (scr != 0 && dldResolve(scr + 1) == (char *)ScriptCtrlDef_SCRHorseDash)
        goto stm;
    r = p60[2];
    if (__builtin_fabsf(r) <= ai->param->yawDeadZone) {
    stm:
        st = ai->lastTurn;
        if (0 <= ang) {
            if (st == 2 && ai->turnTime < 2.0f) {
                ai->turn = 2;
                goto add;
            } else {
                ai->turnTime = 0;
                ai->turn = 1;
            }
        } else {
            if (st == 1 && ai->turnTime < 2.0f) {
                ai->turn = 1;
            add:
                ai->turnTime += gcGlobalVar.gameDelta;
            } else {
                ai->turnTime = 0;
                ai->turn = 2;
            }
        }
        p60[2] = 0;
    } else {
        if (0 < r) {
            ai->turnTime = 0;
            ai->turn = 1;
        } else {
            ai->turnTime = 0;
            ai->turn = 2;
        }
    }
    if (ai->turn == 1) {
        SCRIPT_BITS(ctrl) |= 1LL << ScriptCtrlDef_SCRStopR->status;
        SCRIPT_BITS(ctrl) &= ~(1LL << ScriptCtrlDef_SCRStopL->status);
    } else {
        SCRIPT_BITS(ctrl) |= 1LL << ScriptCtrlDef_SCRStopL->status;
        SCRIPT_BITS(ctrl) &= ~(1LL << ScriptCtrlDef_SCRStopR->status);
    }
    return 1;
ret0:
    return 0;
}

/* Handles a wall at distance *outDist and angle *outAng: sets the wall stop or touch control bits, and when it
   reacts, records the new heading (wallHeading) and turns towards it. */
#define CTRLBIT(d, def) ((int)(((d) >> (def)->status) & 1))
#define DEG 0.017453293f
static int horseTurnFromWall(float f12, float f13, float f14, float f15, void *obj, void *plane, void *tgt, int skip,
        int flag, int *out, float *slot, char *ctrl, float f16, float *outDist, float *outAng)
{
    Vec4 v;
    float dist;
    float ang;
    HorseWork *ai = GetSCRCharaAIWorkPtr((int)obj);
    ObjCharacter *cc = GetCharacterClass((int)obj);
    float r;
    float a;
    float s;
    float t;
    float lo;
    int hit;

    *out = 0;
    if (flag == 0)
        skip = 1;
    if (!(cc->wallSlope * 57.29578f <= __builtin_fabsf(GetPlaneSlopeDegree(plane))))
        return 0;
    hit = 0;
    r = ai->param->wallAngle;
    if (skip != 0)
        r = 0;
    getWallDistAngle(obj, &dist, &ang, tgt, plane);
    if (0 <= ang)
        a = ang - (1.5707963f - r * DEG);
    else
        a = ang + (1.5707963f - r * DEG);
    *outDist = dist;
    *outAng = a;
    if (skip == 0) {
        if (dist < f16 || 0.29999999f <= ai->runTime) {
            unsigned EE_LONG d;
            int right;

            d = SCRIPT_BITS(ctrl);
            if (CTRLBIT(d, ScriptCtrlDef_SCRGoR))
                right = 1;
            else if (CTRLBIT(d, ScriptCtrlDef_SCRGoL))
                right = 0;
            else {
                s = slot[2];
                if (__builtin_fabsf(s) <= ai->param->yawDeadZone) {
                    if (0 < ang)
                        right = 1;
                    else
                        right = 0;
                } else {
                    if (0 <= s)
                        right = 1;
                    else
                        right = 0;
                }
            }
            if (right != 0) {
                hit = 1;
                SCRIPT_BITS(ctrl) = d | (1LL << ScriptCtrlDef_SCRHorseWallStopR->status);
                *out = hit;
            } else {
                hit = 1;
                SCRIPT_BITS(ctrl) = d | (1LL << ScriptCtrlDef_SCRHorseWallStopL->status);
                *out = hit;
            }
        } else if (dist <= f14) {
            t = f15 * DEG;
            lo = t + -3.1415926f;
            if (ang <= lo || 3.1415926f - t <= ang) {
                unsigned EE_LONG d;
                int right;

                d = SCRIPT_BITS(ctrl);
                right = 0;
                if (CTRLBIT(d, ScriptCtrlDef_SCRGoR))
                    right = 1;
                else if (!CTRLBIT(d, ScriptCtrlDef_SCRGoL)) {
                    s = slot[2];
                    if (__builtin_fabsf(s) <= ai->param->yawDeadZone) {
                        if (lo <= ang)
                            right = 1;
                    } else {
                        if (0 <= s)
                            right = 1;
                    }
                }
                if (right != 0) {
                    hit = 1;
                    SCRIPT_BITS(ctrl) = d | (1LL << ScriptCtrlDef_SCRHorseWallStopR->status);
                    *out = hit;
                } else {
                    hit = 1;
                    SCRIPT_BITS(ctrl) = d | (1LL << ScriptCtrlDef_SCRHorseWallStopL->status);
                    *out = hit;
                }
            }
        }
    }
    if (dist <= f12 && hit == 0) {
        hit = 1;
        if (skip == 0 && dist <= f13) {
            float u = ai->param->touchAngle * DEG;

            if (u < a) {
                SCRIPT_BITS(ctrl) |= 1LL << ScriptCtrlDef_SCRHorseTouchWallR->status;
                *out = hit;
            } else if (a < -u) {
                SCRIPT_BITS(ctrl) |= 1LL << ScriptCtrlDef_SCRHorseTouchWallL->status;
                *out = hit;
            }
        }
    }
    if (hit != 0) {
        quatDir(v, cc->motionQuat);
        v[1] = 0;
        vu0_normalize3(v, v);
        ai->wallHeading = adjustAnglePI(iosGetATan2fExact(v[0], v[2]) + a);
        /* the angle goes second here, which sets up f12 before a1 */
        PORT_horseTurnInPlace_3(obj, a, slot, ctrl);
    }
    {
        /* Reading f again on the fall-through makes gcc annul the delay slot, as in the Original. */
        register int f REGPIN("$2") = flag;

        if (f == 0) {
            ASM_BARRIER("" : : "r"(f));
            ai->wallHeading = RO_0017D4EC;
        }
    }
    return hit;
}

#define FABS(x) ((x) < 0.0f ? -(x) : (x))
#define DEADZONE(v, lim, dead) \
    { \
        float r_; \
 \
        if (!(FABS(v) < (dead))) \
            r_ = ((v) < 0.0f ? -1.0f : 1.0f) * ((FABS(v) - (dead)) * ((lim) / ((lim) - (dead)))); \
        else \
            r_ = 0.0f; \
        (v) = r_; \
    }

/* Dead zone of 0.4 around the centre of a stick, per axis in proportion to its direction. */
#define STICK(x, y) \
    { \
        float len = (x) * (x) + (y) * (y); \
 \
        if (len < 0.15999997f) { \
            (y) = (x) = 0.0f; \
        } else { \
            float m = vu0_sqrt(len); \
            float s = 1.0f / m; \
            float nx, ny; \
 \
            nx = (x) * s; \
            ny = (y) * s; \
            if (m > 1.0f) { \
                (x) = nx; \
                (y) = ny; \
            } else { \
                float lx_ = FABS(nx); \
                float ly_ = FABS(ny); \
                float dedx = lx_ * 0.4f; \
                float dedy = ly_ * 0.4f; \
 \
                DEADZONE((x), lx_, dedx) \
                DEADZONE((y), ly_, dedy) \
            } \
        } \
    }

#define BTN(o) padOn(gcGlobalVar.button[((o) - 0x314) / 4])

/* Returns 1 while the pad is idle: none of the ten game buttons held and both sticks centred. */
static int isPadIdle(void)
{
    float lx, ly, rx, ry;

    lx = -((float)padManagerData.lx / 127.5f - 1.0f);
    ly = -((float)padManagerData.ly / 127.5f - 1.0f);
    rx = -((float)padManagerData.rx / 127.5f - 1.0f);
    ry = -((float)padManagerData.ry / 127.5f - 1.0f);
    STICK(lx, ly)
    STICK(rx, ry)
    if (!(BTN(0x314) || BTN(0x318) || BTN(0x31C) || BTN(0x320) ||
          BTN(0x324) || BTN(0x328) || BTN(0x32C) || BTN(0x330) ||
          BTN(0x334) || BTN(0x338))) {
        if (lx == 0.0f && ly == 0.0f && rx == 0.0f && ry == 0.0f)
            return 1;
    }
    return 0;
}

/* Picks a random horse stand motion and sends it as a key. The selector's five stores are in natural order;
   sched1 moves p[4] first by itself. res is pinned to $4 for the third (written-out) copy of the loop. */
#define SEND (w->forcedKeys)

void SCRFuncHorseStandRundmSendkey(int obj, int u1, int u2, int u3, int u4, int u5, int x, float a, float b,
                                   float c, float e)
{
    float p[5];
    HorseWork *w = GetSCRCharaAIWorkPtr(obj);
    ObjCharacter *cc;
    int *m;
    int st;
    int i;
    register int res REGPIN("$4");
    float d, r, acc, sum, z;

    if (execCondition(obj, x)) {
    cc = GetCharacterClass(obj);
    m = (int *)(cc->anim);
    if (w->standMotion == 0) {
        if (PHMotionKind_HORSE_STAND1 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1->status != 0)
                SEND |= 1LL << ScriptCtrlDef_SCRHorseStand1->status;
            goto end;
        }
    } else if (w->standMotion == 1) {
        if (PHMotionKind_HORSE_STAND2 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1->status != 0)
                SEND |= 1LL << ScriptCtrlDef_SCRHorseStand2->status;
            goto end;
        }
    } else if (w->standMotion == 2) {
        if (PHMotionKind_HORSE_STAND3 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1->status != 0)
                SEND |= 1LL << ScriptCtrlDef_SCRHorseStand3->status;
            goto end;
        }
    } else if (w->standMotion == 3) {
        if (PHMotionKind_HORSE_STAND4 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1->status != 0)
                SEND |= 1LL << ScriptCtrlDef_SCRHorseStand4->status;
            goto end;
        }
    } else if (w->standMotion == 4) {
        if (PHMotionKind_HORSE_STAND5 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1->status != 0)
                SEND |= 1LL << ScriptCtrlDef_SCRHorseStand5->status;
            goto end;
        }
    }
    d = c - e;
    z = 0.0f;
    if (d < z) {
        w->standMotion = sel(p, a, b, c, e, e - c);
    } else if (d > z) {
        w->standMotion = sel(p, a, b, c, e, d);
    } else {
        r = iosGetRandom();
        acc = z;
        sum = a + b + c + e + z;
        p[0] = a / sum;
        p[1] = b / sum;
        p[2] = c / sum;
        p[3] = e / sum;
        p[4] = z / sum;
        for (i = 0; i < 5;) {
            res = i;
            acc += p[i++];
            if (r <= acc)
                goto found3;
        }
        res = 0;
found3:
        w->standMotion = res;
    }
    } else {
        w->standMotion = 0;
    }
end:;
}

/* 1 unless the surface's attribute is one of the excluded materials or flags. */
static int horseWallColJudge(void *surface)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG material = attribute & 0x7C000000ULL;
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG mode = attribute & (0xF000ULL << 30);

    if (flags == (0xA000ULL << 18) || material == 0x64000000ULL || material == 0x68000000ULL ||
        material == 0x6C000000ULL || material == 0x24000000ULL || mode == (0x8000ULL << 28))
        return 0;
    return 1;
}

/* As horseWallColJudge, with two more excluded flag values. */
static int horseWallColJudgeNoWater(void *surface)
{
    unsigned EE_LONG attribute = *GetCollisionDBAttributeAdr(surface);
    unsigned EE_LONG material = attribute & 0x7C000000ULL;
    unsigned EE_LONG flags = attribute & (0xF800ULL << 20);
    unsigned EE_LONG mode = attribute & (0xF000ULL << 30);

    if (flags == (0xA000ULL << 18) || material == 0x64000000ULL || material == 0x68000000ULL ||
        material == 0x6C000000ULL || material == 0x24000000ULL || mode == (0x8000ULL << 28) || flags == (0xC000ULL << 18) ||
        flags == (0xA000ULL << 19))
        return 0;
    return 1;
}

/* Wall check against the edge, object and attribute hits: runs horseTurnFromWall on the nearest one, then retries with
   the previous control word and timer on a climbable-type surface. Returns 0, 1 or 2. */
static int horseTurnFromNearestWall(void *ctx, Geo *g1, Quad *quad, Geo *g3, int hasA, int hasB, int hasC, Slot *slot,
                                    float f0,
        float f1, float f2, float f3, float f4,
                  Owner *owner, int s7, int fp)
{
    int found = 0;
    Slot **sp;
    struct { Quad plane; State st; } L;
    register float savedF REGPIN("$f26");
    s64 saved;

    L.st.ctx = ctx;
    L.st.zero = 0;
    sp = &slot; /* reading slot through its address puts the load of f8 where the Original has it */
    savedF = (*sp)->f8;
    ASM_BARRIER("" : "+f"(savedF)); /* the two empty asm set the order of the loads and the store */
    saved = owner->d1C0;
    ASM_BARRIER("" : "+r"(saved) : "r"(s7), "r"(fp));
    L.st.saved = saved;
    if (hasB != 0) {
        L.plane = *quad;
        found = WALL(L.st.ctx, (char *)quad + 0x10, &L.plane, 0, hasB == 1, &L.st, slot, owner, f0, f1, f2, f3, f4,
                              s7, fp);
    } else if (hasA != 0) {
        int e = hasA == 1;
        L.plane = g1->q;
        found = WALL(L.st.ctx, GetGeometryPointerSurfacePlane(g1), &L.plane, 0, e, &L.st, slot, owner, f0, f1,
                              f2, f3, f4, s7, fp);
    }
    if (L.st.zero != 0)
        return 1;
    if (hasC != 0) {
        s64 mask = (s64)0xF800 << 20;
        s64 c1 = (s64)0xC000 << 18;
        if ((nico_GetGeometryPointerAttr(g3) & mask) == c1 ||
            (nico_GetGeometryPointerAttr(g3) & mask) == ((s64)0xA000 << 19)) {
            s64 old = owner->d1C0;
            float oldF = slot->f8;
            int same = ((nico_GetGeometryPointerAttr(g3) & mask) ^ c1) == 0;
            owner->d1C0 = L.st.saved;
            slot->f8 = savedF;
            L.plane = g3->q;
            if (WALL(L.st.ctx, GetGeometryPointerSurfacePlane(g3), &L.plane, 1, same, &L.st, slot, owner, f0, f1, f2,
                              f3, f4, s7, fp) != 0)
                return 2;
            owner->d1C0 = old;
            slot->f8 = oldF;
        }
    }
    return found != 0;
}

/* Distance to target and the angle of the wall plane's direction in the horse's local frame. */
static void getWallDistAngle(void *obj, float *dist, float *angle, float *target, float *dir)
{
    ObjCharacter *chara = GetCharacterClass((int)obj);
    ObjLayout *layout = GetLayoutClass((int)obj);
    VecQ d;
    Vec4 m[4];

    *dist = vecDist(layout->worldPos, target);
    d.q = ((VecQ *)dir)->q;
    d.f[1] = 0;
    vu0_normalize3(d.f, d.f);
    quatToMatrix(m[0], (float *)(chara->motionQuat));
    vu0_clear(m[3]);
    vu0_invert(m[0], m[0]);
    vu0_apply(d.f, m[0], d.f);
    *angle = iosGetATan2fExact(d.f[0], d.f[2]);
}

/* Near-clip bypass: hides the player's horse hide list objects. */
int nico_hydeHorseByNearClip(void *a, int b)
{
    HydeList *h = &SH_PlayerHydeObjListHorseHydeList;
    if (h->n != 0)
        parseHydeObject(a, h->list, h->n, b, 7);
    return 0;
}

void setHorseAIStopFlag(int arg0)
{
    D_0017ABC4 = arg0;
}

int getHorseStandByMode(void)
{
    return D_0017ABC8;
}

/* Horse script main loop: updates every frame, waiting while the stage area under the horse is not loaded or the
   AI is stopped. */
static void horseMain(HorseWork *w)
{
    int th = isysGetThisSubThread();
    for (;;) {
        horseUpdate(w);
        isysGetThisSubThread();
        scrRunM(1);
        if (w->advertise != 0 || opflowAdvertiseDemoStat == 2) {
            while (((ObjCharacter *)GetCharacterClass(th))->areaCheck != 0
                   && StageManagerCheckAreaExist((int)((ObjLayout *)GetLayoutClass(th))->worldPos) == 0) {
                scrRun();
            }
        }
        while (D_0017ABC4 != 0) {
            scrRun();
        }
    }
}

/* Edge finder filter: emits an edge for each side of a wall face whose neighbour is not a wall face. */
static int edgeFinderFilter(char *a, int *b)
{
    int cnt = 0;
    int max;
    char *out;
    int n;
    int *p;
    int nb[6];
    int *q;
    int i;
    int k;

    max = *(short *)(a + 0x10);
    p = (int *)b[3];
    n = b[1] < b[0] ? b[1] : b[0];
    out = *(char **)(a + 0x24);
    for (n--; n != -1; n--, p += 2) {
        if (*p == 0)
            continue;
        if ((*GetCollisionDBAttributeAdr(p) & 0xF80000000) != 0x780000000)
            continue;
        GetCollisionDBNext3Direct(nb, p);
        for (i = 0, q = nb, k = 2; k != -1; k--, q += 2, i++) {
            if (*q == 0)
                continue;
            if ((*GetCollisionDBAttributeAdr(q) & 0xF80000000) == 0x780000000)
                continue;
            MakeCollisionEdgePointer(out, p, i);
            out += 0x14;
            if (++cnt >= max)
                goto end;
        }
    }
end:
    return cnt;
}

/* Script entry for a horse without control: sets up the work and the edge filter, then idles. */
void nico_blankHorseStart(void)
{
    int th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x4283);
    ScriptCharacter *c;
    char *w;
    char *cc;

    GetScriptCharacterClass(th)->partition = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, sizeof(HorseWork), 0x10);
    c->work = w;
    *(int *)(w + 0x4248) = 0;
    cc = GetCharacterClass(th);
    if ((void *)((ObjCharacter *)cc)->edgeLinkDB != 0) {
        SetCollisionEdgeLinkDBFinderCollectStatus((void *)((ObjCharacter *)cc)->edgeLinkDB, 0, 0, YUnitVector,
                (void (*)(void))edgeFinderFilter, 3.0f);
        cc[0xAA0] = 1;
        cc[0xB10] = 1;
    }
    D_0017ABC8 = 0;
    for (;;)
        scrRun();
}

/* Script condition: the object differs from the one its character class records at 0x960. */
int SCRConditionHorseRiddenOn(int arg0)
{
    return arg0 != (int)((ObjCharacter *)GetCharacterClass((void *)arg0))->controlSource;
}

/* Script call: initialises the horse's interest work. */
void SCRFuncHorseInterestInit(void *actor)
{
    initInterestWork((int)actor, GetSCRCharaAIWorkPtr(actor)->interest);
}

/* Script call: updates the horse's interest work. */
int SCRFuncHorseInterestMain(void *actor, int a, int b, int c, int d, int e)
{
    return updateInterestWork(actor, GetSCRCharaAIWorkPtr(actor)->interest, e);
}

/* Script condition: the horse's interest is running. */
int SCRConditionHorseInterestExec(void *actor)
{
    return getInterestExec((int *)GetSCRCharaAIWorkPtr(actor)->interest);
}

/* Script condition: the player called the horse; clears the call. */
int SCRConditionHorseCalled(void *actor)
{
    return IsHorseCalled_withFlgOff(getSCRDataCtrlWork(actor)->player);
}

/* The horse's interpolated speed. */
float getHorseInterpSpeed(void *actor)
{
    return *(float *)(GetSCRCharaAIWorkPtr(actor)->script.moveCtrl + 0xF0);
}

/* Turns semi-automatic control on or off; the wall stop is off while it is on. */
void setHorseSemiAutomaticCtrl(void *actor, int on)
{
    HorseWork *w = GetSCRCharaAIWorkPtr(actor);
    w->semiAutomatic = on;
    if (on != 0)
        setWallStopHorseCtrlWork(w->script.moveCtrl, 0);
    else
        setWallStopHorseCtrlWork(w->script.moveCtrl, 1);
}

/* Script call: sets the bit of the given script key in the horse's forced keys. */
void SCRFuncHorseForceScriptKey(void *a, int b, int c, int d, int e, int f, int g, int i, unsigned int *h)
{
    HorseWork *ai = GetSCRCharaAIWorkPtr(a);
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    char *p = (t != 0 && t != (char *)DldSysUndefSymbol)
        ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
        : 0;
    if (p != 0)
        ai->forcedKeys |= 1LL << *(int *)(p + 4);
}

/* Script call: sets the horse's advertise flag. */
void SCRFuncHorseAdvertisFlag(void *actor, int flag)
{
    GetSCRCharaAIWorkPtr(actor)->advertise = flag;
}

/* Script call: sets the horse stand-by flag. */
void SCRFuncHorseStandByFlag(int a, int b)
{
    D_0017ABC8 = b;
}
