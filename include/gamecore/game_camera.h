#ifndef GAMECORE_GAME_CAMERA_H
#define GAMECORE_GAME_CAMERA_H

#include "common.h"
#include "vu0.h"
#include "gamecore/game_camera_param.h"

typedef struct CamSeg {
    int pad0;
    int place;
    int sub;
    int padC;
    int layout;
    int pad14;
    long f18;
    char pad20[4];
    int type;
    int pad28;
    int kind;
    int pad30;
    unsigned int cond;
    char pad38[0x10];
} CamSeg;

typedef struct CamCond {
    int place;
    int sub;
    int layout;
    int count;
    void *obj[3];
    int type[3];
    int kind[3];
    char *etc;
    int t2;
} CamCond;

typedef struct CamPlaceEnt {
    long mask;
    float w;
    int padC;
} CamPlaceEnt;

typedef struct { u_long128 a, b, c; float x, y, z; } Sp;

typedef int s128 __attribute__((mode(TI)));

/* Union member accesses get alias set 0, keeping the int load of the mode
   ordered against the quadword copies as in the Original. */
typedef union { float f; int i; s128 q; } UQ;

typedef struct { float f[4]; } __attribute__((aligned(16))) FVec4;

typedef union { s128 q; float f[4]; } __attribute__((aligned(16))) V4;

typedef struct {
    V4 q0;
    V4 q1;
    V4 q2;
    float yaw;
    float pitch;
    float z;
} Blk;

typedef union { s128 q; float f[4]; } Vec4;

typedef union { s128 q; float f[4]; int i[4]; } U4;

typedef union { int i; float f; } UI;

typedef struct {
    U4 dir;
    UI yaw;
    UI pitch;
    UI on0;
    UI on1;
    float dist;
    float ang0[3];
    float b[8];
    float ang1[3];
    float d[8];
    float e;
    float f;
    UI g;
    UI h;
} CamModeParam;

typedef float FVEC[4] __attribute__((aligned(16)));

typedef struct {
    U4 dir;
    float yaw;
    float pitch;
    UI on0;
    UI on1;
    float dist;
    float ang0[3];
    float b[8];
    float ang1[3];
    float d[8];
    float e;
    float f;
    UI g;
    UI h;
} CamModeParamF;

typedef struct {
    char pad0[0x10];
    unsigned int f0 : 6;
    unsigned int b6 : 1;
    unsigned int b7 : 1;
    unsigned int b8 : 1;
    unsigned int b9 : 1;
    unsigned int b10 : 1;
    unsigned int rest : 21;
    char pad14[0xC];
    float f20, f24, f28, f2C, f30, f34, f38;
    char pad3C[0x10];
    int f4C;
    char f50[0x34];
    int f84;
    float f88;
    char pad8C[8];
    int f94;
    int f98;
    float f9C, fA0, fA4, fA8, fAC, fB0;
    unsigned int fB4;
    int fB8;
} LwsParam;

typedef union { int i; float f; char *p; } W;

typedef struct { char pad0[0x9C]; W w[0x19]; } CamWork;

typedef union { float f; char *p; } FloatOrPtr;

typedef struct { float x, y, z, w; } __attribute__((aligned(8))) V;

typedef struct {
    s128 q;
} Quad;

typedef struct {
    Quad pos;
    Quad target;
    Quad up;
    float roll;
    float fov_offset;
    float dist;
} ModeCommonCameraData;

typedef union { s128 q; float f[4]; } CameraWord;

typedef struct { int a; int b; int c; int d; int e; } CameraEtcFlags;

typedef union { float f; int i; } FU;

typedef struct Seg {
    int a;
    struct Seg *self;
} Seg;

typedef struct {
    char pad0[0x10];
    Seg seg0;
    char pad18[0x7C];
    Seg seg1;
    char pad9C[4];
    Seg seg2;
    char padA8[0xEC];
} CommonParam;

typedef struct {
    char pad0[0xC];
    int num;
    CommonParam *params;
} CommonParamManager;

typedef struct {
    char pad0[0x10];
    Seg seg[7];
} SegGroup;

typedef struct {
    char pad0[0xC];
    int num;
    SegGroup *groups;
} SegManager;

typedef struct { char pad[0x8C]; int x8C; int x90; } Cam;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) XYZW;

typedef struct { char pad[0x80]; int x80; } Demo;

