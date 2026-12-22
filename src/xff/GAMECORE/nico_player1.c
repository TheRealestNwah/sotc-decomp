typedef struct {
    unsigned int ref;
    float time;
} MotListItem;

typedef struct {
    char pad0[0xC];
    int count;
    MotListItem *items;
} MotList;

typedef struct {
    char *motion;
    char pad4[4];
    float frame;
    float prevFrame;
    char pad10[0x1C];
    float rate;
} AnimationClass;

typedef struct {
    char pad0[0x6C];
    unsigned int bits : 9;
    unsigned int fixed : 1;
} MotionKind;

typedef struct {
    int down;
    int x4;
    int push;
} PadManager;

extern int *DldSysUndefSymbol;
extern char gcGlobalVar[];
extern PadManager padManagerData;
extern int __gameMode;
extern int ControlMode_PLAYER_JUMP_ATTACK;
extern int ControlMode_PLAYER_JUMP;
extern int ControlMode_PLAYER_RUN_FALL;
extern int ControlMode_PLAYER_HANG_AFTER_FALL;
extern int ControlMode_PLAYER_JUMP_WATER;
extern int *ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon;
extern int *ScriptCtrlDef_SCRPlayerPickUp;
extern int *ScriptCtrlDef_SCRPlayerAvoid;
extern int *ScriptCtrlDef_SCRPlayerJumpLow;
extern int *ScriptCtrlDef_SCRPlayerJumpMiddle;
extern int *ScriptCtrlDef_SCRPlayerJumpHigh;
extern int *ScriptCtrlDef_SCRPlayerBossExist;
extern int *ScriptCtrlDef_SCRPlayerBossNear;
extern int *ScriptCtrlDef_SCRPlayerParachute;
extern int *ScriptCtrlDef_SCRPlayerWhistle;
extern void *ScriptRequestEffectDef_SWORDEXTRACT;
extern MotList SH_SwordExtractMotListDEFAULT;
extern long D_0017AE80;
extern int D_0017AE88;

extern void *isysGetThisSubThread(void);
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern AnimationClass *GetAnimationClass(void *);
extern void *nico_GetPlayerCharacterRidingHorseObject(void *);
extern int StageManagerCheckAreaExist(void *);
extern void MVHIST_Update(void *, void *);
extern void ColCont_Update(void *, void *, int);
extern void ColCont2_Update(void *, void *);
extern void CharaCtrlSetScriptCtrlStatus(void *, int);
extern void CharaCtrlResetScriptCtrlStatus(void *, int);
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void CharaCtrlResetAllScriptCtrlStatus(void *);
extern char *GetPlayerControlButtonContext(void);
extern int GAMEUTIL_is_push_or_down_1p_button(int, int);
extern char *GAMEUTIL_get_motion_kind(void *);
extern void GetMotionNodeQuaternionPos(void *, void *, void *, int, int);
extern int chkPossessWeapon(int);
extern void *SearchNearestObjByGroup(void *, void *, int *, float *);
extern void ExecEff(void *, int, void *, int, void *);
extern int updatePowerWork(void *, float, float, float);
extern float getAttackPowerRatio(void);
extern void *SCRGetFirstObj(void *);
extern int bossStatBootChk(void);
extern char *bossStatGetActiveBoss(void);
extern int _omakeSelectFlagChk(int);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern int get_object_interest_mode_target_game_camera(void *);
extern void set_object_interest_mode_target_game_camera(void *, int);
extern void scrRunM(int);
extern void func_00078168(char *);
extern void func_000767D0(char *);
extern void func_0007C1C0(void *, char *);
extern void func_00075EF0(char *);
extern void func_00075D08(char *);
extern void func_00078F30(void *, char *);
extern void func_00076338(char *);
extern void func_000764B0(char *);
extern void func_00076698(char *);
extern int func_00075BA0(void *);

extern char SH_WeaponChangeMotList2DEFAULT[];
extern int *ScriptCtrlDef_SCRPlayerWeaponChangeExec;
extern int SeList_cursor;
extern int chkMotionList(int, void *);
extern int is_doing_nico_sight_on(void *);
extern void end_nico_sight_on(void *);
extern int selectWeaponNext(int);
extern int selectWeaponBefore(int);
extern int sePlaySystemSound(int);
extern void func_0007A8F0(void *, int);

/*
 * Weapon change: while a weapon-change motion plays, the next and previous buttons step the chosen weapon (w + 0x7C)
 * and play the cursor sound. Afterwards the choice becomes the current weapon (w + 0x70). The explicit returns after
 * the final calls give the sibling-call `j`. nico_player1's delay slots depend on this function being defined first.
 */
