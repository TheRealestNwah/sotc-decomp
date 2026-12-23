#ifndef GAMECORE_CAMERA_COMMON_H
#define GAMECORE_CAMERA_COMMON_H

#include "common.h"
#include "gamecore/camera_default_angle.h"

/* GAMECORE camera common code (src/xff/GAMECORE/camera_common.c). Names of fields and types are descriptive; a field
 * named xNN is at offset 0xNN and its meaning is unknown. */

/* Aim angle rotation control, for yaw (pitch == 0) or pitch. */
typedef struct {
    int pitch;
    int active;
    int done;
    float maxVel; /* negative: not clipped */
    int shortest;
    float high;
    float low;
    int clip;
    int busy;
    char ratio[0x20];
} AimRot;

typedef struct {
    int state; /* 0 idle, 1 active, 2 releasing */
    float yawAngle;
    float pitchAngle;
    AimRot yaw;
    AimRot pitch;
    float x94;
    float x98;
} ViewCut;

typedef struct {
    int id;
    float dist;
    float time;
} ObstacleSlot;

typedef struct {
    ObstacleSlot slot[1];
    int growing;
    float max;
} ObstacleWork;

typedef struct {
    char pad000[0x30];
    char x30[0x10];
    char x40[0x20];
    CameraVec x60;
    CameraVec x70;
    CameraVec x80;
    char spring90[0x20];
    int xB0;
    char pad0B4[0xC];
    CameraVec xC0;
    char lookD0[0x54];
    char aim124[0x10];
    char aim134[0x10];
    int x144;
    char pad148[0x8];
    CameraVec x150;
    char spring160[0x10];
    char pad170[0xC];
    float x17C;
    float x180;
    char x184[0x1C];
    CameraVec x1A0;
    CameraVec x1B0;
} TargetOffset;

/* What func_000DDAC0 fills in for the target offset. */
typedef struct {
    float x0[4];
    int x10;
    float x14;
    int kind;
    float x1C[4];
    int x2C;
    s128 pos;
} TargetDesc;

typedef struct {
    int x0;
    float x4;
    float x8;
    int xC;
    float x10;
    float x14;
    float x18;
    int x1C;
    float x20;
    int x24;
    int x28;
    int x2C;
    float x30;
    float x34;
    float x38;
    float x3C;
} WarpCntrl;

typedef struct {
    CameraVec x0;
    CameraVec x10;
    CameraVec x20;
    CameraVec x30;
    float x40;
    float x44;
} BaseLookAt;

typedef struct {
    float x0;
    float x4;
    float x8;
    int xC;
    float x10;
    float x14;
    float x18;
    float x1C;
    float x20;
    float x24;
} RegionParam;

typedef struct {
    char pad0[0x2C];
    int x2C;
    s128 x30;
} NoiseWork;

typedef struct {
    char pad0[0xA8];
    int enabled;
} CameraSettings;

typedef struct FollowRotationParameter {
    int x0[2];
    float ratio;
    float duration;
} FollowRotationParameter;

typedef struct {
    char pad0[0x2D20];
    FollowRotationParameter *mode2;
    char pad2D24[0x2DE0 - 0x2D24];
    FollowRotationParameter *mode3;
    char pad2DE4[0x2ED0 - 0x2DE4];
    FollowRotationParameter *mode4;
    char pad2ED4[0x2FF0 - 0x2ED4];
    FollowRotationParameter *mode5;
    char pad2FF4[0x3120 - 0x2FF4];
    FollowRotationParameter *mode6;
} FollowRotationParams;

typedef struct {
    char pad0[0x178];
    unsigned long x178_0 : 6;
    unsigned long reset : 2;
    char pad2[0x14F];
    void *motion;
} MotionCam;

typedef struct {
    CameraVec x, y, z;
} CameraAxes;

typedef struct {
    char pad0[0x44];
    float x44;
    float x48;
} CamSub;

/* A motion kind's camera parameters (0xDC bytes), copied whole. */
typedef struct {
    int x0[0x1A];
    unsigned int x68; /* bits 28-31: motion kind flags */
    unsigned int x6C;
    int x70[0x1B];
} MotionParam;

/* The camera target control. */
typedef struct {
    void *obj;
    int changed;
    char ratio[0x20];
    int prevValid;
    MotionParam prev;
    int outValid;
    MotionParam out;
    MotionParam *kind;
    MotionParam cur;
    void *riding;
    char record[0x10];
} CameraTarget;

