#include "gamecore/game_camera.h"

/* The in-game camera: mode selection, the camera modes and the public queries. A call through a cast keeps
   the argument or return types the Original's call was compiled with. */

static void func_000E4C48(char *g, void *arg);
static int func_000E4EC0(char *g, void *arg);
static int func_000E5268(void *mgr, char *a1, char *g, void *a3, void *t0);
static int func_000E54E0(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2);
static int func_000E5738(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2);
static int func_000E5A10(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2);
static void func_000E5D58(char *p, int mgr);
static void func_000E6070(char *g, void *arg);
static void func_000E6140(char *p, void *a1);
static void func_000E6408(char *cam, char *ctx, void *coll);
static void func_000E65E8(char *a, char *b, int arg);
static void func_000E69E8(char *o);
static float func_000E6B00(char **cam);
static void func_000E6CA0(char *self, char *cam, int arg);
static void func_000E6EC0(char *s, int *pending, void *arg);
static void func_000E70B8(char *s, char *g, void *arg);
static void func_000E7758(char *c, char *p, char *mgr);
static void func_000E7C38(char *s, char *g, char *prm, void *arg);
static void func_000E82A8(char *cam, char *g, void *arg);
static void func_000E85E0(char *cam, char *g, void *arg);
static void func_000E8778(char *cam, char *arg);
static void func_000E88E0(char *cam, char *g, void *arg);
static void func_000E8BF8(char *cam, char *g, void *arg);
static void func_000E8F08(char *cam, char *work, int mode);
static void func_000E9060(char *s, char *g, void *arg);
static void func_000E95E0(char *a);
static void func_000E97A0(char *a, char *b, void *c);
static void func_000E9900(CamWork *a, int id, void *c);
static void func_000E9AA0(char *a, void *b, void *c, int force);
static void func_000E9CC8(char *m, char *cm, void *cam);
static void func_000EA258(char *cam, char **mode, int arg2);
static void func_000EA508(float *dir, float *pos, char *mode, char *cam);
static void func_000EA788(char *self, char *src, void *arg);
static void func_000EAAC0(char *self, char *src_, void *arg);
static int func_000EB8D0(Cam *c, int v);
static int func_000EB958(char *p);
static void func_000EB978(int *p);
static void func_000EB980(char *c, int reset);
static void func_000EB9D8(char *c);
static void func_000EBA50(char *c);
static void func_000EBAE8(char *c);
static void func_000EBB88(char *c, int flag);
static void func_000EBC40(int *a);
static void func_000EBC60(void *a);
static void func_000EBC78(void *a);
static void func_000EBC90(char *dst, char *src);
static void func_000EBCD0(char *cam);
static int func_000EBD08(void *cam);
static void func_000EBD48(char *c, void *o);
static void func_000EBD88(char *c, char *o);
static void func_000EBDF8(void *cm, char *c, void *a2);
static void func_000EBE88(void *a, void *b, void *c);
static int func_000EBEA0(void *a, void *b, void *c);
static int func_000EBEF0(char *c);
static void func_000EBF58(char *o, char *c, int flag);
static void func_000EC040(char **o, char *c, int flag);
static void func_000EC148(void *cm, char *c);
static void func_000EC1B8(char *cam);
static void func_000EC2D0(int *type, int *kind, void *obj, char *cam);
static int func_000EC3E8(void *obj);
static void func_000EC420(void *unused, void *work, int mode);
static void func_000EC428(void *unused, char *c, int mode);
static void func_000EC470(void *unused, char *c, int mode);
static void func_000EC480(void *unused, void *work, int mode);
static void func_000EC488(void *unused, void *work, int mode);
static void func_000EC490(void *unused, char *c, int mode);
static void func_000EC538(void *unused, void *work, int mode);
static void func_000EC540(char *cam, Demo *d, int mode);
static void func_000EC5E8(char *cam, Demo *d, int mode);
static void func_000EC690(char *self, char *c, int mgr);
static void func_000EC740(char *self, char *c, int mode);
static void func_000EC7B0(char *self, char *c, int mode);
static void func_000EC828(char *self, char *c, int mode);
static void func_000EC8C8(char *self, char *c, int mode);
static void func_000EC9E0(char *self, char *c, int mode);
static void func_000ECAE8(char *self, char *other, int mode);
static void func_000ECB30(char *self, char *other, int mode);
static void func_000ECB78(void *f, void *ptn);
static void func_000ECBA0(char *cam);
static void func_000ECBD8(char *cam, char *unused, void *unused2);
static void func_000ECC00(char *o, char *c, void *t);
static float func_000ECCE8(CamSpring *c);
static float func_000ECCF0(char *p);
static void func_000ECCF8(char *obj, char *camera, int mode);
static void func_000ECDB0(void *dst, float *buf, int n, float v);
static int func_000ECE28(float *out, int n, float *keys, float *vals, float def);
static void func_000ECED0(float *yaw, float *pitch, char *c, char *p, char *q);
static void func_000ED058(char *w, char *cam, char *prm);
static void func_000ED110(SpringPos *w, float *prm, int on, s128 *pos);
static void func_000ED1F8(Seeker *s, float *range, char *g);
static int func_000ED2E8(s128 *out, char *p);
static void func_000ED330(char *p);
static int func_000ED3A0(char *c, void *unused);
static int func_000ED400(int kind);
static void func_000ED440(char *w, int start);
static int func_000ED530(void *out, s128 *from, s128 *to, void *x, void *e);

static inline float distXZsq(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline int bossCamOk(void *boss)
{
    int b = bossStatGetActiveBoss();
    int r;
    float y;
    if (b == BossStatus_SNAKE_C) {
        if (*(float *)(*(char **)(GetLayoutClass(boss) + 0x134) + 4) < -37.5f)
            return 0;
    } else if (b == BossStatus_NARGA) {
        if (*(float *)(*(char **)(GetLayoutClass(boss) + 0x134) + 4) < -13.5f)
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
    char *pl;
    char *bl;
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
    d = distXZsq(*(void **)(pl + 0x134), *(void **)(bl + 0x134));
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
void constructor_game_camera(char *g, void *arg)
{
    *(int *)(g + 0x0) = 0;
    *(int *)(g + 0x4) = 0;
    constructor_camera_etc_condition(g + 0x10);
    constructor_game_camera_param_manager(g + 0x50);
    *(int *)(g + 0x1360) = -1;
    *(int *)(g + 0x1364) = -1;
    func_000E6140(g + 0x1370, arg);
    func_000EB978(g + 0x2C40);
    func_000EB980(g + 0x2C44, 1);
    func_000EB9D8(g + 0x2D20);
    func_000EBA50(g + 0x2DE0);
    func_000EBAE8(g + 0x2ED0);
    func_000EBB88(g + 0x2FF0, 1);
    func_000EBC40(g + 0x3120);
    func_000EBC60(g + 0x3270);
    func_000EBC78(g + 0x34E0);
    constructor_camera_pause_rise(g + 0x3750);
    func_000EBC90(g, get_interp_game_camera_param_game_camera_param_manager(g + 0x50));
}

/* One frame of the running camera: picks the mode, updates the shared controls and the mode, outputs the result. */
static void func_000E4C48(char *g, void *arg)
{
    char *cm = g + 0x1370;
    int r = func_000EBD08(arg);
    int flag;
    int mode;
    char *p;

    if (r == 1) {
        *(int *)(g + 4) = r;
        func_000EBD48(g, arg);
        GAMEUTIL_get_1p_right_analog_input((float *)(g + 0x137C), (float *)(g + 0x1380));
        *(int *)(g + 0x1360) = func_000E4EC0(g, arg);
        CAM_doit_target(g + 0x15AC, get_cur_camera_target(arg), cm, g, arg, D_0017B720);
        CAM_doit_objective_target_visibility(g + 0x1890, g + 0x13D0, cm, g, arg);
        func_000EBD88(cm, g);
        doit_camera_place_status(g + 0x25E0, g, arg, D_0017B720);
        func_000EBDF8(cm, g, arg);
        func_000E5D58(g, arg);
        if (*(int *)(g + 0x1360) == 7)
            func_000EBE88(g + 0x3270, cm, arg);
        else if (*(int *)(g + 0x1360) == 8)
            func_000EBEA0(g + 0x34E0, cm, arg);
        func_000E6408(cm, g, arg);
        func_000E6070(g, arg);
        flag = func_000EBEF0(g);
        func_000EBF58(cm, g, flag);
        doit_camera_view_angle_cntrl(cm + 0x1C8, g, flag, D_0017B720);
        func_000EC040(cm, g, flag);
        doit_camera_final_update(cm + 0x1760, cm, g, arg, D_0017B720);
        func_000EC148(arg, cm);
        mode = *(int *)(g + 0x1360);
        if (mode == 7)
            p = g + 0x3270;
        else if (mode == 8)
            p = g + 0x34E0;
        else
            p = 0;
        if (*(int *)(cm + 0x1838) == 1 || mode == 0 || (p != 0 && *(int *)(p + 0x98) == 1)
            || act_camera_cutout_game_camera_param_manager(g + 0x50, g) == 1)
            SetCameraResetSw(1);
        else
            SetCameraResetSw(0);
        func_000E6CA0(cm, g, arg);
    } else {
        GAMEUTIL_constructor_col_plane_info(g + 0x27B0);
        func_000EC148(arg, cm);
    }
    *(int *)(g + 0x1364) = *(int *)(g + 0x1360);
}

static inline int isHeld(char *g)
{
    if (*(int *)(g + 0x2C40) > 0)
        return 1;
    return 0;
}

static inline int isFixedPointLws(char *lws)
{
    return func_000EB8D0(lws, get_fixed_point_type_camera_lws_animation());
}

static inline int isMainLws(char *lws)
{
    return func_000EB8D0(lws, get_main_type_camera_lws_animation());
}

static inline int isStickMoved(char *cam)
{
    if (*(int *)(cam + 8) == 1 && (*(float *)(cam + 0xC) != 0.0f || *(float *)(cam + 0x10) != 0.0f))
        return 1;
    return 0;
}

static inline int isPushInterestButton(char *g)
{
    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 1
        || (*(int *)(g + 0x3110) == 1
            && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1))
        return 1;
    return 0;
}

static inline int isBossInterest(int mode, char *g)
{
    char *cam = g + 0x1370;
    float pos[4];

    if (*(int *)(cam + 4) == 1 && !func_000EB958(cam) && !D_0017B730 && isPushInterestButton(g) == 1) {
        if (mode == 4)
            return 1;
        if (GAMEUTIL_get_boss_interest_position(pos, 0) == 1
            || CheckSwordIndicateAimPoint(CAM_get_target_obj(cam + 0x23C)) > 0)
            return 1;
    }
    return 0;
}

static inline int isPushObjectButton(char *g)
{
    if (*(int *)(g + 0x3110) == 0 && GAMEUTIL_is_push_or_down_1p_button(0, GetPlayerControlButtonContext()[5]) == 1)
        return 1;
    return 0;
}

static inline int isObjectInterest(char *g, void *arg)
{
    char *cam = g + 0x1370;
    void *target = get_cur_camera_target(arg);

    if (*(int *)(cam + 4) == 1 && !func_000EB958(cam) && GAMEUTIL_get_horse_obj() != 0
        && GAMEUTIL_get_riding_horse_object(target) == 0 && *(int *)(g + 0x3114) == 1 && isPushObjectButton(g) == 1) {
        *(void **)(g + 0x3118) = GAMEUTIL_get_horse_obj();
        return 1;
    }
    *(int *)(g + 0x3114) = 0;
    *(int *)(g + 0x3118) = 0;
    return 0;
}

static inline int isReset(char *g)
{
    int r = 0;
    char *dir = g + 0x2D20;

    if (D_0017B720 > 0.0f) {
        if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B734) == 1) {
            *(int *)(dir + 0x94) = 1;
            *(int *)(dir + 0x98) = 3;
            r = 1;
        } else if (CAM_motion_kind_get_interest_dir_reset_attr_target(g + 0x15AC) != 0) {
            *(int *)(dir + 0x94) = 1;
            if (*(int *)(dir + 0x98) == 0)
                *(int *)(dir + 0x98) = CAM_motion_kind_get_interest_dir_reset_attr_target(g + 0x15AC);
            r = 1;
        }
    }
    if (r == 0) {
        if (*(int *)(dir + 0x94) != 0) {
            r = 1;
            *(int *)(dir + 0x94) = 2;
        }
        if (r == 0) {
            *(int *)(dir + 0x94) = 0;
            *(int *)(dir + 0x98) = 0;
        }
    }
    return r;
}