static void func_00076180(char *w)
{
    void *t = isysGetThisSubThread();
    int *anim = (int *)GetAnimationClass(t);
    int played;

    if (chkMotionList(anim[0], SH_WeaponChangeMotList2DEFAULT) != 0) {
        int pad;
        int one;
        char *g;

        if (*(int *)(w + 0x80) != 0)
            return;
        g = gcGlobalVar;
        pad = padManagerData.push;
        one = 1;
        played = 0;
        if (pad & (one << *(int *)(g + 0x318))) {
            char *s = w + 0x190;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            *(int *)(w + 0x7C) = selectWeaponNext(*(int *)(w + 0x7C));
            played = 1;
        } else if (pad & (one << *(int *)(g + 0x314))) {
            char *s = w + 0x190;

            if (is_doing_nico_sight_on(s) == one)
                end_nico_sight_on(s);
            *(int *)(w + 0x7C) = selectWeaponBefore(*(int *)(w + 0x7C));
            played = 1;
        }
        CharaCtrlSetScriptCtrlStatus(t, ScriptCtrlDef_SCRPlayerWeaponChangeExec[1]);
        if (played) {
            sePlaySystemSound(SeList_cursor);
            return;
        }
    } else {
        int old;

        *(int *)(w + 0x80) = 0;
        if (GetCharacterClass(t)[0x360] == 0)
            return;
        if (chkMotionList(anim[1], SH_WeaponChangeMotList2DEFAULT) == 0)
            return;
        if (chkMotionList(anim[0], SH_WeaponChangeMotList2DEFAULT) != 0)
            return;
        old = *(int *)(w + 0x70);
        *(int *)(w + 0x70) = *(int *)(w + 0x7C);
        func_0007A8F0(t, old);
        return;
    }
}

#define I(o) (*(int *)(w + (o)))
#define F(o) (*(float *)(w + (o)))

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline float distanceXZ(void *a, void *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "vsqrt Q, vf7x\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline int isPushed(PadManager *pad, int button)
{
    int bit = 1 << button;

    return (pad->push & bit) != 0;
}

static inline int isDown(PadManager *pad, int button)
{
    int bit = 1 << button;

    return (pad->down & bit) != 0;
}

/* No horse, or one whose stage area isn't loaded */
static inline void updateHorseExist(void *th)
{
    char *chr = GetCharacterClass(th);
    int none = 0;
    void *horse = nico_GetPlayerCharacterRidingHorseObject(th);

    if (horse == 0 || *(int *)(GetCharacterClass(horse) + 0x1170) == 0 ||
        StageManagerCheckAreaExist(*(void **)(GetLayoutClass(horse) + 0x134)) != 0)
        none = 1;
    chr[0x534] = none;
}

static inline void updateCollision(void *self, char *w, char *hist)
{
    int jump = 1;
    void *th;
    int mode;

    MVHIST_Update(hist, self);
    th = isysGetThisSubThread();
    mode = *(int *)(GetCharacterClass(th) + 0x750);
    if (mode != ControlMode_PLAYER_JUMP_ATTACK && mode != ControlMode_PLAYER_JUMP && mode != ControlMode_PLAYER_RUN_FALL && mode != ControlMode_PLAYER_HANG_AFTER_FALL)
        jump = mode == ControlMode_PLAYER_JUMP_WATER;
    ColCont_Update(w + 0xDC0, th, jump);
    ColCont2_Update(w + 0xDD0, th);
    D_0017AE80 = *(long *)(w + 0xDD0);
    D_0017AE88 = *(int *)(w + 0xDE0);
}

static inline void updateFlyWeaponLock(void *th, char *w)
{
    if (I(0x188) == 1) {
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon[1]);
        if (GAMEUTIL_is_push_or_down_1p_button(0, *(int *)(GetPlayerControlButtonContext() + 0xC)) == 0)
            I(0x188) = 0;
    } else {
        CharaCtrlResetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerLockBeginFlyWeapon[1]);
    }
}

static inline void updateNodePos(void *th, char *w)
{
    char *kind = GAMEUTIL_get_motion_kind(th);

    if (kind != 0 && ((MotionKind *)kind)->fixed == 1)
        GetMotionNodeQuaternionPos(w + 0x490, w + 0x4A0, th, 0x10000, 1);
}

static inline void updatePickUp(char *w)
{
    void *th = isysGetThisSubThread();
    int index = 0;
    float dist;

    if (chkPossessWeapon(9) == 0) {
        void *obj = SearchNearestObjByGroup(gcGlobalVar + 0x290, *(void **)(GetLayoutClass(th) + 0x134), &index, &dist);

        if (obj != 0) {
            float range = *(float *)(*(char **)(w + 0x184) + 0x74);

            register void *self __asm__("$4") = th;

            if (dist < range * range) {
                *(void **)(w + 0xD90) = obj;
                CharaCtrlSetScriptCtrlStatus(self, ScriptCtrlDef_SCRPlayerPickUp[1]);
            }
        }
    }
}

