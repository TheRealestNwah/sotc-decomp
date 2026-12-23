/* Script data system: the per-character AI script runner. Initializes a
 * character's script data from its dld handle, updates it every frame
 * (movement controllers, gaze, hints, base functions), resolves conditions and
 * base function lists, and loads the motion lists the script names. */

#include "port.h"
#include "gamecore/script_data.h"

extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern char *SCRConditionDef_ORIENT_FINISH;
extern int _ScriptCtrlDef[];
extern int _SCRSlowStatus[];

#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))
/* Stores a pointer as an unsigned int, which keeps gcc's order of the stores. */
#define SETP(field, v) (*(unsigned int *)&(field) = (unsigned int)(v))

extern char *GetScriptClass(void *);
extern int _gameFlagChk(int);
extern void scrRunM(int);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void createEyeWork(void *, void *);
extern void createPerceptionWork(void *, void *);
extern void createUserPathWorkEx(void *, void *, float, float, int);
extern void setSearchRouteMaxAngle(void *, float);
extern void setRouteMinAngle(void *, float);
extern void setPathRayWideParam(void *, float, int);
#ifdef TARGET_PC
#define setPathRayWideParam(a0, a1, a2) ((void (*)(int, int, float))setPathRayWideParam)(a0, a2, a1)
#endif
extern void setStabilizeYPathWork(void *, int);
extern void setAngleStabilizeYPathWork(void *, int);
extern void setRayByRealColPathWork(void *, int);
extern void setPassageWideRayPathWork(void *, int);
extern void setSearchRadius(void *, float);
extern void createFastLegCtrlWork(void *, void *, void *, void *);
extern void createSlowLegCtrlWork(void *, void *, void *, void *);
extern void createBirdCtrlWork(void *, void *, void *, void *);
extern void createWormCtrlWork(void *, void *, void *, void *);
extern void initWormIKWork(void *, float);
extern void createBirdCtrl2Work(void *, void *, void *);
extern void createHorseCtrlWork(void *, void *, void *, void *);
extern void initGazeCtrlWork(void *);
extern void createHintWork(void *, void *);
extern void createAngryWork(void *, void *);
extern void createArrowThrustWork(void *, void *, void *);
extern void SetScriptObjDeleteCallBackFunc2(void *, void *, int);
extern int SCRGetFirstObj(void *);
extern int CheckSCRCharaAIWorkPtr(int);
extern int *GetAnimationClass(void *);
extern char *SCRGetBossWork(void *);
extern void updatePerceptionWork(void *);
extern void updateAngryWork(void *);
extern void updateEyeWork(void *);
extern void updateArrowThrustWork(void *, void *);
extern void CheckCollisionInsideOfSurfaceXZ(void *, int, int, void *);
extern void updateUserPathWorkEx(void *, void *, int);
extern float iosGetRandom(void);
extern void setAttainModePathWork(void *, int);
extern void updateFastLegCtrlWork(void *, void *, void *);
extern void updateSlowLegCtrlWork(void *, void *, void *, int);
extern void updateBirdCtrlWork(void *, void *, void *);
extern void updateWormCtrlWork(void *, void *, void *);
extern void updateBirdCtrl2Work(void *, void *, void *);
extern void updateHorseCtrlWork(void *, void *, void *);
extern void setPosGazeCtrlWork(void *, void *);
extern void updateGazeCtrlWork(void *, void *, void *, void *);
extern void createScrDemoManager(void *);
extern void setCreateTempAttain(void *, int);
extern void setGPSelectMode(void *, int);
extern void setGpReferencePathEx(void *, int);
extern void setForceInitPathEx(void *, int);
extern void setUserPathExMode(void *, int);
extern void setAttackHeadDataFormNewMode(void *);
extern void setAttackHeadDataFormNowMode(void *);
extern void setPerceptionParam(void *, void *);
extern void _setExecBaseMoveWork(void *, int);
extern void _setBackVolumeBaseMoveWork(void *, void *);
extern void _setSlideVolumeBaseMoveWork(void *, void *);
extern void setDashFastLegCtrlWork(void *, int);
extern void setFinalAttainWalkFastLegCtrlWork(void *, int);
extern void setAllowMaxSpeedFastLegCtrlWork(void *, float);
extern void setBackFastLegCtrlWork(void *, int);
extern void setNotFastTurnFastLegCtrlWork(void *, int);
extern void setRunStopTurnFastLegCtrlWork(void *, int);
extern void setWalkStopTurnFastLegCtrlWork(void *, int);
extern void setCurveCollisionFastLegCtrlWork(void *, int);
extern void setRunStopTurnAngleFastLegCtrlWork(void *, float);
extern void setAttainRadPathWork(void *, float);
extern void setDashSlowLegCtrlWork(void *, int);
extern void setStabilizeYSlowLegCtrlWork(void *, int);
extern void setMoveModeSlowLegCtrlWork(void *, int);
extern void setMotScaleMaxSlowLegCtrlWork(void *, float);
extern void setGuardModeSlowLegCtrlWork(void *, int);
extern void setParamBirdCtrlWork(void *, float, float, float, float, float, float, float, float, float, float);
extern void setFlapWingBirdCtrlWork(void *, int);
extern void setHoveringBirdCtrlWork(void *, int);
extern void setHoverAttackBirdCtrlWork(void *, int);
extern void setRouteAttackBirdCtrlWork(void *);
extern void resetRouteAttackBirdCtrlWork(void *);
extern void *getWormIKWork(void *);
extern void setAttainSpeedWormCtrlWork(void *, float);
extern void setAttackParamWormCtrlWork(void *, float);
extern void setOffsetParamWormCtrlWork(void *, void *, int, float, float);
extern void setRotParamWormCtrlWork(void *, float, float);
extern void setWorldPitchLimitWormCtrlWork(void *, float, float);
extern void setChkKeepHitWormCtrlWork(void *, int);
extern void setSelfEvasionUpWormCtrlWork(void *, int);
extern void setFallGravCoffWormCtrlWork(void *, float);
extern void setMaxFallSpeedWormCtrlWork(void *, float);
extern void setGroundFrictionCoffWormCtrlWork(void *, float);
extern void setUnderFrictionCoffWormCtrlWork(void *, float);
extern void setWormIKNodeLimit(void *, float);
extern void setWormIKBankInterpSec(void *, float);
extern void setWormIKBoundDynamics(void *, float, float, float);
extern void setAttainObjBirdCtrl2Work(void *, int);
extern void setPlayerWayColCheckPathWork(void *, int);
extern void setDashHorseCtrlWork(void *, int);
extern void setLimitModeHorseCtrlWork(void *, int);
extern void setFinalAttainWalkHorseCtrlWork(void *, int);
extern void setAllowMaxSpeedHorseCtrlWork(void *, float);
extern void setHorseSemiAutomaticCtrl(void *, int);
extern void startHintWork(void *);
extern void updateHintWork(void *);
extern void CreateDeathTentacle(void *);
extern void bgmScriptBossTickProc(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void *getPlayerColCont2(int);
extern int ColCont2_IsParentObj(void *, void *);
extern int ColCont2_IsColStatus(void *, EE_LONG, EE_LONG);
extern int stagemanager_checkstageAlreadyLoadRequestedByStrptr(unsigned int *);
extern int stagemanager_checkstageAlreadyLoadedByStrptr(unsigned int *);
extern void stagemanager_loadstageByStrptrWithTargetObjectAreaCenter(unsigned int *, void *);
extern void stagemanager_unloadstageByStrptr(unsigned int *);
extern void deleteUserPathWork(char *);
extern void deleteGazeCtrlWork(char *);
extern void setLoadingCheckFunc(int, int);
extern void scrRun(void);
extern void setAttainRangeStruct(void *, float *);
extern void setRatioGazeIKWork(void *, float, float, float);
extern void setGoingAngleGazeIKWork(void *, float);
extern void setSubParamGazeIKWork(void *, void *);
extern void setExecRootQuatGazeIKWork(void *, int);
extern void setExecGazeCtrlWork(void *, int);
extern void setNextDistGazeCtrlWork(void *, float);
extern void setViewJudgeGazeCtrlWork(void *, int);
extern void setGazeCoffGazeCtrlWork(void *, float);
extern void setValidPosGazeCtrlWork(void *, int);
extern void setObjGazeCtrlWork(void *, int);
extern void setBirdModeGazeCtrlWork(void *, int);

static void releaseScriptData(void *chr);

static inline int *dldTable(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *dldData(unsigned int *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
}

static inline char *dldBase(unsigned int *h)
{
    int *t = dldTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t : 0;
}

static inline char *dldResolveB(unsigned int *h)
{
    int *t = (*h & 0x3FFFF) != 0 ? *(int **)((char *)h - (*h & 0x3FFFF)) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

#define R(h) dldResolve((unsigned int *)(h))

static inline char *dldResolveU(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t;
    char *r;
    if (off != 0)
        t = *(int **)((char *)h - off);
    else
        t = 0;
    if (t != 0 && t != DldSysUndefSymbol)
        r = (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    else
        r = 0;
    return r;
}

static inline int *dldBaseU(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t;
    return 0;
}

static inline char *dldResolveReload(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}
static inline char *dldResolveS(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t;
    if (off != 0)
        t = *(char **)((char *)h - off);
    else
        t = 0;
    if (t != 0 && t != (char *)DldSysUndefSymbol)
        t = *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * (*(int **)(t + 8))[3];
    else
        t = 0;
    return t;
}
#define RR(h) dldResolveReload((unsigned int *)(h))

#define RU(h) dldResolveU((unsigned int *)(h))
#define RRU(h) dldResolveReload((unsigned int *)(h))

void initScriptDataSystem(void *obj, unsigned int *h)
{
    char *d;
    SCRDataCtrlWork *ai;
    char *mot;
    char *motf;
    char *lay;
    char *lp;
    char *p;
    char *q;
    char *sd;
    int on;

    d = dldData(h);
    ai = (SCRDataCtrlWork *)(((unsigned int)GetSCRCharaAIWorkPtr(obj) + 0x13) & ~0xF);
    if (d == 0)
        return;
    ai->moveType = I(d, 0);
    SETP(ai->x4178, d + 0x34);
    SETP(ai->releaseFuncs, d + 0x30);
    SETP(ai->releaseStages, d + 0x28);
    mot = d + 0x24;
    SETP(ai->motionList, mot);
    SETP(ai->deathMode, R(d + 0x18));
    SETP(ai->deathControlMode, R(d + 0x1C));
    ai->modeShifted = 0;
    *(int *)&ai->oldMode = 0;
    *(int *)&ai->mode = 0;
    *(int *)&ai->nextMode = 0;
    on = 0;
    if (R(d + 0x10) != 0) {
        lay = GetLayoutClass(obj) != 0 ? P(GetLayoutClass(obj), 0x1A4) : 0;
        if (lay != 0) {
            lp = lay + 0x10;
            if (R(lp) != 0) {
                lp = R(lay + 0x10);
                if (dldResolveB((unsigned int *)lp) != 0 && _gameFlagChk(I(R(lp), 0x1C)) != 0) {
                    SETP(ai->nextMode, R(d + 0x10));
                    on = 1;
                }
            }
        }
    }
    if (*(int *)&ai->nextMode == 0)
        SETP(ai->nextMode, R(d + 0xC));
    ai->startedByFlag = on;

    motf = 0;
    if (on != 0 && R(mot) != 0) {
        loadRequestMotList(obj, mot);
        motf = mot;
    } else if (R(d + 0x20) != 0) {
        loadRequestMotList(obj, d + 0x20);
        motf = d + 0x20;
    }
    if (motf != 0) {
        while (finishLoadMotList(motf) == 0)
            scrRunM(1);
    }

    if (on != 0) {
        q = R(d + 0x14);
        if (q != 0)
            CharaCtrlSetScriptCtrlStatus(obj, I(q, 4));
    }
    if (on != 0 && R(d + 0x40) != 0)
        createEyeWork(obj, d + 0x40);
    else
        createEyeWork(obj, d + 0x3C);
    *(int *)&ai->modeTime = 0;
    ai->modeStarted = 1;
    *(int *)&ai->orientTime = 0;
    createPerceptionWork(obj, R(d + 8));

    if (R(d + 4) != 0) {
        p = R(d + 4);
        createUserPathWorkEx(obj, ai, F(p, 0), F(p, 4), I(p, 0x2C));
        setSearchRouteMaxAngle(ai, F(p, 8) * 0.017453293f);
        setRouteMinAngle(ai, (180.0f - F(p, 0xC)) * 0.017453293f);
        setPathRayWideParam(ai, F(p, 0x10), (int)F(p, 0x14));
        setStabilizeYPathWork(ai, I(p, 0x24));
        setAngleStabilizeYPathWork(ai, I(p, 0x28));
        setRayByRealColPathWork(ai, I(p, 0x18));
        setPassageWideRayPathWork(ai, I(p, 0x20));
        setSearchRadius(ai, F(p, 0x1C));
    } else {
        createUserPathWorkEx(obj, ai, 1.0f, 1.0f, 0);
    }

    switch (ai->moveType) {
    case 0:
        createFastLegCtrlWork(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44), ai);
        break;
    case 1:
        createSlowLegCtrlWork(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44), ai);
        break;
    case 2:
        createBirdCtrlWork(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44), ai);
        break;
    case 3:
        createWormCtrlWork(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44), ai);
        initWormIKWork(obj, 3.1415926f);
        break;
    case 4:
        sd = dldData((unsigned int *)P(GetScriptClass(obj), 0x44));
        createSlowLegCtrlWork(obj, ai->moveCtrl, sd, ai);
        createBirdCtrlWork(obj, ai->moveCtrl + 0xB0, sd + 4, ai);
        break;
    case 5:
        createBirdCtrl2Work(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44));
        break;
    case 6:
        createHorseCtrlWork(obj, ai->moveCtrl, P(GetScriptClass(obj), 0x44), ai);
        break;
    case -1:
        break;
    }

    initGazeCtrlWork(ai->gaze);
    *(long long *)((char *)ai + 0x4190) = 0;
    *(int *)&ai->orientCheckKey = 0;
    *(int *)&ai->orientCheckMotion = 0;
    execSCRBaseFunc(obj, d + 0x2C);
    I(ai, 0x40D8) = 0;
    I(ai, 0x40DC) = 0;
    SETP(ai->tentacleMotion, R(d + 0x4C));
    createHintWork(obj, d + 0x48);
    createAngryWork(obj, d + 0x38);
    createArrowThrustWork(obj, ai->arrowThrust, dldBase((unsigned int *)(d + 0x50)));
    SETP(ai->bossBgm, R(d + 0x44));
    SetScriptObjDeleteCallBackFunc2(obj, releaseScriptData, 0);
    scrRunM(1);
}