/* Copies self+0xD0/D4 into a 16-byte vector for reset_double_spring_interp_cntrl3D
 * after aim/warp init. The vector is passed by value (EABI hands it over by
 * reference to a caller-made copy); the brace initializer gives the Original's
 * store order. */
typedef struct { float x, y; int z; float w; } __attribute__((aligned(8))) VecXYIW;

typedef int qword __attribute__((mode(TI)));

typedef union { qword q; float v[4]; } QVec4;

typedef struct { char pad[0x250]; float x250; } CamSpring;

/* The state store goes through a union so gcc can't move it past the 128-bit copy
   (strict aliasing), as in the Original. */
typedef union {
    int i;
    s128 q;
} IntOrQuad;

typedef struct {
    int state;
    char pad4[0xC];
    s128 pos;
    char spring[1];
} SpringPos;

typedef struct {
    int state;
    char pad4[0x50 - 4];
    Vec4 pos;
    int found;
    char pad64[0x70 - 0x64];
    Vec4 dir;
} Seeker;

extern void *GAMEUTIL_get_player_obj(void);
extern void *get_main_type_camera_lws_animation(void);
extern char *get_camera_lws_animation_param(int);
extern int bossStatGetActiveBoss(void);
extern void end_camera_lws_animation_by_paramID(int);
extern void boot_camera_lws_animation_by_script(int);
extern void sePlaySystemSound(int);
extern int BossStatus_SNAKE_C;
extern int BossStatus_NARGA;
extern int SeList_beep_test;
extern struct { char pad[0x330]; int btnA; int pad334; int btnB; } gcGlobalVar;
extern struct { int on; int pad4; int trg; } padManagerData;
extern void constructor_camera_etc_condition(void *);
/* The camera state inside a game camera (at 0x1370). xNNN fields are not understood yet. */
typedef struct CameraWork {
    char pad000[0x4];
    int x004;
    int x008;
    char x00C[0x8];
    char x014[0x4C];
    char x060[0x20];
    char x080[0x18];
    float x098;
    char pad09C[0x4];
    Vec4 x0A0;
    Vec4 x0B0;
    char x0C0[0x10];
    float x0D0;
    float x0D4;
    char pad0D8[0x8];
    Vec4 x0E0;
    Vec4 x0F0;
    char x100[0x10];
    char x110[0x4];
    char x114[0xC];
    char x120[0x40];
    char x160[0x40];
    float x1A0;
    char x1A4[0x24];
    char x1C8[0x40];
    char x208[0x20];
    int x228;
    float x22C;
    float x230;
    float x234;
    float x238;
    char x23C[0x2E4];
    char x520[0x140];
    char x660[0x40];
    char x6A0[0x90];
    char x730[0x40];
    float x770;
    float x774;
    char pad778[0x7A8];
    char xF20[0x10];
    float xF30;
    float xF34;
    int xF38;
    int xF3C;
    char xF40[0x80];
    char xFC0[0x50];
    Vec4 x1010;
    char pad1020[0x10];
    char x1030[0x80];
    char x10B0[0x140];
    char x11F0[0x80];
    char x1270[0x1D0];
    char x1440[0x60];
    char x14A0[0x210];
    char x16B0[0x9C];
    char x174C[0x14];
    char x1760[0x50];
    int x17B0;
    char pad17B4[0x4];
    int x17B8;
    int x17BC;
    char pad17C0[0x40];
    char x1800[0x14];
    char x1814[0x14];
    float x1828;
    int x182C;
    int x1830;
    int x1834;
    int x1838;
    char pad183C[0x4];
    char x1840[0x80];
    int x18C0;
    int x18C4;
    int x18C8;
    char pad18CC[0x4];
} CameraWork;

/* A game camera. xNNN fields are not understood yet. */
typedef struct GameCamera {
    int x000;
    int x004;
    char pad008[0x8];
    char x010[0x40];
    char x050[0x1310];
    int x1360;
    int x1364;
    char pad1368[0x8];
    CameraWork x1370;
    int x2C40;
    char x2C44[0xDC];
    char x2D20[0xC0];
    char x2DE0[0xF0];
    char x2ED0[0x120];
    char x2FF0[0x120];
    int x3110;
    int x3114;
    void *x3118;
    char pad311C[0x4];
    char x3120[0x150];
    char x3270[0x270];
    char x34E0[0x270];
    char x3750[0x10];
} GameCamera;