/* The target visibility control. */
typedef struct {
    char filter[0x30];
    int x30;
    char status[0x10];
    int state; /* 0: visible */
    char pad48[0x8];
    char collision[0x60];
    char collision2[0x60];
    char ratio[0x20];
    int returning;
} TargetVisibility;

typedef struct {
    char ratio[0x20];
    char value[0xC];
} FollowRatio;

typedef struct {
    char ratio0[0x20];
    char ratio20[0x20];
    char ratio40[0x20];
    FollowRatio axis[6];
    char pad168[0x8];
    CameraVec x170;
    CameraVec x180;
    CameraVec x190;
    float x1A0;
    float x1A4;
    float x1A8;
    float x1AC;
    float x1B0;
    float x1B4;
    float x1B8;
    char pad1BC[0x4];
    char spring[0x40];
    CameraVec x200;
} FollowRot;

typedef struct {
    CameraVec pos;
    CameraVec target;
    float x20;
    float x24;
    float x28;
} CameraBaseData;

void CAM_get_base_space_posi_and_axisXYZ(CameraVec *posi, CameraVec *axisX, CameraVec *axisY, CameraVec *axisZ,
                                         int type, int sheet, void *objArg, int node, int arg8, int arg9, int camId,
                                         int stab);
int CAM_get_warp_position(s128 *out, void *dynOut, s128 *pos, void *a3, void *a4, void *a5, void *a6, void *a7,
                          float f0, float f1, int mode);
void CAM_get_interp_cam_and_look_at_posi(CameraVec *outCam, CameraVec *outLook, CameraVec *cam0, CameraVec *cam1,
                                         CameraVec *look0, CameraVec *look1, int flag, float ra, float rb);
void CAM_get_safety_cam_and_look_at_posi(void *out, s128 *cam, s128 *look, s128 *src, char *cm, void *col, int mode);
float CAM_doit_aim_angle_rot(AimRot *w, int mode, float cur, float center, float a2, float width, float velA,
                             float velB, float range, float expo, float dt);
int CAM_doit_subjective_target_visibility_and_update_cam_data(TargetVisibility *c, int a1, char *p2, int a3, int t0,
                                                              int t1, float f12, float f13);
void CAM_reset_target_offset(TargetOffset *p);
void CAM_doit_target_offset(TargetOffset *ctl, char *cam, int a2, int a3, float f);
void CAM_doit_post_update_new_camera_data_target_offset(TargetOffset *ctl, char *cam, int a2, void *col, float f);
void CAM_doit_view_cut_avoid_cntrl(int *w, char *ctx, char **pp, float dt);
void CAM_doit_obstacle_avoid_cntrl(ObstacleWork *w, void *cam, void *game, void *coll, float dt);
void CAM_constructor_follow_rot(FollowRot *c);
void setAspect(int unusedMode);
void *CAM_get_parent_obj_by_base_space(int type, void *sheet, void *obj, void *cam);
void CAM_shuffle_lws_base_space_target_boss_interest_axis_X(void);
float CAM_get_yaw_velocity(float a, float b, float target, float cur, float range, float exp);
float CAM_get_pitch_velocity(float a, float b, float target, float cur, float range, float exp);
int CAM_is_reach_aim_yaw(float *out, int dir, float a, float b, float c, float d);
int CAM_is_reach_aim_pitch(float *out, int dir, float start, float unused, float pitch, float aim);
float CAM_near_to_aim_yaw(int *direction, float from, float step, float aim);
float CAM_near_to_aim_pitch(int *direction, int clip, float from, float step, float aim, float high, float low);
void CAM_get_camera_position_by_look_at(float *pos, float *dir, float *look_at, float dist);
int CAM_get_camera_space_axisXY(float *x, float *y, float *dir, float rot);
int CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(float *out, int flag, float *dir, float *pos, float *eye,
                                                        float rotX, float rotY, float len);
float CAM_get_interp_ratio_by_time(int mode, float a, float b, float t, float bias);
int CAM_act_ray_check_for_camera(void *out, void *a, void *b, void *c, void *d, void *e);
void CAM_add_plane_offset_in_position(float *out, float *pos, float *dir, float scale);
void CAM_get_mul_ratio_offset_per_axis(float *out, float *v, float *x, float *y, float *z, float xp, float xm,
                                       float yp, float ym, float zp, float zm);
void CAM_copy_camera_base_data(void *arg0, void *arg1);
void CAM_set_all_camera_base_data(CameraBaseData *d, CameraVec *pos, CameraVec *target, float x20,
                                  float x24, float x28);
