#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/game_camera.h"

#ifdef TARGET_PC
#define PORT_CAM_get_camera_position_by_look_at_1(a0, a1, a2, a3) \
    ((void (*)(int, int, int, float))CAM_get_camera_position_by_look_at)(a0, a1, a3, a2)
#else
#define PORT_CAM_get_camera_position_by_look_at_1 \
    ((void (*)(void *, void *, float, void *))CAM_get_camera_position_by_look_at)
#endif
#ifdef TARGET_PC
#define PORT_CAM_get_update_yaw_by_view_cut_avoid_cntrl_2(a0, a1, a2, a3, a4, a5) \
    ((float (*)(int, int, int, float, float, float))CAM_get_update_yaw_by_view_cut_avoid_cntrl)(a3, a4, a5, a0, a1, a2)
#else
#define PORT_CAM_get_update_yaw_by_view_cut_avoid_cntrl_2 \
    ((float (*)(float, float, float, void *, void *, void *))CAM_get_update_yaw_by_view_cut_avoid_cntrl)
#endif
#ifdef TARGET_PC
#define PORT_GAMEUTIL_increase_yaw_3(a0, a1, a2) ((float (*)(int, float, float))GAMEUTIL_increase_yaw)(a2, a0, a1)
#else
#define PORT_GAMEUTIL_increase_yaw_3 ((float (*)(float, float, int))GAMEUTIL_increase_yaw)
#endif
#ifdef TARGET_PC
#define PORT_GAMEUTIL_increase_pitch_4(a0, a1, a2, a3, a4, a5) \
    ((float (*)(int, int, float, float, float, float))GAMEUTIL_increase_pitch)(a4, a5, a0, a1, a2, a3)
#else
#define PORT_GAMEUTIL_increase_pitch_4 ((float (*)(float, float, float, float, int, int))GAMEUTIL_increase_pitch)
#endif
#ifdef TARGET_PC
#define PORT_doit_double_spring_interp_cntrl_5(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a3, a1, a2)
#else
#define PORT_doit_double_spring_interp_cntrl_5 ((float (*)(char *, float, float, int))doit_double_spring_interp_cntrl)
#endif
#ifdef TARGET_PC
#define PORT_doit_double_spring_interp_cntrl3D_6(a0, a1, a2, a3, a4) \
    ((int (*)(int, int, int, float))doit_double_spring_interp_cntrl3D)(a0, a1, a2, a4)
#else
#define PORT_doit_double_spring_interp_cntrl3D_6 \
    ((void (*)(char *, s128 *, int, int, float))doit_double_spring_interp_cntrl3D)
#endif
#ifdef TARGET_PC
#define reset_double_spring_interp_cntrl(a0, a1) ((float (*)(int, float))reset_double_spring_interp_cntrl)(a0, a1)
#endif
#ifdef TARGET_PC
#define get_camera_collision_data(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13) \
    ((int (*)(int, int, int, int, int, int, float, int, float, int, int, int, int))get_camera_collision_data)(a0, a1, a2, a3, a4, a5, a11, a6, a12, a7, a8, a9, a10)
#endif
#ifdef TARGET_PC
#define doit_double_spring_interp_cntrl(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a2, a1, a3)
#endif
#ifdef TARGET_PC
#define GAMEUTIL_increase_pitch(a0, a1, a2, a3, a4, a5) \
    ((float (*)(int, int, float, float, float, float))GAMEUTIL_increase_pitch)(a0, a5, a1, a2, a3, a4)
#endif
#ifdef TARGET_PC
#define CAM_get_update_pitch_by_view_cut_avoid_cntrl(a0, a1, a2, a3, a4, a5) \
    ((float (*)(int, int, int, float, float, float))CAM_get_update_pitch_by_view_cut_avoid_cntrl)(a0, a4, a5, a1, a2, a3)
#endif
#ifdef TARGET_PC
#define CAM_doit_target(a0, a1, a2, a3, a4, a5) ((void (*)(int, int, float))CAM_doit_target)(a0, a1, a5)
#endif
#ifdef TARGET_PC
#define CAM_doit_look_at_spring(a0, a1, a2, a3, a4) \
    ((void (*)(int, int, int, float))CAM_doit_look_at_spring)(a0, a1, a2, a4)
#endif
#ifdef TARGET_PC
#define CAM_act_warp_camera_warp_cntrl(a0, a1, a2, a3, a4) \
    ((int (*)(int, float, float, int, int))CAM_act_warp_camera_warp_cntrl)(a0, a3, a4, a1, a2)
#endif

/* The in-game camera: mode selection, the camera modes and the public queries. A call through a cast keeps
   the argument or return types the Original's call was compiled with. */

static void updateGameCamera(GameCamera *g, void *arg);
static int selectCameraMode(GameCamera *g, void *arg);
static int requestCameraParams(void *mgr, CameraWork *a1, GameCamera *g, void *a3, void *t0);
static int requestCommonParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2);
static int requestRegionParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2);
static int requestObjectParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2);
static void changeCameraMode(GameCamera *p, int mgr);
static void stepCameraMode(GameCamera *g, void *arg);
static void initCameraWork(CameraWork *p, void *a1);
static void updateSharedControls(CameraWork *cam, char *ctx, void *coll);
static void updateLookAt(CameraWork *a, char *b, int arg);
static void turnByRightStick(char *o);
static float getFollowRoll(char **cam);
static void commitCameraData(CameraWork *self, char *cam, int arg);
static void stepResetMode(CameraWork *s, int *pending, void *arg);
static void stepDefaultMode(CameraWork *s, char *g, void *arg);
static void updateDefaultAngles(CameraWork *c, char *p, char *mgr);
static void stepYawPitchMode(CameraWork *s, char *g, char *prm, void *arg);
static void stepMode2(CameraWork *cam, CameraMode2Work *g, void *arg);
static void stepMode3(CameraWork *cam, char *g, void *arg);
static void updateLookAroundAngles(CameraWork *cam, char *arg);
static void stepMode4(CameraWork *cam, char *g, void *arg);
static void stepMode5(CameraWork *cam, char *g, void *arg);
static void startMode6(CameraWork *cam, char *work, int mode);
static void stepMode6(CameraWork *s, char *g, void *arg);
static void initLwsMode(LwsMode *a);
static void startLwsMode(LwsMode *a, CameraWork *b, void *c);
static void copyLwsParam(CamWork *a, int id, void *c);
static void advanceLwsMode(LwsMode *a, void *b, void *c, int force);
static void calcLwsCamera(LwsMode *m, CameraWork *cm, void *cam);
static void interpLwsTransition(LwsMode *cam, char **mode, int arg2);
static void getCameraDirection(float *dir, float *pos, LwsMode *mode, CameraWork *cam);
static void stepLwsFixedMode(CameraWork *self, LwsMode *src, void *arg);
static void stepLwsMovieMode(CameraWork *self, char *src_, void *arg);
static int setLwsAnimation(Cam *c, int v);
static int isBossLookActive(CameraWork *p);
static void initMode0(int *p);
static void initMode1(char *c, int reset);
static void initMode2(CameraMode2Work *c);
static void initMode3(char *c);
static void initMode4(char *c);
static void initMode5(char *c, int flag);
static void initMode6(int *a);
static void initMode7(void *a);
static void initMode8(void *a);
static void setModeParamPointers(char *dst, char *src);
static void releaseCameraWork(CameraWork *cam);
static int hasCharacterTarget(void *cam);
static void resetOnTargetChange(char *c, void *o);
static void updateGroundContact(char *c, char *o);
static void updateCameraParams(void *cm, char *c, void *a2);
static void advanceMode7(void *a, void *b, void *c);
static int advanceMode8(void *a, void *b, void *c);
static int isInstantView(GameCamera *c);
static void updateViewDistance(char *o, GameCamera *c, int flag);
static void updateTimeScale(char **o, GameCamera *c, int flag);
static void outputCameraView(void *cm, char *c);
static void updateBossLookTimer(CameraWork *cam);
static void getConditionTypeKind(int *type, int *kind, void *obj, char *cam);
static int getObjectLayoutId(void *obj);
static void exitMode0(void *unused, void *work, int mode);
static void exitMode1(void *unused, char *c, int mode);
static void exitMode2(void *unused, CameraMode2Work *c, int mode);
static void exitMode3(void *unused, void *work, int mode);
static void exitMode4(void *unused, void *work, int mode);
static void exitMode5(void *unused, char *c, int mode);
static void exitMode6(void *unused, void *work, int mode);
static void exitMode7(CameraWork *cam, Demo *d, int mode);
static void exitMode8(CameraWork *cam, Demo *d, int mode);
static void exitAllModes(CameraWork *self, char *c, int mgr);
static void startMode1(CameraWork *self, char *c, int mode);
static void startMode2(CameraWork *self, CameraMode2Work *c, int mode);
static void startMode3(CameraWork *self, char *c, int mode);
static void startMode4(CameraWork *self, char *c, int mode);
static void startMode5(CameraWork *self, char *c, int mode);
static void startMode7(CameraWork *self, LwsMode *other, int mode);
static void startMode8(CameraWork *self, LwsMode *other, int mode);
static void createFinder(void *f, void *ptn);
static void resetWarpControl(CameraWork *cam);
static void clearCollisionResults(CameraWork *cam, char *unused, void *unused2);
static void placeAtDefaultDistance(char *o, char *c, void *t);
static float getLwsViewDistance(CamSpring *c);
static float getLwsTimeScale(LwsMode *p);
static void resetAfterBadFrames(CameraWork *obj, char *camera, int mode);
static void fillKeysAndValues(void *dst, float *buf, int n, float v);
static int getValueOfLargestKey(float *out, int n, float *keys, float *vals, float def);
static void aimAtTargetAngles(float *yaw, float *pitch, char *c, char *p, char *q);
static void startSpringFollow(char *w, char *cam, char *prm);
static void updateFollowSpring(SpringPos *w, float *prm, int on, s128 *pos);
static void updateSeekDirection(Seeker *s, float *range, char *g);
static int getLookObjectPosition(s128 *out, LwsMode *p);
static void restoreGameMode(LwsMode *p);
static int bootScriptLwsAnimation(LwsMode *c, void *unused);
static int usesOwnLookAt(int kind);
static void controlLwsDemoScript(LwsMode *w, int start);
static int checkCollisionBothWays(void *out, s128 *from, s128 *to, void *x, void *e);

static inline float distXZsq(void *a, void *b)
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

static inline int bossCamOk(void *boss)
{
    int b = bossStatGetActiveBoss();
    int r;
    float y;
    if (b == BossStatus_SNAKE_C) {
        if (*(float *)((char *)((ObjLayout *)GetLayoutClass(boss))->worldPos + 4) < -37.5f)
            return 0;
    } else if (b == BossStatus_NARGA) {
        if (*(float *)((char *)((ObjLayout *)GetLayoutClass(boss))->worldPos + 4) < -13.5f)
            return 0;
    }
    return 1;
}

/* Boots or ends the boss subjective camera animation from the pad buttons and the distance to the boss. */
void check_and_boot_boss_subjective_camera_lws_animation(float nearDist, float farDist)
{
    void *player;
    void *boss;
    int param;
    int cur;
    ObjLayout *pl;
    ObjLayout *bl;
    float d;
    int pressed;
    int one;
    int ma;
    int mb;
    int on;

    player = GAMEUTIL_get_player_obj();
    boss = GAMEUTIL_get_boss_obj();
    param = get_boss_subjective_camera_lws_animation_param();
    if (player == 0 || boss == 0 || param == 0)
        return;
    cur = get_main_type_camera_lws_animation();
    pl = GetLayoutClass(player);
    bl = GetLayoutClass(boss);
    d = distXZsq((void *)pl->worldPos, (void *)bl->worldPos);
    pressed = 0;
    one = 1;
    ma = one << gcGlobalVar.btnA;
    on = padManagerData.on;
    if (((on & ma) && (padManagerData.trg & (one << gcGlobalVar.btnB)))
        || ((padManagerData.trg & ma) && (on & (one << gcGlobalVar.btnB))))
        pressed = 1;
    if (cur != 0 && param == get_camera_lws_animation_param(cur)) {
        if (pressed == 1)
            goto end;
        if (farDist * farDist < d)
            goto end;
        if (bossCamOk(boss))
            return;
    end:
        end_camera_lws_animation_by_paramID(param);
        return;
    } else if (pressed == 1) {
        if (d < nearDist * nearDist) {
            if (bossCamOk(boss)) {
                boot_camera_lws_animation_by_script(param);
                return;
            }
        }
        sePlaySystemSound(SeList_beep_test);
        return;
    }
}

/* Constructs the game camera: condition work, parameter manager and each mode's work block. */
void constructor_game_camera(GameCamera *g, void *arg)
{
    g->x000 = 0;
    g->x004 = 0;
    constructor_camera_etc_condition(g->etcCondition);
    constructor_game_camera_param_manager(g->paramManager);
    g->mode = -1;
    g->lastMode = -1;
    initCameraWork((char *)&g->work, arg);
    initMode0((char *)&g->x2C40);
    initMode1(g->x2C44, 1);
    initMode2(g->x2D20);
    initMode3(g->x2DE0);
    initMode4(g->x2ED0);
    initMode5(g->x2FF0, 1);
    initMode6(g->x3120);
    initMode7(g->x3270);
    initMode8(g->x34E0);
    constructor_camera_pause_rise(g->pauseRise);
    setModeParamPointers(g, get_interp_game_camera_param_game_camera_param_manager(g->paramManager));
}

/* One frame of the running camera: picks the mode, updates the shared controls and the mode, outputs the result. */
static void updateGameCamera(GameCamera *g, void *arg)
{
    CameraWork *cm = &g->work;
    int r = hasCharacterTarget(arg);
    int flag;
    int mode;
    char *p;

    if (r == 1) {
        g->x004 = r;
        resetOnTargetChange(g, arg);
        GAMEUTIL_get_1p_right_analog_input((float *)(g->work.stick), (float *)(((char *)&g->work + 0x10)));
        g->mode = selectCameraMode(g, arg);
        CAM_doit_target(g->work.target, get_cur_camera_target(arg), cm, g, arg, D_0017B720);
        CAM_doit_objective_target_visibility(g->work.visibility, (char *)&g->work.cur, cm, g, arg);
        updateGroundContact(cm, g);
        doit_camera_place_status(g->work.placeStatus, g, arg, D_0017B720);
        updateCameraParams(cm, g, arg);
        changeCameraMode(g, arg);
        if (g->mode == 7)
            advanceMode7(g->x3270, cm, arg);
        else if (g->mode == 8)
            advanceMode8(g->x34E0, cm, arg);
        updateSharedControls(cm, g, arg);
        stepCameraMode(g, arg);
        flag = isInstantView(g);
        updateViewDistance(cm, g, flag);
        doit_camera_view_angle_cntrl(cm->viewAngle, g, flag, D_0017B720);
        updateTimeScale(cm, g, flag);
        doit_camera_final_update(cm->finalUpdate, cm, g, arg, D_0017B720);
        outputCameraView(arg, cm);
        mode = g->mode;
        if (mode == 7)
            p = g->x3270;
        else if (mode == 8)
            p = g->x34E0;
        else
            p = 0;
        if (cm->x1838 == 1 || mode == 0 || (p != 0 && *(int *)(p + 0x98) == 1)
            || act_camera_cutout_game_camera_param_manager(g->paramManager, g) == 1)
            SetCameraResetSw(1);
        else
            SetCameraResetSw(0);
        commitCameraData(cm, g, arg);
    } else {
        GAMEUTIL_constructor_col_plane_info(g->work.colPlane);
        outputCameraView(arg, cm);
    }
    g->lastMode = g->mode;
}

static inline int isHeld(GameCamera *g)
{
    if (g->x2C40 > 0)
        return 1;
    return 0;
}

static inline int isFixedPointLws(char *lws)
{
    return setLwsAnimation(lws, get_fixed_point_type_camera_lws_animation());
}

static inline int isMainLws(char *lws)
{
    return setLwsAnimation(lws, get_main_type_camera_lws_animation());
}

static inline int isStickMoved(CameraWork *cam)
{
    if (cam->x008 == 1 && (*(float *)((char *)cam + 0xC) != 0.0f || *(float *)((char *)cam + 0x10) != 0.0f))
        return 1;
    return 0;
}

static inline int isPushInterestButton(GameCamera *g)
{
    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 1
        || (g->x3110 == 1
            && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1))
        return 1;
    return 0;
}

static inline int isBossInterest(int mode, GameCamera *g)
{
    CameraWork *cam = &g->work;
    float pos[4];

    if (cam->x004 == 1 && !isBossLookActive(cam) && !D_0017B730 && isPushInterestButton(g) == 1) {
        if (mode == 4)
            return 1;
        if (GAMEUTIL_get_boss_interest_position(pos, 0) == 1
            || CheckSwordIndicateAimPoint(CAM_get_target_obj(cam->target)) > 0)
            return 1;
    }
    return 0;
}

static inline int isPushObjectButton(GameCamera *g)
{
    if (g->x3110 == 0 && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1)
        return 1;
    return 0;
}

static inline int isObjectInterest(GameCamera *g, void *arg)
{
    CameraWork *cam = &g->work;
    void *target = get_cur_camera_target(arg);

    if (cam->x004 == 1 && !isBossLookActive(cam) && GAMEUTIL_get_horse_obj() != 0
        && GAMEUTIL_get_riding_horse_object(target) == 0 && g->x3114 == 1 && isPushObjectButton(g) == 1) {
        g->x3118 = GAMEUTIL_get_horse_obj();
        return 1;
    }
    g->x3114 = 0;
    *(int *)&g->x3118 = 0;
    return 0;
}

static inline int isReset(GameCamera *g)
{
    int r = 0;
    CameraMode2Work *dir = g->x2D20;

    if (D_0017B720 > 0.0f) {
        if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B734) == 1) {
            dir->x094 = 1;
            dir->x098 = 3;
            r = 1;
        } else if (CAM_motion_kind_get_interest_dir_reset_attr_target(g->work.target) != 0) {
            dir->x094 = 1;
            if (dir->x098 == 0)
                dir->x098 = CAM_motion_kind_get_interest_dir_reset_attr_target(g->work.target);
            r = 1;
        }
    }
    if (r == 0) {
        if (dir->x094 != 0) {
            r = 1;
            dir->x094 = 2;
        }
        if (r == 0) {
            dir->x094 = 0;
            dir->x098 = 0;
        }
    }
    return r;
}

static inline int resetOrMovieOrCutout(GameCamera *camera)
{
    int mode = camera->mode;
    int reset;

    if (mode == 0 || mode == 8)
        reset = 1;
    else
        reset = 0;
    if (reset == 1 || act_camera_cutout_game_camera_param_manager((int *)(camera->paramManager), camera) == 1)
        return 1;
    return 0;
}

