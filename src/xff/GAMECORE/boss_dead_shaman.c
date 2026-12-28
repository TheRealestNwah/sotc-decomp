#include "port.h"
#include "object_class.h"
#include "boss_status.h"
#include "vu0.h"
#include "gamecore/boss_dead_shaman.h"

typedef float Vec4[4] __attribute__((aligned(16)));

typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union { u_long128 q; Vec4 f; } VecQ;

typedef struct { char pad0[0x190]; float dt; } GlobalVar;

extern char rootPtn[];
extern GlobalVar gcGlobalVar;
extern int gameflowAlertDisable;
extern int gstatTimeAttackMode;
extern int __gameMode;
extern int playerEnableDeath;
extern int AdpcmSeq_P_DOWN;
extern int StageData_PLAYER_BATTLE_END_MOT;
extern int ScrIntrDef_GAME_ENDING;
extern int ScrIntrDef_JUMP_HOKORA;
extern char *ScriptCtrlDef_SCRPlayerBreakDown;
extern int D_0017AF74;
extern int D_0017AF7C;
extern void *DldSysUndefSymbol;
extern int D_0017AF78;
extern int D_0017AF70;
extern unsigned char D_0017AF80[];
extern int ScrIntrDef_DEAD_BOSS;
extern int endingFlowShamanStat;
extern void **GameObject_DORMIN_P;
extern void **GameObject_END_PLAYABLE1_END_CAM_TRIGGER;
extern void **GameObject_GUARD_A_P;
extern void **GameObject_GUARD_B_P;
extern void **GameObject_GUARD_C_P;
extern void **GameObject_GUARD_E_P;
extern int MotionKind_SHAMAN_SPELL_START;
extern int MotionKind_SHAMAN_SPELL_LOOP;
extern int MotionKind_SHAMAN_SPELL_END;
extern int *ScriptCtrlDef_SCRShamanSpell;
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern int *ScriptCtrlDef_SCRDorminFreeze;
extern BossStatus *bossStatGetActiveBoss(void);
extern void *isysGetThisSubThread(void);
extern void scrInit(int);
extern void scriptIntrAllDeleteJump(int);
#ifdef TARGET_PC
#define scriptIntrAllDeleteJump(a, ...) ((int (*)())scriptIntrAllDeleteJump)(a, 0, 0, 0)
#endif
extern void gameflowBossEyeCameraDisable(int);
extern void setSmallManagerSystemLock(int);
extern char *SCRGetFirstObj(void *);
extern void gameflowSetPauseEnable(int);
extern void gStatStopTimeAttack(void);
extern int *GetAnimationClass(void *);
extern void scrRun(void);
extern void YattsukeSetPlayerR1ON(int);
extern void stagemanager_loadstagecore(void *, int, int, int);
extern void effect_death(int, char *);
extern int get_main_cameraman(void);
extern void set_post_boss_dead_playable_flag_camera_etc_condition(int, int);
extern int bgmStandby(int, int, int, int);
extern int CheckDeathTentacle(void);
extern int bgmChkStandbyComplete(int);
extern void bgmPlay(int, float);
extern void bgmStop(int, int, float);
extern void SetPlayerStatusDispSw(int);
extern void addPlayerMaxHp(float);
extern void addPlayerMaxGrip(float);
extern char *getSCRDataCtrlWork(char *);
extern int stagemanager_checkstageAlreadyLoadedByStageData(int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void stagemanager_unloadstagecore(int);
extern void endBossDeathEffect(void);
extern void bossStatSetDeadBoss(int);
extern int bossStatSrhSheetAliveBoss(void);
extern void scriptIntrSignal(int);
extern void bossStatSetActiveBoss(int);
extern void isysJumpSubThread(void (*)(void), void *);
extern int bossStatBootChk(void);
extern char *gStatGetGObjAdrs(int);
extern void scriptIntrEntryJump(int, int, void *);
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern char *GetSCRCharaAIWorkPtr(void *);
extern void allResetLineAttr(char *);
extern void setEventLinePrio(char *, int, int);
extern void setEventLineAttr(char *, int, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void updateUserPathWork(void *, char *);
extern void updateHumanCtrlWork(void *, char *, char *);
extern void updateGazeIKWork(char *, void *);
extern int getLastPassagePointIdx(char *);
extern int getLastPassageAreaIdx(char *);
extern char *getPointDataByAreaIdx(char *, int, int);
extern void _SCRStartLWS(void *, int, int, int);
extern int getWayFinish(char *);
extern float iosGetATan2fExact(float, float);
extern float iosGetRandom(void);
extern float calcProgRotRatio(float, float, float, float, float);
extern void SCRCharaTurnDirectInput(void *, float);
extern void scrRunM(int);
extern int iosCreatePartition(void *, int);
extern char *GetScriptCharacterClass(void *);
extern void CharaCtrlResetCtrlStatus(void *);
extern char *_SCRMallocAlign(int, int, int);
extern void createUserPathWork(void *, void *, int, float, float);
extern void *memset(void *, int, unsigned int);
extern void setAttainRangeData(void *, void *, float, float, float, float);
extern void setCreateTempAttain(void *, int);
extern char *GetScriptClass(void *);
extern void createHumanCtrlWork(void *, char *, unsigned int *, void *);
extern void setAttainModePathWork(void *, int);
extern void setFollowModePathWork(void *, int);
extern void _setExecBaseMoveWork(void *, int);
extern void setUserPathMode(void *, int);
extern char *getEditWorkInitData(int);
extern int getPointPosFromEvent(char *, int, s128 *);
extern void setAttainmentPos(void *, void *);
extern void setDashHumanCtrlWork(void *, int);
extern void setExecGazeIKWork(void *, int);
extern void setGoingAngleGazeIKWork(void *, float);
extern void SetScriptObjDeleteCallBackFunc(void *, void (*)(void), void *);
extern void deleteUserPathWork(char *);

static void shaman_thread(char *w);
static void delete_shaman(void *obj);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    vu0_quatToRotation(out, quat);
    vu0_setTrans(out, pos);
}

static inline void setPrio(char *w, int i)
{
    setEventLinePrio(w + 0x10, i, 0x81);
    setEventLinePrio(w + 0x10, i + 100, 0x81);
}

static inline void updateLines(char *w, char *pw, char *dl)
{
    float x, z;
    int i, k;
    float q;

    allResetLineAttr(pw);
    z = ((float *)*(void **)(dl + 0x134))[2];
    x = ((float *)*(void **)(dl + 0x134))[0];
    z = __builtin_fabsf(z - -2690.0f);
    for (i = 0; i < 2; i++) {
        q = z + (float)(i + 1) * 5.0f;
        k = (int)(q / 5.0f);
        if ((unsigned)k < 14)
            setPrio(w, k);
        q = z - (float)i * 5.0f;
        k = (int)(q / 5.0f);
        if ((unsigned)k < 14) {
            setPrio(w, k);
            if (x < 2698.0f)
                setEventLineAttr(pw, k, 4);
            else if (x > 2702.0f)
                setEventLineAttr(pw, k + 100, 4);
        }
    }
}

static inline void updateCtrl(char *w)
{
    void *d = GameObject_DORMIN_P[2];
    void *th = isysGetThisSubThread();

    CharaCtrlResetAllScriptCtrlStatus(th);
    updateUserPathWork(th, w + 0x10);
    updateHumanCtrlWork(th, w + 0x3C70, w + 0x10);
    updateGazeIKWork(GetCharacterClass(th), (void *)GetLayoutClass(d)->worldPos);
}

static inline char *lastPoint(char *pw)
{
    int p = getLastPassagePointIdx(pw);
    return getPointDataByAreaIdx(pw, p, getLastPassageAreaIdx(pw));
}

void st_boss_dead(int arg)
{
    register BossStatus *boss REGPIN("$18") = bossStatGetActiveBoss();
    int thr = (int)isysGetThisSubThread();
    char *obj, *s3p, *p;
    int *anim;
    int bgm, cam;
    register int next REGPIN("$18");
#ifdef TARGET_PC
    char *endMotion;
#endif

    scrInit(thr);
    scriptIntrAllDeleteJump(thr);
    gameflowAlertDisable = 1;
    gameflowBossEyeCameraDisable(1);
    setSmallManagerSystemLock(1);
    if (boss) {
        obj = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B8);
        gameflowSetPauseEnable(0);
        if (gstatTimeAttackMode)
            gStatStopTimeAttack();
#ifdef TARGET_PC
        /* The object is deleted before the wait for the end motion below reads its work. The PS2 reads through the
         * null into low memory; here the motion is noted while the object is there. */
        endMotion = *(char **)(getSCRDataCtrlWork(obj) + 0x417C);
#endif
        anim = GetAnimationClass(obj);
        p = resourceData(&boss->deathMotion);
        goto t1;
    l1:
        scrRun();
    t1:
        if (*anim != (int)p)
            goto l1;
        scrRun();
        if (boss->option1)
            YattsukeSetPlayerR1ON(1);
        if (boss->deathStage) {
            stagemanager_loadstagecore(rootPtn, boss->deathStage, boss->area, 0);
            s3p = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B8);
            anim = GetAnimationClass(s3p);
            p = resourceData(&boss->deathStageMotion);
            goto t2;
        l2:
            scrRun();
        t2:
            if (*anim != (int)p)
                goto l2;
            effect_death(*(int *)(resourceData(&boss->deathEffect) + 8), s3p);
        }
        D_0017AF74 = 4;
        cam = get_main_cameraman();
        set_post_boss_dead_playable_flag_camera_etc_condition(cam, 1);
        while (__gameMode & 1)
            scrRun();
        YattsukeSetPlayerR1ON(0);
        while (!(bgm = bgmStandby(AdpcmSeq_P_DOWN, 0, 0, 0)))
            scrRun();
        while (CheckDeathTentacle())
            scrRun();
        if (bgmChkStandbyComplete(bgm))
            bgmPlay(bgm, 100.0f);
        D_0017AF7C = 0;
        SetPlayerStatusDispSw(1);
        if (!gstatTimeAttackMode) {
            addPlayerMaxHp(boss->hp);
            addPlayerMaxGrip(boss->grip);
        }
#ifdef TARGET_PC
        if (resourceData((unsigned int *)endMotion)) {
#else
        if (resourceData((unsigned int *)(*(char **)(getSCRDataCtrlWork(obj) + 0x417C)))) {
#endif
            if (!stagemanager_checkstageAlreadyLoadedByStageData(StageData_PLAYER_BATTLE_END_MOT)) {
                PauseGame(1);
                goto t5;
            l5:
                scrRun();
            t5:
                if (!stagemanager_checkstageAlreadyLoadedByStageData(StageData_PLAYER_BATTLE_END_MOT))
                    goto l5;
                ReleaseGame(1);
            }
        }
        if (D_0017AF7C == 0) {
            do {
                CharaCtrlSetOutsideScriptCtrlStatus(SCRGetFirstObj((char *)&gcGlobalVar + 0x2B0), *(int *)(ScriptCtrlDef_SCRPlayerBreakDown + 4));
                scrRun();
            } while (D_0017AF7C == 0);
        }
        set_post_boss_dead_playable_flag_camera_etc_condition(cam, 0);
        if (D_0017AF7C != 2) {
            do {
                scrRun();
            } while (D_0017AF7C != 2);
        }
        bgmStop(bgm, 0, 2.0f);
        if (boss->deathStage) {
            stagemanager_unloadstagecore(boss->deathStage);
            endBossDeathEffect();
        }
        bossStatSetDeadBoss((int)boss);
        SetPlayerStatusDispSw(0);
        playerEnableDeath = 1;
        next = bossStatSrhSheetAliveBoss();
        if (next == 0 && !gstatTimeAttackMode) {
            scriptIntrSignal(ScrIntrDef_GAME_ENDING);
        } else {
            scriptIntrSignal(ScrIntrDef_JUMP_HOKORA);
            bossStatSetActiveBoss(next);
        }
        gameflowSetPauseEnable(1);
    }
    gameflowAlertDisable = 0;
    gameflowBossEyeCameraDisable(0);
    isysJumpSubThread(st_boss_status, (void *)arg);
}