static inline int resetOrMovieOrCutout(char *camera)
{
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

/* Picks the camera mode for this frame. */
static int func_000E4EC0(char *g, void *arg)
{
    char *cam = g + 0x1370;
    int mode;

    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 0)
        D_0017B730 = 0;
    func_000EC1B8(cam);
    if (isHeld(g) == 1)
        mode = 0;
    else if (isFixedPointLws(g + 0x3270) == 1)
        mode = 7;
    else if (isMainLws(g + 0x34E0) == 1)
        mode = 8;
    else if (CAM_motion_kind_is_look_around_motion_target(g + 0x15AC) == 1)
        mode = 3;
    else if (isStickMoved(cam) == 1)
        mode = 6;
    else if (isBossInterest(*(int *)(g + 0x1364), g) == 1)
        mode = 4;
    else if (isObjectInterest(g, arg) == 1)
        mode = 5;
    else if (isReset(g) == 1)
        mode = 2;
    else
        mode = 1;
    if (resetOrMovieOrCutout(g) == 1) {
        D_0017B730 = 0;
        *(float *)(cam + 0x1828) = 0.0f;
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
static int func_000E5268(void *mgr, char *a1, char *g, void *a3, void *t0)
{
    int done = 0;
    char *p;
    char *ps;
    int st;
    int i;
    int mode = *(int *)(g + 0x1360);

    if (mode == 7)
        p = g + 0x3270;
    else if (mode == 8)
        p = g + 0x34E0;
    else
        p = 0;
    ps = a1 + 0x1270;
    st = get_manage_obj_status_camera_place_status(ps);
    doit_camera_etc_condition(g + 0x10, g, t0, D_0017B720);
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
                done = func_000E54E0(mgr, a1, a3, i, st, g, t0);
            else if (s == 1)
                done = func_000E5738(mgr, a1, a3, i, st, g, t0);
            else if (s == 2)
                done = func_000E5A10(mgr, a1, a3, i, st, g, t0);
            if (done == 1)
                break;
        }
        if (done == 0) {
            int *sh = SCameraModeConditionParam_INSURANCE;
            if (sh != DldSysUndefSymbol) {
                reset_game_camera_param_update_data_manager(mgr, 1);
                set_update_data_game_camera_param_update_data_manager(mgr, 0, (void *)*sh, a3, a1, 1.0f);
            } else {
                __asm__ __volatile__("break 0");
            }
        }
    }
}

static inline void camCondInit(CamCond *c, int place, int sub, char *etc, int t2, void *target, void *lobj)
{
    char *cls = GetCharacterClass(target);
    int cnt = 0;

    c->place = place;
    c->sub = sub;
    c->layout = func_000EC3E8(lobj);
    if (cls != 0) {
        c->obj[0] = *(void **)(cls + 0x950);
        cnt = 1;
        func_000EC2D0(&c->type[0], &c->kind[0], *(void **)(cls + 0x950), etc);
        if (*(void **)(cls + 0x950) != target) {
            c->obj[1] = target;
            func_000EC2D0(&c->type[1], &c->kind[1], target, etc);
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
static int func_000E54E0(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2)
{
    CamCond c;
    int n;
    CamSeg *seg;
    int i;

    n = 0;
    seg = get_mode_condition_segment_camera_place_status(&n, 0, cam + 0x1270);
    camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam + 0x23C), 0);
    for (i = 0; i < n; i++) {
        if (camSegMatch(&seg[i], &c) == 1) {
            reset_game_camera_param_update_data_manager(mgr, 1);
            set_update_data_game_camera_param_update_data_manager(mgr, 0, &seg[i], data, cam, 1.0f);
            return 1;
        }
    }
    return 0;
}

/* Requests the first region condition segment that matches, else falls back to func_000E54E0. */
static int func_000E5738(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2)
{
    CamCond c;
    int n;
    int boss;
    void *lobj;
    CamSeg *seg;
    int i;

    n = 0;
    boss = is_parent_obj_boss_camera_region(get_hit_camera_region_camera_place_status(cam + 0x1270));
    lobj = get_manage_obj_camera_place_status(cam + 0x1270);
    seg = get_mode_condition_segment_camera_place_status(&n, 1, cam + 0x1270);
    camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam + 0x23C), lobj);
    for (i = 0; i < n; i++) {
        if (boss != 0 && seg[i].f18 != 0x1F0000 && seg[i].f18 != 0x1F8000)
            continue;
        if (camSegMatch(&seg[i], &c) == 1) {
            reset_game_camera_param_update_data_manager(mgr, 1);
            set_update_data_game_camera_param_update_data_manager(mgr, 0, &seg[i], data, cam, 1.0f);
            return 1;
        }
    }
    return func_000E54E0(mgr, cam, data, place, sub, etc, t2);
}