void updateScriptDataSystem(void *obj)
{
    int bossLink = 0;
    SCRDataCtrlWork *w;
    int found;
    char *gaze;
    char *perc;
    char *d;
    char *s;
    int obj0;

    w = (char *)(((int)GetSCRCharaAIWorkPtr(obj) + 0x13) & ~0xF);
    w->modeShifted = 0;
    found = 0;
    obj0 = SCRGetFirstObj(gcGlobalVar + 0x2B0);
#ifdef TARGET_PC
    *(int *)&w->player = (int)obj0;
#else
    (int)w->player = obj0;
#endif
    if (obj0 == 0 || CheckSCRCharaAIWorkPtr(obj0) == 0)
        return;
    P(w, 0x407C) = GetLayoutClass((void *)(int)w->player);
    if (I(GetCharacterClass(obj), 0x1070) == 1)
        return;
    updatePerceptionWork(obj);
    updateAngryWork(obj);
    updateEyeWork(obj);
    updateArrowThrustWork(obj, w->arrowThrust);
    w->insideAttr = 0;
    if (w->mode != 0 && RU(w->mode + 0x28) != 0) {
        int col = I(RU(w->mode + 0x28), 8);
        if (col != 0)
            CheckCollisionInsideOfSurfaceXZ(&w->insideAttr, col, I(((char *)w->playerLayout), 0x134), w->mode);
    }
    if (w->moveType != -1)
        updateUserPathWorkEx(obj, w, (int)w->player);
    w->random = iosGetRandom();
    if (I(w, 0x3C60) == 2) {
        switch (w->moveType) {
        case 0:
        case 1:
        case 6:
            setAttainModePathWork(w, I(w, 0x3CA0));
            break;
        case 4:
            setAttainModePathWork(w, I(w, 0x3CA0));
            break;
        }
    }
    switch (w->moveType) {
    case -1:
        break;
    case 0:
        updateFastLegCtrlWork(obj, w->moveCtrl, w);
        break;
    case 1:
        updateSlowLegCtrlWork(obj, w->moveCtrl, w, (int)w->player);
        break;
    case 2:
        updateBirdCtrlWork(obj, w->moveCtrl, w);
        break;
    case 3:
        updateWormCtrlWork(obj, w->moveCtrl, w);
        break;
    case 4:
        updateSlowLegCtrlWork(obj, w->moveCtrl, w, (int)w->player);
        updateBirdCtrlWork(obj, w->moveCtrl + 0xB0, w);
        break;
    case 5:
        updateBirdCtrl2Work(obj, w->moveCtrl, w);
        break;
    case 6:
        updateHorseCtrlWork(obj, w->moveCtrl, w);
        break;
    }
    if (w->mode != 0) {
        char *g = RU(RRU(w->mode) + 0x20);
        if (g != 0 && I(g, 0xC) == 4)
            setPosGazeCtrlWork(w->gaze, w->perception);
    }
    gaze = w->gaze;
    perc = w->perception;
    updateGazeCtrlWork(obj, gaze, w, perc);
    if (w->orientCheckKey != 0 && *(int *)&w->orientCheckMotion != 0) {
        int hit = 0;
        if (I(GetCharacterClass(obj), 0x1C0) == *(int *)&w->orientCheckMotion) {
            hit = 1;
        } else {
            int i = 0;
            char *e = P(GetCharacterClass(obj), 0x30C);
            for (; i < I(GetCharacterClass(obj), 0x3FC); i++, e += 0x80) {
                if (I(e, 0x44) != -2 && *(int *)&w->orientCheckMotion == I(e, 4))
                    hit = 1;
            }
        }
        if (hit != 0) {
            w->orientCheckKey = 0;
            *(int *)&w->orientCheckMotion = 0;
        } else {
            CharaCtrlSetScriptCtrlStatus(obj, I(w->orientCheckKey, 4));
        }
    }
    if (obj == (void *)SCRGetFirstObj(gcGlobalVar + 0x2B8) && w->deathControlMode != 0 &&
        w->deathControlMode == I(GetCharacterClass(obj), 0x750) && w->mode != w->deathMode &&
        F(SCRGetBossWork(obj), 0x44) <= 0.0f) {
        bossLink = 1;
        w->modeStarted = 1;
        w->nextMode = w->deathMode;
    }
    if (w->modeStarted == 0) {
        char *cc = GetCharacterClass(obj);
        char *cur = w->mode;
        if (I(cc, 0x1C0) == (int)RU(cur + 0x18)) {
            w->modeStarted = 1;
        } else if (cur != 0) {
            s = RU(cur + 0x14);
            if (s != 0)
                CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
        }
    }
    if (w->modeStarted != 0 && bossLink == 0 && w->mode != 0 && RU(w->mode + 4) != 0) {
        char *c;
        for (c = RU(w->mode + 4); SCRConditionDef_ORIENT_FINISH != dldResolveS((unsigned int *)c); c += 0xC) {
            if (F(c, 8) <= w->orientTime && execCondition(obj, c) != 0) {
                w->nextMode = RU(c + 4);
                found = 1;
                break;
            }
        }
    }
    if (w->mode != w->nextMode || found != 0) {
        int go = 1;
        if (w->mode != 0) {
            d = RU(w->mode + 0x20);
            if (d != 0) {
                if (dldBaseU((unsigned int *)(w->mode + 0x20))[2] == (int)_ScriptCtrlDef) {
                    CharaCtrlSetScriptCtrlStatus(obj, I(d, 4));
                } else {
                    w->demo = d;
                    createScrDemoManager(obj);
                }
            }
            if (bossLink == 0 && RU(w->mode + 0x24) != 0)
                go = I(GetCharacterClass(obj), 0x1C0) == (int)RU(w->mode + 0x24);
            if (go)
                execSCRBaseFunc(obj, w->mode + 0x1C);
        }
        if (go) {
            char *prev;
            register char *s REGPIN("$16");
            s = RU(w->nextMode);
            setCreateTempAttain(w, I(s, 0xC));
            setGPSelectMode(w, I(s, 4));
            setGpReferencePathEx(w, I(s, 8));
            setForceInitPathEx(w, 1);
            setUserPathExMode(w, I(s, 0));
            setSCRAttainRange(w, s + 0x18);
            setAttackHeadDataFormNewMode(obj);
            if (RU(s + 0x1C) != 0) {
                char *s2 = s;
                setPerceptionParam(perc, RU(s2 + 0x1C));
            }
            setSCRGazeStatus(obj, w, s + 0x20);
            switch (w->moveType) {
            case -1:
                break;
            case 0: {
                char *m;
                char *s;
                s = RU(w->nextMode);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                setDashFastLegCtrlWork(m, I(s, 0x2C));
                setFinalAttainWalkFastLegCtrlWork(m, I(s, 0x30));
                setAllowMaxSpeedFastLegCtrlWork(m, F(s, 0x34));
                setBackFastLegCtrlWork(m, I(s, 0x38));
                setNotFastTurnFastLegCtrlWork(m, I(s, 0x3C));
                setRunStopTurnFastLegCtrlWork(m, I(s, 0x40));
                setWalkStopTurnFastLegCtrlWork(m, I(s, 0x48));
                setCurveCollisionFastLegCtrlWork(m, I(s, 0x4C));
                setRunStopTurnAngleFastLegCtrlWork(m, F(s, 0x44));
                _setBackVolumeBaseMoveWork(m, s + 0x50);
                break;
            }
            case 1: {
                char *m;
                char *s;
                s = RU(w->nextMode);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                setAttainRadPathWork(w, F(s, 0x30) * 0.017453293f);
                setDashSlowLegCtrlWork(m, I(s, 0x34));
                setStabilizeYSlowLegCtrlWork(m, I(s, 0x44));
                setMoveModeSlowLegCtrlWork(m, I(s, 0x38));
                setMotScaleMaxSlowLegCtrlWork(m, F(s, 0x2C));
                setGuardModeSlowLegCtrlWork(m, I(s, 0x48));
                _setBackVolumeBaseMoveWork(m, s + 0x3C);
                _setSlideVolumeBaseMoveWork(m, s + 0x40);
                break;
            }
            case 2: {
                char *m;
                char *s;
                s = RU(w->nextMode);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                setParamBirdCtrlWork(m, F(s, 0x2C), F(s, 0x30), F(s, 0x34), F(s, 0x40), F(s, 0x3C), F(s, 0x38),
                                     F(s, 0x44), F(s, 0x48), F(s, 0x4C), F(s, 0x50));
                setFlapWingBirdCtrlWork(m, I(s, 0x5C));
                setHoveringBirdCtrlWork(m, I(s, 0x60));
                setHoverAttackBirdCtrlWork(m, I(s, 0x58));
                if (I(s, 0x54) != 0)
                    setRouteAttackBirdCtrlWork(m);
                else
                    resetRouteAttackBirdCtrlWork(m);
                break;
            }
            case 3: {
                char *m;
                char *s;
                void *ik;
                s = RU(w->nextMode);
                ik = getWormIKWork(obj);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                setAttainSpeedWormCtrlWork(m, F(s, 0x2C));
                setAttackParamWormCtrlWork(m, F(s, 0x30));
                setOffsetParamWormCtrlWork(obj, m, I(s, 0x34), F(s, 0x38), F(s, 0x3C));
                setRotParamWormCtrlWork(m, F(s, 0x48), F(s, 0x4C));
                setWorldPitchLimitWormCtrlWork(m, F(s, 0x40), F(s, 0x44));
                setChkKeepHitWormCtrlWork(m, I(s, 0x60));
                setSelfEvasionUpWormCtrlWork(m, I(s, 0x64));
                setFallGravCoffWormCtrlWork(m, F(s, 0x50));
                setMaxFallSpeedWormCtrlWork(m, F(s, 0x54));
                setGroundFrictionCoffWormCtrlWork(m, F(s, 0x58));
                setUnderFrictionCoffWormCtrlWork(m, F(s, 0x5C));
                setWormIKNodeLimit(ik, F(s, 0x68));
                setWormIKBankInterpSec(ik, F(s, 0x6C));
                setWormIKBoundDynamics(ik, F(s, 0x70), F(s, 0x74), F(s, 0x78));
                break;
            }
            case 4: {
                char *slow = w->moveCtrl;
                char *bird = w->moveCtrl + 0xB0;
                if (dldBaseU((unsigned int *)w->nextMode)[2] == (int)_SCRSlowStatus) {
                    s = RU(w->nextMode);
                    _setExecBaseMoveWork(slow, I(s, 0x24));
                    setAttainModePathWork(w, I(s, 0x28));
                    setAttainRadPathWork(w, F(s, 0x30) * 0.017453293f);
                    setDashSlowLegCtrlWork(slow, I(s, 0x34));
                    setStabilizeYSlowLegCtrlWork(slow, I(s, 0x44));
                    setMoveModeSlowLegCtrlWork(slow, I(s, 0x38));
                    _setExecBaseMoveWork(bird, 0);
                } else {
                    s = RU(w->nextMode);
                    _setExecBaseMoveWork(bird, I(s, 0x24));
                    setAttainModePathWork(w, I(s, 0x28));
                    setParamBirdCtrlWork(bird, F(s, 0x2C), F(s, 0x30), F(s, 0x34), F(s, 0x40), F(s, 0x3C),
                                         F(s, 0x38), F(s, 0x44), F(s, 0x48), F(s, 0x4C), F(s, 0x50));
                    setFlapWingBirdCtrlWork(bird, I(s, 0x5C));
                    setHoveringBirdCtrlWork(bird, I(s, 0x60));
                    setHoverAttackBirdCtrlWork(bird, I(s, 0x58));
                    if (I(s, 0x54) != 0)
                        setRouteAttackBirdCtrlWork(bird);
                    else
                        resetRouteAttackBirdCtrlWork(bird);
                    _setExecBaseMoveWork(slow, 0);
                }
                break;
            }
            case 5: {
                char *m;
                char *s;
                s = RU(w->nextMode);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                if (I(s, 0x2C) != 0)
                    setAttainObjBirdCtrl2Work(m, (int)w->player);
                else
                    setAttainObjBirdCtrl2Work(m, 0);
                break;
            }
            case 6: {
                char *m;
                char *s;
                s = RU(w->nextMode);
                m = w->moveCtrl;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                setPlayerWayColCheckPathWork(w, I(s, 0x40));
                setDashHorseCtrlWork(m, I(s, 0x2C));
                setLimitModeHorseCtrlWork(m, I(s, 0x38));
                setFinalAttainWalkHorseCtrlWork(m, I(s, 0x30));
                setAllowMaxSpeedHorseCtrlWork(m, F(s, 0x34));
                setHorseSemiAutomaticCtrl(obj, I(s, 0x3C));
                break;
            }
            }
            s = RU(w->nextMode + 0x14);
            execSCRBaseFunc(obj, w->nextMode + 0x10);
            if (s != 0) {
                CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
                if (RU(w->nextMode + 0x18) != 0)
                    w->modeStarted = 0;
            }
            prev = w->mode;
            if (prev != w->nextMode)
                w->modeTime = 0.0f;
            w->orientTime = 0.0f;
            if (prev != 0 && w->moveType != 6)
                startHintWork(obj);
            w->oldMode = w->mode;
            w->mode = w->nextMode;
            w->modeShifted = 1;
        }
    }
    if (w->modeStarted != 0) {
        s = RU(w->nextMode + 0xC);
        execSCRBaseFunc(obj, w->mode + 8);
        if (s != 0)
            CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
    }
    execSCRBaseFunc(obj, *(char **)&w->x4178);
    d = RU(w->mode);
    if (d != 0 && RU(d + 0x14) != 0 && execCondition(obj, d + 0x14) != 0)
        setAttackHeadDataFormNowMode(obj);
    {
        char *g = gcGlobalVar;
        w->modeTime += F(g, 0x190);
        w->orientTime += F(g, 0x190);
    }
    updateHintWork(obj);
    if (w->tentacleMotion != 0 && w->tentacleMotion == *GetAnimationClass(obj)) {
        int *a = GetAnimationClass(obj);
        if (*a != GetAnimationClass(obj)[1] && *(signed char *)(GetCharacterClass(obj) + 0x360) != 0)
            CreateDeathTentacle(obj);
    }
    if (w->bossBgm != 0)
        bgmScriptBossTickProc(obj);
    w->startedByFlag = 0;
}

