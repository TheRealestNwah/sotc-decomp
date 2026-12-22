#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern float D_0017B720;
extern char *get_game_camera(void *);
extern int act_camera_cutout_game_camera_param_manager(char *, char *);
extern int CAM_act_warp_camera_warp_cntrl(void *, void *, void *, float, float);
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
        float yaw = F(0xF30);
        float pitch = F(0xF34);

        if (*(int *)&prm[4] == 2)
            yaw = *(float *)(cam + 0x30);
        GAMEUTIL_get_direction_by_yaw_pitch(&dir, yaw, pitch);
        CAM_get_camera_position_by_look_at(&posi, &dir, *(float *)(cam + 0x38), s + 0xB0);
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
        CAM_doit_camera_warp_cntrl(warp, s, F(0xF30), F(0xF34),
                                   prm[7] * get_mode_common_data_filter_base_dist_to_look_at(s), D_0017B720);
    }
}
