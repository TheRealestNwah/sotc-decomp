#ifdef NONMATCHING
/* Parked at 2 differing words: in the second view-cut call the Original sets $f12 (pitch)
   before the $f14 load and $a2 after it; ours sets $a2 first. Permuter can't parse the
   register pins; a barrier sweep found nothing. */
typedef int s128 __attribute__((mode(TI)));

extern float D_0017B720;
extern int CAM_act_warp_camera_warp_cntrl(void *, float, float, void *);
extern int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool(void);
extern int GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool(void);
extern float GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float(void);
extern void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(void *, int);
extern void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(void *, int);
extern void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *, float);
extern void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *, float);
extern void set_base_yaw_nico_yaw_pitch_cntrl(void *, float);
extern void set_base_pitch_nico_yaw_pitch_cntrl(void *, float);
extern void doit_nico_yaw_pitch_cntrl(void *, float, float);
extern void begin_nico_yaw_pitch_cntrl(void *, float, float);
extern float get_merge_yaw_nico_yaw_pitch_cntrl(void *);
extern float get_merge_pitch_nico_yaw_pitch_cntrl(void *);
extern int CAM_is_visible_now_target_visibility(void *);
extern int CAM_is_return_cam_posi_target_visibility(void *);
extern void CAM_reset_view_cut_avoid_cntrl(void *, int);
extern int is_safety_camera_default_angle(void *);
extern char *get_game_camera(void *);
extern float CAM_get_update_yaw_by_view_cut_avoid_cntrl(void *, void *, void *, float, float, float);
extern float CAM_get_update_pitch_by_view_cut_avoid_cntrl(void *, void *, void *, float, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);
extern float get_camera_collision_data_base_filter_radius(float, float, float);
extern void GetCollisionDBRegion(void *, void *, void *, void *, float);
extern void *get_camera_move_collision_group(void *);
extern void *CAM_get_target_riding_obj(void *);
extern void create_camera_collisionDB(void *, void *, void *, void *, int, void *, void *, float, float, float);
extern void *get_cur_camera_target(void *);
extern char *GetLayoutClass(void *);
extern void get_camera_collision_data(void *, void *, void *, void *, void *, void *, void *, void *, int, int, void *,
                                      float, float, float);
extern int GAMEUTIL_is_diff_nearly_equal_zero3D(void *, void *, float);
extern void GAMEUTIL_get_yaw_pitch_by_direction(void *, void *, void *);
extern void CAM_doit_subjective_target_visibility_and_update_cam_data(void *, void *, void *, void *, void *, void *,
                                                                     float, float);
extern void CAM_doit_post_update_new_camera_data_target_offset(void *, void *, void *, void *, float);
extern void CAM_doit_camera_warp_cntrl(void *, void *, float, float, float, float);

typedef union { s128 q; float f[4]; int i[4]; } U4;

#define F(o) (*(float *)(s + (o)))
#define I(o) (*(int *)(s + (o)))
#define Q(o) (*(s128 *)(s + (o)))

static inline void vecSub(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float vecLength(void *v)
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
    w = CAM_act_warp_camera_warp_cntrl(warp, (*(float **)g)[0x22], -1.0f, s);
    yaw0 = F(0xD0);
    pitch0 = F(0xD4);
    set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_reverse_cntrlLR_bool());
    yaw = yaw0;
    set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_reverse_cntrlUD_bool());
    pitch = pitch0;
    set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(nico, GAMEUTIL_get_game_camera_free_mode_angle_vel_ratio_float());
    vis = s + 0x520;
    set_base_yaw_nico_yaw_pitch_cntrl(nico, yaw);
    set_base_pitch_nico_yaw_pitch_cntrl(nico, pitch);
    doit_nico_yaw_pitch_cntrl(nico, -F(0xC), -F(0x10));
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
                yaw = CAM_get_update_yaw_by_view_cut_avoid_cntrl(vc, ss, gc, y, F(0xF30), *dp);
            }
        }
        pitch = CAM_get_update_pitch_by_view_cut_avoid_cntrl(vc, s, gc, pitch, F(0xF34), *dp);
        ok = 1;
    } else {
        CAM_reset_view_cut_avoid_cntrl(s + 0x16B0, 0);
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_yaw_and_yaw(yaw0, yaw), 0.0001f)) {
        changed = 1;
        F(0xD0) = yaw;
        if (ok == changed)
            I(0xF38) = changed;
    }
    if (!GAMEUTIL_is_nearly_equal_zero(GAMEUTIL_get_difference_pitch_and_pitch(pitch0, pitch), 0.0001f)) {
        changed = 1;
        F(0xD4) = pitch;
        if (ok == changed)
            I(0xF3C) = changed;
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
    CAM_doit_subjective_target_visibility_and_update_cam_data(vis, out, s, out, (s + 0xF0), arg, *(float *)(out + 0x38),
                                                           D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    I(0x1830) = I(0x17B0);
    if (I(0x17B0) == 1 && I(0x17BC) != 1 && I(0x17B8) == 0)
        I(0x1834) = 0;
    else
        I(0x1834) = 1;
    I(0x1838) = I(0x17BC);
    CAM_doit_camera_warp_cntrl(warp, s, -1.0f, -1.0f, -1.0f, D_0017B720);
}
#endif