/* Picks the camera mode for this frame. */
static int selectCameraMode(GameCamera *g, void *arg)
{
    CameraWork *cam = &g->work;
    int mode;

    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 0)
        D_0017B730 = 0;
    updateBossLookTimer(cam);
    if (isHeld(g) == 1)
        mode = 0;
    else if (isFixedPointLws(g->x3270) == 1)
        mode = 7;
    else if (isMainLws(g->x34E0) == 1)
        mode = 8;
    else if (CAM_motion_kind_is_look_around_motion_target(g->work.target) == 1)
        mode = 3;
    else if (isStickMoved(cam) == 1)
        mode = 6;
    else if (isBossInterest(g->lastMode, g) == 1)
        mode = 4;
    else if (isObjectInterest(g, arg) == 1)
        mode = 5;
    else if (isReset(g) == 1)
        mode = 2;
    else
        mode = 1;
    if (resetOrMovieOrCutout(g) == 1) {
        D_0017B730 = 0;
        cam->x1828 = 0.0f;
    }
    return mode;
}

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

/* Gathers this frame's camera parameter requests into the update data manager. */
static int requestCameraParams(void *mgr, CameraWork *a1, GameCamera *g, void *a3, void *t0)
{
    int done = 0;
    char *p;
    char *ps;
    int st;
    int i;
    int mode = g->mode;

    if (mode == 7)
        p = g->x3270;
    else if (mode == 8)
        p = g->x34E0;
    else
        p = 0;
    ps = a1->placeStatus;
    st = get_manage_obj_status_camera_place_status(ps);
    doit_camera_etc_condition(g->etcCondition, g, t0, D_0017B720);
    if (p != 0 && *(int *)(p + 0x90) != 0) {
        char *q = dldResolve((unsigned int *)(get_camera_lws_animation_param(*(int *)(p + 0x90)) + 0x80));
        if (q != 0) {
            reset_game_camera_param_update_data_manager(mgr, 1);
            set_update_data_game_camera_param_update_data_manager(mgr, 0, q, a3, a1, 1.0f);
            done = 1;
        }
    }
    if (done == 0) {
        for (i = 2; i >= 0; i--) {
            int s = get_place_status_camera_place_status(ps);
            if (s == 0)
                done = requestCommonParam(mgr, a1, a3, i, st, g, t0);
            else if (s == 1)
                done = requestRegionParam(mgr, a1, a3, i, st, g, t0);
            else if (s == 2)
                done = requestObjectParam(mgr, a1, a3, i, st, g, t0);
            if (done == 1)
                break;
        }
        if (done == 0) {
            int *sh = SCameraModeConditionParam_INSURANCE;
            if (sh != DldSysUndefSymbol) {
                reset_game_camera_param_update_data_manager(mgr, 1);
                set_update_data_game_camera_param_update_data_manager(mgr, 0, (void *)*sh, a3, a1, 1.0f);
            } else {
#ifdef TARGET_PC
                {
                    __builtin_trap();
                }
#else
                __asm__ __volatile__("break 0");
#endif
            }
        }
    }
}

static inline void camCondInit(CamCond *c, int place, int sub, char *etc, int t2, void *target, void *lobj)
{
    ObjCharacter *cls = GetCharacterClass(target);
    int cnt = 0;

    c->place = place;
    c->sub = sub;
    c->layout = getObjectLayoutId(lobj);
    if (cls != 0) {
        c->obj[0] = cls->controlTarget;
        cnt = 1;
        getConditionTypeKind(&c->type[0], &c->kind[0], cls->controlTarget, etc);
        if (cls->controlTarget != target) {
            c->obj[1] = target;
            getConditionTypeKind(&c->type[1], &c->kind[1], target, etc);
            cnt = 2;
        }
    }
    c->count = cnt;
    c->etc = etc;
    c->t2 = t2;
}

static inline int camSegMatch(CamSeg *seg, CamCond *c)
{
    int j;

    if (seg->place == c->place
        && (seg->sub == c->sub || seg->sub == 1000000)
        && (seg->layout == c->layout || seg->layout == 1000000)) {
        for (j = 0; j < c->count; j++) {
            if (seg->type == c->type[j] && (seg->kind == c->kind[j] || seg->kind == 1000000)) {
                if (is_pass_camera_etc_condition(seg->cond, c->etc + 0x10) == 1)
                    return 1;
            }
        }
    }
    return 0;
}

/* Requests the first place-independent condition segment that matches. */
static int requestCommonParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2)
{
    CamCond c;
    int n;
    CamSeg *seg;
    int i;

    n = 0;
    seg = get_mode_condition_segment_camera_place_status(&n, 0, cam->placeStatus);
    camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam->target), 0);
    for (i = 0; i < n; i++) {
        if (camSegMatch(&seg[i], &c) == 1) {
            reset_game_camera_param_update_data_manager(mgr, 1);
            set_update_data_game_camera_param_update_data_manager(mgr, 0, &seg[i], data, cam, 1.0f);
            return 1;
        }
    }
    return 0;
}

/* Requests the first region condition segment that matches, else falls back to requestCommonParam. */
static int requestRegionParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2)
{
    CamCond c;
    int n;
    int boss;
    void *lobj;
    CamSeg *seg;
    int i;

    n = 0;
    boss = is_parent_obj_boss_camera_region(get_hit_camera_region_camera_place_status(cam->placeStatus));
    lobj = get_manage_obj_camera_place_status(cam->placeStatus);
    seg = get_mode_condition_segment_camera_place_status(&n, 1, cam->placeStatus);
    camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam->target), lobj);
    for (i = 0; i < n; i++) {
        if (boss != 0 && seg[i].f18 != 0x1F0000 && seg[i].f18 != 0x1F8000)
            continue;
        if (camSegMatch(&seg[i], &c) == 1) {
            reset_game_camera_param_update_data_manager(mgr, 1);
            set_update_data_game_camera_param_update_data_manager(mgr, 0, &seg[i], data, cam, 1.0f);
            return 1;
        }
    }
    return requestCommonParam(mgr, cam, data, place, sub, etc, t2);
}

/* Requests the last matching object condition segment, else falls back to requestCommonParam. */
static int requestObjectParam(void *mgr, CameraWork *cam, void *data, int place, int sub, char *etc, int t2)
{
    CamCond c;
    int n;
    int ret;
    void *lobj;
    CamSeg *seg;
    int k;
    int m;
    int last;
    int i;
    char *ps = cam->placeStatus;

    lobj = get_manage_obj_camera_place_status(ps);
    ret = 0;
    if (lobj != 0) {
        n = 0;
        seg = get_mode_condition_segment_camera_place_status(&n, 2, ps);
        camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam->target), lobj);
        m = *(int *)(ps + 0x1C);
        reset_game_camera_param_update_data_manager(mgr, m);
        for (k = 0; k < m; k++) {
            CamPlaceEnt *e = &((CamPlaceEnt *)(ps + 0x20))[k];
            EE_LONG mask = e->mask & 0x1F8000;
            last = m - 1;
            for (i = 0; i < n; i++) {
                if (seg[i].f18 != mask && seg[i].f18 != 0x1F8000)
                    continue;
                if (camSegMatch(&seg[i], &c) == 1) {
                    set_update_data_game_camera_param_update_data_manager(mgr, k, &seg[i], data, cam, e->w);
                    break;
                }
            }
            if (is_already_set_game_camera_param_update_data_manager(mgr, k) == 0)
                break;
            if (k == last)
                ret = 1;
        }
    }
    if (ret == 1)
        return 1;
    return requestCommonParam(mgr, cam, data, place, sub, etc, t2);
}

/* On a mode change, runs the old mode's exit and the new mode's start. */
static void changeCameraMode(GameCamera *p, int mgr)
{
    char *cam = get_game_camera(mgr);
    CameraWork *s = &p->work;

    if (*(int *)(cam + 0x1360) != *(int *)(cam + 0x1364)) {
    switch (p->lastMode) {
    case 0: exitMode0(s, p, mgr); break;
    case 1: exitMode1(s, p->x2C44, mgr); break;
    case 2: exitMode2(s, p->x2D20, mgr); break;
    case 3: exitMode3(s, p->x2DE0, mgr); break;
    case 4: exitMode4(s, p->x2ED0, mgr); break;
    case 5: exitMode5(s, p->x2FF0, mgr); break;
    case 6: exitMode6(s, p->x3120, mgr); break;
    case 7: exitMode7(s, p->x3270, mgr); break;
    case 8: exitMode8(s, p->x34E0, mgr); break;
    }
    CAM_reset_mode_ratio_follow_rot(s->followRot, p->lastMode, p);
    s->x228 = 0;
    s->x22C = s->yawSpeed;
    s->x230 = s->pitchSpeed;
    ASM_BARRIER_VOLATILE("" ::: "memory");
    switch (p->mode) {
    case 0: exitAllModes(s, p, mgr); return;
    case 1: startMode1(s, p->x2C44, mgr); return;
    case 2: startMode2(s, p->x2D20, mgr); return;
    case 3: startMode3(s, p->x2DE0, mgr); return;
    case 4: startMode4(s, p->x2ED0, mgr); return;
    case 5: startMode5(s, p->x2FF0, mgr); return;
    case 6: startMode6(s, p->x3120, mgr); return;
    case 7: startMode7(s, p->x3270, mgr); return;
    case 8: startMode8(s, p->x34E0, mgr); return;
    }
    } else {
        *(float *)&s->x228 += D_0017B720;
    }
}

/* Runs the current mode's per-frame step. */
static void stepCameraMode(GameCamera *g, void *arg)
{
    char *cam = (char *)&g->work;

    switch (*(unsigned int *)&g->mode) {
    case 0:
        stepResetMode(cam, (int *)&g->x2C40, arg);
        return;
    case 1:
        stepDefaultMode(cam, g->x2C44, arg);
        return;
    case 2:
        stepMode2(cam, g->x2D20, arg);
        return;
    case 3:
        stepMode3(cam, g->x2DE0, arg);
        return;
    case 4:
        stepMode4(cam, g->x2ED0, arg);
        return;
    case 5:
        stepMode5(cam, g->x2FF0, arg);
        return;
    case 6:
        stepMode6(cam, g->x3120, arg);
        return;
    case 7:
        stepLwsFixedMode(cam, g->x3270, arg);
        return;
    case 8:
        stepLwsMovieMode(cam, g->x34E0, arg);
        break;
    }
}

static inline void initSp(Sp *s)
{
    s->a = ZeroPoint;
    s->b = ZeroPoint;
    s->c = (*(u_long128 *)&ZUnitVector);
    s->x = s->y = 0.0f;
    s->z = 4.5f;
}

/* Constructs the shared camera work. */
static void initCameraWork(CameraWork *p, void *a1)
{
    float zero = 0.0f;
    float one = 1.0f;
    float eps = 0.0001f;
    p->x000 = 0;
    p->x004 = p->x008 = 1;
    *(float *)((char *)p + 0x10) = zero;
    *(float *)((char *)p + 0xC) = zero;
    constructor_game_camera_mode_local_parameter(p->x014);
    initSp((Sp *)((char *)&p->cur.pos));
    initSp((Sp *)((char *)&p->base.pos));
    initSp((Sp *)((char *)&p->next.pos));
    initSp((Sp *)((char *)&p->final.pos));
    initSp((Sp *)((char *)&p->prev.pos));
    p->horizontalDist = one;
    constructor_double_spring_interp_cntrl(p->x1A4, eps);
    *(float *)((char *)p + 0x1C4) = zero;
    constructor_camera_view_angle_cntrl(p->viewAngle);
    constructor_double_spring_interp_cntrl(p->x208, eps);
    ((float (*)(void *, float))reset_double_spring_interp_cntrl)(p->x208, one);
    *(float *)&p->x228 = zero;
    p->x22C = p->x230 = zero;
    p->yawSpeed = p->pitchSpeed = zero;
    CAM_constructor_target(p->target, a1);
    CAM_constructor_target_visibility(p->visibility);
    constructor_camera_target_lost_angle(p->lostAngle);
    constructor_camera_target_approach(p->approach);
    constructor_camera_default_angle(p->defaultAngle);
    *(u_long128 *)((char *)p + 0xF20) = (*(u_long128 *)&ZUnitVector);
    p->xF30 = p->xF34 = zero;
    p->xF38 = p->xF3C = 0;
    CAM_constructor_look_at_spring(p->lookAtSpring);
    CAM_constructor_base_look_at(p->baseLookAt);
    *(u_long128 *)((char *)p + 0x1010) = ZeroPoint;
    p->targetDist = one;
    CAM_reset_target_offset(p->targetOffset);
    constructor_camera_dist_to_look_at(p->distToLookAt);
    init_camera_place_status(p->placeStatus);
    GAMEUTIL_constructor_col_plane_info(p->colPlane);
    CAM_constructor_follow_rot(p->followRot);
    CAM_reset_view_cut_avoid_cntrl(p->viewCut, 1);
    CAM_reset_obstacle_avoid_cntrl(p->obstacleAvoid);
    constructor_camera_final_update(p->finalUpdate);
    constructor_camera_collision_data(&p->x17B0);
    createFinder(p->finder0, a1);
    createFinder(p->finder1, a1);
    p->x1828 = zero;
    p->x182C = 0;
    resetWarpControl(p);
    *(u_long128 *)((char *)p + 0x1880) = ZeroVector;
    *(u_long128 *)((char *)p + 0x1890) = ZeroPoint;
    *(u_long128 *)((char *)p + 0x18A0) = ZeroVector;
    *(u_long128 *)((char *)p + 0x18B0) = ZeroPoint;
    p->x18C0 = 0;
    *(float *)&p->x18C4 = zero;
    p->x18C8 = 0;
}

/* Runs the shared controls (target lost, approach, look at, distance, obstacle and view cut avoidance). */
static void updateSharedControls(CameraWork *cam, char *ctx, void *coll)
{
    char *vc = cam->viewCut;
    char *p;
    int m;

    clearCollisionResults(cam, ctx, coll);
    doit_camera_target_lost_angle(cam->lostAngle, cam, ctx, coll, D_0017B720);
    doit_camera_target_approach(cam->approach, cam, ctx, coll, D_0017B720);
    CAM_doit_base_look_at(cam->baseLookAt, cam, ctx, coll, D_0017B720);
    doit_camera_dist_to_look_at(cam->distToLookAt, cam, ctx, coll, D_0017B720);
    CAM_doit_look_at_spring(cam->lookAtSpring, cam, ctx, coll, D_0017B720);
    CAM_doit_obstacle_avoid_cntrl(cam->obstacleAvoid, cam, ctx, coll, D_0017B720);
    doit_camera_default_angle(cam->defaultAngle, cam, ctx, coll, D_0017B720);
    GAMEUTIL_get_direction_by_yaw_pitch(cam->xF20, cam->x770, cam->x774);
    cam->xF30 = cam->x770;
    cam->xF34 = cam->x774;
    cam->xF3C = 0;
    cam->xF38 = 0;
    placeAtDefaultDistance(cam, ctx, coll);
    updateLookAt(cam, ctx, coll);
    turnByRightStick(cam);
    p = *(char **)(ctx + 0x2C44);
    m = *(int *)(ctx + 0x1360);
    if (m < 7) {
        if (m > 0) {
            if (m == 1)
                CAM_set_param_view_cut_avoid_cntrl(vc, *(float *)(p + 0x70), *(float *)(p + 0x8C));
            else
                CAM_set_param_view_cut_avoid_cntrl(vc, 0.0f, 0.0f);
            CAM_doit_view_cut_avoid_cntrl(vc, cam, ctx + 0x2C44, D_0017B720);
            return;
        }
    }
    CAM_reset_view_cut_avoid_cntrl(vc, 0);
}

#define IP(p, o) (((UQ *)((char *)(p) + (o)))->i)

static inline int isFixMode(char *b)
{
    int m = IP(b, 0x1360);
    if (m == 0 || m == 8)
        return 1;
    return 0;
}

static inline int isNoFollow(char *b)
{
    if (isFixMode(b) == 1 || act_camera_cutout_game_camera_param_manager(b + 0x50, b) == 1)
        return 1;
    return 0;
}

/* Updates the look-at point and, when following, rotates the camera position after it. */
static void updateLookAt(CameraWork *a, char *b, int arg)
{
    s128 tgt[1];
    s128 sum[1];
    s128 ax[1];
    s128 ay[1];
    s128 az[1];
    s128 diff[1];
    float offs[4];
    float d[4];
    float e[4];
    int flag;
    char *cd;
    char *base;
    char *p;
    char *q;
    int m;
    int c;
    int r;

    cd = (char *)&a->base.pos;
    base = a->baseLookAt;
    flag = 0;
    tgt[0] = *(s128 *)((char *)base + 0x10);
    if (isNoFollow(b) == 1) {
        if (IP(b, 0x1360) == 8)
            tgt[0] = *(s128 *)((char *)b + 0x3720);
        a->x1010.q = tgt[0];
    } else {
        az[0] = *(s128 *)((char *)cd + 0x20);
        CAM_get_camera_space_axisXY(ax, ay, az, *(float *)((char *)a + 0x1C0));
        p = a->lookAtSpring;
        e[0] = vu0_dot3(base + 0x20, ax);
        e[1] = vu0_dot3(base + 0x20, ay);
        e[2] = vu0_dot3(base + 0x20, az);
        vu0_sub3(diff, tgt, ((char *)&a->x1010));
        d[0] = vu0_dot3(diff, ax);
        d[1] = vu0_dot3(diff, ay);
        d[2] = vu0_dot3(diff, az);
        offs[0] = GAMEUTIL_get_spring_damp_offset(*(float *)((char *)p + 0x70), d[0], *(float *)((char *)p + 0x30), 0.0f, 0.0f, e[0], -1.0f, 0.001f,
            D_0017B720);
        offs[1] = GAMEUTIL_get_spring_damp_offset(*(float *)((char *)p + 0x74), d[1], *(float *)((char *)p + 0x34), 0.0f, 0.0f, e[1], -1.0f, 0.001f,
            D_0017B720);
        offs[2] = GAMEUTIL_get_spring_damp_offset(*(float *)((char *)p + 0x78), d[2], *(float *)((char *)p + 0x38), 0.0f, 0.0f, e[2], -1.0f, 0.001f,
            D_0017B720);
        if (is_leave_camera_dist_to_look_at(a) == 1)
            *(float *)((char *)cd + 0x38) += offs[2];
        GAMEUTIL_get_offset_position_by_option_space(((char *)&a->x1010), ((char *)&a->x1010), offs, 1, ax, ay, az);
    }
    *(float *)((char *)a + 0x1020) = vu0_dist3b(((char *)&a->x1010), cd);
    CAM_doit_target_offset(a->targetOffset, a, b, arg, D_0017B720);
    vu0_add3(sum, ((char *)&a->x1010), a->x10B0);
    q = cd + 0x10;
    if (GAMEUTIL_is_diff_nearly_equal_zero3D(q, sum, 0.001f) == 0) {
        flag = 1;
        *(s128 *)((char *)q + 0) = sum[0];
    }
    if (CAM_doit_follow_rot(a->followRot, a, b, D_0017B720) == 1)
        flag = 1;
    if (flag == 1)
        CAM_get_camera_position_by_look_at(cd, cd + 0x20, q, *(float *)((char *)cd + 0x38));
}