void constructor_game_camera_param_manager(void *arg0);
extern void constructor_camera_pause_rise(void *);
int get_interp_game_camera_param_game_camera_param_manager(int arg0);
extern float D_0017B720;
extern void GAMEUTIL_get_1p_right_analog_input(float *, float *);
extern void *get_cur_camera_target(void *);
extern void CAM_doit_target(char *, void *, char *, char *, void *, float);
extern void CAM_doit_objective_target_visibility(char *, char *, char *, char *, void *);
extern void doit_camera_place_status(char *, char *, void *, float);
extern void doit_camera_view_angle_cntrl(char *, char *, int, float);
extern void doit_camera_final_update(char *, char *, char *, void *, float);
int act_camera_cutout_game_camera_param_manager(int *param, char *camera);
extern void SetCameraResetSw(int);
extern void GAMEUTIL_constructor_col_plane_info(void *);
extern int D_0017B72C;
extern int D_0017B730;
extern int D_0017B734;
extern int CAM_motion_kind_get_interest_dir_reset_attr_target(void *);
extern int CAM_motion_kind_is_look_around_motion_target(void *);
extern void *CAM_get_target_obj(void *);
extern int CheckSwordIndicateAimPoint(void *);
extern int GAMEUTIL_get_boss_interest_position(float *, int);
extern void *GAMEUTIL_get_horse_obj(void);
extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int GAMEUTIL_is_push_or_down_1p_button(int, int);
extern int *GetPlayerControlButtonContext(void);
extern void *get_fixed_point_type_camera_lws_animation(void);
extern int SCameraModeConditionParam_INSURANCE[];
extern int get_manage_obj_status_camera_place_status(char *);
extern void doit_camera_etc_condition(char *, char *, void *, float);
void reset_game_camera_param_update_data_manager(UpdManager *m, int n);
void set_update_data_game_camera_param_update_data_manager(CameraParamUpdateDataManager *mgr, int index, int mode,
    int a, int b, float value);
extern int get_place_status_camera_place_status(char *);
extern CamSeg *get_mode_condition_segment_camera_place_status(int *, int, char *);
extern void *GetCharacterClass(void *);
extern int get_hit_camera_region_camera_place_status(void *);
extern int is_parent_obj_boss_camera_region(int);
extern void *get_manage_obj_camera_place_status(void *);
extern int is_pass_camera_etc_condition(unsigned int, void *);
int is_already_set_game_camera_param_update_data_manager(void *arg0, int arg1);
extern char *get_game_camera(void *);
extern void CAM_reset_mode_ratio_follow_rot(void *, int, void *);
extern s128 ZeroPoint;
extern Quad ZUnitVector;
extern s128 ZeroVector;
void constructor_game_camera_mode_local_parameter(CameraModeLocal *p);
extern void constructor_double_spring_interp_cntrl(void *, float);
extern void reset_double_spring_interp_cntrl(char *, float);
extern void constructor_camera_view_angle_cntrl(void *);
extern void CAM_constructor_target(void *, void *);
extern void CAM_constructor_target_visibility(void *);
extern void constructor_camera_target_lost_angle(void *);
extern void constructor_camera_target_approach(void *);
extern void constructor_camera_default_angle(void *);
extern void CAM_constructor_look_at_spring(void *);
extern void CAM_constructor_base_look_at(void *);
extern void CAM_reset_target_offset(void *);
extern void constructor_camera_dist_to_look_at(void *);
extern void init_camera_place_status(void *);
extern void CAM_constructor_follow_rot(void *);
extern void CAM_reset_view_cut_avoid_cntrl(void *, int);
extern void CAM_reset_obstacle_avoid_cntrl(void *);
extern void constructor_camera_final_update(void *);
extern void constructor_camera_collision_data(void *);
extern void doit_camera_target_lost_angle(void *, char *, char *, void *, float);
extern void doit_camera_target_approach(void *, char *, char *, void *, float);
extern void CAM_doit_base_look_at(void *, char *, char *, void *, float);
extern void doit_camera_dist_to_look_at(void *, char *, char *, void *, float);
extern void CAM_doit_look_at_spring(void *, char *, char *, void *, float);
extern void CAM_doit_obstacle_avoid_cntrl(void *, char *, char *, void *, float);
extern void doit_camera_default_angle(void *, char *, char *, void *, float);
extern void CAM_set_param_view_cut_avoid_cntrl(void *, float, float);
extern void CAM_doit_view_cut_avoid_cntrl(void *, char *, void *, float);
extern int CAM_get_camera_space_axisXY(void *, void *, void *, float);
extern float GAMEUTIL_get_spring_damp_offset(float, float, float, float, float, float, float, float, float);
extern int is_leave_camera_dist_to_look_at(void *);
extern int GAMEUTIL_get_offset_position_by_option_space(void *, void *, void *, int, void *, void *, void *);
extern void CAM_doit_target_offset(void *, void *, void *, int, float);
extern int GAMEUTIL_is_diff_nearly_equal_zero3D(void *, void *, float);
extern int CAM_doit_follow_rot(void *, void *, void *, float);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_increase_pitch(int *, float, float, float, float, int);
extern char *GAMEUTIL_get_parent_object(void *);
extern FVec4 YUnitVector;
extern void create_original_view_matrix(void *, void *, void *, void *);
extern void iosApplyRotMatrix(void *, void *, void *);
extern float iosGetACosfExact(float);
void drop_camera_cutout_flag_game_camera_param_manager(void *arg0);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float, float);
extern void CAM_init_camera_warp_cntrl(char *, int, int, int);
extern void CAM_get_safety_cam_and_look_at_posi(void *, void *, void *, void *, void *, void *, int);
extern void CAM_doit_subjective_target_visibility_and_update_cam_data(void *, void *, void *, void *, void *,
    void *, float, float);