static inline int isPassed(AnimationClass *anim, float time)
{
    float rate = anim->rate;
    float start = anim->prevFrame * rate;
    float end = anim->frame * rate;

    return start < time && time <= end;
}

static inline void updateSwordExtract(char *w)
{
    void *th = isysGetThisSubThread();
    AnimationClass *anim = GetAnimationClass(th);
    int n = SH_SwordExtractMotListDEFAULT.count;
    MotListItem *item = SH_SwordExtractMotListDEFAULT.items;
    int i;

    for (i = 0; i < n; i++, item++) {
        if (anim->motion == dldResolve(&item->ref)) {
            float rate = anim->rate;
            float start = anim->prevFrame * rate;
            float end = anim->frame * rate;

            if (start < item->time && item->time <= end) {
            ExecEff(ScriptRequestEffectDef_SWORDEXTRACT, 0, th, 0, w + 0xA0);
            return;
            }
        }
    }
}

static inline int isButtonPushed(char *g, PadManager *pad)
{
    int bit = 1 << *(int *)(g + 0x31C);

    return pad->push & bit;
}

static inline void updateAvoid(char *w)
{
    void *th = isysGetThisSubThread();
    PadManager *pad = &padManagerData;
    char *g = gcGlobalVar;
    int bit = 1 << *(int *)(g + 0x32C);

    if (pad->push & bit) {
        F(0x164) = 0.2f;
    } else if (pad->down & bit) {
        F(0x164) -= *(float *)(g + 0x180);
        F(0x164) = F(0x164) <= 0.0f ? 0.0f : F(0x164);
    } else {
        F(0x164) = 0.0f;
    }
    if (!(__gameMode & 1) && F(0x164) > 0.0f && isButtonPushed(gcGlobalVar, &padManagerData))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerAvoid[1]);
}

static inline void updateJump(char *w)
{
    void *th = isysGetThisSubThread();
    float *prm = *(float **)(w + 0x184);

    if (updatePowerWork(th, prm[6], prm[7], prm[8])) {
        if (getAttackPowerRatio() < 0.33f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpLow[1]);
        else if (getAttackPowerRatio() < 0.66f)
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpMiddle[1]);
        else
            CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerJumpHigh[1]);
    }
}

static inline void updateBoss(void)
{
    void *th = isysGetThisSubThread();
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);

    if (obj != 0 && bossStatBootChk() > 0) {
        char *boss = bossStatGetActiveBoss();

        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossExist[1]);
        if (boss != 0) {
            char *me = GetLayoutClass(th);
            char *it = GetLayoutClass(obj);

            if (distanceXZ(*(void **)(me + 0x134), *(void **)(it + 0x134)) <= *(float *)(boss + 0xDC))
                CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerBossNear[1]);
        }
    }
}

static inline void updateParachute(void)
{
    void *th = isysGetThisSubThread();

    if (_omakeSelectFlagChk(0x18))
        CharaCtrlSetScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerParachute[1]);
}

static inline void updateWhistle(void *th)
{
    void *obj = SCRGetFirstObj(gcGlobalVar + 0x2B8);
    void *cam = get_game_camera(get_main_cameraman());
    int mode = get_object_interest_mode_target_game_camera(cam);

    if (obj == 0 || func_00075BA0(th) == 0) {
        if (mode == 1)
            set_object_interest_mode_target_game_camera(cam, 0);
    } else {
        if (mode == 0)
            set_object_interest_mode_target_game_camera(cam, 1);
        CharaCtrlSetOutsideScriptCtrlStatus(th, ScriptCtrlDef_SCRPlayerWhistle[1]);
    }
}

/* The player's main loop: refreshes the control status flags every frame. */
void nico_player1(char *w)
{
    void *th = isysGetThisSubThread();

    func_00078168(w);
    for (;;) {
        char *hist = w + 0xE00;

        updateHorseExist(th);
        updateCollision(th, w, hist);
        func_000767D0(w);
        updateFlyWeaponLock(th, w);
        updateNodePos(th, w);
        func_0007C1C0(th, w);
        updatePickUp(w);
        func_00075EF0(w);
        func_00075D08(w);
        updateSwordExtract(w);
        updateAvoid(w);
        func_00076180(w);
        func_00078F30(th, w);
        func_00076338(w);
        isysGetThisSubThread();
        updateJump(w);
        updateBoss();
        func_000764B0(w);
        updateParachute();
        func_00076698(w);
        updateWhistle(th);
        scrRunM(1);
        CharaCtrlResetAllScriptCtrlStatus(th);
    }
}