/* Turns the camera by the right stick, scaled by the distance ratio. */
static void turnByRightStick(char *o)
{
    float *look = (float *)(o + 0xA0);
    float *dir = (float *)(o + 0xC0);
    int clip[2];
    float rate;
    float yaw_rate;

    clip[0] = 0;
    clip[1] = 0;
    rate = 1.0f - GAMEUTIL_get_dist_ratio(*(float *)(o + 0x228) + ((float *)&D_0017B720)[0], 0.0f, 0.3f);
    yaw_rate = rate * *(float *)(o + 0x22C);
    rate = rate * *(float *)(o + 0x230);
    look[12] = GAMEUTIL_increase_yaw(&clip[0], look[12], yaw_rate * ((float *)&D_0017B720)[0]);
    look[13] = GAMEUTIL_increase_pitch(&clip[1], look[13], rate * ((float *)&D_0017B720)[0], 1.48352985f,
        -1.48352985f, 0);
    if (clip[0] || clip[1]) {
        GAMEUTIL_get_direction_by_yaw_pitch(dir, look[12], look[13]);
        CAM_get_camera_position_by_look_at(look, dir, (float *)(o + 0xB0), look[14]);
    }
}

/* Roll angle that follows the target's orientation, scaled by the mode parameter. */
static float getFollowRoll(char **cam)
{
    float ang = 0.0f;

    if (*(int *)(*cam + 0x168)) {
        char *t = CAM_get_target_obj((char *)cam + 0x23C);
        char *lc;

        if (*(int *)(*cam + 0x16C) == 1)
            t = GAMEUTIL_get_parent_object(t);
        if (t != 0 && (lc = GetLayoutClass(t)) != 0) {
            FVec4 dir;
            FVec4 v;
            FVec4 q;
            float m[16] __attribute__((aligned(16)));

            *(s128 *)&q = *(s128 *)(lc + 0x80);
            vu0_axisY(&dir, &q);
            create_original_view_matrix(m, (char *)cam + 0xE0, (char *)cam + 0x100, &YUnitVector);
            iosApplyRotMatrix(&v, m, &dir);
            if (v.f[2] < 0.999f) {
                v.f[2] = 0.0f;
                vu0_normalize3(&v, &v);
                ang = iosGetACosfExact(vu0_dot3(&v, &YUnitVector));
                if (v.f[0] < 0.0f)
                    ang = -ang;
            }
        }
        ang = -ang;
    }
    return *(float *)(*cam + 0x170) * ang;
}

static inline void copyBlk(Blk *dst, Blk *src)
{
    dst->q0.q = src->q0.q;
    dst->q1.q = src->q1.q;
    dst->q2.q = src->q2.q;
    dst->yaw = src->yaw;
    dst->pitch = src->pitch;
    dst->z = src->z;
}

/* Stores this frame's camera data and how far yaw and pitch turned. */
static void commitCameraData(CameraWork *self, char *cam, int arg)
{
    Blk *next = (Blk *)((char *)&self->next.pos);
    Blk *prev = (Blk *)((char *)&self->prev.pos);
    Blk *base = (Blk *)((char *)&self->base.pos);
    Blk *cur = (Blk *)((char *)&self->cur.pos);
    float f;

    if (resetOrMovieOrCutout(cam) == 0 && self->x1838 != 1 && D_0017B720 != 0.0f) {
        self->yawSpeed = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(cur->yaw, next->yaw) / D_0017B720;
        f = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(cur->pitch, next->pitch) / D_0017B720;
    } else {
        f = 0.0f;
        self->yawSpeed = f;
    }
    self->pitchSpeed = f;
    resetAfterBadFrames(self, cam, arg);
    copyBlk(prev, cur);
    copyBlk(cur, next);
    copyBlk(base, cur);
    self->horizontalDist = vu0_distXZb(&cur->q1, &cur->q0);
    ((void (*)(void *, void *))drop_camera_cutout_flag_game_camera_param_manager)(cam + 0x50, &cur->q1);
    self->x004 = *(int *)(*(char **)(char *)self + 8);
    self->x008 = *(int *)(*(char **)(char *)self + 0xC);
}

/* Camera mode start: resets the collision data and the warp control, places the camera and
   look-at point safely, derives the view direction (0x100), distance (0x118) and yaw/pitch
   (0x110, 0x114), runs the first visibility and target offset update and the warp control,
   and counts the pending start down. */
static void stepResetMode(CameraWork *s, int *pending, void *arg)
{
    char *cam = (char *)&s->next.pos;
    char *look = (char *)&s->next.lookAt;
    char *col = (char *)&s->x17B0;
    char *warp = s->warp;
    float *dir;
    void *game;

    constructor_camera_collision_data(col);
    s->x1830 = 0;
    s->x1834 = 0;
    s->x1838 = 0;
    CAM_init_camera_warp_cntrl(warp, 0, 0, 0);
    dir = (float *)((char *)&s->next.dir);
    CAM_get_safety_cam_and_look_at_posi(cam, look, &s->base.pos, &s->base.lookAt, s, arg, 0);
    vu0_sub3(dir, (float *)look, (float *)cam);
    *(float *)(cam + 0x38) = vu0_length3b(dir);
    vu0_scale3(dir, dir, 1.0f / *(float *)(cam + 0x38));
    GAMEUTIL_get_yaw_pitch_by_direction((float *)((char *)&s->next.yaw), (float *)((char *)&s->next.pitch), dir);
    game = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(s->visibility, cam, s, cam, look, arg,
                                                           *(float *)(cam + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s->targetOffset, s, game, arg, D_0017B720);
    s->x1830 = *(int *)col;
    if (*(int *)col == 1 && s->x17BC != 1 && s->x17B8 == 0)
        s->x1834 = 0;
    else
        s->x1834 = 1;
    s->x1838 = s->x17BC;
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
    (*pending)--;
}

static inline void setCollisionResult(char *s)
{
    *(int *)(s + 0x1830) = *(int *)(s + 0x17B0);
    if (*(int *)(s + 0x17B0) == 1 && *(int *)(s + 0x17BC) != 1 && *(int *)(s + 0x17B8) == 0)
        *(int *)(s + 0x1834) = 0;
    else
        *(int *)(s + 0x1834) = 1;
    *(int *)(s + 0x1838) = *(int *)(s + 0x17BC);
}

static inline void updateNewBase(CameraWork *s, char *out, void *arg)
{
    char *game = get_game_camera(arg);

    CAM_doit_subjective_target_visibility_and_update_cam_data(s->visibility, out, s, out, &s->next.lookAt, arg,
                                                              *(float *)(out + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s->targetOffset, s, game, arg, D_0017B720);
    setCollisionResult(s);
}

static inline void placeCamera(CameraWork *s, char *g, void *arg, char *out, void *cam, void *look)
{
    CAM_get_safety_cam_and_look_at_posi(out, &s->next.lookAt, cam, look, s, arg, 0);
    vu0_sub3(&s->next.dir, &s->next.lookAt, out);
    *(float *)(out + 0x38) = vu0_length3(&s->next.dir);
    vu0_scale3(&s->next.dir, &s->next.dir, 1.0f / *(float *)(out + 0x38));
    GAMEUTIL_get_yaw_pitch_by_direction((float *)&s->next.yaw, (float *)&s->next.pitch, (char *)&s->next.dir);
    updateNewBase(s, out, arg);
    CAM_init_aim_angle_rot(g + 4, 0);
    CAM_init_aim_angle_rot(g + 0x48, 1);
    CAM_init_aim_angle_rot(g + 0x8C, 1);
    *(int *)(g + 0xD0) = 0;
    CAM_init_camera_warp_cntrl(s->warp, 2, 3, 1);
    reset_pitch_rot_cntrl_camera_target_approach(s->approach);
}

static inline void getRegion(void *region, float *radius, void *from, void *to, float r)
{
    GetCollisionDBRegion(region, radius, from, to, r);
}

/* Moves the camera for one frame: places it at once on a cutout or a warp, otherwise runs the collision check
   against the wanted position and lets the warp control turn it. */
static void stepDefaultMode(CameraWork *s, char *g, void *arg)
{
    Vec4 dir;
    Vec4 posi;
    Vec4 region;
    Vec4 newDir;
    float radius;
    char *cam = (char *)&s->base.pos;
    char *out = (char *)&s->next.pos;
    float *prm;
    void *warp;
    int w;

    if (act_camera_cutout_game_camera_param_manager(get_game_camera(arg) + 0x50, get_game_camera(arg)) == 1) {
        placeCamera(s, g, arg, out, cam, &s->base.lookAt);
        return;
    }
    prm = *(float **)g;
    warp = s->warp;
    w = CAM_act_warp_camera_warp_cntrl(warp, s, arg, prm[5], prm[6]);
    updateDefaultAngles(s, g, arg);
    if (w == 1 && *(int *)&prm[4] != 0) {
        float yaw = s->xF30;
        float pitch = s->xF34;

        if (*(int *)&prm[4] == 2)
            yaw = *(float *)(cam + 0x30);
        GAMEUTIL_get_direction_by_yaw_pitch(&dir, yaw, pitch);
        PORT_CAM_get_camera_position_by_look_at_1(&posi, &dir,
            *(float *)(cam + 0x38), (char *)&s->base.lookAt);
        placeCamera(s, g, arg, out, &posi, &s->base.lookAt);
        return;
    }
    {
        char *pos = (char *)&s->cur.pos;
        char *db = s->finder0;
        char *col = (char *)&s->x17B0;
        char *to;

        {
            register float a REGPIN("$f12") = 0.83333337f;
            register float b REGPIN("$f13") = 0.099999998f;
            register float c REGPIN("$f14") = 0.39999998f;

            getRegion(&region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
        }
        {
            void *grp = get_camera_move_collision_group(arg);
            void *rid = CAM_get_target_riding_obj(s->target);
            register float a REGPIN("$f12") = 0.83333337f;
            register float b REGPIN("$f13") = 0.099999998f;
            register float c REGPIN("$f14") = 0.39999998f;

            create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
        }
        get_camera_collision_data(col, s, pos, cam, db, &region, &s->base.lookAt,
                                  (void *)((ObjLayout *)GetLayoutClass(get_cur_camera_target(arg)))->worldPos, 0, w, arg, radius,
                                  *(float *)(cam + 0x38), D_0017B720);
        ((Vec4 *)out)[0].q = ((Vec4 *)cam)[0].q;
        ((Vec4 *)out)[1].q = ((Vec4 *)cam)[1].q;
        ((Vec4 *)out)[2].q = ((Vec4 *)cam)[2].q;
        ((Vec4 *)out)[3].f[0] = ((Vec4 *)cam)[3].f[0];
        ((Vec4 *)out)[3].f[1] = ((Vec4 *)cam)[3].f[1];
        ((Vec4 *)out)[3].f[2] = ((Vec4 *)cam)[3].f[2];
        to = (char *)&s->next.pos;
        if (*(int *)col == 1) {
            char *dirp;

            *(s128 *)out = *(s128 *)(col + 0x10);
            vu0_sub3(&newDir, (char *)&s->next.lookAt, to);
            *(float *)(out + 0x38) = vu0_length3(&newDir);
            vu0_scale3(&newDir, &newDir, 1.0f / *(float *)(out + 0x38));
            dirp = (char *)&s->next.dir;
            if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, &newDir, 0.0001f)) {
                *(s128 *)(out + 0x20) = newDir.q;
                GAMEUTIL_get_yaw_pitch_by_direction((float *)((char *)&s->next.yaw), (float *)((char *)&s->next.pitch), dirp);
            }
        }
        updateNewBase(s, out, arg);
        CAM_doit_camera_warp_cntrl(warp, s, s->xF30, s->xF34,
                                   prm[7] * get_mode_common_data_filter_base_dist_to_look_at(s), D_0017B720);
    }
}

#define DEG 0.017453294f

/* Default angle control: steps yaw and pitch toward the mode's targets and rebuilds the camera position. */
static void updateDefaultAngles(CameraWork *c, char *p, char *mgr)
{
    float keys[4];
    float vals[4];
    char *prm;
    char *look;
    char *ctl;
    float yawA;
    float pitchA;
    float yaw;
    float pitch;
    int force;
    int flag;
    int r1;
    int r2;
    int v;

    force = 0;
    look = (char *)&c->base.pos;
    prm = *(char **)p;
    yawA = *(float *)((char *)c + 0xF30);
    pitchA = *(float *)((char *)c + 0xF34);
    yaw = *(float *)((char *)look + 0x30);
    pitch = *(float *)((char *)look + 0x34);
    if (CAM_is_visible_now_target_visibility(c->visibility) == 0 ||
        is_safety_camera_default_angle(c->defaultAngle) == 1 ||
        is_must_reach_normal_default_angle(c, get_game_camera(mgr)) == 0 ||
        *(int *)((char *)(*(char **)c) + 4) == 2)
        force = 1;
    flag = 0;
    fillKeysAndValues(keys, vals, 4, yaw);
    if (force == 1) {
        if (*(int *)((char *)prm + 0x20) == 0) {
            v = *(int *)((char *)prm + 0x24);
            if (v == 1 || (v == 2 && CAM_motion_kind_is_accept_auto_rot_motion_target(c->target) == 1))
                flag = 1;
        } else if (*(int *)((char *)prm + 0x20) == 1) {
            flag = CAM_motion_kind_act_auto_yaw_rot_target(c->target) == force;
        }
    }
    if (flag == 1 && *(int *)((char *)(get_game_camera(mgr)) + 0x50) != 0 && 0.0f < *(float *)((char *)prm + 0x28))
        CAM_interp_reset_aim_rot_common(p + 4);
    CAM_set_interp_param_extend_aim_rot_common(p + 4, *(float *)((char *)prm + 0x28), *(float *)((char *)prm + 0x2C), 0.29999998211860657f);
    vals[0] = CAM_doit_aim_angle_rot(p + 4, flag, yaw, yawA, *(float *)((char *)prm + 0x30) * DEG, *(float *)((char *)prm + 0x34) * DEG,
                                     *(float *)((char *)prm + 0x38), *(float *)((char *)prm + 0x3C), *(float *)((char *)prm + 0x40), *(float *)((char *)prm + 0x44), D_0017B720);
    vals[1] = CAM_get_update_yaw_by_view_cut_avoid_cntrl(c->viewCut, c, p, yaw, yawA, D_0017B720);
    flag = 0;
    keys[0] = GAMEUTIL_get_difference_yaw_and_yaw(yaw, vals[0]);
    keys[1] = GAMEUTIL_get_difference_yaw_and_yaw(yaw, vals[1]);
    r1 = getValueOfLargestKey((float *)(look + 0x30), 4, keys, vals, yaw);
    fillKeysAndValues(keys, vals, 4, pitch);
    if (force == 1) {
        v = *(int *)((char *)prm + 0x48);
        if (v == 1 || (v == 2 && CAM_motion_kind_is_accept_auto_rot_motion_target(c->target) == 1))
            flag = 1;
    }
    if (flag == 1 && *(int *)((char *)(get_game_camera(mgr)) + 0x50) != 0 && 0.0f < *(float *)((char *)prm + 0x4C))
        CAM_interp_reset_aim_rot_common(p + 0x48);
    CAM_set_interp_param_extend_aim_rot_common(p + 0x48, *(float *)((char *)prm + 0x4C), *(float *)((char *)prm + 0x50), 0.29999998211860657f);
    vals[0] = CAM_doit_aim_angle_rot(p + 0x48, flag, pitch, pitchA, *(float *)((char *)prm + 0x54) * DEG, *(float *)((char *)prm + 0x58) * DEG,
                                     *(float *)((char *)prm + 0x5C), *(float *)((char *)prm + 0x60), *(float *)((char *)prm + 0x64), *(float *)((char *)prm + 0x68), D_0017B720);
    vals[1] = ((float (*)(char *, char *, char *, float, float,
        float))CAM_get_update_pitch_by_view_cut_avoid_cntrl)(c->viewCut, c, p, pitch, pitchA, D_0017B720);
    *(int *)((char *)p + 0xD0) = CAM_act_avoid_rot_obstacle_avoid_cntrl(c, p);
    CAM_set_interp_param_aim_rot_common(p + 0x8C, 0.0f, 0.79999995231628418f);
    vals[2] = CAM_doit_aim_angle_rot(p + 0x8C, *(int *)((char *)p + 0xD0), pitch, pitchA, *(float *)((char *)prm + 0xB4) * DEG, *(float *)((char *)prm + 0xB8) * DEG,
                                     *(float *)((char *)prm + 0xBC), *(float *)((char *)prm + 0xC0), *(float *)((char *)prm + 0xC4), *(float *)((char *)prm + 0xC8), D_0017B720);
    vals[3] = act_pitch_rot_camera_target_approach(c->approach, pitch, pitchA, D_0017B720);
    keys[0] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[0]);
    keys[1] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[1]);
    keys[2] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[2]);
    keys[3] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[3]);
    r2 = getValueOfLargestKey((float *)(look + 0x34), 4, keys, vals, pitch);
    if (r1 == 1 || r2 == 1) {
        GAMEUTIL_get_direction_by_yaw_pitch((char *)&c->base.dir, *(float *)((char *)look + 0x30), *(float *)((char *)look + 0x34));
        CAM_get_camera_position_by_look_at(look, (char *)&c->base.dir, &c->base.lookAt, *(float *)((char *)look + 0x38));
        *(int *)((char *)c + 0xF38) = r1;
        *(int *)((char *)c + 0xF3C) = r2;
    }
}

static inline int selectYaw(float *out, float *value, float *diff, float cur, int n)
{
    float d;
    int i;

    diff[0] = GAMEUTIL_get_difference_yaw_and_yaw(cur, value[0]);
    diff[1] = GAMEUTIL_get_difference_yaw_and_yaw(cur, value[1]);
    d = diff[0];
    *out = value[0];
    for (i = 1; i < n; i++) {
        if (d < diff[i]) {
            d = diff[i];
            *out = value[i];
        }
    }
    if (GAMEUTIL_is_nearly_equal_zero(d, 0.0001f) == 1) {
        *out = cur;
        return 0;
    }
    return 1;
}

static inline int selectPitch(float *out, float *value, float *diff, float cur, int n)
{
    float d;
    int i;

    diff[0] = GAMEUTIL_get_difference_pitch_and_pitch(cur, value[0]);
    diff[1] = GAMEUTIL_get_difference_pitch_and_pitch(cur, value[1]);
    d = diff[0];
    *out = value[0];
    for (i = 1; i < n; i++) {
        if (d < diff[i]) {
            d = diff[i];
            *out = value[i];
        }
    }
    if (GAMEUTIL_is_nearly_equal_zero(d, 0.0001f) == 1) {
        *out = cur;
        return 0;
    }
    return 1;
}

/* Runs one frame of a yaw and pitch camera mode: takes the angles from the mode and from the view cut avoidance,
   keeps the larger change of each, places the camera and runs the collision, target offset and warp updates. */