void setSCRGazeStatus(void *obj, void *w0, void *h0)
{
    SCRDataCtrlWork *w = w0;
    char *s = dldResolve((unsigned int *)h0);
    char *g = w->gaze;

    if (s == 0)
        return;
    setRatioGazeIKWork(GetCharacterClass(obj), *(float *)(s + 0x20), *(float *)(s + 0x18), *(float *)(s + 0x1C));
    setGoingAngleGazeIKWork(GetCharacterClass(obj), *(float *)(s + 4));
    setSubParamGazeIKWork(GetCharacterClass(obj), dldResolve((unsigned int *)(s + 0x28)));
    setExecRootQuatGazeIKWork(GetCharacterClass(obj), *(int *)(s + 0x14));
    setExecGazeCtrlWork(g, *(int *)s);
    setNextDistGazeCtrlWork(g, *(float *)(s + 8));
    setViewJudgeGazeCtrlWork(g, *(int *)(s + 0x10));
    setGazeCoffGazeCtrlWork(g, *(float *)(s + 0x24));
    switch (*(int *)(s + 0xC)) {
    case 0:
        setValidPosGazeCtrlWork(g, 0);
        setObjGazeCtrlWork(g, 0);
        setBirdModeGazeCtrlWork(g, 0);
        return;
    case 1:
        setValidPosGazeCtrlWork(g, 1);
        setObjGazeCtrlWork(g, (int)w->player);
        setBirdModeGazeCtrlWork(g, 0);
        return;
    case 2:
        setValidPosGazeCtrlWork(g, 0);
        setObjGazeCtrlWork(g, 0);
        setBirdModeGazeCtrlWork(g, 1);
        return;
    case 3:
    case 4:
        setValidPosGazeCtrlWork(g, 1);
        setObjGazeCtrlWork(g, 0);
        setBirdModeGazeCtrlWork(g, 0);
        break;
    }
}

