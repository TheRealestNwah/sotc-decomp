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
extern char *bossStatGetActiveBoss(void);
extern void *isysGetThisSubThread(void);
extern void scrInit(int);
extern void scriptIntrAllDeleteJump(int);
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
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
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

static inline void vecNormalize(float *dst, float *src)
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
                         : : "r"(dst), "r"(src) : "memory");
}

static inline void quatRot(float *out, float *quat)
{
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
                         : : "r"(out), "r"(quat) : "memory");
}

static inline void setTrans(float *out, float *pos)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    quatRot(out, quat);
    setTrans(out, pos);
}

static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline float distXZ(float *a, float *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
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
    updateGazeIKWork(GetCharacterClass(th), *(void **)(GetLayoutClass(d) + 0x134));
}

static inline char *lastPoint(char *pw)
{
    int p = getLastPassagePointIdx(pw);
    return getPointDataByAreaIdx(pw, p, getLastPassageAreaIdx(pw));
}

void st_boss_dead(int arg)
{
    register char *boss asm("$18") = (char *)bossStatGetActiveBoss();
    int thr = (int)isysGetThisSubThread();
    char *obj, *s3p, *p;
    int *anim;
    int bgm, cam;
    register int next asm("$18");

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
        anim = GetAnimationClass(obj);
        p = resourceData((unsigned int *)(boss + 0x30));
        goto t1;
    l1:
        scrRun();
    t1:
        if (*anim != (int)p)
            goto l1;
        scrRun();
        if ((*(unsigned *)(boss + 0x50) >> 1) & 1)
            YattsukeSetPlayerR1ON(1);
        if (*(int *)(boss + 0x38)) {
            stagemanager_loadstagecore(rootPtn, *(int *)(boss + 0x38), *(unsigned char *)(boss + 0x51), 0);
            s3p = SCRGetFirstObj((char *)&gcGlobalVar + 0x2B8);
            anim = GetAnimationClass(s3p);
            p = resourceData((unsigned int *)(boss + 0x34));
            goto t2;
        l2:
            scrRun();
        t2:
            if (*anim != (int)p)
                goto l2;
            effect_death(*(int *)(resourceData((unsigned int *)(boss + 0x3C)) + 8), s3p);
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
            addPlayerMaxHp(*(float *)(boss + 0xB4));
            addPlayerMaxGrip(*(float *)(boss + 0xB8));
        }
        if (resourceData((unsigned int *)(*(char **)(getSCRDataCtrlWork(obj) + 0x417C)))) {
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
        if (*(int *)(boss + 0x38)) {
            stagemanager_unloadstagecore(*(int *)(boss + 0x38));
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
    char *b;
    isysGetThisSubThread();
    for (;;) {
        b = bossStatGetActiveBoss();
        if (b != 0 && D_0017AF70 != 0 && bossStatBootChk() >= 0 && *(int *)(gStatGetGObjAdrs(*(int *)(b + 0xE8)) + 8) != 0)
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
        char *dl = GetLayoutClass(dormin);
        char *ml = GetLayoutClass(th);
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
                if (distXZ(*(float **)(dl + 0x134), *(float **)(ml + 0x134)) <= edit[0])
                    goto turn;
            } else {
                __asm__(""); /* keeps the Original's jump over this arm */
            }
            if (distXZ(*(float **)(dl + 0x134), *(float **)(GetLayoutClass(GameObject_GUARD_C_P[2]) + 0x134)) <= edit[3])
                goto turn;
            edit = *(float **)(w + 0x3CBC);
            if (distXZ(*(float **)(dl + 0x134), *(float **)(GetLayoutClass(GameObject_GUARD_E_P[2]) + 0x134)) <= edit[3]) {
            turn:
                quatPosToMatrix(m[0], *(float **)(ml + 0x13C), *(float **)(ml + 0x134));
                matInverse(m[0], m[0]);
                matApply(d.f, m[0], *(float **)(dl + 0x134));
                d.f[1] = 0;
                vecNormalize(d.f, d.f);
                a = iosGetATan2fExact(d.f[0], d.f[2]);
                if (__builtin_fabsf(a) < 0.087266464f) {
                    float rnd = iosGetRandom();
                    *(float *)(w + 0x3CB4) = (*(float **)(w + 0x3CBC))[1] + rnd * (*(float **)(w + 0x3CBC))[2];
                    CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRShamanSpell[1]);
                } else {
                    char *p = *(char **)GetAnimationClass(th);
                    r = calcProgRotRatio(a, (float)*(int *)(p + 0x74) * 0.017453294f, gcGlobalVar.dt,
                                         *(float *)(GetCharacterClass(th) + 0x72C) * 0.017453294f, *(float *)(p + 0x78));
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