int getBossCloudObj(void)
{
    return D_0017AF78;
}

void bossCloudStart(void)
{
    D_0017AF74 = 1;
}

void YattsukeGetSeamlessAreaCenter(float *center, int area)
{
    int x = (area % 10) * 600 - 2700;

    center[0] = -x;
    center[1] = 0.0f;
    center[2] = (area / 10) * 600 - 2700;
    center[3] = 1.0f;
}

void rootscripttest(void)
{
    BossStatus *b;
    isysGetThisSubThread();
    for (;;) {
        b = bossStatGetActiveBoss();
        if (b != 0 && D_0017AF70 != 0 && bossStatBootChk() >= 0 && *(int *)(gStatGetGObjAdrs(*(int *)&b->gameObject) + 8) != 0)
            D_0017AF70 = 0;
        scrRun();
    }
}

void bossDemoPlayerBreakDownAccept(void)
{
    D_0017AF7C = 1;
}

void bossDemoPlayerBreakDownEnd(void)
{
    D_0017AF7C = 2;
}

void st_boss_status(void)
{
    int temp_v0;

    temp_v0 = (int)isysGetThisSubThread();
    scrInit(temp_v0);
    scriptIntrAllDeleteJump(temp_v0);
    scriptIntrEntryJump(ScrIntrDef_DEAD_BOSS, temp_v0, D_0017AF80);
loop_1:
    scrRun();
    goto loop_1;
}