static inline int *dpTable(int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

static inline int dldObj(int *h)
{
    int *t = dpTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[4] : 0;
}

static inline int dldCount(int *h)
{
    int *t = dpTable(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

int getDPGroupID(void *a0, int *h)
{
    SCRDataCtrlWork *w = (SCRDataCtrlWork *)(((int)GetSCRCharaAIWorkPtr(a0) + 0x13) & ~0xF);
    int *t;
    char *e;
    int n;
    int i;

    e = (char *)dldObj(h);
    if (e != 0) {
    n = dldCount(h);
    for (i = 0; i < n; i++, e += 0x20) {
        int *h2 = (int *)(e + 0x18);
        int ok = 1;
        int par;
        char *o;

        t = dpTable(h2);
        if (t != 0 && t != DldSysUndefSymbol)
            o = (char *)t[4] + ((*(unsigned *)h2 >> 18) & 0xFFF) * ((int *)t[2])[3];
        else
            o = 0;
        if (*(EE_LONG *)(e + 8) != -1)
            ok = ColCont2_IsColStatus(getPlayerColCont2((int)w->player), *(EE_LONG *)(e + 8), *(EE_LONG *)(e + 0x10));
        if (o != 0) {
            par = 0;
            if (ColCont2_IsParentObj(getPlayerColCont2((int)w->player), o))
                par = 1;
        } else {
            par = dpTable(h2) == 0;
        }
        if (ok && par && execCondition(a0, e + 0x1C))
            return *(int *)e;
    }
    }
    return -1;
}

static inline char *DldGetPtr(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

int execCondition(void *obj, void *h0)
{
    Cond *c;
    unsigned int *h = h0;
    CondFunc fn;

    c = (Cond *)DldGetPtr(h);
    if (c == 0)
        return 1;

    if (c->mode == 1) {
        for (; c->func != 0; c++) {
            fn = c->func;
            if (c->result != PS2_CALL(fn, obj, c->a1, c->a2, c->a3, c->f0, c->f1, c->f2, c->l0, c->l1, c->l2, &c->p40, &c->p44, &c->p48))
                return 0;
        }
        return 1;
    }
    if (c->mode == 2) {
        for (; c->func != 0; c++) {
            fn = c->func;
            if (c->result == PS2_CALL(fn, obj, c->a1, c->a2, c->a3, c->f0, c->f1, c->f2, c->l0, c->l1, c->l2, &c->p40, &c->p44, &c->p48))
                return 1;
        }
        return 0;
    }
    return 0;
}

static inline char *dldA(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC) : 0;
}

static inline int dldRef(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(int *)((char *)h - off) : 0;
}

static void releaseScriptData(void *chr)
{
    SCRDataCtrlWork *w = (SCRDataCtrlWork *)(((int)GetSCRCharaAIWorkPtr(chr) + 0x13) & ~0xF);
    AIInitEnt *e = (AIInitEnt *)dldA(w->releaseFuncs);
    unsigned int *s;

    if (e != 0) {
        for (; e->fn != 0; e++) {
            AIInitFn fn = e->fn;
            PS2_CALL(fn, chr, e->a, e->b, e->f0, e->f1, e->f2, e->f3, e->c, e->d, &e->p30, &e->p34, &e->p38, &e->p3C);
        }
    }
    s = (unsigned int *)dldA(w->releaseStages);
    if (s != 0 && dldRef(s) != 0) {
        while (dldRef(s) != 0) {
            if (stagemanager_checkstageAlreadyLoadRequestedByStrptr(s)) {
                stagemanager_unloadstageByStrptr(s);
            }
            s++;
        }
    }
    deleteUserPathWork(w);
    deleteGazeCtrlWork(w->gaze);
}

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

static inline char *dldStr(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(char **)((char *)h - off) : 0;
}

static inline int allLoaded(unsigned int *p)
{
    if (p == 0)
        return 1;
    if (dldStr(p) != 0) {
        while (dldStr(p) != 0) {
            if (!stagemanager_checkstageAlreadyLoadedByStrptr(p))
                return 0;
            p++;
        }
        return 1;
    }
    return 0;
}

void checkDeadMotionLoadByScriptDataSystem(PS2_VOID(void *self))
{
    SCRDataCtrlWork *w = (SCRDataCtrlWork *)(((int)((char *(*)(PS2_VOID()))GetSCRCharaAIWorkPtr)(PS2_IMPLICIT(self)) + 0x13) & ~0xF);
    unsigned int *p = (unsigned int *)dldElem(((unsigned int *)w->motionList));

    if (allLoaded(p))
        return;
    setLoadingCheckFunc((int)finishLoadMotList, (int)w->motionList);
    scrRun();
}

void *getSCRDataCtrlWork(void *actor)
{
    return (void *)(((unsigned int)GetSCRCharaAIWorkPtr(actor) + 0x13) & ~0xF);
}

void execSCRBaseFunc(void *actor, void *h)
{
    SCRBaseEntry *e = (SCRBaseEntry *)dldResolve((unsigned int *)h);

    SCRBaseFunc f;

    if (e != 0) {
        while (e->func != 0) {
            f = e->func;
            PS2_CALL(f, actor, e->a, e->b, e->f0, e->f1, e->f2, e->f3, e->l0, e->l1, &e->p0, &e->p1, &e->p2, &e->p3);
            e++;
        }
    }
}

void setSCRAttainRange(void *w, void *h)
{
    float *p = (float *)dldResolve((unsigned int *)h);
    float r[8];

    if (p == 0)
        return;
    r[0] = p[0];
    r[1] = p[1];
    r[2] = p[2];
    r[3] = 1.0f;
    r[4] = p[3];
    r[5] = p[4];
    r[6] = p[5] * 0.0174532933f;
    r[7] = p[6];
    setAttainRangeStruct(w, r);
}

static inline int *dldSymbol(unsigned int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(int **)((char *)h - off) : 0;
}

void loadRequestMotList(void *object, void *handle)
{
    unsigned int *list = (unsigned int *)dldResolve((unsigned int *)handle);

    if (list == 0)
        return;
    if (dldSymbol(list) == 0)
        return;
    for (; dldSymbol(list) != 0; list++) {
        if (!stagemanager_checkstageAlreadyLoadRequestedByStrptr(list))
            stagemanager_loadstageByStrptrWithTargetObjectAreaCenter(list, object);
    }
}

static inline char *dldPtr(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(char **)((char *)h - off) : 0;
}

int finishLoadMotList(void *h0)
{
    unsigned int *p = (unsigned int *)dldElem((unsigned int *)h0);

    if (p == 0)
        return 1;
    if (dldPtr(p) == 0)
        return 0;
    while (dldPtr(p) != 0) {
        if (!stagemanager_checkstageAlreadyLoadedByStrptr(p))
            return 0;
        p++;
    }
    return 1;
}