static void stepYawPitchMode(CameraWork *s, char *g, char *prm, void *arg)
{
    Vec4 region;
    Vec4 newDir;
    float radius;
    const int n = 2;
    char *cam = (char *)&s->base.pos;
    float yaw0 = *(float *)(cam + 0x30);
    float pitch0 = *(float *)(cam + 0x34);
    float yawDiff[n];
    float yaw[n];
    float pitchDiff[n];
    float pitch[n];
    char *vis;
    int w;
    int avoid;
    int safe;
    int one;
    void *warp;
    char *pos;
    char *db;
    char *col;
    char *out;

    ((int (*)(void *, int, int))memset)(yawDiff, 0, 8);
    yaw[0] = yaw[1] = yaw0;
    ((int (*)(void *, int, int))memset)(pitchDiff, 0, 8);
    pitch[0] = pitch[1] = pitch0;
    vis = s->visibility;
    warp = s->warp;
    avoid = 0;
    CAM_set_invisible_warp_apply_range_camera_warp_cntrl(warp, *(float *)(prm + 0x28), *(float *)(prm + 0x54));
    w = ((int (*)(void *, float, float, void *, void *))CAM_act_warp_camera_warp_cntrl)(warp,
        *(float *)(prm + 0x7C), *(float *)(prm + 0x80), s, arg);
    if (CAM_is_visible_now_target_visibility(vis) == 0 && ({
            safe = is_safety_camera_default_angle(s->defaultAngle);
            one = 1;
            ASM_BARRIER("" : "+r"(one));
            safe == one;
        })) {
        avoid = one;
        *(float *)(prm + 0x10) = s->xF30;
        *(float *)(prm + 0x14) = s->xF34;
    } else {
        if (CAM_is_return_cam_posi_target_visibility(vis) == 1 && *(int *)(vis + 0xB0) == 2) {
            CAM_init_aim_angle_rot(g, 0);
            CAM_init_aim_angle_rot(g + 0x44, 1);
        }
        CAM_reset_view_cut_avoid_cntrl(s->viewCut, 0);
    }
    aimAtTargetAngles(yaw, pitch, g, prm, s);
    if (avoid == 1) {
        char *game = get_game_camera(arg);
        char *cut = s->viewCut;
        char *view = game + 0x2C44;

        yaw[1] = PORT_CAM_get_update_yaw_by_view_cut_avoid_cntrl_2(yaw0, *(float *)(prm + 0x10), D_0017B720, cut, s,
            view);
        pitch[1] = CAM_get_update_pitch_by_view_cut_avoid_cntrl(cut, pitch0, *(float *)(prm + 0x14), D_0017B720, s,
            view);
    }
    *(int *)(prm + 0x84) = selectYaw((float *)(cam + 0x30), yaw, yawDiff, yaw0, 2);
    *(int *)(prm + 0x88) = selectPitch((float *)(cam + 0x34), pitch, pitchDiff, pitch0, 2);
    if (*(int *)(prm + 0x84) == 1 || *(int *)(prm + 0x88) == 1) {
        GAMEUTIL_get_direction_by_yaw_pitch(cam + 0x20, *(float *)(cam + 0x30), *(float *)(cam + 0x34));
        PORT_CAM_get_camera_position_by_look_at_1(cam, cam + 0x20,
            *(float *)(cam + 0x38), cam + 0x10);
    }
    pos = (char *)&s->cur.pos;
    db = s->finder0;
    col = (char *)&s->x17B0;
    out = (char *)&s->next.pos;
    {
        register float a REGPIN("$f12") = 0.83333337f;
        register float b REGPIN("$f13") = 0.099999998f;
        register float c REGPIN("$f14") = 0.39999998f;

        GetCollisionDBRegion(&region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
    }
    {
        void *grp = get_camera_move_collision_group(arg);
        void *rid = CAM_get_target_riding_obj(s->target);
        register float a REGPIN("$f12") = 0.83333337f;
        register float b REGPIN("$f13") = 0.099999998f;
        register float c REGPIN("$f14") = 0.39999998f;

        create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
    }
    get_camera_collision_data(col, s, pos, cam, db, &region, &s->base.lookAt,
                              (void *)((ObjLayout *)GetLayoutClass(get_cur_camera_target(arg)))->worldPos, 1, w, arg, radius,
                              *(float *)(cam + 0x38), D_0017B720);
    ((Vec4 *)out)[0].q = ((Vec4 *)cam)[0].q;
    ((Vec4 *)out)[1].q = ((Vec4 *)cam)[1].q;
    ((Vec4 *)out)[2].q = ((Vec4 *)cam)[2].q;
    ((Vec4 *)out)[3].f[0] = ((Vec4 *)cam)[3].f[0];
    ((Vec4 *)out)[3].f[1] = ((Vec4 *)cam)[3].f[1];
    ((Vec4 *)out)[3].f[2] = ((Vec4 *)cam)[3].f[2];
    if (*(int *)col == 1) {
        char *dirp;

        *(s128 *)out = *(s128 *)(col + 0x10);
        vu0_sub3(&newDir, (char *)&s->next.lookAt, out);
        *(float *)(out + 0x38) = vu0_length3(&newDir);
        vu0_scale3(&newDir, &newDir, 1.0f / *(float *)(out + 0x38));
        dirp = (char *)&s->next.dir;
        if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, &newDir, 0.0001f)) {
            *(s128 *)(out + 0x20) = newDir.q;
            GAMEUTIL_get_yaw_pitch_by_direction((float *)((char *)&s->next.yaw), (float *)((char *)&s->next.pitch), dirp);
        }
    }
    updateNewBase(s, out, arg);
    CAM_doit_camera_warp_cntrl(warp, s, *(float *)(prm + 0x10), *(float *)(prm + 0x14), -1.0f, D_0017B720);
    startSpringFollow(g, s, prm);
    s->x18C0 = *(int *)(g + 0x88);
    *(float *)&s->x18C4 = *(float *)(g + 0x8C);
    if (avoid == 1) {
        s->xF38 = *(int *)(prm + 0x84);
        s->xF3C = *(int *)(prm + 0x88);
    }
}

#define DEG2 0.0174532924f

#define FB(b, o) (*(float *)((char *)(b) + (o)))

/* Camera mode tick: steps the requested yaw/pitch by the mode speeds, starts the mode with a parameter block
   (flags from the 0x98 axis mode), keeps its result pair at 0xF38, and in state 2 ends the mode once the target
   is lost or the camera has reached the requested yaw/pitch. */
static void stepMode2(CameraWork *cam, CameraMode2Work *g, void *arg)
{
    CamModeParam p;
    float *src;
    float *py;
    float *pp;
    float yawSpd;
    float pmin;
    float pmax;
    float pf;
    float pitchSpd;
    int mode;
    int done;
    char *c;
    char *vis;
    register int one REGPIN("$21");
    int two;
    int one2;
    float *dirp;

    one = 1;
    src = *(float **)g;
    if (g->x094 == one) {
        py = g->x0B0.f;
        pp = (float *)&g->x0B0.f[1];
        dirp = g->x0A0.f;
        yawSpd = src[16];
        pmin = src[28];
        pmax = src[29];
        pitchSpd = src[30];
        if (GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam->xF20) == one) {
            *py = GAMEUTIL_increase_yaw(0, *py, yawSpd * DEG2);
            *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, pitchSpd * DEG2, pmin * DEG2, pmax * DEG2);
            GAMEUTIL_get_direction_by_yaw_pitch(dirp, *py, *pp);
        }
    }
    one2 = 1;
    two = 2;
    mode = g->x098;
    done = mode != one2;
    p.on0.i = mode != two;
    p.dir.q = g->x0A0.q;
    p.yaw.f = g->x0B0.f[0];
    p.pitch.f = g->x0B0.f[1];
    p.on1.i = done;
    p.dist = src[4];
    p.ang0[0] = src[5] * DEG2;
    p.ang0[1] = src[6] * DEG2;
    p.ang0[2] = src[7] * DEG2;
    p.b[0] = src[8];
    p.b[1] = src[9];
    p.b[2] = src[10];
    p.b[3] = src[11];
    p.b[4] = src[12];
    p.b[5] = src[13];
    p.b[6] = src[14];
    p.b[7] = src[15];
    p.ang1[0] = src[17] * DEG2;
    p.ang1[1] = src[18] * DEG2;
    p.ang1[2] = src[19] * DEG2;
    p.d[0] = src[20];
    p.d[1] = src[21];
    p.d[2] = src[22];
    p.d[3] = src[23];
    p.d[4] = src[24];
    p.d[5] = src[25];
    p.d[6] = src[26];
    p.d[7] = src[27];
    p.e = src[31];
    p.f = src[32];
    p.g.i = 0;
    p.h.i = 0;
    stepYawPitchMode(cam, g->x004, &p, arg);
    ASM_BARRIER_VOLATILE("");
    cam->xF38 = p.g.i;
    cam->xF3C = p.h.i;
    if (g->x094 == two) {
        done = 0;
        c = (char *)&cam->next.pos;
        if (cam->x1838 == one2) {
            done = 1;
        } else {
            vis = cam->visibility;
            if (CAM_is_visible_now_target_visibility(vis) == 0) {
                done = 1;
            } else if (CAM_is_return_cam_posi_target_visibility(vis) == one2) {
                done = 1;
            } else {
                switch (g->x098) {
                case 1:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(*(float *)((char *)c + 0x30), g->x0B0.f[0]) <= DEG2)
                        done = 1;
                    break;
                case 2:
                    if (GAMEUTIL_get_difference_pitch_and_pitch(*(float *)((char *)c + 0x34), g->x0B0.f[1]) <= DEG2)
                        done = 1;
                    break;
                case 3:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(*(float *)((char *)c + 0x30), g->x0B0.f[0]) <= DEG2
                        && GAMEUTIL_get_difference_pitch_and_pitch(*(float *)((char *)c + 0x34), g->x0B0.f[1]) <= DEG2)
                        done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        }
        if (done == 1)
            g->x094 = 0;
    }
}

/* The block's yaw, pitch and flag fields are unions and the table pointer is read as an int, so
   the stores and the table load keep the Original's order. */
/* Camera mode setup: refreshes the mode work, then fills a parameter block from the current yaw
   and pitch (0xD0, 0xD4) and the mode's table (angles converted from degrees) and starts it. */
static void stepMode3(CameraWork *cam, char *g, void *arg)
{
    CamModeParam p;
    FVEC dir;
    float yaw;
    float pitch;
    float *src;
    int i;

    updateLookAroundAngles(g, cam);
    yaw = *(float *)(g + 0xD0);
    pitch = *(float *)(g + 0xD4);
    GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw, pitch);
    p.dir.q = *(s128 *)dir;
    p.yaw.f = yaw;
    p.pitch.f = pitch;
    p.on0.i = 1;
    p.on1.i = 1;
    src = (float *)*(int *)g;
    p.dist = src[7];
    p.ang0[0] = src[8] * DEG2;
    p.ang0[1] = src[9] * DEG2;
    p.ang0[2] = src[10] * DEG2;
    p.b[0] = src[11];
    p.b[1] = src[12];
    p.b[2] = src[13];
    p.b[3] = src[14];
    p.b[4] = src[15];
    p.b[5] = src[16];
    p.b[6] = src[17];
    p.b[7] = src[18];
    p.ang1[0] = src[20] * DEG2;
    p.ang1[1] = src[21] * DEG2;
    p.ang1[2] = src[22] * DEG2;
    p.d[0] = src[23];
    p.d[1] = src[24];
    p.d[2] = src[25];
    p.d[3] = src[26];
    p.d[4] = src[27];
    p.d[5] = src[28];
    p.d[6] = src[29];
    p.d[7] = src[30];
    p.e = src[34];
    p.f = src[35];
    p.g.i = 0;
    p.h.i = 0;
    stepYawPitchMode(cam, g + 4, &p, arg);
}

/* Player look-around setup: takes yaw and pitch from the look direction, scaled by the mode's speeds. */
static void updateLookAroundAngles(CameraWork *cam, char *arg)
{
    char *p = *(char **)cam;
    float dir[4];
    float yaw;
    float pitch;
    float yawSpd = *(float *)((char *)p + 0x4C) * 0.017453293f;
    float pitchSpd = *(float *)((char *)p + 0x84) * 0.017453293f;
    int r;

    if (yawSpd < 0.0f)
        yawSpd = 0.0f;
    if (pitchSpd < 0.0f)
        pitchSpd = 0.0f;
    r = GAMEUTIL_get_player_look_around_direction(dir, CAM_get_target_obj(arg + 0x23C));
    if (r == 1 && GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir) == r)
        cam->next.pos.f[0] = GAMEUTIL_increase_yaw(0, yaw, *(float *)((char *)arg + 0xC) * yawSpd);
    else
        cam->next.pos.f[0] = cam->base.yaw;
    cam->next.pos.f[1] = ((float (*)(int, int, float, float, float, float))GAMEUTIL_increase_pitch)(0, 0, 0.0f, FB(arg,
        0x10) * pitchSpd, *(float *)((char *)p + 0x7C) * 0.017453293f, *(float *)((char *)p + 0x80) * 0.017453293f);
    set_param_double_spring_interp_common((char *)&cam->base.pos, *(float *)((char *)p + 0x10), *(float *)((char *)p + 0x18) * 0.017453293f, *(float *)((char *)p + 0x14), -1.0f);
    doit_double_spring_interp_cntrl3D(&cam->base.pos, &cam->next.pos, 0, D_0017B720);
}

/* Boss camera mode setup: same as stepMode5, with the mode work updated from the boss
   interest position. The flag fields are unions so their stores keep their place among the
   float copies, as in the Original. */
static void stepMode4(CameraWork *cam, char *g, void *arg)
{
    struct {
        float v[4];
        CamModeParamF p;
        float tmp[4];
        U4 dir;
        float yaw;
        float pitch;
    } L;
    float *src;
    float *py;
    float *pp;
    char *w;
    float yawSpd;
    float pitchSpd;
    float pmin;
    float pmax;
    int ok;
    int mode;

    ok = 0;
    w = g + 0x10;
    src = *(float **)g;
    {
        void *t = GAMEUTIL_get_boss_interest_position(L.tmp, 1);
        L.v[0] = src[4];
        L.v[1] = src[5];
        L.v[2] = src[6];
        L.v[3] = src[7];
        updateFollowSpring(w, L.v, t, L.tmp);
    }
    updateSeekDirection(w, L.v, cam);
    yawSpd = src[20];
    mode = *(int *)(w + 0x60);
    py = &L.yaw;
    pp = &L.pitch;
    pmin = src[32];
    pmax = src[33];
    pitchSpd = src[34];
    if (mode == 1 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, g + 0x80) == mode) {
        ok = 1;
        L.yaw = GAMEUTIL_increase_yaw(0, L.yaw, yawSpd * DEG2);
        L.pitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, L.pitch, pitchSpd * DEG2, pmin * DEG2, pmax * DEG2);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, L.yaw, L.pitch);
    }
    if (ok == 0 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam->xF20) == 1) {
        {
            register float y REGPIN("$f12") = *py;
            register float z REGPIN("$f13") = 0.0f;
            *py = GAMEUTIL_increase_yaw(0, y, z);
        }
        *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, 0.0f, pmin * DEG2, pmax * DEG2);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, *py, *pp);
    }
    L.p.dir.q = L.dir.q;
    L.p.yaw = L.yaw;
    L.p.pitch = L.pitch;
    L.p.on0.i = 1;
    L.p.on1.i = 1;
    L.p.dist = src[8];
    L.p.ang0[0] = src[9] * DEG2;
    L.p.ang0[1] = src[10] * DEG2;
    L.p.ang0[2] = src[11] * DEG2;
    L.p.b[0] = src[12];
    L.p.b[1] = src[13];
    L.p.b[2] = src[14];
    L.p.b[3] = src[15];
    L.p.b[4] = src[16];
    L.p.b[5] = src[17];
    L.p.b[6] = src[18];
    L.p.b[7] = src[19];
    L.p.ang1[0] = src[21] * DEG2;
    L.p.ang1[1] = src[22] * DEG2;
    L.p.ang1[2] = src[23] * DEG2;
    L.p.d[0] = src[24];
    L.p.d[1] = src[25];
    L.p.d[2] = src[26];
    L.p.d[3] = src[27];
    L.p.d[4] = src[28];
    L.p.d[5] = src[29];
    L.p.d[6] = src[30];
    L.p.d[7] = src[31];
    L.p.e = src[35];
    L.p.f = src[36];
    L.p.g.i = 0;
    L.p.h.i = 0;
    stepYawPitchMode(cam, g + 0x90, &L.p, arg);
}

/* Camera mode setup: updates the mode work, turns the requested direction (0x80) into yaw and
   pitch, steps them by the mode's speeds (falling back to the camera's current direction at
   0xF20), and starts the mode with a parameter block filled from the mode table. The flag
   fields are unions so their stores keep their place among the float copies, as in the
   Original. */
static void stepMode5(CameraWork *cam, char *g, void *arg)
{
    struct {
        float v[4];
        CamModeParamF p;
        float tmp[4];
        U4 dir;
        float yaw;
        float pitch;
    } L;
    float *src;
    float *py;
    float *pp;
    char *w;
    float yawSpd;
    float pitchSpd;
    float pmin;
    float pmax;
    int ok;
    int mode;

    ok = 0;
    w = g + 0x10;
    src = *(float **)g;
    {
        void *t = ((void * (*)(void * PS2_IMPLICIT(, void *)))getLookObjectPosition)(L.tmp PS2_IMPLICIT(, g));
        L.v[0] = src[4];
        L.v[1] = src[5];
        L.v[2] = src[6];
        L.v[3] = src[7];
        updateFollowSpring(w, L.v, t, L.tmp);
    }
    updateSeekDirection(w, L.v, cam);
    yawSpd = src[20];
    mode = *(int *)(w + 0x60);
    py = &L.yaw;
    pp = &L.pitch;
    pmin = src[32];
    pmax = src[33];
    pitchSpd = src[34];
    if (mode == 1 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, g + 0x80) == mode) {
        ok = 1;
        L.yaw = GAMEUTIL_increase_yaw(0, L.yaw, yawSpd * DEG2);
        L.pitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, L.pitch, pitchSpd * DEG2, pmin * DEG2, pmax * DEG2);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, L.yaw, L.pitch);
    }
    if (ok == 0 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam->xF20) == 1) {
        {
            register float y REGPIN("$f12") = *py;
            register float z REGPIN("$f13") = 0.0f;
            *py = GAMEUTIL_increase_yaw(0, y, z);
        }
        *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, 0.0f, pmin * DEG2, pmax * DEG2);
        GAMEUTIL_get_direction_by_yaw_pitch(L.dir.f, *py, *pp);
    }
    L.p.dir.q = L.dir.q;
    L.p.yaw = L.yaw;
    L.p.pitch = L.pitch;
    L.p.on0.i = 1;
    L.p.on1.i = 1;
    L.p.dist = src[8];
    L.p.ang0[0] = src[9] * DEG2;
    L.p.ang0[1] = src[10] * DEG2;
    L.p.ang0[2] = src[11] * DEG2;
    L.p.b[0] = src[12];
    L.p.b[1] = src[13];
    L.p.b[2] = src[14];
    L.p.b[3] = src[15];
    L.p.b[4] = src[16];
    L.p.b[5] = src[17];
    L.p.b[6] = src[18];
    L.p.b[7] = src[19];
    L.p.ang1[0] = src[21] * DEG2;
    L.p.ang1[1] = src[22] * DEG2;
    L.p.ang1[2] = src[23] * DEG2;
    L.p.d[0] = src[24];
    L.p.d[1] = src[25];
    L.p.d[2] = src[26];
    L.p.d[3] = src[27];
    L.p.d[4] = src[28];
    L.p.d[5] = src[29];
    L.p.d[6] = src[30];
    L.p.d[7] = src[31];
    L.p.e = src[35];
    L.p.f = src[36];
    L.p.g.i = 0;
    L.p.h.i = 0;
    stepYawPitchMode(cam, g + 0x90, &L.p, arg);
}