/* Requests the last matching object condition segment, else falls back to func_000E54E0. */
static int func_000E5A10(void *mgr, char *cam, void *data, int place, int sub, char *etc, int t2)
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
    char *ps = cam + 0x1270;

    lobj = get_manage_obj_camera_place_status(ps);
    ret = 0;
    if (lobj != 0) {
        n = 0;
        seg = get_mode_condition_segment_camera_place_status(&n, 2, ps);
        camCondInit(&c, place, sub, etc, t2, CAM_get_target_obj(cam + 0x23C), lobj);
        m = *(int *)(ps + 0x1C);
        reset_game_camera_param_update_data_manager(mgr, m);
        for (k = 0; k < m; k++) {
            CamPlaceEnt *e = &((CamPlaceEnt *)(ps + 0x20))[k];
            long mask = e->mask & 0x1F8000;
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
    return func_000E54E0(mgr, cam, data, place, sub, etc, t2);
}

/* On a mode change, runs the old mode's exit and the new mode's start. */
static void func_000E5D58(char *p, int mgr)
{
    char *cam = get_game_camera(mgr);
    char *s = p + 0x1370;

    if (*(int *)(cam + 0x1360) != *(int *)(cam + 0x1364)) {
    switch (*(int *)(p + 0x1364)) {
    case 0: func_000EC420(s, p, mgr); break;
    case 1: func_000EC428(s, p + 0x2C44, mgr); break;
    case 2: func_000EC470(s, p + 0x2D20, mgr); break;
    case 3: func_000EC480(s, p + 0x2DE0, mgr); break;
    case 4: func_000EC488(s, p + 0x2ED0, mgr); break;
    case 5: func_000EC490(s, p + 0x2FF0, mgr); break;
    case 6: func_000EC538(s, p + 0x3120, mgr); break;
    case 7: func_000EC540(s, p + 0x3270, mgr); break;
    case 8: func_000EC5E8(s, p + 0x34E0, mgr); break;
    }
    CAM_reset_mode_ratio_follow_rot(s + 0x14A0, *(int *)(p + 0x1364), p);
    *(int *)(s + 0x228) = 0;
    *(float *)(s + 0x22C) = *(float *)(s + 0x234);
    *(float *)(s + 0x230) = *(float *)(s + 0x238);
    __asm__ __volatile__("" ::: "memory");
    switch (*(int *)(p + 0x1360)) {
    case 0: func_000EC690(s, p, mgr); return;
    case 1: func_000EC740(s, p + 0x2C44, mgr); return;
    case 2: func_000EC7B0(s, p + 0x2D20, mgr); return;
    case 3: func_000EC828(s, p + 0x2DE0, mgr); return;
    case 4: func_000EC8C8(s, p + 0x2ED0, mgr); return;
    case 5: func_000EC9E0(s, p + 0x2FF0, mgr); return;
    case 6: func_000E8F08(s, p + 0x3120, mgr); return;
    case 7: func_000ECAE8(s, p + 0x3270, mgr); return;
    case 8: func_000ECB30(s, p + 0x34E0, mgr); return;
    }
    } else {
        *(float *)(s + 0x228) += D_0017B720;
    }
}

/* Runs the current mode's per-frame step. */
static void func_000E6070(char *g, void *arg)
{
    char *cam = g + 0x1370;

    switch (*(unsigned int *)(g + 0x1360)) {
    case 0:
        func_000E6EC0(cam, (int *)(g + 0x2C40), arg);
        return;
    case 1:
        func_000E70B8(cam, g + 0x2C44, arg);
        return;
    case 2:
        func_000E82A8(cam, g + 0x2D20, arg);
        return;
    case 3:
        func_000E85E0(cam, g + 0x2DE0, arg);
        return;
    case 4:
        func_000E88E0(cam, g + 0x2ED0, arg);
        return;
    case 5:
        func_000E8BF8(cam, g + 0x2FF0, arg);
        return;
    case 6:
        func_000E9060(cam, g + 0x3120, arg);
        return;
    case 7:
        func_000EA788(cam, g + 0x3270, arg);
        return;
    case 8:
        func_000EAAC0(cam, g + 0x34E0, arg);
        break;
    }
}

#define F(o) (*(float *)(p + (o)))

#define I(o) (*(int *)(p + (o)))

#define V(o) (*(u_long128 *)(p + (o)))

static inline void initSp(Sp *s)
{
    s->a = ZeroPoint;
    s->b = ZeroPoint;
    s->c = (*(u_long128 *)&ZUnitVector);
    s->x = s->y = 0.0f;
    s->z = 4.5f;
}

/* Constructs the shared camera work. */
static void func_000E6140(char *p, void *a1)
{
    float zero = 0.0f;
    float one = 1.0f;
    float eps = 0.0001f;
    I(0) = 0;
    I(4) = I(8) = 1;
    F(0x10) = zero;
    F(0xC) = zero;
    constructor_game_camera_mode_local_parameter(p + 0x14);
    initSp((Sp *)(p + 0x60));
    initSp((Sp *)(p + 0xA0));
    initSp((Sp *)(p + 0xE0));
    initSp((Sp *)(p + 0x120));
    initSp((Sp *)(p + 0x160));
    F(0x1A0) = one;
    constructor_double_spring_interp_cntrl(p + 0x1A4, eps);
    F(0x1C4) = zero;
    constructor_camera_view_angle_cntrl(p + 0x1C8);
    constructor_double_spring_interp_cntrl(p + 0x208, eps);
    ((float (*)(void *, float))reset_double_spring_interp_cntrl)(p + 0x208, one);
    F(0x228) = zero;
    F(0x22C) = F(0x230) = zero;
    F(0x234) = F(0x238) = zero;
    CAM_constructor_target(p + 0x23C, a1);
    CAM_constructor_target_visibility(p + 0x520);
    constructor_camera_target_lost_angle(p + 0x660);
    constructor_camera_target_approach(p + 0x6A0);
    constructor_camera_default_angle(p + 0x730);
    V(0xF20) = (*(u_long128 *)&ZUnitVector);
    F(0xF30) = F(0xF34) = zero;
    I(0xF38) = I(0xF3C) = 0;
    CAM_constructor_look_at_spring(p + 0xF40);
    CAM_constructor_base_look_at(p + 0xFC0);
    V(0x1010) = ZeroPoint;
    F(0x1020) = one;
    CAM_reset_target_offset(p + 0x1030);
    constructor_camera_dist_to_look_at(p + 0x11F0);
    init_camera_place_status(p + 0x1270);
    GAMEUTIL_constructor_col_plane_info(p + 0x1440);
    CAM_constructor_follow_rot(p + 0x14A0);
    CAM_reset_view_cut_avoid_cntrl(p + 0x16B0, 1);
    CAM_reset_obstacle_avoid_cntrl(p + 0x174C);
    constructor_camera_final_update(p + 0x1760);
    constructor_camera_collision_data(p + 0x17B0);
    func_000ECB78(p + 0x1800, a1);
    func_000ECB78(p + 0x1814, a1);
    F(0x1828) = zero;
    I(0x182C) = 0;
    func_000ECBA0(p);
    V(0x1880) = ZeroVector;
    V(0x1890) = ZeroPoint;
    V(0x18A0) = ZeroVector;
    V(0x18B0) = ZeroPoint;
    I(0x18C0) = 0;
    F(0x18C4) = zero;
    I(0x18C8) = 0;
}

/* Runs the shared controls (target lost, approach, look at, distance, obstacle and view cut avoidance). */
static void func_000E6408(char *cam, char *ctx, void *coll)
{
    char *vc = cam + 0x16B0;
    char *p;
    int m;

    func_000ECBD8(cam, ctx, coll);
    doit_camera_target_lost_angle(cam + 0x660, cam, ctx, coll, D_0017B720);
    doit_camera_target_approach(cam + 0x6A0, cam, ctx, coll, D_0017B720);
    CAM_doit_base_look_at(cam + 0xFC0, cam, ctx, coll, D_0017B720);
    doit_camera_dist_to_look_at(cam + 0x11F0, cam, ctx, coll, D_0017B720);
    CAM_doit_look_at_spring(cam + 0xF40, cam, ctx, coll, D_0017B720);
    CAM_doit_obstacle_avoid_cntrl(cam + 0x174C, cam, ctx, coll, D_0017B720);
    doit_camera_default_angle(cam + 0x730, cam, ctx, coll, D_0017B720);
    GAMEUTIL_get_direction_by_yaw_pitch(cam + 0xF20, *(float *)(cam + 0x770), *(float *)(cam + 0x774));
    *(float *)(cam + 0xF30) = *(float *)(cam + 0x770);
    *(float *)(cam + 0xF34) = *(float *)(cam + 0x774);
    *(int *)(cam + 0xF3C) = 0;
    *(int *)(cam + 0xF38) = 0;
    func_000ECC00(cam, ctx, coll);
    func_000E65E8(cam, ctx, coll);
    func_000E69E8(cam);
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

#define FP(p, o) (*(float *)((char *)(p) + (o)))

#define IP(p, o) (((UQ *)((char *)(p) + (o)))->i)

#define Q(p, o) (*(s128 *)((char *)(p) + (o)))

static inline float dotVector(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void subVector(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void addVector(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float distVector(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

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
static void func_000E65E8(char *a, char *b, int arg)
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

    cd = a + 0xA0;
    base = a + 0xFC0;
    flag = 0;
    tgt[0] = Q(base, 0x10);
    if (isNoFollow(b) == 1) {
        if (IP(b, 0x1360) == 8)
            tgt[0] = Q(b, 0x3720);
        Q(a, 0x1010) = tgt[0];
    } else {
        az[0] = Q(cd, 0x20);
        CAM_get_camera_space_axisXY(ax, ay, az, FP(a, 0x1C0));
        p = a + 0xF40;
        e[0] = dotVector(base + 0x20, ax);
        e[1] = dotVector(base + 0x20, ay);
        e[2] = dotVector(base + 0x20, az);
        subVector(diff, tgt, (a + 0x1010));
        d[0] = dotVector(diff, ax);
        d[1] = dotVector(diff, ay);
        d[2] = dotVector(diff, az);
        offs[0] = GAMEUTIL_get_spring_damp_offset(FP(p, 0x70), d[0], FP(p, 0x30), 0.0f, 0.0f, e[0], -1.0f, 0.001f,
            D_0017B720);
        offs[1] = GAMEUTIL_get_spring_damp_offset(FP(p, 0x74), d[1], FP(p, 0x34), 0.0f, 0.0f, e[1], -1.0f, 0.001f,
            D_0017B720);
        offs[2] = GAMEUTIL_get_spring_damp_offset(FP(p, 0x78), d[2], FP(p, 0x38), 0.0f, 0.0f, e[2], -1.0f, 0.001f,
            D_0017B720);
        if (is_leave_camera_dist_to_look_at(a) == 1)
            FP(cd, 0x38) += offs[2];
        GAMEUTIL_get_offset_position_by_option_space((a + 0x1010), (a + 0x1010), offs, 1, ax, ay, az);
    }
    FP(a, 0x1020) = distVector((a + 0x1010), cd);
    CAM_doit_target_offset(a + 0x1030, a, b, arg, D_0017B720);
    addVector(sum, (a + 0x1010), a + 0x10B0);
    q = cd + 0x10;
    if (GAMEUTIL_is_diff_nearly_equal_zero3D(q, sum, 0.001f) == 0) {
        flag = 1;
        Q(q, 0) = sum[0];
    }
    if (CAM_doit_follow_rot(a + 0x14A0, a, b, D_0017B720) == 1)
        flag = 1;
    if (flag == 1)
        CAM_get_camera_position_by_look_at(cd, cd + 0x20, q, FP(cd, 0x38));
}

/* Turns the camera by the right stick, scaled by the distance ratio. */
static void func_000E69E8(char *o)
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

static inline void vecNormalize(void *d, void *s)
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
                         : : "r"(d), "r"(s) : "memory");
}

static inline float vecDot(void *a, void *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatDir(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

/* Roll angle that follows the target's orientation, scaled by the mode parameter. */
static float func_000E6B00(char **cam)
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
            quatDir(&dir, &q);
            create_original_view_matrix(m, (char *)cam + 0xE0, (char *)cam + 0x100, &YUnitVector);
            iosApplyRotMatrix(&v, m, &dir);
            if (v.f[2] < 0.999f) {
                v.f[2] = 0.0f;
                vecNormalize(&v, &v);
                ang = iosGetACosfExact(vecDot(&v, &YUnitVector));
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

static inline float distXZ(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         ".word 0x4A2703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Stores this frame's camera data and how far yaw and pitch turned. */
static void func_000E6CA0(char *self, char *cam, int arg)
{
    Blk *next = (Blk *)(self + 0xE0);
    Blk *prev = (Blk *)(self + 0x160);
    Blk *base = (Blk *)(self + 0xA0);
    Blk *cur = (Blk *)(self + 0x60);
    float f;

    if (resetOrMovieOrCutout(cam) == 0 && *(int *)(self + 0x1838) != 1 && D_0017B720 != 0.0f) {
        *(float *)(self + 0x234) = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(cur->yaw, next->yaw) / D_0017B720;
        f = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(cur->pitch, next->pitch) / D_0017B720;
    } else {
        f = 0.0f;
        *(float *)(self + 0x234) = f;
    }
    *(float *)(self + 0x238) = f;
    func_000ECCF8(self, cam, arg);
    copyBlk(prev, cur);
    copyBlk(cur, next);
    copyBlk(base, cur);
    *(float *)(self + 0x1A0) = distXZ(&cur->q1, &cur->q0);
    ((void (*)(void *, void *))drop_camera_cutout_flag_game_camera_param_manager)(cam + 0x50, &cur->q1);
    *(int *)(self + 4) = *(int *)(*(char **)self + 8);
    *(int *)(self + 8) = *(int *)(*(char **)self + 0xC);
}

#define IS(o) (*(int *)(s + (o)))

static inline void vecSub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(float *v)
{
    float f;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(f) : "r"(v) : "$2");
    return f;
}

static inline void vecScale(void *dst, void *src, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(k) : "memory");
}

/* Camera mode start: resets the collision data and the warp control, places the camera and
   look-at point safely, derives the view direction (0x100), distance (0x118) and yaw/pitch
   (0x110, 0x114), runs the first visibility and target offset update and the warp control,
   and counts the pending start down. */
static void func_000E6EC0(char *s, int *pending, void *arg)
{
    char *cam = s + 0xE0;
    char *look = s + 0xF0;
    char *col = s + 0x17B0;
    char *warp = s + 0x1840;
    float *dir;
    void *game;

    constructor_camera_collision_data(col);
    IS(0x1830) = 0;
    IS(0x1834) = 0;
    IS(0x1838) = 0;
    CAM_init_camera_warp_cntrl(warp, 0, 0, 0);
    dir = (float *)(s + 0x100);
    CAM_get_safety_cam_and_look_at_posi(cam, look, s + 0xA0, s + 0xB0, s, arg, 0);
    vecSub(dir, (float *)look, (float *)cam);
    *(float *)(cam + 0x38) = vecLength(dir);
    vecScale(dir, dir, 1.0f / *(float *)(cam + 0x38));
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(s + 0x110), (float *)(s + 0x114), dir);
    game = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(s + 0x520, cam, s, cam, look, arg,
                                                           *(float *)(cam + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    IS(0x1830) = *(int *)col;
    if (*(int *)col == 1 && IS(0x17BC) != 1 && IS(0x17B8) == 0)
        IS(0x1834) = 0;
    else
        IS(0x1834) = 1;
    IS(0x1838) = IS(0x17BC);
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
    (*pending)--;
}

#define FS(o) (*(float *)(s + (o)))

static inline void setCollisionResult(char *s)
{
    IS(0x1830) = IS(0x17B0);
    if (IS(0x17B0) == 1 && IS(0x17BC) != 1 && IS(0x17B8) == 0)
        IS(0x1834) = 0;
    else
        IS(0x1834) = 1;
    IS(0x1838) = IS(0x17BC);
}

static inline void updateNewBase(char *s, char *out, void *arg)
{
    char *game = get_game_camera(arg);

    CAM_doit_subjective_target_visibility_and_update_cam_data(s + 0x520, out, s, out, s + 0xF0, arg,
                                                              *(float *)(out + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    setCollisionResult(s);
}

static inline void placeCamera(char *s, char *g, void *arg, char *out, void *cam, void *look)
{
    CAM_get_safety_cam_and_look_at_posi(out, s + 0xF0, cam, look, s, arg, 0);
    vu0_sub3(s + 0x100, s + 0xF0, out);
    *(float *)(out + 0x38) = vu0_length3(s + 0x100);
    vu0_scale3(s + 0x100, s + 0x100, 1.0f / *(float *)(out + 0x38));
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(s + 0x110), (float *)(s + 0x114), s + 0x100);
    updateNewBase(s, out, arg);
    CAM_init_aim_angle_rot(g + 4, 0);
    CAM_init_aim_angle_rot(g + 0x48, 1);
    CAM_init_aim_angle_rot(g + 0x8C, 1);
    *(int *)(g + 0xD0) = 0;
    CAM_init_camera_warp_cntrl(s + 0x1840, 2, 3, 1);
    reset_pitch_rot_cntrl_camera_target_approach(s + 0x6A0);
}

static inline void getRegion(void *region, float *radius, void *from, void *to, float r)
{
    GetCollisionDBRegion(region, radius, from, to, r);
}

/* Moves the camera for one frame: places it at once on a cutout or a warp, otherwise runs the collision check
   against the wanted position and lets the warp control turn it. */
static void func_000E70B8(char *s, char *g, void *arg)
{
    Vec4 dir;
    Vec4 posi;
    Vec4 region;
    Vec4 newDir;
    float radius;
    char *cam = s + 0xA0;
    char *out = s + 0xE0;
    float *prm;
    void *warp;
    int w;

    if (act_camera_cutout_game_camera_param_manager(get_game_camera(arg) + 0x50, get_game_camera(arg)) == 1) {
        placeCamera(s, g, arg, out, cam, s + 0xB0);
        return;
    }
    prm = *(float **)g;
    warp = s + 0x1840;
    w = CAM_act_warp_camera_warp_cntrl(warp, s, arg, prm[5], prm[6]);
    func_000E7758(s, g, arg);
    if (w == 1 && *(int *)&prm[4] != 0) {
        float yaw = FS(0xF30);
        float pitch = FS(0xF34);

        if (*(int *)&prm[4] == 2)
            yaw = *(float *)(cam + 0x30);
        GAMEUTIL_get_direction_by_yaw_pitch(&dir, yaw, pitch);
        ((void (*)(void *, void *, float, void *))CAM_get_camera_position_by_look_at)(&posi, &dir,
            *(float *)(cam + 0x38), s + 0xB0);
        placeCamera(s, g, arg, out, &posi, s + 0xB0);
        return;
    }
    {
        char *pos = s + 0x60;
        char *db = s + 0x1800;
        char *col = s + 0x17B0;
        char *to;

        {
            register float a asm("$f12") = 0.83333337f;
            register float b asm("$f13") = 0.099999998f;
            register float c asm("$f14") = 0.39999998f;

            getRegion(&region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
        }
        {
            void *grp = get_camera_move_collision_group(arg);
            void *rid = CAM_get_target_riding_obj(s + 0x23C);
            register float a asm("$f12") = 0.83333337f;
            register float b asm("$f13") = 0.099999998f;
            register float c asm("$f14") = 0.39999998f;

            create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
        }
        get_camera_collision_data(col, s, pos, cam, db, &region, s + 0xB0,
                                  *(void **)(GetLayoutClass(get_cur_camera_target(arg)) + 0x134), 0, w, arg, radius,
                                  *(float *)(cam + 0x38), D_0017B720);
        ((Vec4 *)out)[0].q = ((Vec4 *)cam)[0].q;
        ((Vec4 *)out)[1].q = ((Vec4 *)cam)[1].q;
        ((Vec4 *)out)[2].q = ((Vec4 *)cam)[2].q;
        ((Vec4 *)out)[3].f[0] = ((Vec4 *)cam)[3].f[0];
        ((Vec4 *)out)[3].f[1] = ((Vec4 *)cam)[3].f[1];
        ((Vec4 *)out)[3].f[2] = ((Vec4 *)cam)[3].f[2];
        to = s + 0xE0;
        if (*(int *)col == 1) {
            char *dirp;

            *(s128 *)out = *(s128 *)(col + 0x10);
            vu0_sub3(&newDir, s + 0xF0, to);
            *(float *)(out + 0x38) = vu0_length3(&newDir);
            vu0_scale3(&newDir, &newDir, 1.0f / *(float *)(out + 0x38));
            dirp = s + 0x100;
            if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, &newDir, 0.0001f)) {
                *(s128 *)(out + 0x20) = newDir.q;
                GAMEUTIL_get_yaw_pitch_by_direction((float *)(s + 0x110), (float *)(s + 0x114), dirp);
            }
        }
        updateNewBase(s, out, arg);
        CAM_doit_camera_warp_cntrl(warp, s, FS(0xF30), FS(0xF34),
                                   prm[7] * get_mode_common_data_filter_base_dist_to_look_at(s), D_0017B720);
    }
}

#define I2(p, o) (*(int *)((char *)(p) + (o)))

#define DEG 0.017453294f

/* Default angle control: steps yaw and pitch toward the mode's targets and rebuilds the camera position. */
static void func_000E7758(char *c, char *p, char *mgr)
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
    look = c + 0xA0;
    prm = *(char **)p;
    yawA = FP(c, 0xF30);
    pitchA = FP(c, 0xF34);
    yaw = FP(look, 0x30);
    pitch = FP(look, 0x34);
    if (CAM_is_visible_now_target_visibility(c + 0x520) == 0 ||
        is_safety_camera_default_angle(c + 0x730) == 1 ||
        is_must_reach_normal_default_angle(c, get_game_camera(mgr)) == 0 ||
        I2(*(char **)c, 4) == 2)
        force = 1;
    flag = 0;
    func_000ECDB0(keys, vals, 4, yaw);
    if (force == 1) {
        if (I2(prm, 0x20) == 0) {
            v = I2(prm, 0x24);
            if (v == 1 || (v == 2 && CAM_motion_kind_is_accept_auto_rot_motion_target(c + 0x23C) == 1))
                flag = 1;
        } else if (I2(prm, 0x20) == 1) {
            flag = CAM_motion_kind_act_auto_yaw_rot_target(c + 0x23C) == force;
        }
    }
    if (flag == 1 && I2(get_game_camera(mgr), 0x50) != 0 && 0.0f < FP(prm, 0x28))
        CAM_interp_reset_aim_rot_common(p + 4);
    CAM_set_interp_param_extend_aim_rot_common(p + 4, FP(prm, 0x28), FP(prm, 0x2C), 0.29999998211860657f);
    vals[0] = CAM_doit_aim_angle_rot(p + 4, flag, yaw, yawA, FP(prm, 0x30) * DEG, FP(prm, 0x34) * DEG,
                                     FP(prm, 0x38), FP(prm, 0x3C), FP(prm, 0x40), FP(prm, 0x44), D_0017B720);
    vals[1] = CAM_get_update_yaw_by_view_cut_avoid_cntrl(c + 0x16B0, c, p, yaw, yawA, D_0017B720);
    flag = 0;
    keys[0] = GAMEUTIL_get_difference_yaw_and_yaw(yaw, vals[0]);
    keys[1] = GAMEUTIL_get_difference_yaw_and_yaw(yaw, vals[1]);
    r1 = func_000ECE28((float *)(look + 0x30), 4, keys, vals, yaw);
    func_000ECDB0(keys, vals, 4, pitch);
    if (force == 1) {
        v = I2(prm, 0x48);
        if (v == 1 || (v == 2 && CAM_motion_kind_is_accept_auto_rot_motion_target(c + 0x23C) == 1))
            flag = 1;
    }
    if (flag == 1 && I2(get_game_camera(mgr), 0x50) != 0 && 0.0f < FP(prm, 0x4C))
        CAM_interp_reset_aim_rot_common(p + 0x48);
    CAM_set_interp_param_extend_aim_rot_common(p + 0x48, FP(prm, 0x4C), FP(prm, 0x50), 0.29999998211860657f);
    vals[0] = CAM_doit_aim_angle_rot(p + 0x48, flag, pitch, pitchA, FP(prm, 0x54) * DEG, FP(prm, 0x58) * DEG,
                                     FP(prm, 0x5C), FP(prm, 0x60), FP(prm, 0x64), FP(prm, 0x68), D_0017B720);
    vals[1] = ((float (*)(char *, char *, char *, float, float,
        float))CAM_get_update_pitch_by_view_cut_avoid_cntrl)(c + 0x16B0, c, p, pitch, pitchA, D_0017B720);
    I2(p, 0xD0) = CAM_act_avoid_rot_obstacle_avoid_cntrl(c, p);
    CAM_set_interp_param_aim_rot_common(p + 0x8C, 0.0f, 0.79999995231628418f);
    vals[2] = CAM_doit_aim_angle_rot(p + 0x8C, I2(p, 0xD0), pitch, pitchA, FP(prm, 0xB4) * DEG, FP(prm, 0xB8) * DEG,
                                     FP(prm, 0xBC), FP(prm, 0xC0), FP(prm, 0xC4), FP(prm, 0xC8), D_0017B720);
    vals[3] = act_pitch_rot_camera_target_approach(c + 0x6A0, pitch, pitchA, D_0017B720);
    keys[0] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[0]);
    keys[1] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[1]);
    keys[2] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[2]);
    keys[3] = GAMEUTIL_get_difference_pitch_and_pitch(pitch, vals[3]);
    r2 = func_000ECE28((float *)(look + 0x34), 4, keys, vals, pitch);
    if (r1 == 1 || r2 == 1) {
        GAMEUTIL_get_direction_by_yaw_pitch(c + 0xC0, FP(look, 0x30), FP(look, 0x34));
        CAM_get_camera_position_by_look_at(look, c + 0xC0, c + 0xB0, FP(look, 0x38));
        I2(c, 0xF38) = r1;
        I2(c, 0xF3C) = r2;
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
static void func_000E7C38(char *s, char *g, char *prm, void *arg)
{
    Vec4 region;
    Vec4 newDir;
    float radius;
    const int n = 2;
    char *cam = s + 0xA0;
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
    vis = s + 0x520;
    warp = s + 0x1840;
    avoid = 0;
    CAM_set_invisible_warp_apply_range_camera_warp_cntrl(warp, *(float *)(prm + 0x28), *(float *)(prm + 0x54));
    w = ((int (*)(void *, float, float, void *, void *))CAM_act_warp_camera_warp_cntrl)(warp,
        *(float *)(prm + 0x7C), *(float *)(prm + 0x80), s, arg);
    if (CAM_is_visible_now_target_visibility(vis) == 0 && ({
            safe = is_safety_camera_default_angle(s + 0x730);
            one = 1;
            __asm__("" : "+r"(one));
            safe == one;
        })) {
        avoid = one;
        *(float *)(prm + 0x10) = FS(0xF30);
        *(float *)(prm + 0x14) = FS(0xF34);
    } else {
        if (CAM_is_return_cam_posi_target_visibility(vis) == 1 && *(int *)(vis + 0xB0) == 2) {
            CAM_init_aim_angle_rot(g, 0);
            CAM_init_aim_angle_rot(g + 0x44, 1);
        }
        CAM_reset_view_cut_avoid_cntrl(s + 0x16B0, 0);
    }
    func_000ECED0(yaw, pitch, g, prm, s);
    if (avoid == 1) {
        char *game = get_game_camera(arg);
        char *cut = s + 0x16B0;
        char *view = game + 0x2C44;

        yaw[1] = ((float (*)(float, float, float, void *, void *,
            void *))CAM_get_update_yaw_by_view_cut_avoid_cntrl)(yaw0, *(float *)(prm + 0x10), D_0017B720, cut, s,
            view);
        pitch[1] = CAM_get_update_pitch_by_view_cut_avoid_cntrl(cut, pitch0, *(float *)(prm + 0x14), D_0017B720, s,
            view);
    }
    *(int *)(prm + 0x84) = selectYaw((float *)(cam + 0x30), yaw, yawDiff, yaw0, 2);
    *(int *)(prm + 0x88) = selectPitch((float *)(cam + 0x34), pitch, pitchDiff, pitch0, 2);
    if (*(int *)(prm + 0x84) == 1 || *(int *)(prm + 0x88) == 1) {
        GAMEUTIL_get_direction_by_yaw_pitch(cam + 0x20, *(float *)(cam + 0x30), *(float *)(cam + 0x34));
        ((void (*)(void *, void *, float, void *))CAM_get_camera_position_by_look_at)(cam, cam + 0x20,
            *(float *)(cam + 0x38), cam + 0x10);
    }
    pos = s + 0x60;
    db = s + 0x1800;
    col = s + 0x17B0;
    out = s + 0xE0;
    {
        register float a asm("$f12") = 0.83333337f;
        register float b asm("$f13") = 0.099999998f;
        register float c asm("$f14") = 0.39999998f;

        GetCollisionDBRegion(&region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
    }
    {
        void *grp = get_camera_move_collision_group(arg);
        void *rid = CAM_get_target_riding_obj(s + 0x23C);
        register float a asm("$f12") = 0.83333337f;
        register float b asm("$f13") = 0.099999998f;
        register float c asm("$f14") = 0.39999998f;

        create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
    }
    get_camera_collision_data(col, s, pos, cam, db, &region, s + 0xB0,
                              *(void **)(GetLayoutClass(get_cur_camera_target(arg)) + 0x134), 1, w, arg, radius,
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
        vu0_sub3(&newDir, s + 0xF0, out);
        *(float *)(out + 0x38) = vu0_length3(&newDir);
        vu0_scale3(&newDir, &newDir, 1.0f / *(float *)(out + 0x38));
        dirp = s + 0x100;
        if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, &newDir, 0.0001f)) {
            *(s128 *)(out + 0x20) = newDir.q;
            GAMEUTIL_get_yaw_pitch_by_direction((float *)(s + 0x110), (float *)(s + 0x114), dirp);
        }
    }
    updateNewBase(s, out, arg);
    CAM_doit_camera_warp_cntrl(warp, s, *(float *)(prm + 0x10), *(float *)(prm + 0x14), -1.0f, D_0017B720);
    func_000ED058(g, s, prm);
    IS(0x18C0) = *(int *)(g + 0x88);
    FS(0x18C4) = *(float *)(g + 0x8C);
    if (avoid == 1) {
        IS(0xF38) = *(int *)(prm + 0x84);
        IS(0xF3C) = *(int *)(prm + 0x88);
    }
}

#define DEG2 0.0174532924f

#define FB(b, o) (*(float *)((char *)(b) + (o)))

#define IB(b, o) (*(int *)((char *)(b) + (o)))

/* Camera mode tick: steps the requested yaw/pitch by the mode speeds, starts the mode with a parameter block
   (flags from the 0x98 axis mode), keeps its result pair at 0xF38, and in state 2 ends the mode once the target
   is lost or the camera has reached the requested yaw/pitch. */
static void func_000E82A8(char *cam, char *g, void *arg)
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
    register int one asm("$21");
    int two;
    int one2;
    float *dirp;

    one = 1;
    src = *(float **)g;
    if (IB(g, 0x94) == one) {
        py = (float *)(g + 0xB0);
        pp = (float *)(g + 0xB4);
        dirp = (float *)(g + 0xA0);
        yawSpd = src[16];
        pmin = src[28];
        pmax = src[29];
        pitchSpd = src[30];
        if (GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam + 0xF20) == one) {
            *py = GAMEUTIL_increase_yaw(0, *py, yawSpd * DEG2);
            *pp = GAMEUTIL_increase_pitch_limit_clip(0, 0, *pp, pitchSpd * DEG2, pmin * DEG2, pmax * DEG2);
            GAMEUTIL_get_direction_by_yaw_pitch(dirp, *py, *pp);
        }
    }
    one2 = 1;
    two = 2;
    mode = IB(g, 0x98);
    done = mode != one2;
    p.on0.i = mode != two;
    p.dir.q = *(s128 *)(g + 0xA0);
    p.yaw.f = FB(g, 0xB0);
    p.pitch.f = FB(g, 0xB4);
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
    func_000E7C38(cam, g + 4, &p, arg);
    __asm__ volatile("");
    IB(cam, 0xF38) = p.g.i;
    IB(cam, 0xF3C) = p.h.i;
    if (IB(g, 0x94) == two) {
        done = 0;
        c = cam + 0xE0;
        if (IB(cam, 0x1838) == one2) {
            done = 1;
        } else {
            vis = cam + 0x520;
            if (CAM_is_visible_now_target_visibility(vis) == 0) {
                done = 1;
            } else if (CAM_is_return_cam_posi_target_visibility(vis) == one2) {
                done = 1;
            } else {
                switch (IB(g, 0x98)) {
                case 1:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(FB(c, 0x30), FB(g, 0xB0)) <= DEG2)
                        done = 1;
                    break;
                case 2:
                    if (GAMEUTIL_get_difference_pitch_and_pitch(FB(c, 0x34), FB(g, 0xB4)) <= DEG2)
                        done = 1;
                    break;
                case 3:
                    if (GAMEUTIL_get_difference_yaw_and_yaw(FB(c, 0x30), FB(g, 0xB0)) <= DEG2
                        && GAMEUTIL_get_difference_pitch_and_pitch(FB(c, 0x34), FB(g, 0xB4)) <= DEG2)
                        done = 1;
                    break;
                default:
                    done = 1;
                    break;
                }
            }
        }
        if (done == 1)
            IB(g, 0x94) = 0;
    }
}