/* Script loop of the shaman in the ending: lights the event lines next to Dormin, starts the end camera when Dormin
 * reaches its trigger, and while the guards A and B are walking turns to Dormin and casts the freezing spell on it when
 * it comes near the shaman or the guards C and E. */
static void shaman_thread(char *w)
{
    char *pw = w + 0x10;
    void *th = isysGetThisSubThread();

    endingFlowShamanStat = 1;
    for (;;) {
        void *dormin = GameObject_DORMIN_P[2];
        ObjLayout *dl = GetLayoutClass(dormin);
        ObjLayout *ml = GetLayoutClass(th);
        int busy;
        void *gb;
        char *pa;
        char *pb;
        float *edit;
        Vec4 m[4];
        VecQ d;
        float a;
        float r;

        updateLines(w, pw, dl);
        updateCtrl(w);
        if (*(int *)(w + 0x3CB0) == 0 && lastPoint(pw) != 0) {
            short k = *(short *)(lastPoint(pw) + 0x1C);
            if (k == 1) {
                *(int *)(w + 0x3CB0) = k;
                _SCRStartLWS(GameObject_END_PLAYABLE1_END_CAM_TRIGGER[2], -1, 4, 0);
                endingFlowShamanStat = 2;
            }
        }
        if (*(float *)(w + 0x3CB4) > 0.0f
            && MotionKind_SHAMAN_SPELL_START != *GetAnimationClass(th)
            && MotionKind_SHAMAN_SPELL_LOOP != *GetAnimationClass(th)
            && MotionKind_SHAMAN_SPELL_END != *GetAnimationClass(th)) {
            float t = *(float *)(w + 0x3CB4) - gcGlobalVar.dt;
            float u = 0.0f;
            *(float *)(w + 0x3CB4) = t;
            if (!(t <= u))
                u = t;
            *(float *)(w + 0x3CB4) = u;
        }
        busy = 0;
        gb = GameObject_GUARD_B_P[2];
        pa = GetSCRCharaAIWorkPtr(GameObject_GUARD_A_P[2]) + 0x10;
        pb = GetSCRCharaAIWorkPtr(gb) + 0x10;
        if (getWayFinish(pa) == 0 || getWayFinish(pb) == 0)
            busy = 1;
        if (busy) {
            if (*(int *)(w + 0x3CB8) != 0)
                goto turn;
            edit = *(float **)(w + 0x3CBC);
            if (*(float *)(w + 0x3CB4) <= 0.0f) {
                if (vu0_distXZ(dl->worldPos, ml->worldPos) <= edit[0])
                    goto turn;
            } else {
                ASM_BARRIER(""); /* keeps the Original's jump over this arm */
            }
            if (vu0_distXZ(dl->worldPos, GetLayoutClass(GameObject_GUARD_C_P[2])->worldPos) <= edit[3])
                goto turn;
            edit = *(float **)(w + 0x3CBC);
            if (vu0_distXZ(dl->worldPos, GetLayoutClass(GameObject_GUARD_E_P[2])->worldPos) <= edit[3]) {
            turn:
                quatPosToMatrix(m[0], ml->worldQuat, ml->worldPos);
                vu0_invert(m[0], m[0]);
                vu0_apply(d.f, m[0], dl->worldPos);
                d.f[1] = 0;
                vu0_normalize3(d.f, d.f);
                a = iosGetATan2fExact(d.f[0], d.f[2]);
                if (__builtin_fabsf(a) < 0.087266464f) {
                    float rnd = iosGetRandom();
                    *(float *)(w + 0x3CB4) = (*(float **)(w + 0x3CBC))[1] + rnd * (*(float **)(w + 0x3CBC))[2];
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRShamanSpell[1]);
                } else {
                    char *p = *(char **)GetAnimationClass(th);
                    r = calcProgRotRatio(a, (float)*(int *)(p + 0x74) * 0.017453294f, gcGlobalVar.dt,
                                         GetCharacterClass(th)->turnRate * 0.017453294f, *(float *)(p + 0x78));
                    if (a > 0.0f) {
                        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoR[1]);
                        SCRCharaTurnDirectInput(th, r);
                    } else if (a < 0.0f) {
                        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRGoL[1]);
                        SCRCharaTurnDirectInput(th, -r);
                    }
                }
            }
        }
        if (MotionKind_SHAMAN_SPELL_LOOP == *GetAnimationClass(th)) {
            CharaCtrlSetOutsideScriptCtrlStatus(dormin, ScriptCtrlDef_SCRDorminFreeze[1]);
            *(int *)(w + 0x3CB8) = 0;
        }
        isysGetThisSubThread();
        scrRunM(1);
    }
}