/* Starts the yaw/pitch controller mode from the parameter table. */
static void startMode6(CameraWork *cam, char *work, int mode)
{
    char *p = *(char **)work;
    char *ctrl = work + 4;
    float yaw = *(float *)((char *)cam + 0xD0);
    float pitch = *(float *)((char *)cam + 0xD4);

    set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(ctrl, *(float *)((char *)p + 0x10), *(float *)((char *)p + 0x10), *(float *)((char *)p + 0x14), FB(p,
        0x14));
    set_offset_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, *(float *)((char *)p + 0x18), *(float *)((char *)p + 0x1C), *(float *)((char *)p + 0x20), *(float *)((char *)p + 0x24),
        *(float *)((char *)p + 0x28), *(float *)((char *)p + 0x2C), *(float *)((char *)p + 0x30), *(float *)((char *)p + 0x34));
    set_offset_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, *(float *)((char *)p + 0x38), *(float *)((char *)p + 0x3C), *(float *)((char *)p + 0x40), *(float *)((char *)p + 0x44),
        *(float *)((char *)p + 0x48), *(float *)((char *)p + 0x4C), *(float *)((char *)p + 0x50), *(float *)((char *)p + 0x54));
    set_base_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 1, *(float *)((char *)p + 0x58), *(float *)((char *)p + 0x5C), *(float *)((char *)p + 0x60), *(float *)((char *)p + 0x64), 0.0f,
        1.0f);
    set_base_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 1, *(float *)((char *)p + 0x68), *(float *)((char *)p + 0x6C), *(float *)((char *)p + 0x70), *(float *)((char *)p + 0x74),
        *(float *)((char *)p + 0x78), *(float *)((char *)p + 0x7C));
    set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, *(float *)((char *)p + 0x80), *(float *)((char *)p + 0x84));
    begin_nico_yaw_pitch_cntrl(ctrl, yaw, pitch);
    CAM_init_camera_warp_cntrl(cam->warp, 2, 0, 0);
}

/* Free camera mode tick: steps the yaw/pitch controller from the pad, follows the view-cut
   avoidance when the target is hidden, rebuilds the camera position, runs the collision
   update and the usual visibility, target offset and warp updates. */
static void stepMode6(CameraWork *s, char *g, void *arg)
{
    char region[0x10] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float radius;
    char *nico = g + 4;
    int r = 1;
    int ok = 0;
    int changed = 0;
    char *vis;
    int w;
    void *warp;
    float yaw0;
    float pitch0;
    float yaw;
    float pitch;
    char *cam;
    char *look;
    char *pos;
    char *db;
    char *col;
    char *out;
    char *game;

    warp = s->warp;
#ifdef TARGET_PC
    w = CAM_act_warp_camera_warp_cntrl(warp, s, arg, (*(float **)g)[0x22], -1.0f);
#else
    w = ((int (*)(void *, float, float, void *))CAM_act_warp_camera_warp_cntrl)(warp, (*(float **)g)[0x22], -1.0f, s);
#endif
    yaw0 = s->base.yaw;
    pitch0 = s->base.pitch;
    set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool());
    yaw = yaw0;
    set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool());
    pitch = pitch0;
    set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    vis = s->visibility;
    set_base_yaw_nico_yaw_pitch_cntrl(nico, yaw);
    set_base_pitch_nico_yaw_pitch_cntrl(nico, pitch);
    doit_nico_yaw_pitch_cntrl(nico, -*(float *)((char *)s + 0xC), -*(float *)((char *)s + 0x10));
    if (CAM_is_visible_now_target_visibility(vis) == r) {
        if (CAM_is_return_cam_posi_target_visibility(vis) == r && *(int *)(vis + 0xB0) == 2)
            begin_nico_yaw_pitch_cntrl(nico, yaw, pitch);
        yaw = get_merge_yaw_nico_yaw_pitch_cntrl(nico);
        pitch = get_merge_pitch_nico_yaw_pitch_cntrl(nico);
        CAM_reset_view_cut_avoid_cntrl(s->viewCut, 0);
    } else if (is_safety_camera_default_angle(s->defaultAngle) == r) {
        register char *vc REGPIN("$17");
        register char *gc REGPIN("$18");
        register float *dp REGPIN("$16");
        game = get_game_camera(arg);
        vc = s->viewCut;
        {
            register float y REGPIN("$f12") = yaw;
            gc = game + 0x2C44;
            dp = &D_0017B720;
            {
                register char *ss REGPIN("$5") = s;
                yaw = CAM_get_update_yaw_by_view_cut_avoid_cntrl(vc, ss, gc, y, s->xF30, *dp);
            }
        }
        pitch = CAM_get_update_pitch_by_view_cut_avoid_cntrl(vc, pitch, s->xF34, *dp, s, gc);
        ok = 1;
    } else {
        CAM_reset_view_cut_avoid_cntrl(s->viewCut, 0);
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_yaw_and_yaw(yaw0, yaw), 0.0001f)) {
        changed = 1;
        s->base.yaw = yaw;
        if (ok == changed)
            s->xF38 = changed;
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_pitch_and_pitch(pitch0, pitch), 0.0001f)) {
        changed = 1;
        s->base.pitch = pitch;
        if (ok == changed)
            s->xF3C = changed;
    }
    if (changed != 0) {
        cam = (char *)&s->base.pos;
        GAMEUTIL_get_direction_by_yaw_pitch((char *)&s->base.dir, *(float *)(cam + 0x30), *(float *)(cam + 0x34));
        look = (char *)&s->base.lookAt;
        CAM_get_camera_position_by_look_at(cam, &s->base.dir, look, *(float *)(cam + 0x38));
    } else {
        cam = (char *)&s->base.pos;
        look = (char *)&s->base.lookAt;
    }
    pos = (char *)&s->cur.pos;
    db = s->finder0;
    col = (char *)&s->x17B0;
    out = (char *)&s->next.pos;
    {
        register float a REGPIN("$f12") = 0.83333337f;
        register float b REGPIN("$f13") = 0.099999998f;
        register float c REGPIN("$f14") = 0.39999998f;
        GetCollisionDBRegion(region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
    }
    {
        void *grp = get_camera_move_collision_group(arg);
        void *rid = CAM_get_target_riding_obj(s->target);
        register float a REGPIN("$f12") = 0.83333337f;
        register float b REGPIN("$f13") = 0.099999998f;
        register float c REGPIN("$f14") = 0.39999998f;
        create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
    }
    get_camera_collision_data(col, s, pos, cam, db, region, look,
                              (void *)((ObjLayout *)GetLayoutClass(get_cur_camera_target(arg)))->worldPos, 0, w, arg, radius,
                              *(float *)(cam + 0x38), D_0017B720);
    ((U4 *)out)[0].q = ((U4 *)cam)[0].q;
    ((U4 *)out)[1].q = ((U4 *)cam)[1].q;
    ((U4 *)out)[2].q = ((U4 *)cam)[2].q;
    ((U4 *)out)[3].f[0] = ((U4 *)cam)[3].f[0];
    ((U4 *)out)[3].f[1] = ((U4 *)cam)[3].f[1];
    ((U4 *)out)[3].f[2] = ((U4 *)cam)[3].f[2];
    if (*(int *)col == 1) {
        char *dirp;
        *(s128 *)out = *(s128 *)(col + 0x10);
        vu0_sub3(dir, ((char *)&s->next.lookAt), out);
        *(float *)(out + 0x38) = vu0_length3b(dir);
        vu0_scale3(dir, dir, 1.0f / *(float *)(out + 0x38));
        dirp = (char *)&s->next.dir;
        if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, dir, 0.0001f)) {
            *(s128 *)(out + 0x20) = *(s128 *)dir;
            GAMEUTIL_get_yaw_pitch_by_direction((char *)&s->next.yaw, (char *)&s->next.pitch, dirp);
        }
    }
    game = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(vis, out, s, out, ((char *)&s->next.lookAt), arg,
        *(float *)(out + 0x38),
                                                           D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s->targetOffset, s, game, arg, D_0017B720);
    s->x1830 = s->x17B0;
    if (s->x17B0 == 1 && s->x17BC != 1 && s->x17B8 == 0)
        s->x1834 = 0;
    else
        s->x1834 = 1;
    s->x1838 = s->x17BC;
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
}

/* Constructor of the camera work: clears the positions and vectors, the mode words and
   timers, and resets the four camera base data blocks and the LWS animation data. */
static void initLwsMode(LwsMode *a)
{
    float zero = 0.0f;
    float one = 1.0f;

    a->x000.q = ZeroPoint;
    a->x010.q = ZeroVector;
    a->x020.q = ZeroVector;
    a->x030.q = ZeroVector;
    a->x040.q = ZeroPoint;
    a->x050.q = ZeroVector;
    a->x060.q = ZeroVector;
    a->x070.q = ZeroVector;
    a->x08C = 4;
    a->x0BC = 0.1f;
    a->x0C0 = 0.4f;
    a->x0A8 = zero;
    a->x080 = 0;
    a->x084 = 0;
    a->x088 = 0;
    a->x090 = 0;
    a->x094 = 0;
    a->x098 = 0;
    a->x09C = 0;
    a->x0A0 = 0;
    a->x0A4 = zero;
    a->x0B0 = zero;
    a->x0AC = zero;
    a->x0B4 = one;
    a->x0D4 = one;
    a->x104 = -1.0f;
    a->x0E8 = zero;
    a->x0E4 = zero;
    a->x0E0 = zero;
    a->x0EC = zero;
    a->x0F0 = zero;
    a->x0F4 = zero;
    a->x100 = zero;
    a->x0B8 = 0;
    a->x0C4 = 0;
    a->x0C8 = 0;
    a->x0CC = 0;
    a->x0D0 = 0;
    a->x0D8 = 0;
    a->x0DC = 0;
    a->x0F8 = 0;
    a->x0FC = 0;
    CAM_set_all_camera_base_data(a->x110, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a->x140, &ZeroPoint, &ZeroPoint, zero, zero, one);
    constructor_camera_lws_anime_data(a->x170);
    CAM_set_all_camera_base_data(a->x200, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a->x230, &ZeroPoint, &ZeroPoint, zero, zero, one);
    a->x260 = 0;
}

/* Starts an LWS animation camera from the current view. */
static void startLwsMode(LwsMode *a, CameraWork *b, void *c)
{
    void *p60 = (char *)&b->cur.pos;
    float va;

    a->x08C = 0;
    a->x098 = 0;
    copyLwsParam(a, a->x090, c);
    *(int *)&a->x100 = 0;
    a->x104 = -1.0f;
    va = get_view_angle_camera_view_angle_cntrl(b->viewAngle);
    CAM_set_all_camera_base_data(a->x110, p60, &b->cur.lookAt, *(float *)((char *)b + 0x1C0), va,
                                 GetGameTimeScaleRatio());
    CAM_shuffle_lws_base_space_target_boss_interest_axis_X();
    if (a->x0A0 != 0)
        setDemoBar(1.0f, 2.0f);
    else
        setDemoBar(0.0f, 2.0f);
    restoreGameMode(a);
    if (a->x0C4 == 1) {
        gameModeSet(1);
        CharaCtrlResetPlayableCtrlStatus(CAM_get_target_obj(b->target));
        (a->x080)++;
    } else if (a->x080 > 0) {
        gameModeCls(1);
        (a->x080)--;
    }
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(b->target), a->x0C8);
    a->x084 = 1;
}

/* Copies an LWS animation parameter into the mode work. */
static void copyLwsParam(CamWork *a, int id, void *c)
{
    LwsParam *p = get_camera_lws_animation_param(id);

    a->w[0].i = p->b6;
    a->w[1].i = p->b7;
    a->w[2].f = p->f20;
    a->w[3].f = p->f24;
    a->w[4].f = p->f28;
    a->w[5].f = p->f2C;
    a->w[6].f = p->f30;
    a->w[7].i = p->b8;
    a->w[8].f = p->f34;
    a->w[9].f = p->f38;
    a->w[10].i = p->b9;
    a->w[11].i = p->b10;
    a->w[12].i = CAM_get_parent_obj_by_base_space(p->f4C, p->f50, get_boot_obj_camera_lws_animation(id), c);
    a->w[13].i = p->f84;
    a->w[14].f = p->f88;
    a->w[15].i = p->f94;
    a->w[16].i = p->f98;
    a->w[17].f = p->f9C;
    a->w[18].f = p->fA0;
    a->w[19].f = p->fA4;
    a->w[20].f = p->fA8;
    a->w[21].f = p->fAC;
    a->w[22].f = p->fB0;
    a->w[23].p = dldResolve(&p->fB4);
    a->w[24].i = p->fB8;
}

/* Camera mode step: restarts the mode when asked, then either runs the LWS animation camera
   (0x90), advancing its time (0x100) and ending it once both lengths have passed, or the plain
   transition, advancing 0x104 and setting the next mode (0x8C) when it is over. */
static void advanceLwsMode(LwsMode *a, void *b, void *c, int force)
{
    char *prm;

    if (bootScriptLwsAnimation(a, c) == 1 || force == 1)
        startLwsMode(a, b, c);
    a->x098 = 0;
    if (a->x090 != 0) {
        prm = get_camera_lws_animation_param(a->x090);
        if (a->x100 <= 0.0f && *(float *)(prm + 0x8C) <= 0.0f && *(float *)(prm + 0x90) <= 0.0f)
            a->x098 = 1;
        copyLwsParam(a, a->x090, c);
        a->x100 += D_0017B720;
        a->x104 = -1.0f;
        if (a->x08C == 0 && *(float *)(prm + 0x8C) <= a->x100 && *(float *)(prm + 0x90) <= a->x100 && a->x098 == 0)
            a->x08C = 1;
        calcLwsCamera(a, b, c);
    } else {
        if (a->x094 != 0 || a->x0FC != 0 || *(int *)((char *)a + 0xF8) != 0) {
            a->x08C = 3;
        } else if (a->x0D8 == 0) {
            ASM_BARRIER_VOLATILE("");
            a->x08C = 4;
        } else {
                if (a->x104 < 0.0f) {
                    if (a->x0EC <= 0.0f && a->x0F0 <= 0.0f)
                        a->x098 = 1;
                    a->x104 = 0.0f;
                    CAM_copy_camera_base_data(a->x140, a->x230);
                    a->x08C = 2;
                }
                a->x104 += D_0017B720;
                if (a->x0EC <= a->x104 && a->x0F0 <= a->x104 && a->x098 == 0)
                    a->x08C = 4;
        }
    }
    interpLwsTransition(a, b, c);
    a->x084 = 0;
}

static inline int isInvertZ(char *prm)
{
    return (*(unsigned int *)(prm + 0x10) >> 12) & 1;
}

static inline float getViewDist(char *data)
{
    if (*(int *)((char *)data + 0x80) == 1) {
        ASM_BARRIER("");
        return *(float *)((char *)data + 0x84);
    }
    return -1.0f;
}

static inline float getLookLength(int kind, void *target, void *look, void *posi)
{
    Vec4 v;
    register float len REGPIN("$f14");

    if (usesOwnLookAt(kind) == 1) {
        len = vu0_dist3(look, posi);
    } else {
        GAMEUTIL_get_camera_target_look_at_position(&v, CAM_get_target_obj(target));
        len = vu0_dist3(&v, posi);
    }
    if (len < 1.0f)
        len = 1.0f;
    if (len > 100.0f)
        len = 100.0f;
    return len;
}

static inline void setLookLength(void *look, void *posi, float len)
{
    Vec4 v;

    vu0_sub3(&v, look, posi);
    {
        float ratio = len / vu0_length3(&v);

        vu0_scale3(&v, &v, ratio);
        ASM_BARRIER("" : "+m"(v) : "f"(len));
    }
    vu0_add3(look, posi, &v);
}

static inline void fixLookLength(void *out, void *look, int kind, void *target, void *posi)
{
    float len = getLookLength(kind, target, look, posi);

    setLookLength(out, posi, len);
}

/* Works out the LWS animation camera: the base spaces of its position and look at point, both points from the
   animation data, the roll angle and the view angle. */