/* The block's yaw, pitch and flag fields are unions and the table pointer is read as an int, so
   the stores and the table load keep the Original's order. */
/* Camera mode setup: refreshes the mode work, then fills a parameter block from the current yaw
   and pitch (0xD0, 0xD4) and the mode's table (angles converted from degrees) and starts it. */
static void func_000E85E0(char *cam, char *g, void *arg)
{
    CamModeParam p;
    FVEC dir;
    float yaw;
    float pitch;
    float *src;
    int i;

    func_000E8778(g, cam);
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
    func_000E7C38(cam, g + 4, &p, arg);
}

/* Player look-around setup: takes yaw and pitch from the look direction, scaled by the mode's speeds. */
static void func_000E8778(char *cam, char *arg)
{
    char *p = *(char **)cam;
    float dir[4];
    float yaw;
    float pitch;
    float yawSpd = FB(p, 0x4C) * 0.017453293f;
    float pitchSpd = FB(p, 0x84) * 0.017453293f;
    int r;

    if (yawSpd < 0.0f)
        yawSpd = 0.0f;
    if (pitchSpd < 0.0f)
        pitchSpd = 0.0f;
    r = GAMEUTIL_get_player_look_around_direction(dir, CAM_get_target_obj(arg + 0x23C));
    if (r == 1 && GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir) == r)
        FB(cam, 0xE0) = GAMEUTIL_increase_yaw(0, yaw, FB(arg, 0xC) * yawSpd);
    else
        FB(cam, 0xE0) = FB(cam, 0xD0);
    FB(cam, 0xE4) = ((float (*)(int, int, float, float, float, float))GAMEUTIL_increase_pitch)(0, 0, 0.0f, FB(arg,
        0x10) * pitchSpd, FB(p, 0x7C) * 0.017453293f, FB(p, 0x80) * 0.017453293f);
    set_param_double_spring_interp_common(cam + 0xA0, FB(p, 0x10), FB(p, 0x18) * 0.017453293f, FB(p, 0x14), -1.0f);
    doit_double_spring_interp_cntrl3D(cam + 0xA0, cam + 0xE0, 0, D_0017B720);
}

