/* Parked: 6 of 1526 words differ.
 * Per-frame update of a boss AI's script data: refreshes perception and
 * movement controllers, resolves the current and pending script entries
 * through their dld handles, applies the entry's movement parameters per
 * controller type and runs its base functions.
 * Remaining: the prologue (the Original computes the aligned work pointer
 * in $v0/$v1, where ours adds into $s3)
 * and the register of the resolved entry in the ORIENT_FINISH loop
 * ($a0 against our $v1). */
#ifdef NONMATCHING
extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern char *SCRConditionDef_ORIENT_FINISH;
extern int _ScriptCtrlDef[];
extern int _SCRSlowStatus[];

#define I(p, o) (*(int *)((char *)(p) + (o)))
#define F(p, o) (*(float *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

static inline char *dldResolve(unsigned int *h)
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

static inline int *dldBase(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return t;
    return 0;
}

#define R(h) dldResolve((unsigned int *)(h))

static inline char *dldResolveReload(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((*h >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}
#define RR(h) dldResolveReload((unsigned int *)(h))

extern int GetSCRCharaAIWorkPtr(void *);
extern int SCRGetFirstObj(void *);
extern int CheckSCRCharaAIWorkPtr(int);
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(void *);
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
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern int execCondition(void *, void *);
extern void createScrDemoManager(void *);
extern void execSCRBaseFunc(void *, void *);
extern void setCreateTempAttain(void *, int);
extern void setGPSelectMode(void *, int);
extern void setGpReferencePathEx(void *, int);
extern void setForceInitPathEx(void *, int);
extern void setUserPathExMode(void *, int);
extern void setSCRAttainRange(void *, void *);
extern void setAttackHeadDataFormNewMode(void *);
extern void setAttackHeadDataFormNowMode(void *);
extern void setPerceptionParam(void *, void *);
extern void setSCRGazeStatus(void *, void *, void *);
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

void updateScriptDataSystem(void *obj)
{
    int bossLink = 0;
    register char *w asm("$19");
    int found;
    char *gaze;
    char *perc;
    char *d;
    char *s;
    int obj0;

    {
        char *t = (char *)((GetSCRCharaAIWorkPtr(obj) + 0x13) & ~0xF);
        __asm__("" : "+r"(t));
        do {
            w = t;
        } while (0);
        __asm__("" :: "r"(w));
    }
    I(w, 0x4094) = 0;
    found = 0;
    obj0 = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    I(w, 0x4078) = obj0;
    if (obj0 == 0 || CheckSCRCharaAIWorkPtr(obj0) == 0)
        return;
    P(w, 0x407C) = GetLayoutClass(I(w, 0x4078));
    if (I(GetCharacterClass(obj), 0x1070) == 1)
        return;
    updatePerceptionWork(obj);
    updateAngryWork(obj);
    updateEyeWork(obj);
    updateArrowThrustWork(obj, w + 0x4184);
    *(long *)(w + 0x4190) = 0;
    if (P(w, 0x409C) != 0 && R(P(w, 0x409C) + 0x28) != 0) {
        int col = I(R(P(w, 0x409C) + 0x28), 8);
        if (col != 0)
            CheckCollisionInsideOfSurfaceXZ(w + 0x4190, col, I(P(w, 0x407C), 0x134), P(w, 0x409C));
    }
    if (I(w, 0x4090) != -1)
        updateUserPathWorkEx(obj, w, I(w, 0x4078));
    F(w, 0x40B4) = iosGetRandom();
    if (I(w, 0x3C60) == 2) {
        switch (I(w, 0x4090)) {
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
    switch (I(w, 0x4090)) {
    case -1:
        break;
    case 0:
        updateFastLegCtrlWork(obj, w + 0x3D10, w);
        break;
    case 1:
        updateSlowLegCtrlWork(obj, w + 0x3D10, w, I(w, 0x4078));
        break;
    case 2:
        updateBirdCtrlWork(obj, w + 0x3D10, w);
        break;
    case 3:
        updateWormCtrlWork(obj, w + 0x3D10, w);
        break;
    case 4:
        updateSlowLegCtrlWork(obj, w + 0x3D10, w, I(w, 0x4078));
        updateBirdCtrlWork(obj, w + 0x3DC0, w);
        break;
    case 5:
        updateBirdCtrl2Work(obj, w + 0x3D10, w);
        break;
    case 6:
        updateHorseCtrlWork(obj, w + 0x3D10, w);
        break;
    }
    if (P(w, 0x409C) != 0) {
        char *g = R(RR(P(w, 0x409C)) + 0x20);
        if (g != 0 && I(g, 0xC) == 4)
            setPosGazeCtrlWork(w + 0x3CC0, w + 0x4030);
    }
    gaze = w + 0x3CC0;
    perc = w + 0x4030;
    updateGazeCtrlWork(obj, gaze, w, perc);
    if (P(w, 0x40B8) != 0 && I(w, 0x40BC) != 0) {
        int hit = 0;
        if (I(GetCharacterClass(obj), 0x1C0) == I(w, 0x40BC)) {
            hit = 1;
        } else {
            int i = 0;
            char *e = P(GetCharacterClass(obj), 0x30C);
            for (; i < I(GetCharacterClass(obj), 0x3FC); i++, e += 0x80) {
                if (I(e, 0x44) != -2 && I(w, 0x40BC) == I(e, 4))
                    hit = 1;
            }
        }
        if (hit != 0) {
            P(w, 0x40B8) = 0;
            I(w, 0x40BC) = 0;
        } else {
            CharaCtrlSetScriptCtrlStatus(obj, I(P(w, 0x40B8), 4));
        }
    }
    if (obj == (void *)SCRGetFirstObj(gcGlobalVar + 0x2B8) && I(w, 0x4170) != 0 &&
        I(w, 0x4170) == I(GetCharacterClass(obj), 0x750) && P(w, 0x409C) != P(w, 0x416C) &&
        F(SCRGetBossWork(obj), 0x44) <= 0.0f) {
        bossLink = 1;
        I(w, 0x40B0) = 1;
        P(w, 0x40A0) = P(w, 0x416C);
    }
    if (I(w, 0x40B0) == 0) {
        char *cc = GetCharacterClass(obj);
        char *cur = P(w, 0x409C);
        if (I(cc, 0x1C0) == (int)R(cur + 0x18)) {
            I(w, 0x40B0) = 1;
        } else if (cur != 0) {
            s = R(cur + 0x14);
            if (s != 0)
                CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
        }
    }
    if (I(w, 0x40B0) != 0 && bossLink == 0 && P(w, 0x409C) != 0 && R(P(w, 0x409C) + 4) != 0) {
        char *c;
        for (c = R(P(w, 0x409C) + 4); SCRConditionDef_ORIENT_FINISH != R(c); c += 0xC) {
            if (F(c, 8) <= F(w, 0x40A8) && execCondition(obj, c) != 0) {
                P(w, 0x40A0) = R(c + 4);
                found = 1;
                break;
            }
        }
    }
    if (P(w, 0x409C) != P(w, 0x40A0) || found != 0) {
        int go = 1;
        if (P(w, 0x409C) != 0) {
            d = R(P(w, 0x409C) + 0x20);
            if (d != 0) {
                if (dldBase((unsigned int *)(P(w, 0x409C) + 0x20))[2] == (int)_ScriptCtrlDef) {
                    CharaCtrlSetScriptCtrlStatus(obj, I(d, 4));
                } else {
                    P(w, 0x4168) = d;
                    createScrDemoManager(obj);
                }
            }
            if (bossLink == 0 && R(P(w, 0x409C) + 0x24) != 0)
                go = I(GetCharacterClass(obj), 0x1C0) == (int)R(P(w, 0x409C) + 0x24);
            if (go)
                execSCRBaseFunc(obj, P(w, 0x409C) + 0x1C);
        }
        if (go) {
            char *prev;
            register char *s asm("$16");
            s = R(P(w, 0x40A0));
            setCreateTempAttain(w, I(s, 0xC));
            setGPSelectMode(w, I(s, 4));
            setGpReferencePathEx(w, I(s, 8));
            setForceInitPathEx(w, 1);
            setUserPathExMode(w, I(s, 0));
            setSCRAttainRange(w, s + 0x18);
            setAttackHeadDataFormNewMode(obj);
            if (R(s + 0x1C) != 0) {
                char *s2 = s;
                setPerceptionParam(perc, R(s2 + 0x1C));
            }
            setSCRGazeStatus(obj, w, s + 0x20);
            switch (I(w, 0x4090)) {
            case -1:
                break;
            case 0: {
                char *m;
                char *s;
                s = R(P(w, 0x40A0));
                m = w + 0x3D10;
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
                s = R(P(w, 0x40A0));
                m = w + 0x3D10;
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
                s = R(P(w, 0x40A0));
                m = w + 0x3D10;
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
                s = R(P(w, 0x40A0));
                ik = getWormIKWork(obj);
                m = w + 0x3D10;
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
                char *slow = w + 0x3D10;
                char *bird = w + 0x3DC0;
                if (dldBase((unsigned int *)P(w, 0x40A0))[2] == (int)_SCRSlowStatus) {
                    s = R(P(w, 0x40A0));
                    _setExecBaseMoveWork(slow, I(s, 0x24));
                    setAttainModePathWork(w, I(s, 0x28));
                    setAttainRadPathWork(w, F(s, 0x30) * 0.017453293f);
                    setDashSlowLegCtrlWork(slow, I(s, 0x34));
                    setStabilizeYSlowLegCtrlWork(slow, I(s, 0x44));
                    setMoveModeSlowLegCtrlWork(slow, I(s, 0x38));
                    _setExecBaseMoveWork(bird, 0);
                } else {
                    s = R(P(w, 0x40A0));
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
                s = R(P(w, 0x40A0));
                m = w + 0x3D10;
                _setExecBaseMoveWork(m, I(s, 0x24));
                setAttainModePathWork(w, I(s, 0x28));
                if (I(s, 0x2C) != 0)
                    setAttainObjBirdCtrl2Work(m, I(w, 0x4078));
                else
                    setAttainObjBirdCtrl2Work(m, 0);
                break;
            }
            case 6: {
                char *m;
                char *s;
                s = R(P(w, 0x40A0));
                m = w + 0x3D10;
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
            s = R(P(w, 0x40A0) + 0x14);
            execSCRBaseFunc(obj, P(w, 0x40A0) + 0x10);
            if (s != 0) {
                CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
                if (R(P(w, 0x40A0) + 0x18) != 0)
                    I(w, 0x40B0) = 0;
            }
            prev = P(w, 0x409C);
            if (prev != P(w, 0x40A0))
                F(w, 0x40A4) = 0.0f;
            F(w, 0x40A8) = 0.0f;
            if (prev != 0 && I(w, 0x4090) != 6)
                startHintWork(obj);
            P(w, 0x4098) = P(w, 0x409C);
            P(w, 0x409C) = P(w, 0x40A0);
            I(w, 0x4094) = 1;
        }
    }
    if (I(w, 0x40B0) != 0) {
        s = R(P(w, 0x40A0) + 0xC);
        execSCRBaseFunc(obj, P(w, 0x409C) + 8);
        if (s != 0)
            CharaCtrlSetScriptCtrlStatus(obj, I(s, 4));
    }
    execSCRBaseFunc(obj, P(w, 0x4178));
    d = R(P(w, 0x409C));
    if (d != 0 && R(d + 0x14) != 0 && execCondition(obj, d + 0x14) != 0)
        setAttackHeadDataFormNowMode(obj);
    {
        char *g = gcGlobalVar;
        F(w, 0x40A4) += F(g, 0x190);
        F(w, 0x40A8) += F(g, 0x190);
    }
    updateHintWork(obj);
    if (I(w, 0x4160) != 0 && I(w, 0x4160) == *GetAnimationClass(obj)) {
        int *a = GetAnimationClass(obj);
        if (*a != GetAnimationClass(obj)[1] && *(signed char *)(GetCharacterClass(obj) + 0x360) != 0)
            CreateDeathTentacle(obj);
    }
    if (I(w, 0x4164) != 0)
        bgmScriptBossTickProc(obj);
    I(w, 0x4198) = 0;
}
#endif