static void calcLwsCamera(LwsMode *m, CameraWork *cm, void *cam)
{
    char *data;
    char *prm;
    void *posiSheet;
    void *lookSheet;
    char *target;
    char *cur;
    void *boot;
    void *posiObj;
    void *lookObj;
    char *posi;
    char *look;
    float len;

    target = cm->target;
    cur = (char *)&cm->cur.pos;
    data = m->x170;
    prm = get_camera_lws_animation_param(m->x090);
    posiSheet = prm + 0x40;
    lookSheet = prm + 0x50;
    boot = get_boot_obj_camera_lws_animation(m->x090);
    posiObj = CAM_get_parent_obj_by_base_space(*(int *)((char *)prm + 0x3C), posiSheet, boot, cam);
    lookObj = CAM_get_parent_obj_by_base_space(*(int *)((char *)prm + 0x4C), lookSheet, boot, cam);
    if (get_camera_lws_animation_data(data, m->x090, cur,
                                      (void *)((ObjLayout *)GetLayoutClass(CAM_get_target_obj(target)))->worldPos, posiObj,
                                      &cm->cur.lookAt, lookObj) == 0)
#ifdef TARGET_PC
        {
            __builtin_trap();
        }
#else
        __asm__ __volatile__("break 0");
#endif
    if (*(int *)((char *)prm + 0x44) == 0 || m->x084 == 1)
        CAM_get_base_space_posi_and_axisXYZ(m, &m->x010, &m->x020, &m->x030, *(int *)((char *)prm + 0x3C), posiSheet, boot,
                                            *(int *)((char *)data + 8), 0, 1, cam, *(int *)((char *)prm + 0x48));
    if (*(int *)((char *)prm + 0x54) == 0 || m->x084 == 1)
        CAM_get_base_space_posi_and_axisXYZ(&m->x040, &m->x050, &m->x060, &m->x070, *(int *)((char *)prm + 0x4C), lookSheet, boot,
                                            *(int *)((char *)data + 0x54), 0, 1, cam, *(int *)((char *)prm + 0x58));
    if (isInvertZ(prm) == 1) {
        *(float *)((char *)data + 0x40) = -*(float *)((char *)data + 0x40);
        *(float *)((char *)data + 0x48) = -*(float *)((char *)data + 0x48);
    }
    posi = m->x200;
    GAMEUTIL_get_offset_position_by_option_space(posi, m, data + 0x40, 1, &m->x010, &m->x020, &m->x030);
    if (*(int *)((char *)data + 0) == 0) {
        len = getLookLength(*(int *)((char *)prm + 0x3C), target, m, posi);

        look = m->x210;
        CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(look, 0, &ZeroPoint, posi, &m->x070, *(float *)((char *)data + 0x20),
                                                            *(float *)((char *)data + 0x24), len);
    } else {
        look = m->x210;
        GAMEUTIL_get_offset_position_by_option_space(look, &m->x040, data + 0x70, 1, &m->x050, &m->x060, &m->x070);
        fixLookLength(m->x210, look, *(int *)((char *)prm + 0x4C), target, posi);
    }
    {
        Vec4 dir;
        Vec4 euler;
        Vec4 quat;
        Vec4 base;
        Vec4 rot;

        GetQuaternionByEulerYXZExact(&rot, *(float *)((char *)data + 0x20), *(float *)((char *)data + 0x24), *(float *)((char *)data + 0x28));
        GetQuaternionByAxisDirZY(&base, &m->x030, &m->x020);
        vu0_quatMul(&quat, &base, &rot);
        GetEulerYXZFromQuaternion(&euler, &quat);
        m->x220 = euler.f[2];
        if (isInvertZ(prm) == 1) {
            vu0_axisZ(&dir, &quat);
            vu0_scale3(&dir, &dir, 4.5f);
            vu0_add3(look, posi, &dir);
        }
    }
    if (*(int *)((char *)data + 0x80) == 1) {
        ASM_BARRIER("");
        m->x224 = *(float *)((char *)data + 0x84);
    } else {
        m->x224 = -1.0f;
    }
    m->x228 = *(float *)((char *)data + 0x8C);
}

#define FU(p, o) (((FloatOrPtr *)((char *)(p) + (o)))->f)

/* Interpolates the camera data through the LWS animation transition. */
static void interpLwsTransition(LwsMode *cam, char **mode, int arg2)
{
    s128 pos[1];
    s128 dir[1];
    s128 look[1];
    char *to = cam->x110;
    char *from = cam->x200;
    char *dst = cam->x230;
    char *base = cam->x140;
    float r1;
    float r2;
    float t1;
    float t2;
    float dist;
    char *lws;

    switch (cam->x08C) {
    case 0:
    case 1:
        lws = get_camera_lws_animation_param(cam->x090);
        r1 = CAM_get_interp_ratio_by_time(1, cam->x0D4, cam->x100, *(float *)((char *)lws + 0x8C), 0.0f);
        r2 = CAM_get_interp_ratio_by_time(1, cam->x0D4, cam->x100, *(float *)((char *)lws + 0x90), 0.0f);
        CAM_get_interp_cam_and_look_at_posi(dst, dst + 0x10, to, to + 0x10, from, from + 0x10, cam->x0D0, r1, r2);
        *(float *)((char *)dst + 0x20) = GAMEUTIL_get_interp_value(*(float *)((char *)from + 0x20), *(float *)((char *)to + 0x20), r1);
        *(float *)((char *)dst + 0x24) = GAMEUTIL_get_interp_value(*(float *)((char *)from + 0x24), *(float *)((char *)to + 0x24), r2);
        *(float *)((char *)dst + 0x28) = GAMEUTIL_get_interp_value(*(float *)((char *)from + 0x28), *(float *)((char *)to + 0x28), r2);
        break;
    case 2:
        t1 = CAM_get_interp_ratio_by_time(1, cam->x0D4, cam->x104, cam->x0EC, 0.0f);
        t2 = CAM_get_interp_ratio_by_time(1, cam->x0D4, cam->x104, cam->x0F0, 0.0f);
        dist = cam->x0F4;
        if (dist <= 0.0f) {
            dist = get_mode_common_data_filter_base_dist_to_look_at(mode);
        }
        look[0] = *(s128 *)((char *)mode + 0xFD0);
        getCameraDirection(dir, look, cam, mode);
        /* Called through a (pos, dir, dist, look) type: EABI passes dist in $f12 either way, and this
           argument order is what sets $a2 before $f12 like the Original. */
        PORT_CAM_get_camera_position_by_look_at_1(pos, dir, dist, look);
        if (cam->x0D8 == 2) {
            CAM_get_safety_cam_and_look_at_posi(pos, look, pos, look, mode, arg2, 1);
        } else {
            CAM_get_safety_cam_and_look_at_posi(pos, look, pos, look, mode, arg2, 0);
        }
        CAM_get_interp_cam_and_look_at_posi(dst, dst + 0x10, base, base + 0x10, pos, look, cam->x0D0, t1, t2);
        FU(dst, 0x20) = GAMEUTIL_get_interp_value(getFollowRoll(mode), *(float *)((char *)base + 0x20), t1);
        FU(dst, 0x24) = GAMEUTIL_get_interp_value(*(float *)((char *)(*mode) + 0x160), *(float *)((char *)base + 0x24), t2);
        *(float *)((char *)dst + 0x28) = GAMEUTIL_get_interp_value(*(float *)((char *)(*mode) + 0x18C), *(float *)((char *)base + 0x28), t2);
        break;
    case 3:
    case 4:
        break;
    }
}

/* Direction the camera takes for a mode: from a target, the boss interest position or the current view. */
static void getCameraDirection(float *dir, float *pos, LwsMode *mode, CameraWork *cam)
{
    V buf;
    V tmp;
    float yaw;
    V *bp;
    float pitch;
    float *yp;
    int ok = 0;
    int t = mode->x0DC;

    if (t == 1) {
        vu0_sub3(dir, pos, (char *)&cam->cur.pos);
        if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1)
            ok = 1;
    } else if (t == 2 || t == 3) {
        if (GAMEUTIL_get_boss_interest_position(&buf, 1) == 1) {
            yp = &yaw;
            vu0_sub3(dir, &buf, pos);
            if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1
                && GAMEUTIL_get_yaw_pitch_by_direction(yp, &pitch, dir) == 1) {
                if (mode->x0DC == 3)
                    pitch = cam->xF34;
                ok = 1;
                yaw = PORT_GAMEUTIL_increase_yaw_3(yaw,
                    mode->x0E0 * 0.017453292519943295f, 0);
                pitch = PORT_GAMEUTIL_increase_pitch_4(pitch,
                    mode->x0E4 * 0.017453292519943295f,
                                                1.4835298641951802f, -1.4835298641951802f, 0, 0);
                GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw, pitch);
            }
        }
    } else if (t == 4) {
        dir[0] = mode->x0E0;
        dir[1] = mode->x0E4;
        dir[2] = mode->x0E8;
        dir[3] = 0.0f;
        GAMEUTIL_convert_from_lw_to_game_coord(dir);
        if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1)
            ok = 1;
    } else if (t == 5) {
        {
            /* The Original loads 0xE0 into $f1 and 0xE4 into $f0. */
            register float a REGPIN("$f1") = mode->x0E0;
            tmp.x = a;
            tmp.y = mode->x0E4;
            tmp.z = mode->x0E8;
        }
        tmp.w = 1.0f;
        buf = tmp;
        GAMEUTIL_convert_from_lw_to_game_coord(bp = &buf);
        GAMEUTIL_get_add_cur_stage_ofst_position(bp, bp);
        vu0_sub3(dir, &buf, pos);
        ok = GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1;
    }
    if (ok == 1)
        ok = GAMEUTIL_is_yaw_pitch_get_direction(dir);
    if (ok == 0)
        *(s128 *)dir = *(s128 *)((char *)cam + 0xF20);
}

static inline void updateDir(char *data)
{
    float *dir = (float *)(data + 0x20);
    float len;

    vu0_sub3(dir, data + 0x10, data);
    len = vu0_length3(dir);
    *(float *)(data + 0x38) = len;
    vu0_mulBy3(dir, 1.0f / len);
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(data + 0x30), (float *)(data + 0x34), dir);
}

/* LWS animation camera mode step. */
static void stepLwsFixedMode(CameraWork *self, LwsMode *src, void *arg)
{
    s128 tmp[1];
#ifdef TARGET_PC
    s128 hit[5]; /* a whole ClipHit; the PS2's frame runs on into h1..h4 */
    s128 h1;
#else
    s128 hit;
    s128 h1;
#endif
    s128 h2;
    s128 h3;
    s128 h4;
#ifdef TARGET_PC
    s128 dyn[3]; /* a whole CollisionDynamics */
#else
    s128 dyn;
#endif
    s128 padA;
    s128 padB;
    char *cam;
    char *cam2;
    int mode;
    int flag;
    char *pa;
    char *pb;
    char *pe;
    register char *ps REGPIN("$16");

    cam = get_game_camera(arg);
    ps = src->x230;
    controlLwsDemoScript(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    self->base.pos.q = *(s128 *)ps;
    pa = (char *)&self->base.pos;
    pb = (char *)&self->base.lookAt;
    vu0_sub3(tmp, pb, pa);
    if (GAMEUTIL_check_and_get_normalize_vector((float *)tmp, 0, (float *)tmp) == 0 ||
        GAMEUTIL_is_yaw_pitch_get_direction((float *)tmp) == 0)
        CAM_get_camera_position_by_look_at(pa, (char *)&self->cur.dir, pb, self->cur.dist);
    updateDir((char *)&self->base.pos);
    mode = src->x0B8;
    if (mode == 1) {
        ps = *(char **)&src->x0CC;
        pe = (char *)&self->next.pos;
        if (checkCollisionBothWays(&hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            ASM_BARRIER("" : : "m"(h1), "m"(h2), "m"(h3), "m"(h4));
            ConvertFromCollisionPointToDynamics(&dyn, &hit);
            { register s128 *d2 REGPIN("$6") = &dyn;
            get_camera_position_float_by_hit_collision(pe, pb, d2, self->finder1, arg, ps, 0,
                                                       src->x0BC, src->x0C0);
            }
            src->x260 = mode;
        } else {
            int r = check_camera_position_float_by_collision(pe, 0, self->finder1, pa, arg, ps, 0,
                                                             src->x0BC, src->x0C0);
            if (r == mode)
                src->x260 = r;
        }
    } else {
        self->next.pos.q = self->base.pos.q;
        pe = (char *)&self->next.pos;
    }
    self->next.lookAt.q = self->base.lookAt.q;
    updateDir((char *)&self->next.pos);
    cam2 = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(self->visibility, pe, self, pe, &self->next.lookAt, arg,
                                                         *(float *)(pe + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(self->targetOffset, self, cam2, arg, D_0017B720);
    flag = self->x17B0;
    self->x1830 = flag;
    if (flag == 1 && self->x17BC != 1 && self->x17B8 == 0)
        self->x1834 = 0;
    else
        self->x1834 = 1;
    self->x1838 = self->x17BC;
    CAM_doit_camera_warp_cntrl(self->warp, self, -1.0f, -1.0f, -1.0f, D_0017B720);
    ASM_BARRIER("" : : "m"(padA), "m"(padB));
}

/* LWS movie camera mode step. */
static void stepLwsMovieMode(CameraWork *self, char *src_, void *arg)
{
    register char *src REGPIN("$17") = src_;
    s128 hit[5];
#ifdef TARGET_PC
    s128 dyn[3]; /* a whole CollisionDynamics */
#else
    s128 dyn;
#endif
    s128 padA;
    s128 padB;
    char *cam;
    char *cam2;
    int mode;
    int a0;
    int flag;
    char *pa;
    char *pb;
    char *pe;
    char *ps;

    cam = get_game_camera(arg);
    ps = src + 0x230;
    controlLwsDemoScript(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    self->base.lookAt.q = ((s128 *)ps)[1];
    self->base.pos.q = ((s128 *)ps)[0];
    pa = (char *)&self->base.pos;
    pb = (char *)&self->base.lookAt;
    updateDir(pa);
    mode = *(int *)(src + 0xB8);
    if (mode == 1) {
        ps = *(char **)(src + 0xCC);
        pe = (char *)&self->next.pos;
        if (checkCollisionBothWays(hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            ConvertFromCollisionPointToDynamics(&dyn, hit);
            { register s128 *d2 REGPIN("$6") = &dyn;
            get_camera_position_float_by_hit_collision(pe, pb, d2, self->finder1, arg, ps, 0,
                                                       *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            }
            *(int *)(src + 0x260) = mode;
        } else {
            int r = check_camera_position_float_by_collision(pe, 0, self->finder1, pa, arg, ps, 0,
                                                             *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            if (r == mode)
                *(int *)(src + 0x260) = r;
        }
    } else {
        self->next.pos.q = self->base.pos.q;
        pe = (char *)&self->next.pos;
    }
    self->next.lookAt.q = self->base.lookAt.q;
    updateDir((char *)&self->next.pos);
    cam2 = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(self->visibility, pe, self, pe, &self->next.lookAt, arg,
                                                         *(float *)(pe + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(self->targetOffset, self, cam2, arg, D_0017B720);
    flag = self->x17B0;
    self->x1830 = flag;
    if (flag == 1 && self->x17BC != 1 && self->x17B8 == 0)
        self->x1834 = 0;
    else
        self->x1834 = 1;
    self->x1838 = self->x17BC;
    CAM_doit_camera_warp_cntrl(self->warp, self, -1.0f, -1.0f, -1.0f, D_0017B720);
    ASM_BARRIER("" : : "m"(padA), "m"(padB));
}

/* Zero positions, Z up, default distance. */
void constructor_mode_common_camera_data(ModeCommonCameraData *d)
{
    d->pos = (*(Quad *)&ZeroPoint);
    d->target = (*(Quad *)&ZeroPoint);
    d->up = ZUnitVector;
    d->roll = d->fov_offset = 0.0f;
    d->dist = 4.5f;
}

/* Copies one mode's common camera data. */
void copy_mode_common_camera_data(CameraWord *d, CameraWord *s)
{
 d[0].q = s[0].q;
 d[1].q = s[1].q;
 d[2].q = s[2].q;
 d[3].f[0] = s[3].f[0];
 d[3].f[1] = s[3].f[1];
 d[3].f[2] = s[3].f[2];
}

/* Camera position from the look-at point, yaw, pitch and distance. */
void update_by_yaw_pitch_mode_common_camera_data(void *arg0)
{
    int temp_s1;

    temp_s1 = arg0 + 0x20;
    GAMEUTIL_get_direction_by_yaw_pitch(temp_s1, (*(float *)((char *)(arg0) + 0x30)),
        (*(float *)((char *)(arg0) + 0x34)));
    CAM_get_camera_position_by_look_at(arg0, temp_s1, arg0 + 0x10, (*(float *)((char *)(arg0) + 0x38)));
}

/* Direction, distance, yaw and pitch from the camera and look-at positions. */
void update_by_cam_and_look_at_posi_mode_common_camera_data(char *data)
{
    float *dir = (float *)(data + 0x20);
    float len;

    vu0_sub3(dir, data + 0x10, data);
    len = vu0_length3(dir);
    *(float *)(data + 0x38) = len;
    vu0_mulBy3(dir, 1.0f / len);
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(data + 0x30), (float *)(data + 0x34), dir);
}

/* Releases the camera's resources. */
void flush_game_camera(int arg0)
{
    releaseCameraWork(arg0 + 0x1370);
}

/* Per-frame entry: runs the camera, or the pause rise camera. */
void doit_game_camera(int *g, void *arg, float dt)
{
    D_0017B720 = dt;
    if (GAMEUTIL_is_boss_booting() == 0)
        g[0x3110 / 4] = 0;
    switch ((unsigned int)g[0]) {
    case 1:
        break;
    case 0:
        updateGameCamera(g, arg);
        return;
    case 2:
        doit_camera_pause_rise((char *)g + 0x3750, g, arg);
        if (is_end_camera_pause_rise((char *)g + 0x3750) == 1)
            g[0] = 0;
        break;
    }
}

/* Requests a camera reset. */
void reset_game_camera(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x2C40)) = 5;
}

/* Current camera mode. */
int get_game_camera_cur_mode(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x1360));
}

/* Mode 0 (reset) or 8 (LWS movie). */
int is_reset_or_lws_movie_game_camera(char *p)
{
    int m = *(int *)(p + 0x1360);

    if (m == 0 || m == 8) {
        return 1;
    }
    return 0;
}

/* Reset, LWS movie or a cutout. */
int is_reset_or_lws_movie_or_cutout_game_camera(void *object)
{
    char *camera = object;
    int mode = *(int *)(camera + 0x1360);
    int reset;
    if (mode == 0 || mode == 8)
        reset = 1;
    else
        reset = 0;
    if (reset == 1 || act_camera_cutout_game_camera_param_manager((int *)(camera + 0x50), camera) == 1)
        return 1;
    return 0;
}

/* Reset, either LWS mode or a cutout. */
int is_reset_or_lws_fixed_point_or_lws_movie_or_cutout_game_camera(void *object)
{
    char *camera = object;
    if (resetOrMovieOrCutout(camera) == 1 || *(int *)(camera + 0x1360) == 7)
        return 1;
    return 0;
}

/* Work block of the LWS mode in use, or 0. */
char *get_cur_using_lws_anime_mode_base_class(GameCamera *cam)
{
    int mode = cam->mode;

    if (mode == 7)
        return cam->x3270;
    if (mode == 8)
        return cam->x34E0;
    return 0;
}

/* Copies the look-at position. */
void get_look_at_position_game_camera(char *dst, GameCamera *src)
{
    *(s128 *)(dst + 0x0) = (*(Vec4 *)((char *)&src->work + 0x70)).q;
}

/* Takes the camera over from the game. */
void jack_game_camera(int *arg0)
{
    *arg0 = 1;
}

/* Gives the camera back and resets it. */
void end_jack_game_camera(int *arg0)
{
    *arg0 = 0;
    reset_game_camera(arg0);
}

/* Starts the pause rise camera. */
void begin_pause_rise_game_camera(int *c, int a)
{
    if (c[0] == 2)
        return;
    c[0] = 2;
    init_camera_pause_rise((char *)c + 0x3750, c, a);
}

/* Asks the pause rise camera to end. */
void request_end_pause_rise_game_camera(int a, int b, int c, int d)
{
    request_end_camera_pause_rise(a + 14160, a, b, d);
}

/* The pause rise camera has finished. */
int is_end_pause_rise_game_camera(GameCamera *work)
{
    return is_end_camera_pause_rise((int *)(work->pauseRise));
}

/* Standby flag. */
int is_game_camera_standby_ok(void *arg0)
{
    return (*(int *)((char *)(arg0) + 4));
}

/* Clears the standby flag. */
void reset_game_camera_standby_flag(void *arg0)
{
    (*(int *)((char *)(arg0) + 4)) = 0;
}

/* Sets the object interest target. */
void set_object_interest_mode_target_game_camera(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x3110)) = arg1;
}

/* Object interest target. */
int get_object_interest_mode_target_game_camera(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x3110));
}

/* Turns object interest on. */
void begin_object_interest_game_camera(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x3114)) = 1;
}