extern void CAM_doit_post_update_new_camera_data_target_offset(void *, void *, void *, void *, float);
extern void CAM_doit_camera_warp_cntrl(void *, void *, float, float, float, float);
extern int CAM_act_warp_camera_warp_cntrl(void *, void *, void *, float, float);
extern void reset_pitch_rot_cntrl_camera_target_approach(void *);
extern void CAM_init_aim_angle_rot(void *, int);
extern float get_camera_collision_data_base_filter_radius(float, float, float);
extern void GetCollisionDBRegion(void *, float *, void *, void *, float);
extern void *get_camera_move_collision_group(void *);
extern void *CAM_get_target_riding_obj(void *);
extern void create_camera_collisionDB(void *, void *, void *, void *, int, void *, void *, float, float, float);
extern int get_camera_collision_data(void *, void *, void *, void *, void *, void *, void *, void *, int, int,
    void *, float, float, float);
float get_mode_common_data_filter_base_dist_to_look_at(CameraModeCommonData **mode);
extern int CAM_is_visible_now_target_visibility(void *);
extern int is_safety_camera_default_angle(void *);
extern int is_must_reach_normal_default_angle(char *, char *);
extern int CAM_motion_kind_is_accept_auto_rot_motion_target(char *);
extern int CAM_motion_kind_act_auto_yaw_rot_target(char *);
extern void CAM_interp_reset_aim_rot_common(char *);
extern void CAM_set_interp_param_extend_aim_rot_common(char *, float, float, float);
extern void CAM_set_interp_param_aim_rot_common(char *, float, float);
extern float CAM_doit_aim_angle_rot(char *, int, float, float, float, float, float, float, float, float, float);
extern float CAM_get_update_yaw_by_view_cut_avoid_cntrl(char *, char *, char *, float, float, float);
extern float CAM_get_update_pitch_by_view_cut_avoid_cntrl(void *, float, float, float, void *, void *);
extern int CAM_act_avoid_rot_obstacle_avoid_cntrl(char *, char *);
extern float act_pitch_rot_camera_target_approach(char *, float, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern void CAM_set_invisible_warp_apply_range_camera_warp_cntrl(void *, float, float);
extern int CAM_is_return_cam_posi_target_visibility(void *);
extern int GAMEUTIL_get_player_look_around_direction(void *, void *);
extern void set_param_double_spring_interp_common(char *, float, float, float, float);
extern void doit_double_spring_interp_cntrl3D(void *, void *, int, float);
extern void begin_nico_yaw_pitch_cntrl(void *, float, float);
extern void set_base_pitch_parameter_nico_yaw_pitch_cntrl(char *, int, float, float, float, float, float, float);
extern void set_base_yaw_parameter_nico_yaw_pitch_cntrl(char *, int, float, float, float, float, float, float);
extern void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(char *, float, float);
extern void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float, float, float,
    float, float, float);