/* Boss camera mode setup: same as func_000E8BF8, with the mode work updated from the boss
   interest position. The flag fields are unions so their stores keep their place among the
   float copies, as in the Original. */
static void func_000E88E0(char *cam, char *g, void *arg)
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
        func_000ED110(w, L.v, t, L.tmp);
    }
    func_000ED1F8(w, L.v, cam);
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
    if (ok == 0 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam + 0xF20) == 1) {
        {
            register float y asm("$f12") = *py;
            register float z asm("$f13") = 0.0f;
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
    func_000E7C38(cam, g + 0x90, &L.p, arg);
}

/* Camera mode setup: updates the mode work, turns the requested direction (0x80) into yaw and
   pitch, steps them by the mode's speeds (falling back to the camera's current direction at
   0xF20), and starts the mode with a parameter block filled from the mode table. The flag
   fields are unions so their stores keep their place among the float copies, as in the
   Original. */
static void func_000E8BF8(char *cam, char *g, void *arg)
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
        void *t = ((void * (*)(void *))func_000ED2E8)(L.tmp);
        L.v[0] = src[4];
        L.v[1] = src[5];
        L.v[2] = src[6];
        L.v[3] = src[7];
        func_000ED110(w, L.v, t, L.tmp);
    }
    func_000ED1F8(w, L.v, cam);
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
    if (ok == 0 && GAMEUTIL_get_yaw_pitch_by_direction(py, pp, cam + 0xF20) == 1) {
        {
            register float y asm("$f12") = *py;
            register float z asm("$f13") = 0.0f;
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
    func_000E7C38(cam, g + 0x90, &L.p, arg);
}

/* Starts the yaw/pitch controller mode from the parameter table. */
static void func_000E8F08(char *cam, char *work, int mode)
{
    char *p = *(char **)work;
    char *ctrl = work + 4;
    float yaw = FB(cam, 0xD0);
    float pitch = FB(cam, 0xD4);

    set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(ctrl, FB(p, 0x10), FB(p, 0x10), FB(p, 0x14), FB(p,
        0x14));
    set_offset_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, FB(p, 0x18), FB(p, 0x1C), FB(p, 0x20), FB(p, 0x24),
        FB(p, 0x28), FB(p, 0x2C), FB(p, 0x30), FB(p, 0x34));
    set_offset_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 0.0f, FB(p, 0x38), FB(p, 0x3C), FB(p, 0x40), FB(p, 0x44),
        FB(p, 0x48), FB(p, 0x4C), FB(p, 0x50), FB(p, 0x54));
    set_base_yaw_parameter_nico_yaw_pitch_cntrl(ctrl, 1, FB(p, 0x58), FB(p, 0x5C), FB(p, 0x60), FB(p, 0x64), 0.0f,
        1.0f);
    set_base_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, 1, FB(p, 0x68), FB(p, 0x6C), FB(p, 0x70), FB(p, 0x74),
        FB(p, 0x78), FB(p, 0x7C));
    set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(ctrl, FB(p, 0x80), FB(p, 0x84));
    begin_nico_yaw_pitch_cntrl(ctrl, yaw, pitch);
    CAM_init_camera_warp_cntrl(cam + 0x1840, 2, 0, 0);
}

#define QS(o) (*(s128 *)(s + (o)))

/* Free camera mode tick: steps the yaw/pitch controller from the pad, follows the view-cut
   avoidance when the target is hidden, rebuilds the camera position, runs the collision
   update and the usual visibility, target offset and warp updates. */
static void func_000E9060(char *s, char *g, void *arg)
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

    warp = s + 0x1840;
    w = ((int (*)(void *, float, float, void *))CAM_act_warp_camera_warp_cntrl)(warp, (*(float **)g)[0x22], -1.0f, s);
    yaw0 = FS(0xD0);
    pitch0 = FS(0xD4);
    set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool());
    yaw = yaw0;
    set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool());
    pitch = pitch0;
    set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico,
        GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    vis = s + 0x520;
    set_base_yaw_nico_yaw_pitch_cntrl(nico, yaw);
    set_base_pitch_nico_yaw_pitch_cntrl(nico, pitch);
    doit_nico_yaw_pitch_cntrl(nico, -FS(0xC), -FS(0x10));
    if (CAM_is_visible_now_target_visibility(vis) == r) {
        if (CAM_is_return_cam_posi_target_visibility(vis) == r && *(int *)(vis + 0xB0) == 2)
            begin_nico_yaw_pitch_cntrl(nico, yaw, pitch);
        yaw = get_merge_yaw_nico_yaw_pitch_cntrl(nico);
        pitch = get_merge_pitch_nico_yaw_pitch_cntrl(nico);
        CAM_reset_view_cut_avoid_cntrl(s + 0x16B0, 0);
    } else if (is_safety_camera_default_angle(s + 0x730) == r) {
        register char *vc asm("$17");
        register char *gc asm("$18");
        register float *dp asm("$16");
        game = get_game_camera(arg);
        vc = s + 0x16B0;
        {
            register float y asm("$f12") = yaw;
            gc = game + 0x2C44;
            dp = &D_0017B720;
            {
                register char *ss asm("$5") = s;
                yaw = CAM_get_update_yaw_by_view_cut_avoid_cntrl(vc, ss, gc, y, FS(0xF30), *dp);
            }
        }
        pitch = CAM_get_update_pitch_by_view_cut_avoid_cntrl(vc, pitch, FS(0xF34), *dp, s, gc);
        ok = 1;
    } else {
        CAM_reset_view_cut_avoid_cntrl(s + 0x16B0, 0);
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_yaw_and_yaw(yaw0, yaw), 0.0001f)) {
        changed = 1;
        FS(0xD0) = yaw;
        if (ok == changed)
            IS(0xF38) = changed;
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_pitch_and_pitch(pitch0, pitch), 0.0001f)) {
        changed = 1;
        FS(0xD4) = pitch;
        if (ok == changed)
            IS(0xF3C) = changed;
    }
    if (changed != 0) {
        cam = s + 0xA0;
        GAMEUTIL_get_direction_by_yaw_pitch(s + 0xC0, *(float *)(cam + 0x30), *(float *)(cam + 0x34));
        look = s + 0xB0;
        CAM_get_camera_position_by_look_at(cam, s + 0xC0, look, *(float *)(cam + 0x38));
    } else {
        cam = s + 0xA0;
        look = s + 0xB0;
    }
    pos = s + 0x60;
    db = s + 0x1800;
    col = s + 0x17B0;
    out = s + 0xE0;
    {
        register float a asm("$f12") = 0.83333337f;
        register float b asm("$f13") = 0.099999998f;
        register float c asm("$f14") = 0.39999998f;
        GetCollisionDBRegion(region, &radius, pos, cam, get_camera_collision_data_base_filter_radius(a, b, c));
    }
    {
        void *grp = get_camera_move_collision_group(arg);
        void *rid = CAM_get_target_riding_obj(s + 0x23C);
        register float a asm("$f12") = 0.83333337f;
        register float b asm("$f13") = 0.099999998f;
        register float c asm("$f14") = 0.39999998f;
        create_camera_collisionDB(db, arg, grp, rid, 1, pos, cam, a, b, c);
    }
    get_camera_collision_data(col, s, pos, cam, db, region, look,
                              *(void **)(GetLayoutClass(get_cur_camera_target(arg)) + 0x134), 0, w, arg, radius,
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
        vecSub(dir, (s + 0xF0), out);
        *(float *)(out + 0x38) = vecLength(dir);
        vecScale(dir, dir, 1.0f / *(float *)(out + 0x38));
        dirp = s + 0x100;
        if (!GAMEUTIL_is_diff_nearly_equal_zero3D(dirp, dir, 0.0001f)) {
            *(s128 *)(out + 0x20) = *(s128 *)dir;
            GAMEUTIL_get_yaw_pitch_by_direction(s + 0x110, s + 0x114, dirp);
        }
    }
    game = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(vis, out, s, out, (s + 0xF0), arg,
        *(float *)(out + 0x38),
                                                           D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    IS(0x1830) = IS(0x17B0);
    if (IS(0x17B0) == 1 && IS(0x17BC) != 1 && IS(0x17B8) == 0)
        IS(0x1834) = 0;
    else
        IS(0x1834) = 1;
    IS(0x1838) = IS(0x17BC);
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
}

#define IA(o) (*(int *)(a + (o)))

#define FA(o) (*(float *)(a + (o)))

#define QA(o) (*(s128 *)(a + (o)))

/* Constructor of the camera work: clears the positions and vectors, the mode words and
   timers, and resets the four camera base data blocks and the LWS animation data. */
static void func_000E95E0(char *a)
{
    float zero = 0.0f;
    float one = 1.0f;

    QA(0x0) = ZeroPoint;
    QA(0x10) = ZeroVector;
    QA(0x20) = ZeroVector;
    QA(0x30) = ZeroVector;
    QA(0x40) = ZeroPoint;
    QA(0x50) = ZeroVector;
    QA(0x60) = ZeroVector;
    QA(0x70) = ZeroVector;
    IA(0x8C) = 4;
    FA(0xBC) = 0.1f;
    FA(0xC0) = 0.4f;
    FA(0xA8) = zero;
    IA(0x80) = 0;
    IA(0x84) = 0;
    IA(0x88) = 0;
    IA(0x90) = 0;
    IA(0x94) = 0;
    IA(0x98) = 0;
    IA(0x9C) = 0;
    IA(0xA0) = 0;
    FA(0xA4) = zero;
    FA(0xB0) = zero;
    FA(0xAC) = zero;
    FA(0xB4) = one;
    FA(0xD4) = one;
    FA(0x104) = -1.0f;
    FA(0xE8) = zero;
    FA(0xE4) = zero;
    FA(0xE0) = zero;
    FA(0xEC) = zero;
    FA(0xF0) = zero;
    FA(0xF4) = zero;
    FA(0x100) = zero;
    IA(0xB8) = 0;
    IA(0xC4) = 0;
    IA(0xC8) = 0;
    IA(0xCC) = 0;
    IA(0xD0) = 0;
    IA(0xD8) = 0;
    IA(0xDC) = 0;
    IA(0xF8) = 0;
    IA(0xFC) = 0;
    CAM_set_all_camera_base_data(a + 0x110, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a + 0x140, &ZeroPoint, &ZeroPoint, zero, zero, one);
    constructor_camera_lws_anime_data(a + 0x170);
    CAM_set_all_camera_base_data(a + 0x200, &ZeroPoint, &ZeroPoint, zero, zero, one);
    CAM_set_all_camera_base_data(a + 0x230, &ZeroPoint, &ZeroPoint, zero, zero, one);
    IA(0x260) = 0;
}

/* Starts an LWS animation camera from the current view. */
static void func_000E97A0(char *a, char *b, void *c)
{
    void *p60 = b + 0x60;
    float va;

    IA(0x8C) = 0;
    IA(0x98) = 0;
    func_000E9900(a, IA(0x90), c);
    IA(0x100) = 0;
    *(float *)(a + 0x104) = -1.0f;
    va = get_view_angle_camera_view_angle_cntrl(b + 0x1C8);
    CAM_set_all_camera_base_data(a + 0x110, p60, b + 0x70, *(float *)(b + 0x1C0), va,
                                 GetGameTimeScaleRatio());
    CAM_shuffle_lws_base_space_target_boss_interest_axis_X();
    if (IA(0xA0) != 0)
        setDemoBar(1.0f, 2.0f);
    else
        setDemoBar(0.0f, 2.0f);
    func_000ED330(a);
    if (IA(0xC4) == 1) {
        gameModeSet(1);
        CharaCtrlResetPlayableCtrlStatus(CAM_get_target_obj(b + 0x23C));
        IA(0x80)++;
    } else if (IA(0x80) > 0) {
        gameModeCls(1);
        IA(0x80)--;
    }
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(b + 0x23C), IA(0xC8));
    IA(0x84) = 1;
}

/* Copies an LWS animation parameter into the mode work. */
static void func_000E9900(CamWork *a, int id, void *c)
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

#define P(o) (*(float *)(prm + (o)))

/* Camera mode step: restarts the mode when asked, then either runs the LWS animation camera
   (0x90), advancing its time (0x100) and ending it once both lengths have passed, or the plain
   transition, advancing 0x104 and setting the next mode (0x8C) when it is over. */