/* Empty. */
void end_object_interest_game_camera(void)
{

}

/* The current target exists and has a character class. */
int is_proper_camera_target_game_camera(void *camera)
{
    void *target=get_cur_camera_target(camera);
    if (!target) goto no;
    if (!GetCharacterClass(target)) goto no;
    return 1;
no:
    return 0;
}

/* Tests camera condition 3 (leave plane). */
int is_hit_leave_plane_game_camera(char *camera, int b, int c, int d)
{
    return is_pass_camera_etc_condition(3, (CameraEtcFlags *)(camera + 16));
}

/* An LWS movie camera is running. */
int is_playing_lws_movie_now_game_camera(int manager)
{
    if (*(int *)((char *)get_game_camera(manager) + 0x1360) == 8 || get_main_type_camera_lws_animation())
        return 1;
    return 0;
}

/* LWS animation look flag. */
void *get_look_lws_anime_camera_flag(void)
{
    return D_0017B724;
}

/* Condition parameter in use. */
int get_cur_using_camera_mode_condition_param_game_camera(char *work)
{
    return get_cur_base_mode_condition_game_camera_param_manager((void *)(work + 80));
}

/* Manager parameter in use. */
int get_cur_using_camera_mode_manager_param_game_camera(char *work)
{
    return get_cur_base_mode_manager_game_camera_param_manager((void *)(work + 80));
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Fills the aiming parameters from the current camera limits. */
void get_snipe_position_decide_parameter_game_camera(float *pos, FU *param, char *cam)
{
    char *c = cam + 0x700;
    int obj = CAM_get_target_obj(cam + 0x15AC);

    if (obj == 0)
        obj = GAMEUTIL_get_player_obj();
    GAMEUTIL_get_camera_target_look_at_position(pos, obj);
    param[0].f = *(float *)(c + 0x54);
    param[1].f = *(float *)(c + 0x5C);
    if (*(int *)(cam + 0x24E4) == 1) {
        if (*(float *)(c + 0x44) >= 0.0f && *(float *)(c + 0x44) < ABS(param[0].f)) {
            if (param[0].f >= 0.0f)
                param[0].f = *(float *)(c + 0x44);
            else
                param[0].f = -*(float *)(c + 0x44);
        }
        if (*(float *)(c + 0x48) >= 0.0f && *(float *)(c + 0x48) < ABS(param[1].f)) {
            if (param[1].f >= 0.0f)
                param[1].f = *(float *)(c + 0x48);
            else
                param[1].f = -*(float *)(c + 0x48);
        }
    }
    param[2].f = -*(float *)(cam + 0x1408);
    param[3].i = 0;
}

/* Empty. */
void begin_check_and_boot_boss_subjective_camera_lws_animation(void)
{

}

/* Ends the boss subjective camera animation if there is one. */
void end_check_and_boot_boss_subjective_camera_lws_animation(void)
{
    int temp_v0;

    temp_v0 = get_boss_subjective_camera_lws_animation_param();
    if (temp_v0 != 0) {
        end_camera_lws_animation_by_paramID(temp_v0);
    }
}

/* Marks a streamed movie as playing. */
void begin_stream_lws_movie_playing_game_camera(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x3574)) = 1;
}

/* Clears the streamed movie mark. */
void end_stream_lws_movie_playing_game_camera(void *arg0)
{
    (*(int *)((char *)(arg0) + 0x3574)) = 0;
}

/* Forces the LWS movie mode to end. */
int compel_end_lws_movie_mode_game_camera(int id)
{
    char *base = get_game_camera(id) + 0x34E0;
    register int hit REGPIN("$3");

    {
        int type = *(int *)(get_game_camera(id) + 0x1360);
        register int lws REGPIN("$2");

        lws = 8;
        if (type == lws || get_main_type_camera_lws_animation() != 0)
            hit = 1;
        else
            hit = 0;
    }
    {
        register int one REGPIN("$2") = 1;

        if (hit == one) {
            int cur = *(int *)(base + 0x90);

            if (cur != 0) {
                end_camera_lws_animation_by_paramID(get_camera_lws_animation_param(cur));
                *(int *)(base + 0xF8) = 0;
            }
            return 1;
        }
    }
    return 0;
}

int get_boss_interest_position_game_camera(s128 *arg0, void *arg1) {
    if (((*(int *)((char *)(arg1) + 0x1360)) == 4) && ((*(int *)((char *)(arg1) + 0x2EE0)) == 1)) {
        *arg0 = (*(s128 *)((char *)(arg1) + 0x2F30));
        return 1;
    }
    return 0;
}

int get_object_interest_position_game_camera(s128 *arg0, void *arg1) {
    if (((*(int *)((char *)(arg1) + 0x1360)) == 5) && ((*(int *)((char *)(arg1) + 0x3000)) == 1)) {
        *arg0 = (*(s128 *)((char *)(arg1) + 0x3050));
        return 1;
    }
    return 0;
}

static inline int is_push_interest_button(GameCamera *cam)
{
    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 1
        || (cam->x3110 == 1 && GAMEUTIL_is_push_or_down_1p_button(0,
            GetPlayerControlButtonContext()[5]) == 1))
        return 1;
    return 0;
}

/* Whether the camera should look at the boss. */
int is_boss_interest_mode_game_camera(int mode, char *cam)
{
    char *w = cam + 0x1370;
    float pos[4];
    if (*(int *)(w + 4) == 1 && !isBossLookActive(w) && !D_0017B730 && is_push_interest_button(cam) == 1) {
        if (mode == 4) return 1;
        if (GAMEUTIL_get_boss_interest_position(pos,
            0) == 1 || CheckSwordIndicateAimPoint(CAM_get_target_obj(w + 0x23C)) > 0) return 1;
    }
    return 0;
}

/* The mode changed this frame. */
int is_mode_change_game_camera(int owner)
{
    void *temp_v0;

    temp_v0 = (void *)get_game_camera(owner);
    return (*(int *)((char *)(temp_v0) + 0x1360)) != (*(int *)((char *)(temp_v0) + 0x1364));
}

/* The zoom button is held. */
int is_view_angle_zoom_game_camera(void)
{
    return GAMEUTIL_is_push_or_down_1p_button(0, D_0017B738) == 1;
}

/* The LWS animation sets a view angle. */
int is_view_angle_exist_lws_anime_mode_base(void *arg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(arg0) + 0x224)) > 0.0f)) {
        var_v0 = 0;
    }
    return var_v0;
}

/* The LWS animation's view angle, or -1. */
float get_view_angle_lws_anime_mode_base(void *arg0)
{
    float var_f0;
    int var_v1;

    var_v1 = 1;
    if (!((*(float *)((char *)(arg0) + 0x224)) > 0.0f)) {
        var_v1 = 0;
    }
    var_f0 = -1.0f;
    if (var_v1 == 1) {
        var_f0 = (*(float *)((char *)(arg0) + 0x254));
    }
    return var_f0;
}

/* Points each segment of the common parameters at itself after loading. */
void add_camera_mode_common_param_segment(CommonParamManager *m)
{
    CommonParam *p;
    int i;
    int n;
    CommonParam *base;

    if (m != 0) {
        base = m->params;
        n = m->num;
        for (i = 0; i < n; i++) {
            p = &base[i];
            p->seg0.self = &p->seg0;
            p->seg1.self = &p->seg1;
            p->seg2.self = &p->seg2;
        }
    }
}

/* Points each segment of the mode managers at itself after loading. */
void add_camera_mode_manager_segment(SegManager *m)
{
    SegGroup *g;
    int i;
    int n;
    SegGroup *base;

    if (m != 0) {
        base = m->groups;
        n = m->num;
        for (i = 0; i < n; i++) {
            g = &base[i];
            g->seg[0].self = &g->seg[0];
            g->seg[1].self = &g->seg[1];
            g->seg[2].self = &g->seg[2];
            g->seg[3].self = &g->seg[3];
            g->seg[4].self = &g->seg[4];
            g->seg[5].self = &g->seg[5];
            g->seg[6].self = &g->seg[6];
        }
    }
}

/* Empty. */
void free_camera_mode_manager_segment(void)
{

}

/* The boss's subjective camera animation id, or 0. */
int get_boss_subjective_camera_lws_animation_param(void)
{
    void *b = GAMEUTIL_get_boss_obj();
    if (b == 0)
        return 0;
    return *(int *)(GetScriptCharacterClass(b) + 0x11F4);
}

/* Button that looks at the boss. */
int getBossInterestKey(void)
{
    return D_0017B72C;
}

/* Button for object interest. */
int getInterestKey(void)
{
    return D_0017B734;
}

/* Zoom button. */
int getZoomKey(void)
{
    return D_0017B738;
}

/* Sets the boss interest button. */
void setBossInterestKey(int arg0)
{
    D_0017B72C = arg0;
}

/* Sets the object interest button. */
void setInterestKey(int arg0)
{
    D_0017B734 = arg0;
}

/* Sets the zoom button. */
void setZoomKey(int arg0)
{
    D_0017B738 = arg0;
}

/* Records an LWS animation; true if one is set or the state is not 4. */
static int setLwsAnimation(Cam *c, int v)
{
    c->x90 = v;
    if (v != 0 || c->x8C != 4) return 1;
    return 0;
}

/* setLwsAnimation with the fixed point animation. */
void is_lws_fixed_point_mode(int arg0)
{
    setLwsAnimation(arg0, (int)get_fixed_point_type_camera_lws_animation());
}

/* setLwsAnimation with the main animation. */
void is_lws_movie_mode_game_camera(int arg0)
{
    setLwsAnimation(arg0, (int)get_main_type_camera_lws_animation());
}

/* The boss look timer is running. */
static int isBossLookActive(CameraWork *p)
{
    if (p->x1828 > 0.0f) {
        return 1;
    }
    return 0;
}

/* Constructor of mode 0's work. */
static void initMode0(int *p)
{
    *p = 0;
}

/* Constructor of mode 1's work. */
static void initMode1(char *c, int reset)
{
    if (reset == 1)
        *(int *)c = 0;
    CAM_init_aim_angle_rot(c + 4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
}

/* Constructor of mode 2's work. */
static void initMode2(CameraMode2Work *c)
{
    char *a = c->x004;

    *(int *)c = 0;
    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c->x048, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    c->x094 = 0;
    c->x098 = 0;
    c->x0A0.q = (*(s128 *)&ZUnitVector);
    c->x0B0.f[0] = c->x0B0.f[1] = 0.0f;
}

/* Constructor of mode 3's work. */
static void initMode3(char *c)
{
    char *a = c + 4;
    char *s = c + 0xA0;

    *(int *)c = 0;
    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    *(int *)(a + 0x88) = 0;
    *(float *)(a + 0x8C) = 0.0f;
    constructor_double_spring_interp_cntrl3D(s, 0.0001f, *(float *)(a + 0x8C));
    set_rot_radi_value_flag_double_spring_interp_cntrl3D(s, 1, 0, 0);
    *(s128 *)(c + 0xE0) = ZeroVector;
}

/* Constructor of mode 4's work. */
static void initMode4(char *c)
{
    char *a = c + 0x10;
    char *s = c + 0x90;

    *(int *)c = 0;
    *(int *)a = 0;
    *(s128 *)(a + 0x10) = ZeroPoint;
    constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
    *(int *)(a + 0x60) = 0;
    *(s128 *)(a + 0x70) = ZeroVector;
    CAM_init_aim_angle_rot(s, 0);
    CAM_init_aim_angle_rot(c + 0xD4, 1);
    *(int *)(s + 0x88) = 0;
    *(int *)(s + 0x8C) = 0;
}

/* Constructor of mode 5's work. */
static void initMode5(char *c, int flag)
{
    char *a = c + 0x10;
    char *s = c + 0x90;

    if (flag == 1) {
        *(int *)c = 0;
    }
    *(int *)a = 0;
    *(s128 *)(a + 0x10) = ZeroPoint;
    constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
    *(int *)(a + 0x60) = 0;
    *(s128 *)(a + 0x70) = ZeroVector;
    CAM_init_aim_angle_rot(s, 0);
    CAM_init_aim_angle_rot(c + 0xD4, 1);
    *(int *)(s + 0x88) = 0;
    *(int *)(s + 0x8C) = 0;
    *(int *)(c + 0x120) = 0;
    *(int *)(c + 0x124) = 0;
    *(int *)(c + 0x128) = 0;
}

/* Constructor of mode 6's work (yaw/pitch controller). */
static void initMode6(int *a)
{
    *a = 0;
    constructor_nico_yaw_pitch_cntrl(a + 1);
}

/* Constructor of mode 7's work (LWS fixed point). */
static void initMode7(void *a)
{
    initLwsMode(a);
}

/* Constructor of mode 8's work (LWS movie). */
static void initMode8(void *a)
{
    initLwsMode(a);
}

/* Points each mode's work at its part of the parameters. */
static void setModeParamPointers(char *dst, char *src)
{
    *(char **)(dst + 0x1370) = src + 0x4C;
    *(char **)(dst + 0x2C44) = src + 0x1E0;
    *(char **)(dst + 0x2D20) = src + 0x2AC;
    *(char **)(dst + 0x2DE0) = src + 0x330;
    *(char **)(dst + 0x2ED0) = src + 0x400;
    *(char **)(dst + 0x2FF0) = src + 0x4E4;
    *(char **)(dst + 0x3120) = src + 0x5C8;
}

/* Releases the target and collision finders. */
static void releaseCameraWork(CameraWork *cam)
{
    CAM_destructor_target(cam->target);
    ReleaseCollisionFinder(cam->finder0);
    ReleaseCollisionFinder(cam->finder1);
}

/* The camera has a target with a character class. */
static int hasCharacterTarget(void *cam)
{
    void *t = get_cur_camera_target(cam);
    int r;

    if (t != 0 && GetCharacterClass(t) != 0)
        r = 1;
    else
        r = 0;
    return r;
}

/* Requests a reset when the target changes. */
static void resetOnTargetChange(char *c, void *o)
{
    if (is_camera_target_change(o) == 1)
        *(int *)(c + 0x2C40) = 5;
}

/* Updates the ground contact plane. */
static void updateGroundContact(char *c, char *o)
{
    int k = *(int *)(o + 0x1360);
    int z;

    if (k == 0 || k == 8)
        z = 1;
    else
        z = 0;
    if (z == 1)
        GAMEUTIL_constructor_col_plane_info(c + 0x1440);
    else
        GAMEUTIL_set_col_plane_info(c + 0x1440, CAM_get_ground_contact_obj(c + 0x23C));
}

/* Selects this frame's camera parameters. */
static void updateCameraParams(void *cm, char *c, void *a2)
{
    int buf[4];
    char *m = c + 0x50;

    constructor_game_camera_param_update_data_manager(buf);
    ((void (*)(void *, void *, void *, void *, void *))requestCameraParams)(buf, cm, c, m, a2);
    doit_game_camera_param_manager(m, buf, cm, c, D_0017B720);
    get_game_camera_mode_local_parameter(m + 0x1334, c);
}

/* Mode 7 step. */
static void advanceMode7(void *a, void *b, void *c)
{
    ((int (*)(void *, void *, void *, int))advanceLwsMode)(a, b, c, 0);
}

/* is_main_type_camera_lws_animation_update takes no arguments; passing it any puts a and b in each other's saved
   registers. */
static int advanceMode8(void *a, void *b, void *c)
{
    int v = is_main_type_camera_lws_animation_update();

#ifdef TARGET_PC
    advanceLwsMode((LwsMode *)a, b, c, v);
    return 0; /* nobody reads it */
#else
    return ((int (*)(void *, void *, void *, int))advanceLwsMode)(a, b, c, v);
#endif
}

/* Whether the view should be placed at once. */
static int isInstantView(GameCamera *c)
{
    char *s = c->x3270;
    int m = c->mode;

    if (m != 7)
        s = m == 8 ? c->x34E0 : 0;
    if (m == 0 || (s != 0 && (*(int *)(s + 0x8C) == 0 || *(int *)(s + 0x8C) == 2 || *(int *)(s + 0x98) != 0)))
        return 1;
    return 0;
}

/* Sets the view distance spring. */
static void updateViewDistance(char *o, GameCamera *c, int flag)
{
    char *s = c->x3270;
    char *sp = o + 0x1A4;
    int m = c->mode;
    float t;

    if (m != 7)
        s = m == 8 ? c->x34E0 : 0;
    if (s != 0) {
        /* The loop wrapper keeps o and sp in the original's saved registers. */
        do {
            t = getLwsViewDistance(s);
        } while (0);
    } else {
        t = getFollowRoll(o);
    }
    set_param_double_spring_interp_common(sp, *(float *)(*(char **)o + 0x174), *(float *)(*(char **)o + 0x17C),
                                          *(float *)(*(char **)o + 0x178), -1.0f);
    if (flag != 0 || s != 0)
        reset_double_spring_interp_cntrl(sp, t);
    else
        doit_double_spring_interp_cntrl(sp, t, 0, D_0017B720);
}

/* Sets the time scale from its spring. */
static void updateTimeScale(char **o, GameCamera *c, int flag)
{
    char *s = c->x3270;
    int m = c->mode;
    float t;

    if (m != 7)
        s = m == 8 ? c->x34E0 : 0;
    if (s != 0)
        t = getLwsTimeScale(s);
    else
        t = *(float *)(*o + 0x18C);
    if (t < 0.099999997f)
        t = 0.099999997f;
    if (flag != 0 || s != 0) {
        reset_double_spring_interp_cntrl((char *)o + 0x208, t);
        ChangeGameTimeScaleRatio(t);
    } else {
        char *p = *o;

        set_param_double_spring_interp_common((char *)o + 0x208, *(float *)(p + 0x180), *(float *)(p + 0x188),
                                              *(float *)(p + 0x184), -1.0f);
        ChangeGameTimeScaleRatio(PORT_doit_double_spring_interp_cntrl_5((char *)o + 0x208, t, D_0017B720, 0));
    }
}

/* Hands the finished view to the cameraman. */
static void outputCameraView(void *cm, char *c)
{
    float v[4];

    CAM_get_camera_space_axisXY(0, v, c + 0x140, *(float *)(c + 0x1C4));
    set_camera_parameter_cameraman(cm, c + 0x120, c + 0x140, v, get_view_angle_camera_view_angle_cntrl(c + 0x1C8));
}

/* Runs the boss look timer from the target's movement. */
static void updateBossLookTimer(CameraWork *cam)
{
    XYZW dir;
    float d;
    float v;
    int fast;

    if (get_status_camera_target_approach(cam->approach) == 1) {
        fast = 0;
        if (CAM_is_target_fast_moving(cam->target) == 1) {
            GAMEUTIL_get_local_directionZ(&dir.x, CAM_get_target_obj(cam->target));
            d = vu0_dot3(&dir.x, cam->cur.dir.f);
            if (d <= iosGetCosf((120.0f * 0.0174532925f))) {
                fast = 1;
            }
        }
        if (fast == 1) {
            cam->x1828 = 3.8f;
        } else {
            v = cam->x1828 - D_0017B720;
            cam->x1828 = v;
            if (v < 0.0f) {
                cam->x1828 = 0.0f;
            }
        }
    } else {
        cam->x1828 = 0.0f;
    }
}

/* Character type and motion kind used by the camera conditions. */
static void getConditionTypeKind(int *type, int *kind, void *obj, char *cam)
{
    char *mk = GAMEUTIL_get_motion_kind(obj);
    float x;
    float y;
    int k;

    *type = GAMEUTIL_get_character_type(obj);
    if (mk != 0) {
        GAMEUTIL_get_1p_left_analog_input(&x, &y);
        k = *(int *)(mk + 0x90);
        *kind = k;
        switch (k) {
        case 9:
            if (!is_pass_camera_etc_condition(2, cam + 0x10))
                *kind = 0;
            break;
        case 0x1A:
            if (x <= 0.0f)
                *kind = 0x25;
            break;
        case 0x1B:
            if (0.0f <= x)
                *kind = 0x25;
            break;
        }
    } else {
        *kind = 0;
    }
}

/* Layout id of an object, or 1000000. */
static int getObjectLayoutId(void *obj)
{
    if (obj != 0) {
        return *(int *)(GetLayoutClass(obj) + 0x1AC);
    }
    return 1000000;
}

/* Mode 0 exit: nothing. */
static void exitMode0(void *unused, void *work, int mode)
{
}

/* Mode 1 exit. */
static void exitMode1(void *unused, char *c, int mode)
{
    CAM_init_aim_angle_rot(c + 0x4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
}

/* Mode 2 exit. */
static void exitMode2(void *unused, CameraMode2Work *c, int mode)
{
    c->x094 = 0;
    c->x098 = 0;
}

/* Mode 3 exit: nothing. */
static void exitMode3(void *unused, void *work, int mode)
{
}

/* Mode 4 exit: nothing. */
static void exitMode4(void *unused, void *work, int mode)
{
}

/* Mode 5 exit. */
static void exitMode5(void *unused, char *c, int mode)
{
    char *a = c + 0x10;
    char *s = c + 0x90;

    *(int *)a = 0;
    *(s128 *)(a + 0x10) = ZeroPoint;
    constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
    *(int *)(a + 0x60) = 0;
    *(s128 *)(a + 0x70) = ZeroVector;
    CAM_init_aim_angle_rot(s, 0);
    CAM_init_aim_angle_rot(c + 0xD4, 1);
    *(int *)(s + 0x88) = 0;
    *(int *)(s + 0x8C) = 0;
    *(int *)(c + 0x120) = 0;
    *(int *)(c + 0x124) = 0;
    *(int *)(c + 0x128) = 0;
}

static void exitMode6(void *unused, void *work, int mode) {}

/* Mode 7 exit: unwinds the game mode changes of the animation. */
static void exitMode7(CameraWork *cam, Demo *d, int mode)
{
    setDemoBar(0.0f, 2.0f);
    while (d->x80 != 0) {
        if (d->x80 > 0) {
            gameModeCls(1);
            d->x80 = d->x80 - 1;
        } else {
            gameModeSet(1);
            d->x80 = d->x80 + 1;
        }
    }
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(cam->target), 0);
    initLwsMode(d);
}

/* Mode 8 exit: unwinds the game mode changes of the movie. */
static void exitMode8(CameraWork *cam, Demo *d, int mode)
{
    setDemoBar(0.0f, 2.0f);
    while (d->x80 != 0) {
        if (d->x80 > 0) {
            gameModeCls(1);
            d->x80 = d->x80 - 1;
        } else {
            gameModeSet(1);
            d->x80 = d->x80 + 1;
        }
    }
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(cam->target), 0);
    initLwsMode(d);
}