extern void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float, float, float, float,
    float, float);
extern void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(char *, float, float, float, float);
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
extern float get_merge_yaw_nico_yaw_pitch_cntrl(void *);
extern float get_merge_pitch_nico_yaw_pitch_cntrl(void *);
extern void CAM_set_all_camera_base_data(void *, void *, void *, float, float, float);
extern void constructor_camera_lws_anime_data(void *);
extern float get_view_angle_camera_view_angle_cntrl(void *);
extern float GetGameTimeScaleRatio(void);
extern void CAM_shuffle_lws_base_space_target_boss_interest_axis_X(void);
extern void setDemoBar(float, float);
extern void gameModeSet(int);
extern void gameModeCls(int);
extern void CharaCtrlResetPlayableCtrlStatus(void *);
extern void nico_playerSetAttentionHeadActFlag(void *, int);
extern int get_boot_obj_camera_lws_animation(int);
extern int CAM_get_parent_obj_by_base_space(int, void *, int, void *);
extern void CAM_copy_camera_base_data(void *, void *);
extern int get_camera_lws_animation_data(void *, int, void *, void *, void *, void *, void *);
extern void CAM_get_base_space_posi_and_axisXYZ(void *, void *, void *, void *, int, void *, void *, int, int, int,
    void *, int);
extern void GAMEUTIL_get_camera_target_look_at_position(void *, void *);
extern int CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(void *, int, void *, void *, void *, float, float,
    float);
extern void GetQuaternionByEulerYXZExact(void *, float, float, float);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void CAM_get_interp_cam_and_look_at_posi(void *, void *, void *, void *, void *, void *, int, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, int, float *);
extern void GAMEUTIL_convert_from_lw_to_game_coord(void *);
extern void GAMEUTIL_get_add_cur_stage_ofst_position(void *, void *);
extern int GAMEUTIL_is_yaw_pitch_get_direction(float *);
extern void ConvertFromCollisionPointToDynamics(void *, void *);
extern int get_camera_position_float_by_hit_collision(void *, void *, void *, void *, void *, void *, int, float,
    float);
extern int check_camera_position_float_by_collision(void *, void *, void *, void *, void *, void *, int, float,
    float);
extern int GAMEUTIL_is_boss_booting(void);
extern void doit_camera_pause_rise(void *, int *, void *);
extern int is_end_camera_pause_rise(void *);
extern void init_camera_pause_rise(void *, void *, int);
extern void request_end_camera_pause_rise();
extern unsigned char D_0017B724[];
int get_cur_base_mode_condition_game_camera_param_manager(void *arg0);
int get_cur_base_mode_manager_game_camera_param_manager(void *arg0);
extern int D_0017B738;
extern char *GetScriptCharacterClass(void *);
extern void constructor_double_spring_interp_cntrl3D(void *, float, float);
extern void set_rot_radi_value_flag_double_spring_interp_cntrl3D(void *, int, int, int);
extern void constructor_nico_yaw_pitch_cntrl(void *);
void constructor_game_camera_param_update_data_manager(char *p);
void doit_game_camera_param_manager(char *m, int a1, int a2, int a3, float dt);
void get_game_camera_mode_local_parameter(ModeParam *d, char *g);
extern int is_main_type_camera_lws_animation_update(void);
extern void doit_double_spring_interp_cntrl(char *, float, int, float);
extern void CAM_destructor_target(void *);
extern void ReleaseCollisionFinder(void *);
extern int is_camera_target_change(void *);
extern void GAMEUTIL_set_col_plane_info(void *, void *);
extern void *CAM_get_ground_contact_obj(void *);
extern void ChangeGameTimeScaleRatio(float);
extern void set_camera_parameter_cameraman(void *, void *, void *, void *, float);
extern int get_status_camera_target_approach(void *);
extern int CAM_is_target_fast_moving(void *);
extern void GAMEUTIL_get_local_directionZ(float *, void *);
extern float iosGetCosf(float);
extern char *GAMEUTIL_get_motion_kind(void *);
extern int GAMEUTIL_get_character_type(void *);
extern void GAMEUTIL_get_1p_left_analog_input(float *, float *);
extern void reset_double_spring_interp_cntrl3D(char *, VecXYIW);
extern int InitCollisionFinder(void *, void *, int);
extern void reset_camera_collision_data_except_slide_move_ratio(void *);
extern int is_camera_target_debug_move(void *);
extern int GAMEUTIL_is_inside_of_region_yaw(void *, void *, float, float, float);
extern int GAMEUTIL_is_inside_of_region_pitch(void *, void *, float, float, float);
extern void *GAMEUTIL_get_segment_num_and_data(int, void *);
extern int bgmDemoPackagePreload(void *);
extern void bgmDemoPackagePlay(void *);
extern void scriptIntrSignal(int);
extern int ScrIntrDef_DEMO_CONTINUE;
extern int ScrIntrDef_DEMO_PAUSE;
extern int camera_collision_check_direct(void *out, s128 *from, s128 *to, void *x, int a, int b, void *e, int c);