void nico_shamanStart(void)
{
    void *th = isysGetThisSubThread();
    int part = iosCreatePartition(rootPtn, 0x3CF3);
    char *c;
    char *w;
    char *pw;
    char *hc;
    float v[4];
    float pos[4];

    *(int *)(GetScriptCharacterClass(th) + 0x11FC) = part;
    CharaCtrlResetCtrlStatus(th);
    CharaCtrlResetAllScriptCtrlStatus(th);
    c = GetScriptCharacterClass(th);
    w = _SCRMallocAlign(part, 0x3CC0, 0x10);
    *(char **)(c + 0x1200) = w;
    pw = w + 0x10;
    hc = w + 0x3C70;
    *(char **)(w + 0x3CBC) = getEditWorkInitData(*(int *)(GetScriptClass(th) + 0x40));
    CharaCtrlResetCtrlStatus(th);
    createUserPathWork(th, pw, 0, 5.0f, 10.0f);
    memset(v, 0, 0x10);
    v[3] = 1.0f;
    setAttainRangeData(pw, v, 0.0f, 1.0f, 3.1415926f, 10.0f);
    setCreateTempAttain(pw, 0);
    getPointPosFromEvent(pw, 0, (s128 *)pos);
    setAttainmentPos(pw, pos);
    createHumanCtrlWork(th, hc, *(unsigned int **)(GetScriptClass(th) + 0x44), pw);
    setAttainModePathWork(pw, 0);
    _setExecBaseMoveWork(hc, 1);
    setDashHumanCtrlWork(hc, 1);
    setUserPathMode(pw, 0);
    *(int *)(w + 0x3CB0) = 0;
    *(float *)(w + 0x3CB4) = 0.0f;
    *(int *)(w + 0x3CB8) = 0;
    setExecGazeIKWork(GetCharacterClass(th), 1);
    setGoingAngleGazeIKWork(GetCharacterClass(th), 80.0f);
    SetScriptObjDeleteCallBackFunc(th, (void (*)(void))delete_shaman, 0);
    scrRunM(1);
    isysJumpSubThread((void (*)(void))shaman_thread, w);
}

static void delete_shaman(void *obj)
{
    deleteUserPathWork(GetSCRCharaAIWorkPtr(obj) + 0x10);
}