/* Runs every mode's exit and resets the warp control. */
static void exitAllModes(CameraWork *self, char *c, int mgr)
{
    exitMode0(self, c, mgr);
    exitMode1(self, c + 0x2C44, mgr);
    exitMode2(self, c + 0x2D20, mgr);
    exitMode3(self, c + 0x2DE0, mgr);
    exitMode4(self, c + 0x2ED0, mgr);
    exitMode5(self, c + 0x2FF0, mgr);
    exitMode6(self, c + 0x3120, mgr);
    CAM_init_camera_warp_cntrl(self->warp, 0, 0, 0);
}

/* Mode 1 start. */
static void startMode1(CameraWork *self, char *c, int mode)
{
    CAM_init_aim_angle_rot(c + 0x4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
    CAM_init_camera_warp_cntrl(self->warp, 2, 3, 1);
    reset_pitch_rot_cntrl_camera_target_approach(self->approach);
}

/* Mode 2 start. */
static void startMode2(CameraWork *self, CameraMode2Work *c, int mode)
{
    char *a = c->x004;

    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c->x048, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    CAM_init_camera_warp_cntrl(self->warp, 2, 3, 0);
    c->x094 = 1;
}

/* Mode 3 start. */
static void startMode3(CameraWork *self, char *c, int mode)
{
    VecXYIW t = { self->base.yaw, self->base.pitch, 0, 0.0f };
    char *a = c + 0x4;

    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    CAM_init_camera_warp_cntrl(self->warp, 2, 3, 0);
    reset_double_spring_interp_cntrl3D(c + 0xA0, t);
}

/* Mode 4 start. */
static void startMode4(CameraWork *self, char *c, int mode)
{
  float v[4];
  s128 buf;
  s128 *pb = &buf;
  char *a = c + 0x10;
  char *b = c + 0x90;
  int boss = GAMEUTIL_get_boss_interest_position(pb, 1);
  float *src = *((float **) c);
  v[0] = src[4];
  v[1] = src[5];
  v[2] = src[6];
  v[3] = src[7];
  src = (int *) a;
  *src = 0;
  *((s128 *) (a + 0x10)) = ZeroPoint;
  constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
  *((int *) (a + 0x60)) = 0;
  *((s128 *) (a + 0x70)) = ZeroVector;
  updateFollowSpring(a, v, boss, pb);
  CAM_init_aim_angle_rot(b, 0);
  CAM_init_aim_angle_rot(c + 0xD4, 1);
  *((int *) (b + 0x88)) = 0;
  *((int *) (b + 0x8C)) = 0;
  CAM_init_camera_warp_cntrl(self->warp, 2, 3, 0);
}

/* Mode 5 start. */
static void startMode5(CameraWork *self, char *c, int mode)
{
  struct { s128 buf; float v[4]; } L;
  char *a = c + 0x10;
  char *b = c + 0x90;
  int boss = ((int (*)(void * PS2_IMPLICIT(, void *)))getLookObjectPosition)(&L.buf PS2_IMPLICIT(, c));
  float *src = *((float **) c);
  L.v[0] = src[4];
  L.v[1] = src[5];
  L.v[2] = src[6];
  L.v[3] = src[7];
  src = (int *) a;
  *src = 0;
  *((s128 *) (a + 0x10)) = ZeroPoint;
  constructor_double_spring_interp_cntrl3D(c + 0x30, 0.001f, 1.0f);
  *((int *) (a + 0x60)) = 0;
  *((s128 *) (a + 0x70)) = ZeroVector;
  updateFollowSpring(a, L.v, boss, &L.buf);
  CAM_init_aim_angle_rot(b, 0);
  CAM_init_aim_angle_rot(c + 0xD4, 1);
  *((int *) (b + 0x88)) = 0;
  *((int *) (b + 0x8C)) = 0;
  CAM_init_camera_warp_cntrl(self->warp, 2, 3, 0);
}

/* Mode 7 start. */
static void startMode7(CameraWork *self, LwsMode *other, int mode)
{
    other->x080 = 0;
    other->x260 = 0;
    ((void (*)(char *, char * PS2_IMPLICIT(, int)))startLwsMode)(other, self PS2_IMPLICIT(, mode));
    CAM_init_camera_warp_cntrl(self->warp, 0, 0, 0);
}

/* Same body as startMode7. */
static void startMode8(CameraWork *self, LwsMode *other, int mode)
{
    other->x080 = 0;
    other->x260 = 0;
    ((void (*)(char *, char * PS2_IMPLICIT(, int)))startLwsMode)(other, self PS2_IMPLICIT(, mode));
    CAM_init_camera_warp_cntrl(self->warp, 0, 0, 0);
}

/* Creates a collision finder. */
static void createFinder(void *f, void *ptn)
{
    if (!InitCollisionFinder(f, ptn, 0x400))
#ifdef TARGET_PC
        {
            __builtin_trap();
        }
#else
        __asm__ __volatile__("break 0");
#endif
}

/* Resets the warp control. */
static void resetWarpControl(CameraWork *cam)
{
    cam->x1830 = 0;
    cam->x1834 = 0;
    cam->x1838 = 0;
    CAM_init_camera_warp_cntrl(cam->warp, 0, 0, 0);
}

/* Clears the collision results. */
static void clearCollisionResults(CameraWork *cam, char *unused, void *unused2)
{
    cam->x18C0 = 0;
    cam->x18C4 = 0;
    cam->x18C8 = 0;
    reset_camera_collision_data_except_slide_move_ratio(&cam->x17B0);
}

static inline int is_m(int m)
{
    if (m == 0 || m == 8)
        return 1;
    return 0;
}

/* On a reset or cutout, places the camera at the default distance. */
static void placeAtDefaultDistance(char *o, char *c, void *t)
{
    char *s;
    int m = *(int *)(c + 0x1360);
    int a;
    int b;
    float f;

    a = is_m(m);
    if (a == 1 || act_camera_cutout_game_camera_param_manager(c + 0x50, c) == 1)
        b = 1;
    else
        b = 0;
    if (b != 1)
        return;
    s = o + 0xA0;
    *(qword *)(s + 0x10) = *(qword *)(o + 0xFD0);
    if (!is_camera_target_debug_move(t)) {
        ((QVec4 *)(s + 0x20))->q = ((QVec4 *)(o + 0xF20))->q;
        *(float *)(s + 0x30) = *(float *)(o + 0xF30);
        *(float *)(s + 0x34) = *(float *)(o + 0xF34);
    }
    f = get_mode_common_data_filter_base_dist_to_look_at(o);
    *(float *)(s + 0x38) = f;
    CAM_get_camera_position_by_look_at((float *)s, (float *)(o + 0xC0), (float *)(o + 0xB0), f);
}

/* View distance of an LWS work block. */
static float getLwsViewDistance(CamSpring *c)
{
    return c->x250;
}

/* Value at 0x258 of an LWS work block. */
static float getLwsTimeScale(LwsMode *p)
{
    return p->x258;
}

/* Resets the camera after ten bad frames. */
static void resetAfterBadFrames(CameraWork *obj, char *camera, int mode)
{
    if (resetOrMovieOrCutout(camera) == 1) {
        obj->x182C = 0;
    } else if (obj->x1838 == 1) {
        obj->x182C = 0;
    } else if (obj->x1838 == 2) {
        obj->x182C += 1;
    }
    if (obj->x182C >= 10) {
        *(int *)(camera + 0x2C40) = 5;
    }
}

/* Fills a history buffer. */
static void fillKeysAndValues(void *dst, float *buf, int n, float v)
{
    int i;
    memset(dst, 0, n * 4);
    for (i = 0; i < n; i++)
        buf[i] = v;
}

/* The value whose key is largest, or the default. */
static int getValueOfLargestKey(float *out, int n, float *keys, float *vals, float def)
{
    float best = keys[0];
    int i;

    *out = vals[0];
    for (i = 1; i < n; i++) {
        if (best < keys[i]) {
            best = keys[i];
            *out = vals[i];
        }
    }
    if (GAMEUTIL_is_nearly_equal_zero(best, 0.0001f) == 1) {
        *out = def;
        return 0;
    }
    return 1;
}

/* Aim rotation toward the target's yaw and pitch. */
static void aimAtTargetAngles(float *yaw, float *pitch, char *c, char *p, char *q)
{
    float a, b, e, d;

    if (*(int *)((char *)c + 0x88) == 0) {
        a = *(float *)((char *)p + 0x30);
        b = *(float *)((char *)p + 0x34);
        e = *(float *)((char *)p + 0x38);
        d = *(float *)((char *)p + 0x3C);
    } else {
        a = *(float *)((char *)p + 0x40);
        b = *(float *)((char *)p + 0x44);
        e = *(float *)((char *)p + 0x48);
        d = *(float *)((char *)p + 0x4C);
    }
    CAM_set_interp_param_aim_rot_common(c, 0.0f, 0.8f);
    *yaw = CAM_doit_aim_angle_rot(c, *(int *)((char *)p + 0x18), *(float *)((char *)q + 0xD0), *(float *)((char *)p + 0x10), *(float *)((char *)p + 0x24), *(float *)((char *)p + 0x28), a, b, e, d,
        D_0017B720);
    if (*(int *)((char *)c + 0x88) == 0) {
        a = *(float *)((char *)p + 0x5C);
        b = *(float *)((char *)p + 0x60);
        e = *(float *)((char *)p + 0x64);
        d = *(float *)((char *)p + 0x68);
    } else {
        a = *(float *)((char *)p + 0x6C);
        b = *(float *)((char *)p + 0x70);
        e = *(float *)((char *)p + 0x74);
        d = *(float *)((char *)p + 0x78);
    }
    CAM_set_interp_param_aim_rot_common(c + 0x44, 0.0f, 0.8f);
    *pitch = CAM_doit_aim_angle_rot(c + 0x44, *(int *)((char *)p + 0x1C), *(float *)((char *)q + 0xD4), *(float *)((char *)p + 0x14), *(float *)((char *)p + 0x50), *(float *)((char *)p + 0x54), a,
        b, e, d, D_0017B720);
}

/* Starts the spring follow when the yaw is inside its region long enough. */
static void startSpringFollow(char *w, char *cam, char *prm)
{
    float pitch;

    if (*(int *)(w + 0x88) != 0)
        return;
    pitch = *(float *)(prm + 0x14);
    if (GAMEUTIL_is_inside_of_region_yaw(0, 0, *(float *)(cam + 0x110), *(float *)(prm + 0x10),
        *(float *)(prm + 0x2C)) &&
        GAMEUTIL_is_inside_of_region_pitch(0, 0, *(float *)(cam + 0x114), pitch, *(float *)(prm + 0x58))) {
        *(float *)(w + 0x8C) += D_0017B720;
        if (*(float *)(prm + 0x20) <= *(float *)(w + 0x8C))
            *(int *)(w + 0x88) = 1;
    } else {
        *(float *)(w + 0x8C) = 0.0f;
    }
}

/* Runs the 3D spring that follows a position. */
static void updateFollowSpring(SpringPos *w, float *prm, int on, s128 *pos)
{
    char one;

    set_param_double_spring_interp_common(w->spring, prm[0], prm[2], prm[1], -1.0f);
    one = 1;
    if (w->state == 0) {
        /* The Original compares against the $a3 it loaded for the doit call. */
        register int k REGPIN("$7") = 1;

        if (on == k) {
            ((IntOrQuad *)&w->state)->i = on;
            w->pos = *pos;
            ((void (*)(char *, s128 *))reset_double_spring_interp_cntrl3D)(w->spring, pos);
        }
    } else {
        if (on == one)
            w->pos = *pos;
        PORT_doit_double_spring_interp_cntrl3D_6(w->spring, &w->pos, 0, 1,
            D_0017B720);
    }
}

static inline float distXZSq(float *a, float *b)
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

/* Keeps the direction to a found point while it is in range. */
static void updateSeekDirection(Seeker *s, float *range, char *g)
{
    Vec4 pos;
    Vec4 dir;

    if (s->state != 1)
        return;
    pos.q = *(s128 *)(g + 0xB0);
    if (s->found) {
        float d = distXZSq(s->pos.f, pos.f);
        if (!(range[3] * range[3] <= d))
            return;
    }
    vu0_sub3(dir.f, s->pos.f, pos.f);
    vu0_normalize3(dir.f, dir.f);
    if (GAMEUTIL_is_yaw_pitch_get_direction(dir.f) == 1) {
        s->found = 1;
        s->dir.q = dir.q;
        *(int *)(g + 0x18C8) = 1;
    }
}

/* Position of the object to look at. */
static int getLookObjectPosition(s128 *out, LwsMode *p)
{
    ObjLayout *cls = GetLayoutClass(p->x128);
    if (cls == 0) {
        return 0;
    }
    *out = *(s128 *)cls->worldPos;
    return 1;
}

/* Unwinds the game mode changes of an animation. */
static void restoreGameMode(LwsMode *p)
{
    while (p->x080 != 0) {
        if (p->x080 > 0) {
            gameModeCls(1);
            p->x080 -= 1;
        } else {
            gameModeSet(1);
            p->x080 += 1;
        }
    }
}

/* Picks up a newly booted main animation. */
static int bootScriptLwsAnimation(LwsMode *c, void *unused)
{
    void *cur = *(void **)&c->x090;
    int r = 0;

    if (cur == 0) {
        void *anim = *(void **)&c->x0F8;

        if (anim != 0) {
            boot_camera_lws_animation_by_script(anim);
            *(void **)&c->x090 = get_main_type_camera_lws_animation();
            return 1;
        }
    }
    return r;
}

/* Whether a camera mode is one of 2, 3, 7 or 8. */
static int usesOwnLookAt(int kind)
{
    switch (kind) {
    case 2:
    case 3:
    case 7:
    case 8:
        return 1;
    }
    return 0;
}

/* Pauses and resumes the demo script around an animation. */
static void controlLwsDemoScript(LwsMode *w, int start)
{
    void *pkg;

    if (start == 1)
        w->x088 = start;
    if (*(void **)&w->x090 == 0)
        w->x088 = 0;
    if (w->x088 == 1) {
        pkg = GAMEUTIL_get_segment_num_and_data(0, get_camera_lws_animation_param(*(void **)&w->x090) + 0x14);
        if (pkg != 0) {
            if (bgmDemoPackagePreload(pkg) == 1) {
                bgmDemoPackagePlay(pkg);
                w->x088 = 0;
                if (start == 0)
                    scriptIntrSignal(ScrIntrDef_DEMO_CONTINUE);
            } else if (start == 1) {
                scriptIntrSignal(ScrIntrDef_DEMO_PAUSE);
            }
        } else {
            w->x088 = 0;
        }
    }
}

/* Collision check from one point to another, then back. */
static int checkCollisionBothWays(void *out, s128 *from, s128 *to, void *x, void *e)
{
    s128 hit[5];
    s128 pos;

    if (camera_collision_check_direct(hit, from, to, x, 1, 1, e, 0) == 1) {
        pos = hit[4];
    } else {
        pos = *to;
    }
    return camera_collision_check_direct(out, &pos, from, x, 1, 1, e, 0);
}