void check_and_boot_boss_subjective_camera_lws_animation(float nearDist, float farDist);
void constructor_game_camera(GameCamera *g, void *arg);
void constructor_mode_common_camera_data(ModeCommonCameraData *d);
void copy_mode_common_camera_data(CameraWord *d, CameraWord *s);
void update_by_yaw_pitch_mode_common_camera_data(void *arg0);
void update_by_cam_and_look_at_posi_mode_common_camera_data(char *data);
void flush_game_camera(int arg0);
void doit_game_camera(int *g, void *arg, float dt);
void reset_game_camera(void *arg0);
int get_game_camera_cur_mode(void *arg0);
int is_reset_or_lws_movie_game_camera(char *p);
int is_reset_or_lws_movie_or_cutout_game_camera(void *object);
int is_reset_or_lws_fixed_point_or_lws_movie_or_cutout_game_camera(void *object);
char *get_cur_using_lws_anime_mode_base_class(GameCamera *cam);
void get_look_at_position_game_camera(char *dst, GameCamera *src);
void jack_game_camera(int *arg0);
void end_jack_game_camera(int *arg0);
void begin_pause_rise_game_camera(int *c, int a);
void request_end_pause_rise_game_camera(int a, int b, int c, int d);
int is_end_pause_rise_game_camera(GameCamera *work);
int is_game_camera_standby_ok(void *arg0);
void reset_game_camera_standby_flag(void *arg0);
void set_object_interest_mode_target_game_camera(void *arg0, int arg1);
int get_object_interest_mode_target_game_camera(void *arg0);
void begin_object_interest_game_camera(void *arg0);
void end_object_interest_game_camera(void);
int is_proper_camera_target_game_camera(void *camera);
int is_hit_leave_plane_game_camera(char *camera, int b, int c, int d);
int is_playing_lws_movie_now_game_camera(int manager);
void *get_look_lws_anime_camera_flag(void);
int get_cur_using_camera_mode_condition_param_game_camera(char *work);
int get_cur_using_camera_mode_manager_param_game_camera(char *work);
void get_snipe_position_decide_parameter_game_camera(float *pos, FU *param, char *cam);
void begin_check_and_boot_boss_subjective_camera_lws_animation(void);
void end_check_and_boot_boss_subjective_camera_lws_animation(void);
void begin_stream_lws_movie_playing_game_camera(void *arg0);
void end_stream_lws_movie_playing_game_camera(void *arg0);
int compel_end_lws_movie_mode_game_camera(int id);
int get_boss_interest_position_game_camera(s128 *arg0, void *arg1);
int get_object_interest_position_game_camera(s128 *arg0, void *arg1);
int is_boss_interest_mode_game_camera(int mode, char *cam);
int is_mode_change_game_camera(int owner);
int is_view_angle_zoom_game_camera(void);
int is_view_angle_exist_lws_anime_mode_base(void *arg0);
float get_view_angle_lws_anime_mode_base(void *arg0);
void add_camera_mode_common_param_segment(CommonParamManager *m);
void add_camera_mode_manager_segment(SegManager *m);
void free_camera_mode_manager_segment(void);
int get_boss_subjective_camera_lws_animation_param(void);
int getBossInterestKey(void);
int getInterestKey(void);
int getZoomKey(void);
void setBossInterestKey(int arg0);
void setInterestKey(int arg0);
void setZoomKey(int arg0);
void is_lws_fixed_point_mode(int arg0);
void is_lws_movie_mode_game_camera(int arg0);

#endif