static void func_000E9AA0(char *a, void *b, void *c, int force)
{
    char *prm;

    if (func_000ED3A0(a, c) == 1 || force == 1)
        func_000E97A0(a, b, c);
    IA(0x98) = 0;
    if (IA(0x90) != 0) {
        prm = get_camera_lws_animation_param(IA(0x90));
        if (FA(0x100) <= 0.0f && P(0x8C) <= 0.0f && P(0x90) <= 0.0f)
            IA(0x98) = 1;
        func_000E9900(a, IA(0x90), c);
        FA(0x100) += D_0017B720;
        FA(0x104) = -1.0f;
        if (IA(0x8C) == 0 && P(0x8C) <= FA(0x100) && P(0x90) <= FA(0x100) && IA(0x98) == 0)
            IA(0x8C) = 1;
        func_000E9CC8(a, b, c);
    } else {
        if (IA(0x94) != 0 || IA(0xFC) != 0 || IA(0xF8) != 0) {
            IA(0x8C) = 3;
        } else if (IA(0xD8) == 0) {
            __asm__ __volatile__("");
            IA(0x8C) = 4;
        } else {
                if (FA(0x104) < 0.0f) {
                    if (FA(0xEC) <= 0.0f && FA(0xF0) <= 0.0f)
                        IA(0x98) = 1;
                    FA(0x104) = 0.0f;
                    CAM_copy_camera_base_data(a + 0x140, a + 0x230);
                    IA(0x8C) = 2;
                }
                FA(0x104) += D_0017B720;
                if (FA(0xEC) <= FA(0x104) && FA(0xF0) <= FA(0x104) && IA(0x98) == 0)
                    IA(0x8C) = 4;
        }
    }
    func_000EA258(a, b, c);
    IA(0x84) = 0;
}

static inline int isInvertZ(char *prm)
{
    return (*(unsigned int *)(prm + 0x10) >> 12) & 1;
}

static inline float getViewDist(char *data)
{
    if (I2(data, 0x80) == 1) {
        __asm__("");
        return FP(data, 0x84);
    }
    return -1.0f;
}

static inline float distance(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void quatDirection(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

static inline float getLookLength(int kind, void *target, void *look, void *posi)
{
    Vec4 v;
    register float len __asm__("$f14");

    if (func_000ED400(kind) == 1) {
        len = distance(look, posi);
    } else {
        GAMEUTIL_get_camera_target_look_at_position(&v, CAM_get_target_obj(target));
        len = distance(&v, posi);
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
        __asm__("" : "+m"(v) : "f"(len));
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
static void func_000E9CC8(char *m, char *cm, void *cam)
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

    target = cm + 0x23C;
    cur = cm + 0x60;
    data = m + 0x170;
    prm = get_camera_lws_animation_param(I2(m, 0x90));
    posiSheet = prm + 0x40;
    lookSheet = prm + 0x50;
    boot = get_boot_obj_camera_lws_animation(I2(m, 0x90));
    posiObj = CAM_get_parent_obj_by_base_space(I2(prm, 0x3C), posiSheet, boot, cam);
    lookObj = CAM_get_parent_obj_by_base_space(I2(prm, 0x4C), lookSheet, boot, cam);
    if (get_camera_lws_animation_data(data, I2(m, 0x90), cur,
                                      *(void **)(GetLayoutClass(CAM_get_target_obj(target)) + 0x134), posiObj,
                                      cm + 0x70, lookObj) == 0)
        __asm__ __volatile__("break 0");
    if (I2(prm, 0x44) == 0 || I2(m, 0x84) == 1)
        CAM_get_base_space_posi_and_axisXYZ(m, m + 0x10, m + 0x20, m + 0x30, I2(prm, 0x3C), posiSheet, boot,
                                            I2(data, 8), 0, 1, cam, I2(prm, 0x48));
    if (I2(prm, 0x54) == 0 || I2(m, 0x84) == 1)
        CAM_get_base_space_posi_and_axisXYZ(m + 0x40, m + 0x50, m + 0x60, m + 0x70, I2(prm, 0x4C), lookSheet, boot,
                                            I2(data, 0x54), 0, 1, cam, I2(prm, 0x58));
    if (isInvertZ(prm) == 1) {
        FP(data, 0x40) = -FP(data, 0x40);
        FP(data, 0x48) = -FP(data, 0x48);
    }
    posi = m + 0x200;
    GAMEUTIL_get_offset_position_by_option_space(posi, m, data + 0x40, 1, m + 0x10, m + 0x20, m + 0x30);
    if (I2(data, 0) == 0) {
        len = getLookLength(I2(prm, 0x3C), target, m, posi);

        look = m + 0x210;
        CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(look, 0, &ZeroPoint, posi, m + 0x70, FP(data, 0x20),
                                                            FP(data, 0x24), len);
    } else {
        look = m + 0x210;
        GAMEUTIL_get_offset_position_by_option_space(look, m + 0x40, data + 0x70, 1, m + 0x50, m + 0x60, m + 0x70);
        fixLookLength(m + 0x210, look, I2(prm, 0x4C), target, posi);
    }
    {
        Vec4 dir;
        Vec4 euler;
        Vec4 quat;
        Vec4 base;
        Vec4 rot;

        GetQuaternionByEulerYXZExact(&rot, FP(data, 0x20), FP(data, 0x24), FP(data, 0x28));
        GetQuaternionByAxisDirZY(&base, m + 0x30, m + 0x20);
        vu0_quatMul(&quat, &base, &rot);
        GetEulerYXZFromQuaternion(&euler, &quat);
        FP(m, 0x220) = euler.f[2];
        if (isInvertZ(prm) == 1) {
            quatDirection(&dir, &quat);
            vu0_scale3(&dir, &dir, 4.5f);
            vu0_add3(look, posi, &dir);
        }
    }
    if (I2(data, 0x80) == 1) {
        __asm__("");
        FP(m, 0x224) = FP(data, 0x84);
    } else {
        FP(m, 0x224) = -1.0f;
    }
    FP(m, 0x228) = FP(data, 0x8C);
}

#define FU(p, o) (((FloatOrPtr *)((char *)(p) + (o)))->f)

/* Interpolates the camera data through the LWS animation transition. */
static void func_000EA258(char *cam, char **mode, int arg2)
{
    s128 pos[1];
    s128 dir[1];
    s128 look[1];
    char *to = cam + 0x110;
    char *from = cam + 0x200;
    char *dst = cam + 0x230;
    char *base = cam + 0x140;
    float r1;
    float r2;
    float t1;
    float t2;
    float dist;
    char *lws;

    switch (I2(cam, 0x8C)) {
    case 0:
    case 1:
        lws = get_camera_lws_animation_param(I2(cam, 0x90));
        r1 = CAM_get_interp_ratio_by_time(1, FP(cam, 0xD4), FP(cam, 0x100), FP(lws, 0x8C), 0.0f);
        r2 = CAM_get_interp_ratio_by_time(1, FP(cam, 0xD4), FP(cam, 0x100), FP(lws, 0x90), 0.0f);
        CAM_get_interp_cam_and_look_at_posi(dst, dst + 0x10, to, to + 0x10, from, from + 0x10, I2(cam, 0xD0), r1, r2);
        FP(dst, 0x20) = GAMEUTIL_get_interp_value(FP(from, 0x20), FP(to, 0x20), r1);
        FP(dst, 0x24) = GAMEUTIL_get_interp_value(FP(from, 0x24), FP(to, 0x24), r2);
        FP(dst, 0x28) = GAMEUTIL_get_interp_value(FP(from, 0x28), FP(to, 0x28), r2);
        break;
    case 2:
        t1 = CAM_get_interp_ratio_by_time(1, FP(cam, 0xD4), FP(cam, 0x104), FP(cam, 0xEC), 0.0f);
        t2 = CAM_get_interp_ratio_by_time(1, FP(cam, 0xD4), FP(cam, 0x104), FP(cam, 0xF0), 0.0f);
        dist = FP(cam, 0xF4);
        if (dist <= 0.0f) {
            dist = get_mode_common_data_filter_base_dist_to_look_at(mode);
        }
        look[0] = *(s128 *)((char *)mode + 0xFD0);
        func_000EA508(dir, look, cam, mode);
        /* Called through a (pos, dir, dist, look) type: EABI passes dist in $f12 either way, and this
           argument order is what sets $a2 before $f12 like the Original. */
        ((void (*)(void *, void *, float, void *))CAM_get_camera_position_by_look_at)(pos, dir, dist, look);
        if (I2(cam, 0xD8) == 2) {
            CAM_get_safety_cam_and_look_at_posi(pos, look, pos, look, mode, arg2, 1);
        } else {
            CAM_get_safety_cam_and_look_at_posi(pos, look, pos, look, mode, arg2, 0);
        }
        CAM_get_interp_cam_and_look_at_posi(dst, dst + 0x10, base, base + 0x10, pos, look, I2(cam, 0xD0), t1, t2);
        FU(dst, 0x20) = GAMEUTIL_get_interp_value(func_000E6B00(mode), FP(base, 0x20), t1);
        FU(dst, 0x24) = GAMEUTIL_get_interp_value(FP(*mode, 0x160), FP(base, 0x24), t2);
        FP(dst, 0x28) = GAMEUTIL_get_interp_value(FP(*mode, 0x18C), FP(base, 0x28), t2);
        break;
    case 3:
    case 4:
        break;
    }
}

/* Direction the camera takes for a mode: from a target, the boss interest position or the current view. */
static void func_000EA508(float *dir, float *pos, char *mode, char *cam)
{
    V buf;
    V tmp;
    float yaw;
    V *bp;
    float pitch;
    float *yp;
    int ok = 0;
    int t = *(int *)(mode + 0xDC);

    if (t == 1) {
        vecSub(dir, pos, cam + 0x60);
        if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1)
            ok = 1;
    } else if (t == 2 || t == 3) {
        if (GAMEUTIL_get_boss_interest_position(&buf, 1) == 1) {
            yp = &yaw;
            vecSub(dir, &buf, pos);
            if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1
                && GAMEUTIL_get_yaw_pitch_by_direction(yp, &pitch, dir) == 1) {
                if (*(int *)(mode + 0xDC) == 3)
                    pitch = *(float *)(cam + 0xF34);
                ok = 1;
                yaw = ((float (*)(float, float, int))GAMEUTIL_increase_yaw)(yaw,
                    *(float *)(mode + 0xE0) * 0.017453292519943295f, 0);
                pitch = ((float (*)(float, float, float, float, int, int))GAMEUTIL_increase_pitch)(pitch,
                    *(float *)(mode + 0xE4) * 0.017453292519943295f,
                                                1.4835298641951802f, -1.4835298641951802f, 0, 0);
                GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw, pitch);
            }
        }
    } else if (t == 4) {
        dir[0] = *(float *)(mode + 0xE0);
        dir[1] = *(float *)(mode + 0xE4);
        dir[2] = *(float *)(mode + 0xE8);
        dir[3] = 0.0f;
        GAMEUTIL_convert_from_lw_to_game_coord(dir);
        if (GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1)
            ok = 1;
    } else if (t == 5) {
        {
            /* The Original loads 0xE0 into $f1 and 0xE4 into $f0. */
            register float a __asm__("$f1") = *(float *)(mode + 0xE0);
            tmp.x = a;
            tmp.y = *(float *)(mode + 0xE4);
            tmp.z = *(float *)(mode + 0xE8);
        }
        tmp.w = 1.0f;
        buf = tmp;
        GAMEUTIL_convert_from_lw_to_game_coord(bp = &buf);
        GAMEUTIL_get_add_cur_stage_ofst_position(bp, bp);
        vecSub(dir, &buf, pos);
        ok = GAMEUTIL_check_and_get_normalize_vector(dir, 0, dir) == 1;
    }
    if (ok == 1)
        ok = GAMEUTIL_is_yaw_pitch_get_direction(dir);
    if (ok == 0)
        *(s128 *)dir = *(s128 *)(cam + 0xF20);
}

static inline void updateDir(char *data)
{
    float *dir = (float *)(data + 0x20);
    float len;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(data + 0x10), "r"(data) : "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(dir) : "$2");
    *(float *)(data + 0x38) = len;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2 %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(1.0f / len) : "memory");
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(data + 0x30), (float *)(data + 0x34), dir);
}

