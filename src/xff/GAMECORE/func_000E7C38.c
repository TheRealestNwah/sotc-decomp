#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern float D_0017B720;
extern char *get_game_camera(void *);
extern int act_camera_cutout_game_camera_param_manager(char *, char *);
extern int CAM_act_warp_camera_warp_cntrl(void *, float, float, void *, void *);
extern void CAM_init_camera_warp_cntrl(void *, int, int, int);
extern void CAM_doit_camera_warp_cntrl(void *, void *, float, float, float, float);
extern void reset_pitch_rot_cntrl_camera_target_approach(void *);
extern void func_000E7758(char *, char *, void *);
extern void CAM_init_aim_angle_rot(void *, int);
extern void CAM_get_safety_cam_and_look_at_posi(void *, void *, void *, void *, void *, void *, int);
extern void CAM_get_camera_position_by_look_at(void *, void *, float, void *);
extern void CAM_doit_subjective_target_visibility_and_update_cam_data(void *, void *, void *, void *, void *, void *,
                                                                      float, float);
extern void CAM_doit_post_update_new_camera_data_target_offset(void *, void *, void *, void *, float);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern int GAMEUTIL_is_diff_nearly_equal_zero3D(void *, void *, float);
extern float get_camera_collision_data_base_filter_radius(float, float, float);
extern void GetCollisionDBRegion(void *, float *, void *, void *, float);
extern void *get_camera_move_collision_group(void *);
extern void *CAM_get_target_riding_obj(void *);
extern void create_camera_collisionDB(void *, void *, void *, void *, int, void *, void *, float, float, float);
extern void *get_cur_camera_target(void *);
extern char *GetLayoutClass(void *);
extern int get_camera_collision_data(void *, void *, void *, void *, void *, void *, void *, void *, int, int, void *,
                                      float, float, float);
extern float get_mode_common_data_filter_base_dist_to_look_at(void *);

extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int memset(void *, int, int);
extern void CAM_set_invisible_warp_apply_range_camera_warp_cntrl(void *, float, float);
extern int CAM_is_visible_now_target_visibility(void *);
extern int CAM_is_return_cam_posi_target_visibility(void *);
extern int is_safety_camera_default_angle(void *);
extern void CAM_reset_view_cut_avoid_cntrl(void *, int);
extern float CAM_get_update_yaw_by_view_cut_avoid_cntrl(float, float, float, void *, void *, void *);
extern float CAM_get_update_pitch_by_view_cut_avoid_cntrl(void *, float, float, float, void *, void *);
extern void func_000ECED0(float *, float *, char *, char *, char *);
extern void func_000ED058(char *, char *, char *);

#define F(o) (*(float *)(s + (o)))
#define I(o) (*(int *)(s + (o)))

static inline void setCollisionResult(char *s)
{
    I(0x1830) = I(0x17B0);
    if (I(0x17B0) == 1 && I(0x17BC) != 1 && I(0x17B8) == 0)
        I(0x1834) = 0;
    else
        I(0x1834) = 1;
    I(0x1838) = I(0x17BC);
}

static inline void updateNewBase(char *s, char *out, void *arg)
{
    char *game = get_game_camera(arg);

    CAM_doit_subjective_target_visibility_and_update_cam_data(s + 0x520, out, s, out, s + 0xF0, arg,
                                                              *(float *)(out + 0x38), D_0017B720);
    CAM_doit_post_update_new_camera_data_target_offset(s + 0x1030, s, game, arg, D_0017B720);
    setCollisionResult(s);
}

static inline void getRegion(void *region, float *radius, void *from, void *to, float r)
{
    GetCollisionDBRegion(region, radius, from, to, r);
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

    memset(yawDiff, 0, 8);
    yaw[0] = yaw[1] = yaw0;
    memset(pitchDiff, 0, 8);
    pitch[0] = pitch[1] = pitch0;
    vis = s + 0x520;
    warp = s + 0x1840;
    avoid = 0;
    CAM_set_invisible_warp_apply_range_camera_warp_cntrl(warp, *(float *)(prm + 0x28), *(float *)(prm + 0x54));
    w = CAM_act_warp_camera_warp_cntrl(warp, *(float *)(prm + 0x7C), *(float *)(prm + 0x80), s, arg);
    if (CAM_is_visible_now_target_visibility(vis) == 0 && ({
            safe = is_safety_camera_default_angle(s + 0x730);
            one = 1;
            __asm__("" : "+r"(one));
            safe == one;
        })) {
        avoid = one;
        *(float *)(prm + 0x10) = F(0xF30);
        *(float *)(prm + 0x14) = F(0xF34);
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

        yaw[1] = CAM_get_update_yaw_by_view_cut_avoid_cntrl(yaw0, *(float *)(prm + 0x10), D_0017B720, cut, s, view);
        pitch[1] = CAM_get_update_pitch_by_view_cut_avoid_cntrl(cut, pitch0, *(float *)(prm + 0x14), D_0017B720, s, view);
    }
    *(int *)(prm + 0x84) = selectYaw((float *)(cam + 0x30), yaw, yawDiff, yaw0, 2);
    *(int *)(prm + 0x88) = selectPitch((float *)(cam + 0x34), pitch, pitchDiff, pitch0, 2);
    if (*(int *)(prm + 0x84) == 1 || *(int *)(prm + 0x88) == 1) {
        GAMEUTIL_get_direction_by_yaw_pitch(cam + 0x20, *(float *)(cam + 0x30), *(float *)(cam + 0x34));
        CAM_get_camera_position_by_look_at(cam, cam + 0x20, *(float *)(cam + 0x38), cam + 0x10);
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
    I(0x18C0) = *(int *)(g + 0x88);
    F(0x18C4) = *(float *)(g + 0x8C);
    if (avoid == 1) {
        I(0xF38) = *(int *)(prm + 0x84);
        I(0xF3C) = *(int *)(prm + 0x88);
    }
}