void CAM_interp_reset_aim_rot_common(AimRot *arg0);
void CAM_set_clip_max_rot_vel_aim_rot_common(AimRot *p, float f);
void CAM_set_yaw_shortest_rot_flag_aim_rot_common(AimRot *arg0, int arg1);
void CAM_set_interp_param_aim_rot_common(AimRot *p, float start, float duration);
void CAM_set_interp_param_extend_aim_rot_common(AimRot *p, float a, float b, float c);
int CAM_is_inside_of_stop_region_aim_rot_common(AimRot *arg0);
void CAM_init_aim_angle_rot(AimRot *r, int target);
void CAM_reset_aim_angle_rot(AimRot *object);
int CAM_is_inside_of_region_aim_angle_rot(float *first, float *second, int *mode, float value, float center,
                                          float width);
void CAM_constructor_target(CameraTarget *t, void *a);
void CAM_destructor_target(CameraTarget *target);
void CAM_doit_target(CameraTarget *cn, void *obj, float dt);
int CAM_is_motion_kind_change_target(CameraTarget *arg0);
float CAM_get_motion_kind_interp_timer_target(CameraTarget *object);
float CAM_get_motion_kind_interp_ratio_target(CameraTarget *object);
int CAM_motion_kind_is_look_around_motion_target(CameraTarget *arg0);
int CAM_motion_kind_act_auto_yaw_rot_target(CameraTarget *arg0);
int CAM_motion_kind_is_accept_auto_rot_motion_target(CameraTarget *arg0);
unsigned int CAM_motion_kind_is_accept_follow_rot_motion_target(CameraTarget *arg0);
int CAM_get_motion_kind_follow_rot_axis_attr_target(int *camera);
int CAM_motion_kind_is_mode_lock_target(CameraTarget *arg0);
long CAM_motion_kind_get_interest_dir_reset_attr_target(MotionCam *cam);
void CAM_set_target_display_flag(int *t, int on);
int CAM_get_target_obj(int *arg0);
int CAM_get_target_riding_obj(CameraTarget *arg0);
int CAM_get_ground_contact_obj(int *p);
int CAM_is_target_float(CameraTarget *camera, int count);
int CAM_is_target_fast_moving(CameraTarget *camera);
void CAM_constructor_target_visibility(TargetVisibility *c);
void CAM_doit_objective_target_visibility(TargetVisibility *ctx, void *from, char *cam, void *arg, void *to);
int CAM_is_visible_now_target_visibility(TargetVisibility *arg0);
int CAM_is_return_cam_posi_target_visibility(TargetVisibility *arg0);
void CAM_init_camera_warp_cntrl(WarpCntrl *arg0, int arg1, int arg2, int arg3);
void CAM_reset_camera_warp_cntrl(WarpCntrl *work);
void CAM_doit_camera_warp_cntrl(void *a, void *b, float p, float q, float r, float t);
int CAM_act_warp_camera_warp_cntrl(WarpCntrl *w, float x, float y, int unused, int manager);
void CAM_set_invisible_warp_apply_range_camera_warp_cntrl(WarpCntrl *p, float f1, float f2);
void CAM_act_warp_order_camera_warp_cntrl(WarpCntrl *arg0);
void CAM_reset_view_cut_avoid_cntrl(ViewCut *p, int mode);
float CAM_get_update_yaw_by_view_cut_avoid_cntrl(ViewCut *control, void *unused, char **parameters, float from,
                                                 float aim, float delta);
float CAM_get_update_pitch_by_view_cut_avoid_cntrl(ViewCut *control, char *camera, char **parameters, float from,
                                                   float aim, float delta);
int CAM_is_acting_view_cut_avoid_cntrl(int *arg0);
void CAM_set_param_view_cut_avoid_cntrl(ViewCut *p, float f1, float f2);
void CAM_reset_obstacle_avoid_cntrl(ObstacleWork *pa0);
int CAM_is_need_obstacle_avoid_ofst(char *p);
int CAM_act_avoid_rot_obstacle_avoid_cntrl(char *camera, CameraSettings **context);
int CAM_is_use_obstacle_target_ofst_interp_coe(float fparg0, float fparg1);
void CAM_constructor_base_look_at(BaseLookAt *p);
void CAM_doit_base_look_at(void *a, void *b, void *cam, void *d, float t);
void CAM_constructor_look_at_spring(char *c);
void CAM_doit_look_at_spring(void *a, int *b, void *c, float f);
void CAM_reset_mode_ratio_follow_rot(FollowRot *control, int mode, FollowRotationParams *parameters);
void CAM_doit_follow_rot(FollowRot *c, void *b, void *d, float t);

#endif /* GAMECORE_CAMERA_COMMON_H */