/* LWS animation camera mode step. */
static void func_000EA788(char *self, char *src, void *arg)
{
    s128 tmp[1];
    s128 hit;
    s128 h1;
    s128 h2;
    s128 h3;
    s128 h4;
    s128 dyn;
    s128 padA;
    s128 padB;
    char *cam;
    char *cam2;
    int mode;
    int flag;
    char *pa;
    char *pb;
    char *pe;
    register char *ps asm("$16");

    cam = get_game_camera(arg);
    ps = src + 0x230;
    func_000ED440(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    *(s128 *)(self + 0xA0) = *(s128 *)ps;
    pa = self + 0xA0;
    pb = self + 0xB0;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(tmp), "r"(pb), "r"(pa) : "memory");
    if (GAMEUTIL_check_and_get_normalize_vector((float *)tmp, 0, (float *)tmp) == 0 ||
        GAMEUTIL_is_yaw_pitch_get_direction((float *)tmp) == 0)
        CAM_get_camera_position_by_look_at(pa, self + 0x80, pb, *(float *)(self + 0x98));
    updateDir(self + 0xA0);
    mode = *(int *)(src + 0xB8);
    if (mode == 1) {
        ps = *(char **)(src + 0xCC);
        pe = self + 0xE0;
        if (func_000ED530(&hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            __asm__("" : : "m"(h1), "m"(h2), "m"(h3), "m"(h4));
            ConvertFromCollisionPointToDynamics(&dyn, &hit);
            { register s128 *d2 asm("$6") = &dyn;
            get_camera_position_float_by_hit_collision(pe, pb, d2, self + 0x1814, arg, ps, 0,
                                                       *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            }
            *(int *)(src + 0x260) = mode;
        } else {
            int r = check_camera_position_float_by_collision(pe, 0, self + 0x1814, pa, arg, ps, 0,
                                                             *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            if (r == mode)
                *(int *)(src + 0x260) = r;
        }
    } else {
        *(s128 *)(self + 0xE0) = *(s128 *)(self + 0xA0);
        pe = self + 0xE0;
    }
    *(s128 *)(self + 0xF0) = *(s128 *)(self + 0xB0);
    updateDir(self + 0xE0);
    cam2 = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(self + 0x520, pe, self, pe, self + 0xF0, arg,
                                                         *(float *)(pe + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(self + 0x1030, self, cam2, arg, D_0017B720);
    flag = *(int *)(self + 0x17B0);
    *(int *)(self + 0x1830) = flag;
    if (flag == 1 && *(int *)(self + 0x17BC) != 1 && *(int *)(self + 0x17B8) == 0)
        *(int *)(self + 0x1834) = 0;
    else
        *(int *)(self + 0x1834) = 1;
    *(int *)(self + 0x1838) = *(int *)(self + 0x17BC);
    CAM_doit_camera_warp_cntrl(self + 0x1840, self, -1.0f, -1.0f, -1.0f, D_0017B720);
    __asm__("" : : "m"(padA), "m"(padB));
}

/* LWS movie camera mode step. */
static void func_000EAAC0(char *self, char *src_, void *arg)
{
    register char *src asm("$17") = src_;
    s128 hit[5];
    s128 dyn;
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
    func_000ED440(src, *(int *)(cam + 0x1360) != *(int *)(cam + 0x1364));
    *(s128 *)(self + 0xB0) = ((s128 *)ps)[1];
    *(s128 *)(self + 0xA0) = ((s128 *)ps)[0];
    pa = self + 0xA0;
    pb = self + 0xB0;
    updateDir(pa);
    mode = *(int *)(src + 0xB8);
    if (mode == 1) {
        ps = *(char **)(src + 0xCC);
        pe = self + 0xE0;
        if (func_000ED530(hit, (s128 *)pa, (s128 *)pb, arg, ps) == mode) {
            ConvertFromCollisionPointToDynamics(&dyn, hit);
            { register s128 *d2 asm("$6") = &dyn;
            get_camera_position_float_by_hit_collision(pe, pb, d2, self + 0x1814, arg, ps, 0,
                                                       *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            }
            *(int *)(src + 0x260) = mode;
        } else {
            int r = check_camera_position_float_by_collision(pe, 0, self + 0x1814, pa, arg, ps, 0,
                                                             *(float *)(src + 0xBC), *(float *)(src + 0xC0));
            if (r == mode)
                *(int *)(src + 0x260) = r;
        }
    } else {
        *(s128 *)(self + 0xE0) = *(s128 *)(self + 0xA0);
        pe = self + 0xE0;
    }
    *(s128 *)(self + 0xF0) = *(s128 *)(self + 0xB0);
    updateDir(self + 0xE0);
    cam2 = get_game_camera(arg);
    CAM_doit_subjective_target_visibility_and_update_cam_data(self + 0x520, pe, self, pe, self + 0xF0, arg,
                                                         *(float *)(pe + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(self + 0x1030, self, cam2, arg, D_0017B720);
    flag = *(int *)(self + 0x17B0);
    *(int *)(self + 0x1830) = flag;
    if (flag == 1 && *(int *)(self + 0x17BC) != 1 && *(int *)(self + 0x17B8) == 0)
        *(int *)(self + 0x1834) = 0;
    else
        *(int *)(self + 0x1834) = 1;
    *(int *)(self + 0x1838) = *(int *)(self + 0x17BC);
    CAM_doit_camera_warp_cntrl(self + 0x1840, self, -1.0f, -1.0f, -1.0f, D_0017B720);
    __asm__("" : : "m"(padA), "m"(padB));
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

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(data + 0x10), "r"(data) : "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(dir) : "$2");
    *(float *)(data + 0x38) = len;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2 %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dir), "r"(1.0f / len) : "memory");
    GAMEUTIL_get_yaw_pitch_by_direction((float *)(data + 0x30), (float *)(data + 0x34), dir);
}

/* Releases the camera's resources. */
void flush_game_camera(int arg0)
{
    func_000EBCD0(arg0 + 0x1370);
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
        func_000E4C48(g, arg);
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
char *get_cur_using_lws_anime_mode_base_class(char *cam)
{
    int mode = *(int *)(cam + 0x1360);

    if (mode == 7)
        return cam + 0x3270;
    if (mode == 8)
        return cam + 0x34E0;
    return 0;
}

/* Copies the look-at position. */
void get_look_at_position_game_camera(char *dst, char *src)
{
    *(s128 *)(dst + 0x0) = *(s128 *)(src + 0x13E0);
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
int is_end_pause_rise_game_camera(char *work)
{
    return is_end_camera_pause_rise((int *)(work + 14160));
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
    register int hit __asm__("$3");

    {
        int type = *(int *)(get_game_camera(id) + 0x1360);
        register int lws __asm__("$2");

        lws = 8;
        if (type == lws || get_main_type_camera_lws_animation() != 0)
            hit = 1;
        else
            hit = 0;
    }
    {
        register int one __asm__("$2") = 1;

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

static inline int is_push_interest_button(char *cam)
{
    if (GAMEUTIL_is_push_or_down_1p_button(0, D_0017B72C) == 1
        || (*(int *)(cam + 0x3110) == 1 && GAMEUTIL_is_push_or_down_1p_button(0,
            GetPlayerControlButtonContext()[5]) == 1))
        return 1;
    return 0;
}

/* Whether the camera should look at the boss. */
int is_boss_interest_mode_game_camera(int mode, char *cam)
{
    char *w = cam + 0x1370;
    float pos[4];
    if (*(int *)(w + 4) == 1 && !func_000EB958(w) && !D_0017B730 && is_push_interest_button(cam) == 1) {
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
static int func_000EB8D0(Cam *c, int v)
{
    c->x90 = v;
    if (v != 0 || c->x8C != 4) return 1;
    return 0;
}

/* func_000EB8D0 with the fixed point animation. */
void is_lws_fixed_point_mode(int arg0)
{
    func_000EB8D0(arg0, (int)get_fixed_point_type_camera_lws_animation());
}

/* func_000EB8D0 with the main animation. */
void is_lws_movie_mode_game_camera(int arg0)
{
    func_000EB8D0(arg0, (int)get_main_type_camera_lws_animation());
}

/* The boss look timer is running. */
static int func_000EB958(char *p)
{
    if (*(float *)(p + 0x1828) > 0.0f) {
        return 1;
    }
    return 0;
}

/* Constructor of mode 0's work. */
static void func_000EB978(int *p)
{
    *p = 0;
}

/* Constructor of mode 1's work. */
static void func_000EB980(char *c, int reset)
{
    if (reset == 1)
        *(int *)c = 0;
    CAM_init_aim_angle_rot(c + 4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
}

/* Constructor of mode 2's work. */
static void func_000EB9D8(char *c)
{
    char *a = c + 4;

    *(int *)c = 0;
    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    *(int *)(c + 0x94) = 0;
    *(int *)(c + 0x98) = 0;
    *(s128 *)(c + 0xA0) = (*(s128 *)&ZUnitVector);
    *(float *)(c + 0xB0) = *(float *)(c + 0xB4) = 0.0f;
}

/* Constructor of mode 3's work. */
static void func_000EBA50(char *c)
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
static void func_000EBAE8(char *c)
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
static void func_000EBB88(char *c, int flag)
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
static void func_000EBC40(int *a)
{
    *a = 0;
    constructor_nico_yaw_pitch_cntrl(a + 1);
}

/* Constructor of mode 7's work (LWS fixed point). */
static void func_000EBC60(void *a)
{
    func_000E95E0(a);
}

/* Constructor of mode 8's work (LWS movie). */
static void func_000EBC78(void *a)
{
    func_000E95E0(a);
}

/* Points each mode's work at its part of the parameters. */
static void func_000EBC90(char *dst, char *src)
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
static void func_000EBCD0(char *cam)
{
    CAM_destructor_target(cam + 0x23C);
    ReleaseCollisionFinder(cam + 0x1800);
    ReleaseCollisionFinder(cam + 0x1814);
}

/* The camera has a target with a character class. */
static int func_000EBD08(void *cam)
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
static void func_000EBD48(char *c, void *o)
{
    if (is_camera_target_change(o) == 1)
        *(int *)(c + 0x2C40) = 5;
}

/* Updates the ground contact plane. */
static void func_000EBD88(char *c, char *o)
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
static void func_000EBDF8(void *cm, char *c, void *a2)
{
    int buf[4];
    char *m = c + 0x50;

    constructor_game_camera_param_update_data_manager(buf);
    ((void (*)(void *, void *, void *, void *, void *))func_000E5268)(buf, cm, c, m, a2);
    doit_game_camera_param_manager(m, buf, cm, c, D_0017B720);
    get_game_camera_mode_local_parameter(m + 0x1334, c);
}

/* Mode 7 step. */
static void func_000EBE88(void *a, void *b, void *c)
{
    ((int (*)(void *, void *, void *, int))func_000E9AA0)(a, b, c, 0);
}

/* is_main_type_camera_lws_animation_update takes no arguments; passing it any puts a and b in each other's saved
   registers. */
static int func_000EBEA0(void *a, void *b, void *c)
{
    int v = is_main_type_camera_lws_animation_update();

    return ((int (*)(void *, void *, void *, int))func_000E9AA0)(a, b, c, v);
}

/* Whether the view should be placed at once. */
static int func_000EBEF0(char *c)
{
    char *s = c + 0x3270;
    int m = *(int *)(c + 0x1360);

    if (m != 7)
        s = m == 8 ? c + 0x34E0 : 0;
    if (m == 0 || (s != 0 && (*(int *)(s + 0x8C) == 0 || *(int *)(s + 0x8C) == 2 || *(int *)(s + 0x98) != 0)))
        return 1;
    return 0;
}

/* Sets the view distance spring. */
static void func_000EBF58(char *o, char *c, int flag)
{
    char *s = c + 0x3270;
    char *sp = o + 0x1A4;
    int m = *(int *)(c + 0x1360);
    float t;

    if (m != 7)
        s = m == 8 ? c + 0x34E0 : 0;
    if (s != 0) {
        /* The loop wrapper keeps o and sp in the original's saved registers. */
        do {
            t = func_000ECCE8(s);
        } while (0);
    } else {
        t = func_000E6B00(o);
    }
    set_param_double_spring_interp_common(sp, *(float *)(*(char **)o + 0x174), *(float *)(*(char **)o + 0x17C),
                                          *(float *)(*(char **)o + 0x178), -1.0f);
    if (flag != 0 || s != 0)
        reset_double_spring_interp_cntrl(sp, t);
    else
        doit_double_spring_interp_cntrl(sp, t, 0, D_0017B720);
}

/* Sets the time scale from its spring. */
static void func_000EC040(char **o, char *c, int flag)
{
    char *s = c + 0x3270;
    int m = *(int *)(c + 0x1360);
    float t;

    if (m != 7)
        s = m == 8 ? c + 0x34E0 : 0;
    if (s != 0)
        t = func_000ECCF0(s);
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
        ChangeGameTimeScaleRatio(((float (*)(char *, float, float,
            int))doit_double_spring_interp_cntrl)((char *)o + 0x208, t, D_0017B720, 0));
    }
}

/* Hands the finished view to the cameraman. */
static void func_000EC148(void *cm, char *c)
{
    float v[4];

    CAM_get_camera_space_axisXY(0, v, c + 0x140, *(float *)(c + 0x1C4));
    set_camera_parameter_cameraman(cm, c + 0x120, c + 0x140, v, get_view_angle_camera_view_angle_cntrl(c + 0x1C8));
}

/* Runs the boss look timer from the target's movement. */
static void func_000EC1B8(char *cam)
{
    XYZW dir;
    float d;
    float v;
    int fast;

    if (get_status_camera_target_approach(cam + 0x6A0) == 1) {
        fast = 0;
        if (CAM_is_target_fast_moving(cam + 0x23C) == 1) {
            GAMEUTIL_get_local_directionZ(&dir.x, CAM_get_target_obj(cam + 0x23C));
            d = vecDot(&dir.x, (float *)(cam + 0x80));
            if (d <= iosGetCosf((120.0f * 0.0174532925f))) {
                fast = 1;
            }
        }
        if (fast == 1) {
            *(float *)(cam + 0x1828) = 3.8f;
        } else {
            v = *(float *)(cam + 0x1828) - D_0017B720;
            *(float *)(cam + 0x1828) = v;
            if (v < 0.0f) {
                *(float *)(cam + 0x1828) = 0.0f;
            }
        }
    } else {
        *(float *)(cam + 0x1828) = 0.0f;
    }
}

/* Character type and motion kind used by the camera conditions. */
static void func_000EC2D0(int *type, int *kind, void *obj, char *cam)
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
static int func_000EC3E8(void *obj)
{
    if (obj != 0) {
        return *(int *)(GetLayoutClass(obj) + 0x1AC);
    }
    return 1000000;
}

/* Mode 0 exit: nothing. */
static void func_000EC420(void *unused, void *work, int mode)
{
}

/* Mode 1 exit. */
static void func_000EC428(void *unused, char *c, int mode)
{
    CAM_init_aim_angle_rot(c + 0x4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
}

/* Mode 2 exit. */
static void func_000EC470(void *unused, char *c, int mode)
{
    *(int *)(c + 0x94) = 0;
    *(int *)(c + 0x98) = 0;
}

/* Mode 3 exit: nothing. */
static void func_000EC480(void *unused, void *work, int mode)
{
}

/* Mode 4 exit: nothing. */
static void func_000EC488(void *unused, void *work, int mode)
{
}

/* Mode 5 exit. */
static void func_000EC490(void *unused, char *c, int mode)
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

static void func_000EC538(void *unused, void *work, int mode) {}

/* Mode 7 exit: unwinds the game mode changes of the animation. */
static void func_000EC540(char *cam, Demo *d, int mode)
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
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(cam + 0x23C), 0);
    func_000E95E0(d);
}

/* Mode 8 exit: unwinds the game mode changes of the movie. */
static void func_000EC5E8(char *cam, Demo *d, int mode)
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
    nico_playerSetAttentionHeadActFlag(CAM_get_target_obj(cam + 0x23C), 0);
    func_000E95E0(d);
}

/* Runs every mode's exit and resets the warp control. */
static void func_000EC690(char *self, char *c, int mgr)
{
    func_000EC420(self, c, mgr);
    func_000EC428(self, c + 0x2C44, mgr);
    func_000EC470(self, c + 0x2D20, mgr);
    func_000EC480(self, c + 0x2DE0, mgr);
    func_000EC488(self, c + 0x2ED0, mgr);
    func_000EC490(self, c + 0x2FF0, mgr);
    func_000EC538(self, c + 0x3120, mgr);
    CAM_init_camera_warp_cntrl(self + 0x1840, 0, 0, 0);
}

/* Mode 1 start. */
static void func_000EC740(char *self, char *c, int mode)
{
    CAM_init_aim_angle_rot(c + 0x4, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    CAM_init_aim_angle_rot(c + 0x8C, 1);
    *(int *)(c + 0xD0) = 0;
    CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 1);
    reset_pitch_rot_cntrl_camera_target_approach(self + 0x6A0);
}

/* Mode 2 start. */
static void func_000EC7B0(char *self, char *c, int mode)
{
    char *a = c + 0x4;

    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 0);
    *(int *)(c + 0x94) = 1;
}

/* Mode 3 start. */
static void func_000EC828(char *self, char *c, int mode)
{
    VecXYIW t = { *(float *)(self + 0xD0), *(float *)(self + 0xD4), 0, 0.0f };
    char *a = c + 0x4;

    CAM_init_aim_angle_rot(a, 0);
    CAM_init_aim_angle_rot(c + 0x48, 1);
    *(int *)(a + 0x88) = 0;
    *(int *)(a + 0x8C) = 0;
    CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 0);
    reset_double_spring_interp_cntrl3D(c + 0xA0, t);
}

/* Mode 4 start. */
static void func_000EC8C8(char *self, char *c, int mode)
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
  func_000ED110(a, v, boss, pb);
  CAM_init_aim_angle_rot(b, 0);
  CAM_init_aim_angle_rot(c + 0xD4, 1);
  *((int *) (b + 0x88)) = 0;
  *((int *) (b + 0x8C)) = 0;
  CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 0);
}

/* Mode 5 start. */
static void func_000EC9E0(char *self, char *c, int mode)
{
  struct { s128 buf; float v[4]; } L;
  char *a = c + 0x10;
  char *b = c + 0x90;
  int boss = ((int (*)(void *))func_000ED2E8)(&L.buf);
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
  func_000ED110(a, L.v, boss, &L.buf);
  CAM_init_aim_angle_rot(b, 0);
  CAM_init_aim_angle_rot(c + 0xD4, 1);
  *((int *) (b + 0x88)) = 0;
  *((int *) (b + 0x8C)) = 0;
  CAM_init_camera_warp_cntrl(self + 0x1840, 2, 3, 0);
}

/* Mode 7 start. */
static void func_000ECAE8(char *self, char *other, int mode)
{
    *(int *)(other + 0x80) = 0;
    *(int *)(other + 0x260) = 0;
    ((void (*)(char *, char *))func_000E97A0)(other, self);
    CAM_init_camera_warp_cntrl(self + 0x1840, 0, 0, 0);
}

/* Same body as func_000ECAE8. */
static void func_000ECB30(char *self, char *other, int mode)
{
    *(int *)(other + 0x80) = 0;
    *(int *)(other + 0x260) = 0;
    ((void (*)(char *, char *))func_000E97A0)(other, self);
    CAM_init_camera_warp_cntrl(self + 0x1840, 0, 0, 0);
}

/* Creates a collision finder. */
static void func_000ECB78(void *f, void *ptn)
{
    if (!InitCollisionFinder(f, ptn, 0x400))
        __asm__ __volatile__("break 0");
}

/* Resets the warp control. */
static void func_000ECBA0(char *cam)
{
    *(int *)(cam + 0x1830) = 0;
    *(int *)(cam + 0x1834) = 0;
    *(int *)(cam + 0x1838) = 0;
    CAM_init_camera_warp_cntrl(cam + 0x1840, 0, 0, 0);
}

/* Clears the collision results. */
static void func_000ECBD8(char *cam, char *unused, void *unused2)
{
    *(int *)(cam + 0x18C0) = 0;
    *(int *)(cam + 0x18C4) = 0;
    *(int *)(cam + 0x18C8) = 0;
    reset_camera_collision_data_except_slide_move_ratio(cam + 0x17B0);
}

static inline int is_m(int m)
{
    if (m == 0 || m == 8)
        return 1;
    return 0;
}

/* On a reset or cutout, places the camera at the default distance. */
static void func_000ECC00(char *o, char *c, void *t)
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
static float func_000ECCE8(CamSpring *c)
{
    return c->x250;
}

/* Value at 0x258 of an LWS work block. */
static float func_000ECCF0(char *p)
{
    return *(float *)(p + 0x258);
}

/* Resets the camera after ten bad frames. */
static void func_000ECCF8(char *obj, char *camera, int mode)
{
    if (resetOrMovieOrCutout(camera) == 1) {
        *(int *)(obj + 0x182C) = 0;
    } else if (*(int *)(obj + 0x1838) == 1) {
        *(int *)(obj + 0x182C) = 0;
    } else if (*(int *)(obj + 0x1838) == 2) {
        *(int *)(obj + 0x182C) += 1;
    }
    if (*(int *)(obj + 0x182C) >= 10) {
        *(int *)(camera + 0x2C40) = 5;
    }
}

/* Fills a history buffer. */
static void func_000ECDB0(void *dst, float *buf, int n, float v)
{
    int i;
    memset(dst, 0, n * 4);
    for (i = 0; i < n; i++)
        buf[i] = v;
}

/* The value whose key is largest, or the default. */
static int func_000ECE28(float *out, int n, float *keys, float *vals, float def)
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
static void func_000ECED0(float *yaw, float *pitch, char *c, char *p, char *q)
{
    float a, b, e, d;

    if (IB(c, 0x88) == 0) {
        a = FB(p, 0x30);
        b = FB(p, 0x34);
        e = FB(p, 0x38);
        d = FB(p, 0x3C);
    } else {
        a = FB(p, 0x40);
        b = FB(p, 0x44);
        e = FB(p, 0x48);
        d = FB(p, 0x4C);
    }
    CAM_set_interp_param_aim_rot_common(c, 0.0f, 0.8f);
    *yaw = CAM_doit_aim_angle_rot(c, IB(p, 0x18), FB(q, 0xD0), FB(p, 0x10), FB(p, 0x24), FB(p, 0x28), a, b, e, d,
        D_0017B720);
    if (IB(c, 0x88) == 0) {
        a = FB(p, 0x5C);
        b = FB(p, 0x60);
        e = FB(p, 0x64);
        d = FB(p, 0x68);
    } else {
        a = FB(p, 0x6C);
        b = FB(p, 0x70);
        e = FB(p, 0x74);
        d = FB(p, 0x78);
    }
    CAM_set_interp_param_aim_rot_common(c + 0x44, 0.0f, 0.8f);
    *pitch = CAM_doit_aim_angle_rot(c + 0x44, IB(p, 0x1C), FB(q, 0xD4), FB(p, 0x14), FB(p, 0x50), FB(p, 0x54), a,
        b, e, d, D_0017B720);
}

/* Starts the spring follow when the yaw is inside its region long enough. */
static void func_000ED058(char *w, char *cam, char *prm)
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
static void func_000ED110(SpringPos *w, float *prm, int on, s128 *pos)
{
    char one;

    set_param_double_spring_interp_common(w->spring, prm[0], prm[2], prm[1], -1.0f);
    one = 1;
    if (w->state == 0) {
        /* The Original compares against the $a3 it loaded for the doit call. */
        register int k asm("$7") = 1;

        if (on == k) {
            ((IntOrQuad *)&w->state)->i = on;
            w->pos = *pos;
            ((void (*)(char *, s128 *))reset_double_spring_interp_cntrl3D)(w->spring, pos);
        }
    } else {
        if (on == one)
            w->pos = *pos;
        ((void (*)(char *, s128 *, int, int, float))doit_double_spring_interp_cntrl3D)(w->spring, &w->pos, 0, 1,
            D_0017B720);
    }
}

static inline float distXZSq(float *a, float *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

/* Keeps the direction to a found point while it is in range. */
static void func_000ED1F8(Seeker *s, float *range, char *g)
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
    vecSub(dir.f, s->pos.f, pos.f);
    vecNormalize(dir.f, dir.f);
    if (GAMEUTIL_is_yaw_pitch_get_direction(dir.f) == 1) {
        s->found = 1;
        s->dir.q = dir.q;
        *(int *)(g + 0x18C8) = 1;
    }
}

/* Position of the object to look at. */
static int func_000ED2E8(s128 *out, char *p)
{
    char *cls = GetLayoutClass(*(void **)(p + 0x128));
    if (cls == 0) {
        return 0;
    }
    *out = **(s128 **)(cls + 0x134);
    return 1;
}

/* Unwinds the game mode changes of an animation. */
static void func_000ED330(char *p)
{
    while (*(int *)(p + 0x80) != 0) {
        if (*(int *)(p + 0x80) > 0) {
            gameModeCls(1);
            *(int *)(p + 0x80) -= 1;
        } else {
            gameModeSet(1);
            *(int *)(p + 0x80) += 1;
        }
    }
}

/* Picks up a newly booted main animation. */
static int func_000ED3A0(char *c, void *unused)
{
    void *cur = *(void **)(c + 0x90);
    int r = 0;

    if (cur == 0) {
        void *anim = *(void **)(c + 0xF8);

        if (anim != 0) {
            boot_camera_lws_animation_by_script(anim);
            *(void **)(c + 0x90) = get_main_type_camera_lws_animation();
            return 1;
        }
    }
    return r;
}

/* Whether a camera mode is one of 2, 3, 7 or 8. */
static int func_000ED400(int kind)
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
static void func_000ED440(char *w, int start)
{
    void *pkg;

    if (start == 1)
        *(int *)(w + 0x88) = start;
    if (*(void **)(w + 0x90) == 0)
        *(int *)(w + 0x88) = 0;
    if (*(int *)(w + 0x88) == 1) {
        pkg = GAMEUTIL_get_segment_num_and_data(0, get_camera_lws_animation_param(*(void **)(w + 0x90)) + 0x14);
        if (pkg != 0) {
            if (bgmDemoPackagePreload(pkg) == 1) {
                bgmDemoPackagePlay(pkg);
                *(int *)(w + 0x88) = 0;
                if (start == 0)
                    scriptIntrSignal(ScrIntrDef_DEMO_CONTINUE);
            } else if (start == 1) {
                scriptIntrSignal(ScrIntrDef_DEMO_PAUSE);
            }
        } else {
            *(int *)(w + 0x88) = 0;
        }
    }
}

/* Collision check from one point to another, then back. */
static int func_000ED530(void *out, s128 *from, s128 *to, void *x, void *e)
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
