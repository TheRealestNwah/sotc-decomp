#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE camera common code, 0xDBE98 to 0xE28E8: target offset, base look-at, follow rotation, aim angle
 * rotation, target, target visibility, warp, view cut avoidance and obstacle avoidance controls.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */
#include "port.h"
#include "object_class.h"
#include "gamecore/camera_common.h"
#include "vu0.h"

#ifdef TARGET_PC
#define PORT_CAM_is_inside_of_region_aim_angle_rot_1(a0, a1, a2, a3, a4, a5) \
    ((int (*)(int, int, int, float, float, float))CAM_is_inside_of_region_aim_angle_rot)(a0, a1, a5, a2, a3, a4)
#else
#define PORT_CAM_is_inside_of_region_aim_angle_rot_1 \
    ((int (*)(float *, float *, float, float, float, void *))CAM_is_inside_of_region_aim_angle_rot)
#endif
#ifdef TARGET_PC
#define PORT_getNearerAngle_2(a0, a1, a2, a3) ((float (*)(int, float, float, float))getNearerAngle)(a3, a0, a1, a2)
#else
#define PORT_getNearerAngle_2 ((float (*)(float, float, float, void *))getNearerAngle)
#endif
#ifdef TARGET_PC
#define PORT_GAMEUTIL_inc_or_dec_for_near_to_aim_pitch_3(a0, a1, a2, a3, a4, a5, a6) \
    ((int (*)(int, int, float, float, float, float, float))GAMEUTIL_inc_or_dec_for_near_to_aim_pitch)(a5, a6, a0, a1, a2, a3, a4)
#else
#define PORT_GAMEUTIL_inc_or_dec_for_near_to_aim_pitch_3 \
    ((int (*)(float, float, float, float, float, float *, int)) GAMEUTIL_inc_or_dec_for_near_to_aim_pitch)
#endif
#ifdef TARGET_PC
#define PORT_GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl_4(a0, a1) \
    ((void (*)(int))GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl)(a1)
#else
#define PORT_GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl_4 \
    ((void (*)(float, void *))GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl)
#endif
#ifdef TARGET_PC
#define PORT_calcTargetOffset_5(a0, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11) \
    ((void (*)(int, int, int, int, float, float, int, int, int, int, int, int))calcTargetOffset)(a0, a1, a2, a3, a4, a8, a5, a6, a7, a9, a10, a11)
#else
#define PORT_calcTargetOffset_5 \
    ((void (*)(void *, void *, void *, void *, float, void *, int, void *, float, void *, void *, int)) calcTargetOffset)
#endif
#ifdef TARGET_PC
#define PORT_addAvoidOffset_6(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((void (*)(int, int, int, int, int, int, int, float, float))addAvoidOffset)(a0, a1, a2, a4, a5, a6, a7, a3, a8)
#else
#define PORT_addAvoidOffset_6 \
    ((void (*)(void *, void *, void *, float, void *, void *, int, int, float))addAvoidOffset)
#endif
#ifdef TARGET_PC
#define PORT_iosRotMatrixAxis_7(a0, a1, a2, a3) ((void (*)(int, int, int, float))iosRotMatrixAxis)(a0, a1, a3, a2)
#else
#define PORT_iosRotMatrixAxis_7 ((void (*)(void *, void *, float, int))iosRotMatrixAxis)
#endif
#ifdef TARGET_PC
#define PORT_returnLookAtSpring_8(a0, a1, a2, a3, a4) \
    ((void (*)(int, float, int, int, int))returnLookAtSpring)(a0, a4, a1, a2, a3)
#else
#define PORT_returnLookAtSpring_8 ((void (*)(void *, int *, int, int, float))returnLookAtSpring)
#endif
#ifdef TARGET_PC
#define PORT_doit_double_spring_interp_cntrl_9(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a2, a1, a3)
#else
#define PORT_doit_double_spring_interp_cntrl_9 ((float (*)(char *, float, int, float))doit_double_spring_interp_cntrl)
#endif

typedef unsigned int u_long128 __attribute__((mode(TI)));
typedef float FVec4[4] __attribute__((aligned(16)));

typedef struct {
    char pad0[0x6C];
    unsigned int x6C_0 : 6;
    unsigned int reset : 2;
} MotionKind;

typedef struct {
    char pad0[0x260];
    unsigned EE_LONG x260_0 : 10;
    unsigned EE_LONG hide : 1;
    unsigned EE_LONG x260_11 : 53;
} LayoutFlags;

typedef struct {
    int x0;
    int x4;
    void *buf;
    int xC;
} RecordInfo;

typedef struct {
    void *p[2];
} ObjPair;

/* The store to *out goes through a union so it may alias the int loads that follow, as in the Original. */
typedef union {
    float f;
    int i;
} FloatOrInt;

typedef struct {
    float f[4];
} __attribute__((aligned(8))) QuadInit;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) QuadXYZW;

typedef struct {
    char pad0[0x6C];
    float x6C;
} ViewAngleParam;

typedef struct {
    ViewAngleParam *param;
    char pad4[0xD0 - 0x4];
    float yaw;
} ViewAngleWork;

typedef struct {
    char pad0[0x64];
    float x64;
} SpringParam;

typedef struct {
    char pad0[0xD8];
    float xD8;
    char padDC[0x564 - 0xDC];
    int x564;
} CameraHeightView;

typedef struct {
    char pad0[0x1834];
    int x1834;
} CameraWarpView;

typedef struct {
    char pad0[0xC];
    int active;
} ObstacleAvoid;

extern CameraVec ZeroPoint, ZeroVector, XUnitVector, YUnitVector, ZUnitVector;
extern int D_0017B680;

extern void *memset(void *, int, unsigned int);
extern float powf(float, float);
extern float iosGetRandom();
extern float iosGetACosfExact(float);
extern float iosGetCosf(float);
extern float iosGetTanf(float);
extern void iosRotMatrixY(float *, float);
extern void iosRotMatrixAxis(float *, float, float *, int);
#ifdef TARGET_PC
#define iosRotMatrixAxis(a0, a1, a2, a3) ((void (*)(int, int, int, float))iosRotMatrixAxis)(a0, a2, a3, a1)
#endif
extern void iosApplyRotMatrix(void *, void *, void *);
extern void iosTransposeMatrix(float *, float *);
extern void create_original_view_matrix(float *, float *, float *, float *);

extern char *get_game_camera(int);
extern int get_game_camera_cur_mode(PS2_VOID());
extern int get_main_cameraman(void);
extern void *get_camera_obj(void *);
extern void *get_cur_camera_target(void *);
extern void *get_clip_screen(void *);
extern float get_view_angle(void *);
extern float get_aspect_ratio(void *);
extern void set_camera_obj_screen_size(char *, int, int);
extern void set_screen_wide_and_progressive(int, int);
extern void update_camera_obj(void *);
extern int _optionWorkChk(int);
extern int getDrawScreenHeight(void);
extern int getDrawScreenWidth(void);

extern void *GAMEUTIL_get_boss_obj(void);
extern void *getBossCloudObj(void);
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern void *GAMEUTIL_get_obj_from_stagelayout_sheet(void *);
extern int GAMEUTIL_get_boss_interest_position(void *, int);
extern void GAMEUTIL_get_local_quaternion(void *, void *);
extern int GAMEUTIL_check_and_get_normalize_vector(void *, float *, void *);
extern void GetQuaternionByAxisDirZY(CameraVec *, CameraVec *, CameraVec *);
extern int GAMEUTIL_get_node_quaternion_posi_by_id_extend(CameraVec *, CameraVec *, void *, int, int, int);
extern void GetStabYRotQuaternion(CameraVec *, CameraVec *);
extern void GAMEUTIL_get_xyz_axis_from_quaternion(CameraVec *, CameraVec *, CameraVec *, CameraVec *);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern void GAMEUTIL_get_direction_by_yaw(float *, float);
extern float GAMEUTIL_increase_yaw(int *, float, float);
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(float *, float, float, float);
extern int GAMEUTIL_inc_or_dec_for_near_to_aim_pitch(float *, int, float, float, float, float, float);
extern int GAMEUTIL_is_reach_aim_yaw_angle(float *, float, float, float);
extern int GAMEUTIL_is_reach_aim_pitch_angle(float *, float, float, float);
#ifdef TARGET_PC
#define GAMEUTIL_is_reach_aim_pitch_angle(a0, a1, a2, a3) \
    ((int (*)(float, float, float, int))GAMEUTIL_is_reach_aim_pitch_angle)(a1, a2, a3, a0)
#endif
extern int GAMEUTIL_is_inside_of_region_yaw(float *, float *, float, float, float);
extern int GAMEUTIL_is_inside_of_region_pitch(float *, float *, float, float, float);
extern float GAMEUTIL_is_inside_of_region_ratio(int, float *, float *, float *, float, float, float, float, float,
                                                float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern int GAMEUTIL_is_nearly_equal_zero3D(float *, float);
extern int GAMEUTIL_is_nearly_equal_yaw(float, float, float);
extern int GAMEUTIL_is_nearly_equal_pitch(float, float, float);
extern float GAMEUTIL_get_cos_ratio(float, float, float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_mul_ratio(int, float, float);
extern float GAMEUTIL_convert_from_cos_to_linear_ratio(float);
extern float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float, float);
extern void GAMEUTIL_get_divide_vector_value(float *, float *, float *, float *, float *, float *, float *);
extern void GAMEUTIL_get_local_directionX(float *, void *);
extern void GAMEUTIL_get_local_directionY(float *, void *);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern void GAMEUTIL_get_offset_position_by_option_space(void *, void *, float *, int, void *, void *, void *);
extern void GAMEUTIL_add_local_offset_root_position(float *, void *, float, float, float);
extern void GAMEUTIL_get_camera_target_look_at_position(void *, int);
extern void GAMEUTIL_get_vector_velocity_by_diff_move3D(void *, void *, void *, void *, float);

extern void GAMEUTIL_constructor_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *, int);
extern void GAMEUTIL_set_param_interp_ratio_cntrl(void *, float, float);
extern void GAMEUTIL_set_param_extend_interp_ratio_cntrl(void *, float, float, float);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern float GAMEUTIL_doit_interp_ratio_cntrl(void *, float);
extern float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *);
extern float GAMEUTIL_get_interp_timer_interp_ratio_cntrl(void *);
extern void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(void *);
extern void GAMEUTIL_reset_interp_value_cntrl(char *, float);
#ifdef TARGET_PC
#define GAMEUTIL_reset_interp_value_cntrl(a0, a1) ((float (*)(int, float))GAMEUTIL_reset_interp_value_cntrl)(a0, a1)
#endif
extern float GAMEUTIL_get_hope_value_interp_value_cntrl(void *);
extern float GAMEUTIL_get_interp_value_interp_value_cntrl(void *);
extern float GAMEUTIL_doit_interp_value_cntrl(void *, void *, float);
extern void GAMEUTIL_constructor_position_filter(char *);
extern void GAMEUTIL_reset_position_filter(void *, void *);
extern void GAMEUTIL_set_parameter_position_filter(void *, float);
extern int GAMEUTIL_doit_position_filter(void *, void *, int);
extern void GAMEUTIL_reset_status_manager(void *, int);
extern void GAMEUTIL_doit_status_manager(void *, int, int, float);
extern int GAMEUTIL_get_cur_status_status_manager(void *);
extern int GAMEUTIL_get_pre_status_status_manager(void *);
extern float GAMEUTIL_get_status_continue_time_status_manager(void *);
extern void GAMEUTIL_init_record_info(char *, int, int, void *, int);
extern void GAMEUTIL_destructor_record_info(RecordInfo *);
extern int *GAMEUTIL_get_data_record_info(void *, int);
extern void GAMEUTIL_add_data_record_info(void *, int *);
extern void GAMEUTIL_reset_collision_info(char *);
extern void GAMEUTIL_set_data_by_dynamics_collision_info(void *, void *, int);
extern float GAMEUTIL_get_object_move_noise(void *);
extern float GAMEUTIL_get_object_move_noise_square(int);
extern char *GAMEUTIL_get_motion_kind(void *);
extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int GAMEUTIL_is_horse_obj(void *);
extern int GAMEUTIL_get_horse_move_status(int *, void *);
extern int GAMEUTIL_is_floating_now(void *);
extern void GAMEUTIL_constructor_look_at_vs_offset(void *);
extern void GAMEUTIL_set_parameter_look_at_vs_offset(float, void *, float, float, float, float);
#ifdef TARGET_PC
#define GAMEUTIL_set_parameter_look_at_vs_offset(a0, a1, a2, a3, a4, a5) \
    ((void (*)(int, float, float, float, float, float))GAMEUTIL_set_parameter_look_at_vs_offset)(a1, a0, a2, a3, a4, a5)
#endif
extern void GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(void *, int);
extern void GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(void *, float);
extern float GAMEUTIL_doit_look_at_vs_offset(void *, void *, void *, float, void *, int, void *, void *, float);
#ifdef TARGET_PC
#define GAMEUTIL_doit_look_at_vs_offset(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((float (*)(int, int, int, int, int, int, int, float, float))GAMEUTIL_doit_look_at_vs_offset)(a0, a1, a2, a4, a5, a6, a7, a3, a8)
#endif
extern float GAMEUTIL_doit_look_at_vs_offset_vec(void *, void *, float, void *, int, void *, void *, float);
#ifdef TARGET_PC
#define GAMEUTIL_doit_look_at_vs_offset_vec(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((float (*)(int, int, int, int, int, int, float, float))GAMEUTIL_doit_look_at_vs_offset_vec)(a0, a1, a3, a4, a5, a6, a2, a7)
#endif

extern int camera_collision_check_direct(void *, void *, void *, void *, int, int, void *, int);
extern int camera_collision_check_with_keep(void *, void *, void *, void *, void *, int);
extern void ConvertFromCollisionPointToDynamics(void *, void *);
extern void CopyCollisionDynamics(void *, void *);
extern int check_camera_position_float_by_collision(s128 *, void *, void *, s128 *, float, float, void *, void *, int);
#ifdef TARGET_PC
#define check_camera_position_float_by_collision(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, float, float))check_camera_position_float_by_collision)(a0, a1, a2, a3, a6, a7, a8, a4, a5)
#endif
extern void get_camera_position_float_by_hit_collision(void *, void *, void *, float, float, void *, void *, void *,
                                                       int);
#ifdef TARGET_PC
#define get_camera_position_float_by_hit_collision(a0, a1, a2, a3, a4, a5, a6, a7, a8) \
    ((int (*)(int, int, int, int, int, int, int, float, float))get_camera_position_float_by_hit_collision)(a0, a1, a2, a5, a6, a7, a8, a3, a4)
#endif
extern void update_by_cam_and_look_at_posi_mode_common_camera_data(void *);
extern void update_by_yaw_pitch_mode_common_camera_data(void *);
extern int is_reset_or_lws_movie_game_camera(void *);
extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
extern int is_reset_or_lws_fixed_point_or_lws_movie_or_cutout_game_camera(char *);
extern int get_attr_camera_target_lost_angle(int *);
extern int act_camera_cutout_game_camera_param_manager(int, int);
extern int act_local_vs_ofst_camera_place_status(void *, void *);
extern int act_horse_look_at_ofst_decrease_camera_place_status(void *);
extern int act_look_at_ofst_cut_camera_place_status(void *);
extern int get_nearest_camera_vs_ofst_cntrl_position(void *, void *, int, void *);
extern float get_view_angle_camera_view_angle_cntrl(void *);
extern float get_rewind_begin_dist_to_target_camera_dist_to_look_at(int, float);
extern int is_acting_rewind_camera_dist_to_look_at(void *);
extern void end_rewind_camera_dist_to_look_at(int, void *);
extern int is_leave_camera_dist_to_look_at(void *);
extern void constructor_double_spring_interp_cntrl3D(void *, float, float);
extern void constructor_double_spring_interp_cntrl(void *, float);
extern void reset_double_spring_interp_cntrl3D(void *, void *);
extern void reset_double_spring_interp_cntrl(void *, float);
#ifdef TARGET_PC
#define reset_double_spring_interp_cntrl(a0, a1) ((float (*)(int, float))reset_double_spring_interp_cntrl)(a0, a1)
#endif
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern float doit_double_spring_interp_cntrl(void *, int, float, float);
extern void *doit_double_spring_interp_cntrl3D(void *, void *, int, float);
extern int GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(float *, float *, int, char *, float, char *);
#ifdef TARGET_PC
#define GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(a0, a1, a2, a3, a4, a5) \
    ((int (*)(float, int, int, int, int, int))GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor)(a4, a0, a1, a2, a3, a5)
#endif
extern void constructor_aim_angle_interp_cntrl(void *, int);
extern void doit_aim_angle_interp_cntrl(void *, float, float, int, float);
#ifdef TARGET_PC
#define doit_aim_angle_interp_cntrl(a0, a1, a2, a3, a4) \
    ((float (*)(int, int, float, float, float))doit_aim_angle_interp_cntrl)(a0, a3, a1, a2, a4)
#endif
extern int GAMEUTIL_divide_yaw_pitch_dir(void *, void *, void *);
extern float GAMEUTIL_increase_yaw_region(float, float, float, float, int *, int);
extern float GAMEUTIL_get_yaw_by_direction(void *);
extern float GAMEUTIL_get_pitch_radi(void *);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);

typedef union {
    u_long128 q;
    FVec4 f;
} VecQ;

static int stepAimRotValue(float *out, AimRot *s, float from, float step, float aim);
static void updateTargetPosFilter(TargetVisibility *ctx, void *pos, CameraWork *cam, void *arg);
static int stepCameraRewind(int owner, int a1, CameraWork *camera, CameraVec *from, CameraVec *target, int t1);
static void updateReturnPosition(int outAddr, TargetVisibility *st0, char *co, int a3, int move, void *pos0,
                                 int camAddr,
                                 float dt);
static void updateLookAtBlocked(TargetOffset *w, CameraWork *cam, void *to);
static void makeTargetDesc(TargetDesc *out, char *cam, char *ctl, GameCamera *base);
static void calcTargetOffset(void *out, TargetOffset *obj, float *prm, void *add, float ratio, float dt, char *cam,
                             int forced,
                             void *m1, void *m2, void *pos, int opt);
static float calcLookAtVsOffset(TargetOffset *obj, int *prm0, CameraWork *cam, int forced, float dt);
static void updateLookAtVelocity(s128 *out, CameraWork *cam, int mode, float time);
static void updateFollowAxisWeights(FollowRot *c, CameraWork *b, float t);
static int turnTowardLookAt(FollowRot *c, CameraWork *b, char *mode, float t);
static void calcLocalLookOffset(void *out, float *pos, float *base, char *lim, void *mtx);
static void rotateByTargetAngle(float *dst, FollowRot *w, float *v, char **pp);
static float getLimitRatio(float value, float limit);
static void resetAimRot(AimRot *object);
static void stopAimRot(AimRot *object);
static int startAimRotOutsideRegion(AimRot *object, float from, float aim, float high, float low);
static float getNearerAngle(AimRot *object, float a, float b, float center);
static void setAimRotDirection(AimRot *object, int force, float from, float aim);
static void updateMotionParamOutput(CameraTarget *object);
static void interpMotionParam(MotionParam *output, char *camera, MotionParam *previous, MotionParam *current,
                              float ratio);
static void resetTargetOffset(TargetOffset *self);
static void addAvoidOffset(u_long128 *out, TargetOffset *w, u_long128 *src, int unused, CameraWork *a,
                           GameCamera *cam, int c, float rate,
                           float dt);
static int hasSideOffset(float *a, int **b);
static int isOffsetMode3Or4(int a);
static int isOffsetMode1Or2(int a);
static int isDirRatioMotionKind(void *a, char *b);
static int isViewHeightInLimit(CameraHeightView *c, float f);
static void updateTargetMovedAfterReset(NoiseWork *w, char *obj);
static void updateWarpRatio(WarpCntrl *s, CameraWarpView *g, float dt);
static void updateWarpTurn(WarpCntrl *a, CameraWork *b, float yaw, float pitch, float dt);
static void updateWarpTimer(WarpCntrl *a, CameraWork *b, float r, float dt);
static int isWarpViewHidden(void *a, char *b);
static float getObstacleDistance(void *obj, void *unused, RegionParam *prm, char *target);
static void listBossObstacles(int *n, int *ids);
static void calcViewHalfExtents(char *a, char *b, void *cam);
static void returnLookAtSpring(void *self, float t, int u1, int u2, int p);
static void stepLookAtSpring(void *a, int *b, int reset, float rate);
static float getSpringSpeedLimit(float a, float b, float min);
static float updateHiddenRatio(FollowRot *control, void *camera, float delta);
static float updateMode1Ratio(FollowRot *control, void *camera, float delta);
static float updateContactRatio(FollowRot *control, void *camera, float delta);
static float getContactDistRatio(void *object, void *unused);
static float updateRatioValue(char *ratio, void *value, float target, float delta);
static void updateLookOffsetSpring(FollowRot *obj, void *a, void *b, void *c, SpringParam **prm, char *mode, float t);
static void calcFollowPoints(int *outA, int *outB, FollowRot *w, char **p, char *mode, float t);
static float getSignedInterpValue(void *pos, void *neg, float t);
static void calcFollowRatios(float *a, float *b, float *v, char **pp, float fa, float fb);
static float getFollowYawRatio(float *vec, ViewAngleWork *w);

#define ABS(x) (((x) < 0.0f) ? -(x) : (x))
#define F(b, o) (*(float *)((char *)(b) + (o)))
#define OBSTACLE_PARAM(layout) (*(char **)(*(char **)((layout) + 0x1A8) + 4))
#ifdef TARGET_PC
#define DIST_SQ(d, a, b) \
    { EeReg o0 = {{0}}; \
        EeReg o1 = EE_REG(a); \
        EeReg o2 = EE_REG(b); \
        EeReg r2 = {{0}}; \
        vu0_load(5, EE_ADDR(o1, 0x0)); \
        vu0_load(6, EE_ADDR(o2, 0x0)); \
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6)); \
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7)); \
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1)); \
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2)); \
        r2 = vu0_qmfc2(7); \
        o0 = r2; \
        EE_OUT(d, o0); }
#else
#define DIST_SQ(d, a, b) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vsub.xyzw vf7, vf5, vf6\n" \
                         "vmul.xyz vf7, vf7, vf7\n" \
                         "vaddy.x vf7, vf7, vf7y\n" \
                         "vaddz.x vf7, vf7, vf7z\n" \
                         "qmfc2.ni $2, vf7\n" \
                         "mtc1 $2, %0\n" \
                         : "=f"(d) : "r"(a), "r"(b) : "$2")
#endif

static inline int toDyn(void *dyn, char *res, void *from, s128 *to, void *cam, void *a6)
{
    int none = camera_collision_check_direct(res, from, to, cam, 1, 0, a6, 1) == 0;
    if (!none)
        ConvertFromCollisionPointToDynamics(dyn, res);
    return none;
}

static inline void lerp3(CameraVec *out, CameraVec *a, CameraVec *b, float t)
{
    register int ti REGPIN("$8");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(t));
        o0 = o1;
        EE_OUT(ti, o0);
    }
#else
    __asm__("mfc1 %0, %1" : "=r"(ti) : "f"(t));
#endif
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG(ti);
        vu0_qmtc2(7, o3);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(ti) : "memory");
#endif
}

static inline void scaleAdd(CameraVec *out, CameraVec *base, CameraVec *dir, float s, CameraVec *tmp)
{
    register CameraVec *tp REGPIN("$2") = tmp;
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(base);
        EeReg o2 = EE_REG(dir);
        EeReg o3 = EE_REG(tp);
        EeReg o4 = EE_REG((float)(s));
        EeReg r3 = {{0}};
        r3 = o4;
        vu0_load(5, EE_ADDR(o2, 0x0));
        vu0_qmtc2(6, r3);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
        vu0_store(EE_ADDR(o3, 0x0), 5);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o3, 0x0));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("mfc1 $3, %4\n"
                         "lqc2 vf5, 0x0(%2)\n"
                         "qmtc2.ni $3, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%3)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(base), "r"(dir), "r"(tp), "f"(s) : "$3", "memory");
#endif
}

static inline int checkHitRiding(void *dyn, void *tgt, void *to, void *col, char *sub)
{
    char hit[0x50] __attribute__((aligned(16)));
    int miss;

    miss = camera_collision_check_direct(hit, tgt, to, col, 1, 0,
                                         (void *)CAM_get_target_riding_obj((CameraTarget *)sub), 1) == 0;
    if (!miss)
        ConvertFromCollisionPointToDynamics(dyn, hit);
    return miss;
}

static inline int anyRecord(char *rec)
{
    register int n REGPIN("$19") = 2;
    int i;

    if (*(int *)(rec + 0xC) < n)
        n = *(int *)(rec + 0xC);

    for (i = 0; i < n; i++) {
        if (*GAMEUTIL_get_data_record_info(rec, i) == 1)
            return 1;
    }
    return 0;
}

static inline int chk(void *a, void *b, void *c, void *d, int e, void *f) { return camera_collision_check_direct(a, b,
    c, d, e, 0, f, 1); }

static inline void conv(void *a, void *b) { ConvertFromCollisionPointToDynamics(a, b); }

static inline float distSqMem(CameraVec *a, CameraVec *b)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 1));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        r2 = vu0_qmfc2(7);
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
#endif
    return r;
}

static inline int probe(CameraVec *a0, CameraVec *a1, CameraVec *a2, int a3, int a4, int a5, int a6, int a7)
{
    return camera_collision_check_direct(a0, a1, a2, (void *)a3, a4, a5, (void *)a6, a7);
}

static inline void copyDyn(int owner, CameraVec *dyn)
{
    CopyCollisionDynamics((void *)owner, dyn);
}

static inline void getSideUp(CameraVec *a, CameraVec *b, CameraWork *cam)
{
    CameraVec matrix[4] __attribute__((aligned(16)));
    CameraVec fwd __attribute__((aligned(16)));
    CameraVec side __attribute__((aligned(16)));
    CameraVec *up = (CameraVec *)&cam->base.dir;
    float roll = *(float *)((char *)cam + 0x1C0);

    ((void (*)(void *, void *, int, float))iosRotMatrixAxis)(matrix, up, 1, roll);
    vu0_cross(&fwd, &YUnitVector, up);
    vu0_normalize3(&fwd, &fwd);
    iosApplyRotMatrix(a, matrix, &fwd);
    vu0_cross(&side, up, &fwd);
    iosApplyRotMatrix(b, matrix, &side);
}

/* No "memory" clobber: the Original reloads constants and rebuilds addresses after it. */
static inline void cross2(CameraVec *out, CameraVec *a, CameraVec *b)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(7), VF(6), VF(5));
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7));
        vu0_store(EE_ADDR(o0, 0x0), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b));
#endif
}

static inline float dot3F0(void *a, void *b)
{
    register float r REGPIN("$f0");
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg r2 = {{0}};
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        r2 = vu0_qmfc2(6);
        o0 = r2;
        EE_OUT(r, o0);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2", "memory");
#endif
    return r;
}

static inline int checkHitFlag(void *dyn, char *hit, void *from, void *to, void *col, int flag, int riding)
{
    int miss = camera_collision_check_direct(hit, from, to, col, flag, 0, (void *)riding, 1) == 0;
    if (!miss)
        ConvertFromCollisionPointToDynamics(dyn, hit);
    return miss;
}

static inline void resetit(TargetOffset *ctl)
{
        reset_double_spring_interp_cntrl(ctl->spring160, 1.0f);
        { register float o REGPIN("$f1") = 1.0f; ctl->x180 = o; }
        GAMEUTIL_reset_status_manager(ctl->x184, 0);
        ctl->x1A0.q = ZeroPoint.q;
        ctl->x1B0.q = ZUnitVector.q;
        }

static inline int getAxisXY(float *x, float *y, float *dir, float rot)
{
    float m[4][4] __attribute__((aligned(16)));
    float side[4] __attribute__((aligned(16)));
    float up[4] __attribute__((aligned(16)));

    iosRotMatrixAxis(m[0], rot, dir, 1);
    vu0_cross(side, &YUnitVector, dir);
    vu0_normalize3(side, side);
    if (x != 0)
        iosApplyRotMatrix(x, m[0], side);
    if (y != 0) {
        vu0_cross(up, dir, side);
        iosApplyRotMatrix(y, m[0], up);
    }
    if (dir[1] < 0.0f ? -0.9999f <= dir[1] : dir[1] <= 0.9999f)
        return 1;
    return 0;
}

static inline int checkHitVisible(void *dyn, void *ctx, void *from, void *to, char *sub)
{
    char hit[0x50] __attribute__((aligned(16)));
    int miss;

    miss = camera_collision_check_direct(hit, ctx, from, to, 0, 0, (void *)*(int *)(sub + 0x2C8), 1) == 0;

    if (!miss)
        ConvertFromCollisionPointToDynamics(dyn, hit);
    return miss;
}

static inline void clearSlot(ObstacleSlot *s)
{
    s->id = 0;
    s->dist = 0.0f;
    s->time = 0.0f;
}

/* A closer obstacle replaces the distance at once when it is unset or not closer, else only after a delay. */
static inline void updateSlot(ObstacleSlot *s, float dist, char *param, float dt)
{
    if (0.0f < s->dist && !(s->dist <= dist)) {
        if (!(F(param, 0x28) <= dist)) {
            s->time += dt;
            if (F(param, 0x2C) < s->time)
                s->dist = dist;
        } else {
            s->time = 0.0f;
        }
    } else {
        s->dist = dist;
        s->time = 0.0f;
    }
}

static inline void trackSlot(ObstacleSlot *s, void *cam, float dt)
{
    char *layout = GetLayoutClass((void *)s->id);
    char *param = OBSTACLE_PARAM(layout);

    updateSlot(s, getObstacleDistance((void *)s->id, layout, (RegionParam *)param, cam), param, dt);
}

static inline float occupySlot(ObstacleSlot *s, int id, void *cam)
{
    char *layout = GetLayoutClass((void *)id);
    char *param = OBSTACLE_PARAM(layout);

    s->id = id;
    return getObstacleDistance((void *)id, layout, (RegionParam *)param, cam);
}

static inline void initAimRot(AimRot *r, int target)
{
    r->pitch = 0;
    r->active = 0;
    r->done = 0;
    r->maxVel = -1.0f;
    r->shortest = 1;
    r->high = 1.483529806137085f;
    r->low = -1.483529806137085f;
    r->clip = 1;
    r->busy = 0;
    GAMEUTIL_constructor_interp_ratio_cntrl(r->ratio);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(r->ratio, 1);
    r->pitch = target;
    resetAimRot(r);
}

static inline void initRatio(int *r)
{
    float *f = (float *)r;

    r[0] = 0;
    r[1] = 0;
    r[2] = 0;
    f[3] = -1.0f;
    r[4] = 1;
    f[5] = 1.4835299f;
    f[6] = -1.4835299f;
    r[7] = 1;
    r[8] = 0;
}

static inline void setExtendedCommon(char *control, float start, float value, float time)
{
    if (*(int *)(control + 0x20) == 0)
        GAMEUTIL_set_param_extend_interp_ratio_cntrl(control + 0x24, start, value, time);
}

static inline void clampYaw(float *output, int direction, float from, float next, float aim, float step)
{
    float value = next;
    if (from == aim || next == aim)
        value = aim;
    else if (direction == 1) {
        float bound = aim;
        if (aim < from)
            bound = aim + 6.2831852f;
        if (from + step > bound)
            value = aim;
    } else if (direction == -1) {
        float bound = aim;
        if (from < aim)
            bound = aim - 6.2831852f;
        if (from - step < bound)
            value = aim;
    }
    if (output)
        *output = value;
}

static inline void clampPitch(float *output, int direction, float from, float next, float aim)
{
    float value = next;
    if (from == aim || next == aim)
        value = aim;
    else if (direction == 1) {
        if (next > aim)
            value = aim;
    } else if (direction == -1) {
        if (next < aim)
            value = aim;
    }
    if (output)
        *output = value;
}

static inline void reset_warp(WarpCntrl *w)
{
    *(int *)&w->x4 = 0;
    *(int *)&w->x8 = 0;
    *(int *)&w->x10 = 0;
    *(int *)&w->x20 = 0;
    w->x24 = 0;
    w->x28 = 0;
    w->x2C = 0;
    w->x30 = w->x34 = w->x38 = 3.4028235e38f;
    w->x3C = 1.0f;
}

void CAM_get_base_space_posi_and_axisXYZ(CameraVec *posi, CameraVec *axisX, CameraVec *axisY, CameraVec *axisZ,
                                         int type, int sheet,
                                         void *objArg, int node, int arg8, int arg9, int camId, int stab)
{
    CameraVec q;
    CameraVec tgt;
    CameraVec ax;
    CameraVec dir;
    void *obj;
    int ok;
    int r;

    ok = 0;
    obj = 0;
    memset(&q, 0, 0x10);
    q.f[3] = 1.0f;
    if (type == 1) {
    } else if (type == 2 || type == 8) {
        obj = get_cur_camera_target((void *)camId);
    } else if (type == 3) {
        obj = GAMEUTIL_get_boss_obj();
    } else if (type == 4) {
        obj = getBossCloudObj();
    } else if (type == 7) {
        void *b = GAMEUTIL_get_boss_obj();
        if (b != 0)
            obj = b;
        else
            obj = getBossCloudObj();
    } else if (type == 5) {
        obj = GAMEUTIL_get_obj_from_stagelayout_sheet((void *)sheet);
    } else if (type == 6) {
        obj = objArg;
    } else {
        obj = 0;
    }
    if (obj != 0) {
        if (type == 7) {
            if (GAMEUTIL_get_boss_interest_position(posi, 1) == 1) {
                GAMEUTIL_get_local_quaternion(&q, obj);
                ok = 1;
            }
        } else if (type == 8) {
            r = GAMEUTIL_get_boss_interest_position(&tgt, 1);
            if (r == 1) {
                posi->q = ((CameraVec *)GetLayoutClass(obj)->worldPos)->q;
                vu0_sub3(&dir, posi, &tgt);
                if (GAMEUTIL_check_and_get_normalize_vector(&dir, 0, &dir) == r
                    && CAM_get_camera_space_axisXY(0, (float *)&ax, (float *)&dir, 0.0f) == r) {
                    GetQuaternionByAxisDirZY(&q, &dir, &ax);
                    ok = 1;
                }
            }
        } else {
            ok = GAMEUTIL_get_node_quaternion_posi_by_id_extend(&q, posi, obj, node, arg8, arg9) == 1;
        }
    }
    if (ok == 1) {
        if (stab == 1)
            GetStabYRotQuaternion(&q, &q);
        GAMEUTIL_get_xyz_axis_from_quaternion(axisX, axisY, axisZ, &q);
        if (type == 8 && D_0017B680 == 1)
            vu0_scale3(axisX, axisX, -1.0f);
    } else {
        posi->q = ZeroPoint.q;
        axisX->q = XUnitVector.q;
        axisY->q = YUnitVector.q;
        axisZ->q = ZUnitVector.q;
    }
}

/* Probes the camera path from a3, then a4; a hit is re-aimed and copied to out (and dynOut), else mode 1 falls back to
   a float collision check. toDyn returns the no-hit flag,
       which keeps it in $s0 and rebuilds the hit buffer's address at
   each use. The volatile asms and the $a0 copies give the tail's and the mode test's order. */
int CAM_get_warp_position(s128 *out, void *dynOut, s128 *pos, void *a3, void *a4, void *a5, void *a6, void *a7,
                          float f0, float f1, int mode)
{
    struct {
        s128 dyn[3];
        s128 p30;
        char res40[0x50];
        char res90[0x50];
    } L;
    char *fp;
    register int ok REGPIN("$18");

    fp = get_game_camera((int)a5) + 0x10;
    ok = 0;
    L.p30 = *pos;
    if (!camera_collision_check_direct(L.res40, a4, a3, a5, 1, 0, a6, 1)) {
        if (!toDyn(L.dyn, L.res90, a3, &L.p30, a5, a6)) {
            get_camera_position_float_by_hit_collision(L.dyn, a3, L.dyn, f0, f1, a7, a5, a6, 1);
            ok = 1;
        }
    }
    if (ok == 0) {
        if (!toDyn(L.dyn, L.res90, a4, &L.p30, a5, a6)) {
            get_camera_position_float_by_hit_collision(L.dyn, a4, L.dyn, f0, f1, a7, a5, a6, 1);
            ok = 1;
        }
    }
    if (ok == 1) {
        *out = L.dyn[0];
        if (dynOut != 0)
            CopyCollisionDynamics(dynOut, L.dyn);
        else
            goto after;
    } else if (({ register int m REGPIN("$4") = mode; ASM_BARRIER("" : "+r"(m)); m; }) == 1) {
        ok = check_camera_position_float_by_collision(out, dynOut, a7, &L.p30, f0, f1, a5, a6, 1);
    }
after:
    if (*(int *)(fp + 4) == 1) {
        {
            register s128 *o REGPIN("$4") = out;
            ASM_BARRIER_VOLATILE("" : "+r"(o));
            ok = 1;
            ASM_BARRIER_VOLATILE("");
            *o = *(s128 *)(fp + 0x20);
        }
        ASM_BARRIER_VOLATILE("");
        *(int *)(fp + 0x30) = 1;
    }
    return ok;
}

void CAM_get_interp_cam_and_look_at_posi(CameraVec *outCam, CameraVec *outLook, CameraVec *cam0, CameraVec *cam1,
                                         CameraVec *look0, CameraVec *look1, int flag, float ra, float rb)
{
    CameraVec d0, d1, dir, t0, t1;
    float len0, len1, yaw0, pitch0, yaw1, pitch1, len, yaw, pitch;

    if (ra <= 0.0f && rb <= 0.0f) {
        outCam->q = cam0->q;
        outLook->q = cam1->q;
        return;
    }
    if (ra >= 1.0f && rb >= 1.0f) {
        outCam->q = look0->q;
        outLook->q = look1->q;
        return;
    }
    vu0_sub3(&d0, cam1, cam0);
    GAMEUTIL_check_and_get_normalize_vector(&d0, &len0, &d0);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw0, &pitch0, &d0);
    vu0_sub3(&d1, look1, look0);
    GAMEUTIL_check_and_get_normalize_vector(&d1, &len1, &d1);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw1, &pitch1, &d1);
    len = GAMEUTIL_get_interp_value(len1, len0, rb);
    yaw = GAMEUTIL_get_interp_yaw(yaw0, yaw1, ra);
    pitch = GAMEUTIL_get_interp_pitch(pitch0, pitch1, ra);
    GAMEUTIL_get_direction_by_yaw_pitch(&dir, yaw, pitch);
    if (flag == 0) {
        lerp3(outCam, look0, cam0, rb);
        scaleAdd(outLook, outCam, &dir, len, &t0);
    } else {
        lerp3(outLook, look1, cam1, ra);
        scaleAdd(outCam, outLook, &dir, -len, &t1);
    }
}

/* cand sits 0x50 past L in one frame block and the Original addresses cand[best] through &L: an empty asm keeps &L in a
   register. &M.d and &M.ofs are hoisted into pointers, and &L and the copied quad are pinned to $a0 and $v1. */
void CAM_get_safety_cam_and_look_at_posi(void *out, s128 *cam, s128 *look, s128 *src, char *cm, void *col, int mode)
{
    struct {
        s128 pos;
        s128 tgt;
    } L;
    char *sub = cm + 0x23C;
    int best;
    int i;
    float len;
    float neg;

    L.tgt = *(s128 *)GetLayoutClass((void *)CAM_get_target_obj((int *)sub))->worldPos;
    *cam = *src;
    if (mode == 1) {
        float yaw[3] = { 0.0f, 3.14159251f, 0.0f };
        float pitch[3] = { 0.0f, 0.0f, -1.57079626f };
        float dist[3] = { 0 };
        s128 cand[3];
        struct {
            s128 dir;
            s128 dyn[3];
            s128 d;
            s128 ofs;
        } M;
        float y0;
        float p0;
        int miss;
        s128 *c;
        s128 *dp;
        s128 *op;

        best = -1;
#ifdef TARGET_PC
        {
            EeReg o0 = {{0}};
            EeReg o1 = EE_REG(cam);
            EeReg o2 = EE_REG(look);
            EeReg o3 = EE_REG(&M.dir);
            EeReg r2 = {{0}};
            vu0_load(5, EE_ADDR(o1, 0x0));
            vu0_load(6, EE_ADDR(o2, 0x0));
            vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store(EE_ADDR(o3, 0x0), 5);
            vu0_load(7, EE_ADDR(o3, 0x0));
            vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
            vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
            vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
            vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
            vu0_sqrtq(VF(7).f[3]);
            r2 = vu0_cfc2q();
            o0 = r2;
            EE_OUT(len, o0);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsub.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%3)\n"
                             "lqc2 vf7, 0x0(%3)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             ".word 0x4BA703BD\n"
                             "vwaitq\n"
                             "cfc2.ni $2, $vi22\n"
                             "mtc1 $2, %0\n"
                             : "=f"(len) : "r"(cam), "r"(look), "r"(&M.dir) : "$2", "memory");
#endif
        {
            float inv = 1.0f / len;
            vu0_mulBy3(&M.dir, inv);
        }
        neg = -len;
        GAMEUTIL_get_yaw_pitch_by_direction(&y0, &p0, &M.dir);
        dp = &M.d;
        op = &M.ofs;
        c = cand;
        for (i = 0; i < 3; i++, c++) {
            float y = GAMEUTIL_increase_yaw(0, y0, yaw[i]);
            GAMEUTIL_get_direction_by_yaw_pitch(dp, y, GAMEUTIL_increase_pitch(0, 0, p0, pitch[i], 1.48352981f,
                -1.48352981f));
            vu0_scale3(op, dp, neg);
            vu0_add3(c, cam, op);
            miss = checkHitRiding(M.dyn, &L.tgt, c, col, sub);
            if (miss == 1) {
                best = i;
                break;
            }
            {
                float dd;
                dd = vu0_distSq(&L.tgt, M.dyn);
                dist[i] = dd;
            }
        }
        if (best < 0) {
            best = 0;
            for (i = 1; i < 3; i++)
                if (dist[best] < dist[i])
                    best = i;
        }
#ifdef TARGET_PC
        L.pos = cand[best]; /* 0x50 past L is cand in the PS2's frame only */
#else
        {
            register char *lp REGPIN("$4") = (char *)&L;
            ASM_BARRIER("" : "+r"(lp));
            {
                register s128 t REGPIN("$3") = ((s128 *)(lp + 0x50))[best];
                L.pos = t;
            }
        }
#endif
    } else {
        L.pos = *look;
    }
    CAM_get_warp_position(out, 0, &L.pos, cam, &L.tgt, col, (void *)CAM_get_target_riding_obj((CameraTarget *)sub),
                          cm + 0x1814, 0.1f, 0.4f, 1);
}

/* The region check and getNearerAngle go through casts with w moved after the floats: the same registers, but $a2/$a0
   are set before $f12. hi is reused in the yaw branch ($f21); hp fixes the half/0.5f registers; in the pitch branch
   the scaled velB goes back into VA and the scaled velA into h2 ($f25). */
float CAM_doit_aim_angle_rot(AimRot *w, int mode, float cur, float center, float a2, float width,
                             float velA, float velB, float range, float expo, float dt)
{
    float *hp;
    register float W REGPIN("$f20") = width;
    register float VB REGPIN("$f22") = velB;
    register float VA REGPIN("$f21") = velA;
    float rs, re;
    float out;
    float r, vA, vB, target, vel, lo, hi, half, d;
    int ret;

    out = cur;
    if (mode == 1 && w->busy == 0) {
        GAMEUTIL_doit_interp_ratio_cntrl(w->ratio, dt);
    } else if (GAMEUTIL_doit_interp_ratio_cntrl(w->ratio, -dt) <= 0.0f) {
        w->busy = 0;
        GAMEUTIL_reset_interp_ratio_cntrl(w->ratio);
    }
    startAimRotOutsideRegion(w, cur, center, a2, W);
    if (w->active == 0) {
        w->done = 1;
    } else {
        w->done = 0;
        hp = &half;
        ret = PORT_CAM_is_inside_of_region_aim_angle_rot_1(&rs, &re,
            cur, center, W, w);
        if (ret == 1) {
            w->done = ret;
            w->active = 0;
        } else {
            r = GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(w->ratio);
            VA = r * VA;
            VB = r * VB;
            target = PORT_getNearerAngle_2(rs, re, cur, w);
            if (w->pitch == 0) {
                half = range * 0.5f * 0.017453292519943295f;
                lo = VB * 0.017453292519943295f;
                hi = VA * 0.017453292519943295f;
                d = GAMEUTIL_get_difference_yaw_and_yaw(cur, target);
                hi = hi - lo;
                hi = hi * powf(getLimitRatio(d, half), expo);
                vel = lo + hi;
            } else {
                float t, h2;
                half = range * 0.5f * 0.017453292519943295f;
                h2 = VA * 0.017453292519943295f;
                d = GAMEUTIL_get_difference_pitch_and_pitch(cur, target);
                VA = VB * 0.017453292519943295f;
                t = 1.0f;
                if (!(*hp <= d))
                    t = d / half;
                vel = VA + (h2 - VA) * powf(t, expo);
            }
            if (w->maxVel >= 0.0f && w->maxVel < vel)
                vel = w->maxVel;
            ret = stepAimRotValue(&out, w, cur, vel * dt, target);
            if (ret == 1) {
                w->done = ret;
                w->active = 0;
            }
            if (GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(w->ratio) <= 0.0f)
                w->active = 0;
        }
    }
    if (w->active == 0 && w->done == 1) {
        stopAimRot(w);
        w->busy = 0;
        GAMEUTIL_reset_interp_ratio_cntrl(w->ratio);
    }
    return out;
}

static int stepAimRotValue(float *out, AimRot *s, float from, float step, float aim)
{
    int st;

    ((FloatOrInt *)out)->f = from;
    if (s->pitch == 0) {
        if (s->shortest == 1) {
            s->active = 1;
            st = 1;
        } else {
            st = s->active;
            if (s->active == 1) {
                int dir = GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(0, from, 1.0f, aim);
                if (dir == st) {
                    s->active = 2;
                    st = 2;
                } else if (dir == -1) {
                    s->active = 3;
                    st = 3;
                } else {
                    s->active = 0;
                    st = 0;
                }
            }
        }
        if (st == 1) {
            GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(out, from, step, aim);
        } else if (st == 2) {
            *out = GAMEUTIL_increase_yaw(0, from, step);
        } else if (st == 3) {
            *out = GAMEUTIL_increase_yaw(0, from, -step);
        } else {
#ifdef TARGET_PC
            {
                __builtin_trap();
            }
#else
            __asm__ __volatile__("break 0");
#endif
        }
        return GAMEUTIL_is_reach_aim_yaw_angle(out, from, *out, aim);
    }
    PORT_GAMEUTIL_inc_or_dec_for_near_to_aim_pitch_3(from, step, aim, s->high, s->low, out, s->clip);
    return GAMEUTIL_is_reach_aim_pitch_angle(out, from, *out, aim);
}

static void updateTargetPosFilter(TargetVisibility *ctx, void *pos, CameraWork *cam, void *arg)
{
    char *sm = ctx->status;
    char *c = cam->target;
    int flag;

    if ((GAMEUTIL_get_pre_status_status_manager(sm) && !GAMEUTIL_get_cur_status_status_manager(sm)) ||
        ctx->returning == 1)
        ctx->x30 = 1;
    if (is_reset_or_lws_movie_game_camera(arg) == 1) {
        GAMEUTIL_reset_position_filter(ctx, pos);
        ctx->x30 = 0;
        return;
    }
    flag = ctx->x30 == 0;
    if (GAMEUTIL_get_cur_status_status_manager(sm) != 0 || anyRecord(c + 0x2CC) == 1)
        flag = 1;
    GAMEUTIL_set_parameter_position_filter(ctx, GAMEUTIL_get_object_move_noise(*(void **)c));
    if (GAMEUTIL_doit_position_filter(ctx, pos, flag) == 1)
        ctx->x30 = 0;
}

/* Subjective camera visibility: collision probe, camera state checks, and a VU0 lerp between p2+0x60 and the
   context into v, then updateReturnPosition and the status manager. The == 1 hit test comes first, p60 and dst are
   separate copies, and t goes to qmtc2 through $t0, as in the Original. */
int CAM_doit_subjective_target_visibility_and_update_cam_data(TargetVisibility *c, int a1, char *p2, int a3, int t0,
    int t1, float f12, float f13)
{
    CameraVec v;
    char info[0x30];
    float t;
    float u;
    GameCamera *cam;
    int cam1360;
    int r;
    char *p60 = p2 + 0x60;
    char *dst = (char *)c;

    cam = get_game_camera(t1);
    cam1360 = cam->mode;
    memset(&v, 0, 0x10);
    c->returning = 0;
    v.f[3] = 1.0f;
    if (stepCameraRewind((int)info, a1, p2, (CameraVec *)c, (CameraVec *)a3, t1) == 1) {
        GAMEUTIL_reset_collision_info(c->collision2);
        c->state = 0;
    } else {
        GAMEUTIL_set_data_by_dynamics_collision_info(c->collision2, info, 0);
        if (is_reset_or_lws_fixed_point_or_lws_movie_or_cutout_game_camera(cam) == 0
            && (cam->mode != 1 || is_must_reach_normal_default_angle((Camera *)p2,
                (CameraManagerView *)cam) == 0)
            && c->state == 0) {
            r = GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(&t, &u, t0, (char *)c, f12, p60);
            if (r == 1) {
                if (GAMEUTIL_is_nearly_equal_zero(t - 1.0f, 0.001f) == r) {
                    v.q = *(s128 *)p60;
                } else {
                    register int ti REGPIN("$8");
#ifdef TARGET_PC
                    {
                        EeReg o0 = {{0}};
                        EeReg o1 = EE_REG((float)(t));
                        o0 = o1;
                        EE_OUT(ti, o0);
                    }
#else
                    __asm__("mfc1 %0, %1" : "=r"(ti) : "f"(t));
#endif
#ifdef TARGET_PC
                    {
                        EeReg o0 = EE_REG(ti);
                        EeReg o1 = EE_REG(p60);
                        EeReg o2 = EE_REG(dst);
                        EeReg o3 = EE_REG(&v);
                        vu0_qmtc2(7, o0);
                        vu0_load(5, EE_ADDR(o1, 0x0));
                        vu0_load(6, EE_ADDR(o2, 0x0));
                        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
                        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
                        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
                        vu0_store(EE_ADDR(o3, 0x0), 5);
                    }
#else
                    __asm__ __volatile__("qmtc2.ni %0, vf7\n"
                                         "lqc2 vf5, 0x0(%1)\n"
                                         "lqc2 vf6, 0x0(%2)\n"
                                         "vsubx.w vf8, vf0, vf7x\n"
                                         "vmulax.xyz ACC, vf5, vf7x\n"
                                         "vmaddw.xyz vf5, vf6, vf8w\n"
                                         "sqc2 vf5, 0x0(%3)\n"
                                         :
                                         : "r"(ti), "r"(p60), "r"(dst), "r"(&v)
                                         : "memory");
#endif
                }
                c->returning = 1;
            }
        }
        if (c->returning == 0 && c->state == 0)
            c->state = 2;
    }
    updateReturnPosition(a1, c, p2, cam1360, c->returning, &v, t1, f13);
    GAMEUTIL_doit_status_manager(c->status, c->state, 0, f13);
    return c->returning;
}

/* Camera rewind step: while the rewind is active and the target is closer than the rewind distance, probes from + dir *
   limit instead of the target,
       collision-checks it and either copies the hit back or ends the rewind. Returns whether it
   is still rewinding. The inline wrappers rebuild their buffer addresses at each call. */
static int stepCameraRewind(int owner, int a1, CameraWork *camera, CameraVec *from, CameraVec *target, int t1)
{
    CameraVec pos __attribute__((aligned(16)));
    CameraVec dir __attribute__((aligned(16)));
    CameraVec tmp __attribute__((aligned(16)));
    CameraVec dyn[3] __attribute__((aligned(16)));
    CameraVec hit[5] __attribute__((aligned(16)));
    struct { float dist; int owner; } ctl;
    char *rew = camera->distToLookAt;
    int still = 1;
    register int moved REGPIN("$22") = 0;
    register char *sub REGPIN("$23") = camera->target;
    int none;
    char *rew2;
    float limit;

    ctl.owner = owner;
    ctl.dist = 1.0f;
    limit = get_rewind_begin_dist_to_target_camera_dist_to_look_at((int)rew, 1.0f);
    if (is_acting_rewind_camera_dist_to_look_at((void *)rew) == 1) {
        vu0_sub3(&dir, target, from);
        if (GAMEUTIL_check_and_get_normalize_vector(&dir, &ctl.dist, &dir) == 1 && ctl.dist < limit) {
            vu0_scale3(&tmp, &dir, limit);
            vu0_add3(&pos, from, &tmp);
            moved = 1;
        }
    }
    if (moved == 0)
        pos.q = target->q;
    none = probe(hit, from, &pos, t1, 0, 0, *(int *)(sub + 0x2C8), 1) == 0;
    if (!none)
        ConvertFromCollisionPointToDynamics(dyn, hit);
    rew2 = rew;
    if (!none) {
        if (is_acting_rewind_camera_dist_to_look_at((void *)rew2) == 1 && !(distSqMem(from,
            dyn) < ctl.dist * ctl.dist)) {
            end_rewind_camera_dist_to_look_at((int)rew2, dyn);
            GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl((void *)(camera->visibility + 0x110));
        } else {
            copyDyn(ctl.owner, dyn);
            still = 0;
        }
    }
    return still;
}

static void updateReturnPosition(int outAddr, TargetVisibility *st0, char *co, int a3, int move, void *pos0,
                                 int camAddr,
                                 float dt)
{
    s128 *out = (s128 *)outAddr;
    char *cam = (char *)camAddr;
    register char *st REGPIN("$16") = (char *)st0;
    register char *pos REGPIN("$20") = pos0;
    char res[0x30] __attribute__((aligned(16)));
    char tmp[0x50] __attribute__((aligned(16)));
    char *prev;
    float dpos;
    float dprev;
    register int ok REGPIN("$18");
    int one;
    register s128 v REGPIN("$2");
    register float timerDt REGPIN("$f12") = dt;

    one = 1;
    if (move == one) {
        if (*(int *)(st + 0x44) == 0) {
            prev = co + 0x60;
            ASM_BARRIER("" : "+r"(pos));
            DIST_SQ(dpos, st, pos);
            DIST_SQ(dprev, st, prev);
            if (dprev < dpos) {
                ok = chk(tmp, st, pos, cam, move, *(void **)(co + 0x504)) == 0;
                if (ok) {
                    v = *(s128 *)pos;
                } else {
                    conv(res, tmp);
                    ASM_BARRIER("" : "+r"(ok));
                    if (ok)
                        v = *(s128 *)pos;
                    else
                        v = *(s128 *)prev;
                    do { } while (0);
                }
            } else {
                v = *(s128 *)pos;
            }
        } else {
            if (camera_collision_check_with_keep(res, co, out, pos, cam, 0) == one)
                v = *(s128 *)res;
            else
                v = *(s128 *)pos;
        }
        *out = v;
        update_by_cam_and_look_at_posi_mode_common_camera_data(out);
        GAMEUTIL_reset_interp_ratio_cntrl(st + 0x110);
        return;
    }

    if (a3 == one) {
        int rewinding = is_acting_rewind_camera_dist_to_look_at(co + 0x11F0);
        timerDt = dt;
        if (!rewinding) {
            float r = GAMEUTIL_doit_interp_ratio_cntrl(st + 0x110, dt);
            if (r < 1.0f) {
                /* Old yaw, new yaw and r are read before the copy of out is stored: r is pinned to its argument
                   register and held by the empty asm so that it is moved there ahead of the second load. */
                char *p = co + 0x60;
                float from;
                float cur;
                register float t REGPIN("$f14");
                s128 old = *out;

                from = *(float *)(p + 0x30);
                t = r;
                ASM_BARRIER("" : : "f"(t));
                cur = *(float *)((char *)out + 0x30);
                *(s128 *)tmp = old;
                *(float *)((char *)out + 0x30) = GAMEUTIL_get_interp_yaw(from, cur, t);
                *(float *)((char *)out + 0x34) = GAMEUTIL_get_interp_pitch(*(float *)(p + 0x34),
                    *(float *)((char *)out + 0x34), r);
                update_by_yaw_pitch_mode_common_camera_data(out);
                if (camera_collision_check_with_keep(res, co, tmp, out, cam, 0) == a3) {
                    *out = *(s128 *)res;
                    update_by_cam_and_look_at_posi_mode_common_camera_data(out);
                }
            }
            return;
        }
    }
    PORT_GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl_4(timerDt, st + 0x110);
}

void CAM_reset_target_offset(TargetOffset *p)
{
    constructor_double_spring_interp_cntrl3D(p, 0.001f, 0.0f);
    constructor_double_spring_interp_cntrl((char *)p + 0x40, 0.001f);
    p->x60.q = ZeroVector.q;
    p->x70.q = ZeroVector.q;
    p->x80.q = ZeroVector.q;
    constructor_double_spring_interp_cntrl(p->spring90, 0.0001f);
    set_param_double_spring_interp_common(p->spring90, 10.0f, -1.0f, 5.0f, -1.0f);
    reset_double_spring_interp_cntrl(p->spring90, 1.0f);
    p->xB0 = 0;
    p->xC0.q = ZeroPoint.q;
    GAMEUTIL_constructor_look_at_vs_offset(p->lookD0);
    constructor_aim_angle_interp_cntrl(p->aim124, 0);
    constructor_aim_angle_interp_cntrl(p->aim134, 2);
    p->x144 = 0;
    p->x150.q = ZeroPoint.q;
    constructor_double_spring_interp_cntrl(p->spring160, 0.0001f);
    set_param_double_spring_interp_common(p->spring160, 10.0f, -1.0f, 5.0f, -1.0f);
    resetTargetOffset((char *)p);
}

/* Updates the target offset (reset in reset/movie/cutout). getSideUp is inlined so that its matrix and vectors sit
   after the caller's locals. The empty asm ranks the saved registers. */
void CAM_doit_target_offset(TargetOffset *ctl, CameraWork *cam, int a2, int a3, float f)
{
    CameraVec outA __attribute__((aligned(16)));
    CameraVec outB __attribute__((aligned(16)));
    TargetDesc dyn;
    float ratio;
    CameraVec *up = (CameraVec *)&cam->base.dir;
    CameraAxes *ax = (CameraAxes *)&cam->base.pos;
    int forced;
    int r;

    forced = 0;
    r = is_reset_or_lws_movie_or_cutout_game_camera((void *)a2);
    if (r == 1) {
        CAM_reset_target_offset(ctl);
        if (act_camera_cutout_game_camera_param_manager(a2 + 0x50, a2) != r)
            return;
        forced = 1;
    }
    ((void (*)(void *, void *, int))updateLookAtBlocked)(ctl, cam, a3);
    getSideUp(&outA, &outB, cam);
    ASM_BARRIER("" : : "r"(ctl), "r"(cam));
    /* The loop note stops gcc from reusing addresses worked out before it. */
    do {
        register void *own REGPIN("$5") = ctl; /* set before the other arguments, as in the Original */

        ((void (*)(void *, void *, void *, int))makeTargetDesc)(&dyn, own, cam, a2);
        ratio = GAMEUTIL_get_dist_ratio(cam->targetDist, 0.5f, dyn.x14);
        ctl->x80.q = ZeroVector.q;
        PORT_calcTargetOffset_5(&ctl->x80, ctl, &dyn, &ctl->x80, ratio, cam, a2, &outA, f, &outB, &ax->z, forced);
        PORT_addAvoidOffset_6(&ctl->x80, ctl,
            &ctl->x80, ratio, &dyn, cam, a2, forced, f);
    } while (0);
}

static void updateLookAtBlocked(TargetOffset *w, CameraWork *cam, void *to)
{
    float pos[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    char hit[0x50] __attribute__((aligned(16)));
    char *tgt;
    ObjLayout *lay;
    float noise;
    float d2;
    int r;
    CamSub *sub = *(CamSub **)cam;

    if (0.0f <= sub->x44 || 0.0f <= sub->x48) {
        tgt = cam->target;
        lay = GetLayoutClass(*(void **)tgt);
        if (w->x144 == 1) {
            noise = GAMEUTIL_get_object_move_noise(*(void **)tgt);
            d2 = vu0_distSq(lay->worldPos, w->x150.f);
            if (noise * noise <= d2) {
                w->x144 = 0;
            }
        }
        if (cam->x1834 != 0) {
            return;
        }
        vu0_sub3(d, cam->cur.lookAt.f, lay->worldPos);
        r = GAMEUTIL_check_and_get_normalize_vector(d, 0, d);
        if (r != 1) {
            return;
        }
        vu0_scale3(d, d, 0.29999999f);
        vu0_add3(pos, cam->cur.lookAt.f, d);
        if (camera_collision_check_direct(hit, (void *)lay->worldPos, pos, to, 1, 0, *(void **)(tgt + 0x2C8),
                                          1) == 0) {
            return;
        }
        w->x144 = r;
        w->x150.q = *(s128 *)*(int *)((char *)lay + 0x134);
    } else {
        w->x144 = 0;
    }
}

/* Fills the target descriptor: defaults, the target position from the control, then the interest position from the boss
   (mode 4/5 or work type 1/2) or the versus-offset control. The empty asm keeps the two zero stores in order. */
static void makeTargetDesc(TargetDesc *out, char *cam, char *ctl, GameCamera *base)
{
    char *src = 0;
    char *s2;
    int mode;

    s2 = *(char **)ctl;
    mode = base->mode;
    out->x0[2] = -1.0f;
    out->x0[0] = 1.0f;
    out->x0[1] = 1.0f;
    out->x0[3] = 1.0f;
    out->x10 = 0;
    *(int *)&out->x14 = 0;
    out->kind = 0;
    *(int *)&out->x1C[0] = 0;
    *(int *)&out->x1C[1] = 0;
    *(int *)&out->x1C[2] = 0;
    *(int *)&out->x1C[3] = 0;
    out->x2C = 0;
    out->pos = ZeroPoint.q;
    out->x0[0] = *(float *)(s2 + 0x1C);
    out->x0[1] = *(float *)(s2 + 0x20);
    out->x0[2] = *(float *)(s2 + 0x24);
    out->x0[3] = *(float *)(s2 + 0x28);
    out->x14 = *(float *)(ctl + 0x30);
    ASM_BARRIER("" : "+m"(out->x10));
    if (mode == 4) {
        out->kind = 3;
        src = base->x2ED0 + 0x10;
        out->x1C[0] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x94);
        out->x1C[1] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x98);
        out->x1C[2] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x9C);
        out->x1C[3] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0xA0);
    } else if (mode == 5) {
        out->kind = 4;
        src = base->x2FF0 + 0x10;
        goto boss2;
    } else {
        switch (*(int *)(s2 + 0x2C)) {
        case 1:
            out->kind = 3;
            out->x1C[0] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x94);
            out->x1C[1] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x98);
            out->x1C[2] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0x9C);
            out->x1C[3] = *(float *)(*(char **)((char *)base + 0x2ED0) + 0xA0);
            out->x2C = GAMEUTIL_get_boss_interest_position(&out->pos, 1);
            break;
        case 2:
            out->kind = 4;
        boss2:
            out->x1C[0] = *(float *)(*(char **)((char *)base + 0x2FF0) + 0x94);
            out->x1C[1] = *(float *)(*(char **)((char *)base + 0x2FF0) + 0x98);
            out->x1C[2] = *(float *)(*(char **)((char *)base + 0x2FF0) + 0x9C);
            out->x1C[3] = *(float *)(*(char **)((char *)base + 0x2FF0) + 0xA0);
            break;
        default: {
            int two = 2, one = 1;
            int vs = *(int *)(cam + 0xB0) == two;
            int st = act_local_vs_ofst_camera_place_status(ctl + 0x1270, ctl);
            if (st == one
                && get_nearest_camera_vs_ofst_cntrl_position(cam + 0xC0,
                    (void *)GetLayoutClass((void *)(*(int *)(ctl + 0x23C)))->worldPos, vs, cam + 0xC0) == st) {
                out->kind = two;
            } else {
                out->kind = 1;
            }
            out->x1C[0] = *(float *)(s2 + 0x34);
            out->x1C[1] = *(float *)(s2 + 0x38);
            out->x1C[2] = *(float *)(s2 + 0x3C);
            out->x1C[3] = *(float *)(s2 + 0x40);
        }
        }
    }
    if (src != 0) {
        out->x2C = *(int *)src;
        out->pos = *(s128 *)(src + 0x50);
    }
}

static void calcTargetOffset(void *out, TargetOffset *obj, float *prm, void *add, float ratio, float dt,
                             char *cam, int forced, void *m1, void *m2, void *pos, int opt)
{
    float v[4];
    float *p;
    char *q;
    float a, b, ofs, w, s;
    int mode;
    char *dst;
    void *r;

    p = (float *)(cam + 0x14);
    q = cam + 0xFC0;
    ofs = calcLookAtVsOffset(obj, (int *)prm, cam, forced, dt);
    w = 1.0f;
    mode = *(int *)(*(char **)cam + 0x18);
    a = p[2];
    b = p[4];
    if (mode == 1) {
        if (act_look_at_ofst_cut_camera_place_status(cam + 0x1270) == mode) {
            b = 0.0f;
            a = b;
        } else if (act_horse_look_at_ofst_decrease_camera_place_status(cam + 0x1270) == mode &&
                   GAMEUTIL_get_riding_horse_object((void *)(*(int *)(cam + 0x23C))) != 0) {
            a *= 0.5f;
            b *= 0.5f;
        }
    }
    v[0] = ofs * (p[1] + a * *(float *)(q + 0x40)) + (p[3] + b * *(float *)(q + 0x40));
    v[1] = p[5] + p[6] * *(float *)(q + 0x44);
    v[2] = v[3] = 0.0f;
    if (obj->x144 == 1) {
        float l0, l1;
        char *c = *(char **)cam;
        l0 = *(float *)(c + 0x44);
        if (l0 >= 0.0f) {
            if (v[0] < 0.0f ? l0 < -v[0] : l0 < v[0]) {
                if (v[0] >= 0.0f)
                    v[0] = l0;
                else
                    v[0] = -l0;
            }
        }
        l1 = *(float *)(c + 0x48);
        if (l1 >= 0.0f) {
            if (v[1] < 0.0f ? l1 < -v[1] : l1 < v[1]) {
                if (v[1] >= 0.0f)
                    v[1] = l1;
                else
                    v[1] = -l1;
            }
        }
    }
    GAMEUTIL_get_offset_position_by_option_space(&obj->x60, &ZeroPoint, v, 1, m1, m2, pos);
    if (hasSideOffset(p, (int **)cam) == 1) {
        dst = (char *)&obj->x70;
        v[0] *= obj->x17C;
        GAMEUTIL_get_offset_position_by_option_space(dst, &ZeroPoint, v, 1, m1, m2, pos);
        w = GAMEUTIL_get_interp_value(1.0f, prm[3], obj->x17C);
    } else {
        obj->x70.q = obj->x60.q;
        dst = (char *)&obj->x70;
    }
    s = doit_double_spring_interp_cntrl(obj->spring90, 0, w, dt);
    set_param_double_spring_interp_common(obj, s * prm[0], s * prm[2], s * prm[1], -1.0f);
    r = doit_double_spring_interp_cntrl3D(obj, dst, opt, dt);
    vu0_add3(out, add, r);
}

static float calcLookAtVsOffset(TargetOffset *obj, int *prm0, CameraWork *cam, int forced, float dt)
{
    register int *prm REGPIN("$18") = prm0;
    CameraVec la;
    CameraVec side;
    CameraVec m[4];
    CameraVec fwd;
    CameraVec v70;
    CameraVec dir;
    CameraVec dir2;
    CameraVec diff;
    CameraVec *ps = &side;
    CameraVec *py;
    CameraVec *pd;
    CameraVec *pf;
    EE_LONG tmp[11];
    float yaw, pitch;
    int r;
    float ang;
    float res = 1.0f;
    float sc;
    int own;
    EE_LONG *lo;
    char *sub;
    CameraVec *up;

    up = (CameraVec *)&cam->base.dir;
    sub = (char *)&cam->base.pos;
    ang = get_view_angle_camera_view_angle_cntrl(cam->viewAngle);
    own = *(int *)((char *)cam + 0x23C);
    memset(ps, 0, 0x10);
    side.f[1] = 1.0f;
    PORT_iosRotMatrixAxis_7(m, up, *(float *)((char *)cam + 0x1C0), 1);
    sc = 0.0f;
    vu0_cross(&fwd, &YUnitVector, up);
    vu0_normalize3(&fwd, &fwd);
    py = &v70;
    cross2(py, up, &fwd);
    iosApplyRotMatrix(ps, m, py);
    lo = (EE_LONG *)(obj->lookD0);
    GAMEUTIL_get_camera_target_look_at_position(&la, own);
    GAMEUTIL_set_parameter_look_at_vs_offset(*(float *)&prm[7], lo, *(float *)&prm[8], *(float *)&prm[9],
                                             *(float *)&prm[10], 1.0f);
    if (isOffsetMode3Or4(prm[6]) == 1) {
        if (prm[11] == 1) {
            if (isViewHeightInLimit((CameraHeightView *)cam, 1.0f) == 1)
                sc = 0.61086518f;
            GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(lo, isDirRatioMotionKind((void *)own, cam));
            GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(lo, sc);
            res = GAMEUTIL_doit_look_at_vs_offset(lo, sub, sub + 0x20, ang, &la, own, prm + 0xC, ps, dt);
        }
        obj->xB0 = prm[6];
    } else if (isOffsetMode1Or2(prm[6]) == 1) {
        int ok = 1;

        if (prm[6] == 2) {
            ObjLayout *lay = GetLayoutClass((void *)own);
            pd = &dir;
            vu0_sub3(pd, (char *)&obj->xC0, (void *)lay->worldPos);
            ok = GAMEUTIL_check_and_get_normalize_vector(pd, 0, pd);
        } else {
            pd = &dir;
            GAMEUTIL_get_local_directionZ(pd, (void *)own);
        }
        if (ok == 1) {
            r = GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, pd);
            if (r == ok) {
                int chg = prm[6] != obj->xB0;

                doit_aim_angle_interp_cntrl(obj->aim124, yaw, 0.0f, chg, dt);
                doit_aim_angle_interp_cntrl(obj->aim134, pitch, 0.0f, chg, dt);
                GAMEUTIL_get_direction_by_yaw_pitch(&dir2, *(float *)((char *)obj + 0x130), *(float *)((char *)obj + 0x140));
                pf = &diff;
                vu0_sub3(pf, &la, sub);
                GAMEUTIL_set_need_dir_ratio_flag_look_at_vs_offset(lo, 0);
                ASM_BARRIER("" : : "r"(lo));
                if (isViewHeightInLimit((CameraHeightView *)cam, 2.0f) == r) {
                    EE_LONG *src = (EE_LONG *)(obj->lookD0);
                    float f;

                    __builtin_memcpy(tmp, src, 0x54);
                    res = 2.4434609f;
                    GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(&tmp, res);
                    f = *(float *)&tmp;
                    if (f * GAMEUTIL_doit_look_at_vs_offset_vec(&tmp, sub + 0x20, ang, pf, own, pd, ps, dt) <= 0.0f)
                        sc = res;
                }
                GAMEUTIL_set_enable_side_change_angle_look_at_vs_offset(lo, sc);
                res = GAMEUTIL_doit_look_at_vs_offset_vec(lo, sub + 0x20, ang, pf, own, &dir2, ps, dt);
                obj->xB0 = prm[6];
                goto end;
            }
        }
        if (prm[6] != obj->xB0)
            obj->xB0 = 0;
    }
end:
    return res * *(float *)((char *)obj + 0xDC);
}

/* riding and blocked are pinned to $s7/$s6; dot3F0 returns in $f0; the reset 1.0f store goes through $f1. */
void CAM_doit_post_update_new_camera_data_target_offset(TargetOffset *ctl, CameraWork *cam, int a2, void *col, float f)
{
    struct { s128 dyn[3]; s128 diff; s128 to; s128 from; s128 dir; char hit[0x50]; char hit2[0x50]; float len; } L;
    char *src;
    char *sub;
    int one;
    int r;
    register int riding REGPIN("$23");
    int obj;
    register int blocked REGPIN("$22");
    float ratio;
    int miss;
    int st;
    int force;
    char *sm;
    float noise;
    float cosv;
    float one1;

    r = is_reset_or_lws_movie_or_cutout_game_camera((void *)a2);
    one = 1;
    ASM_BARRIER("" : "+r"(one));
    if (r == one) {
        resetit(ctl);
        return;
    }
    src = (char *)&cam->next.pos;
    sub = cam->target;
    obj = *(int *)sub;
    riding = *(int *)(sub + 0x2C8);
    blocked = 0;
    ratio = 1.0f;
    vu0_sub3(&L.diff, (char *)&ctl->x60, ctl->x30);
    vu0_add3(&L.to, &cam->next.lookAt, &L.diff);
    vu0_add3(&L.from, src, &L.diff);
    L.dir = *(s128 *)(src + 0x20);
    L.len = *(float *)(src + 0x38);
    if (!checkHitFlag(L.dyn, L.hit, src, &L.from, col, 1, riding)) {
        L.from = L.dyn[0];
        vu0_sub3(&L.dir, &L.to, &L.from);
        if (GAMEUTIL_check_and_get_normalize_vector(&L.dir, &L.len, &L.dir) != 1 || dot3F0(&L.dyn[1], &L.dir) <= 0.0f) {
            ratio = 0.0f;
            blocked = 1;
        }
    }
    if (!blocked) {
        miss = checkHitFlag(L.dyn, L.hit2, &L.from, &L.to, col, 0, riding);
        ratio = 1.0f;
        if (miss != 1)
            ratio = GAMEUTIL_get_dist_ratio(vu0_dist3b(&L.from, L.dyn), L.len * 0.39999998f, L.len);
    }
    st = 1;
    one1 = 1.0f;
    if (ratio < one1) {
        ctl->x1A0.q = *(s128 *)GetLayoutClass((void *)obj)->worldPos;
        ctl->x1B0.q = *(s128 *)(src + 0x20);
        if (ratio < ctl->x180)
            ctl->x180 = ratio;
        force = 1;
        sm = ctl->x184;
    } else {
        sm = ctl->x184;
        if (GAMEUTIL_get_cur_status_status_manager(sm) == 0)
            goto reset;
        noise = GAMEUTIL_get_object_move_noise_square(obj);
        cosv = iosGetCosf(0.34906587f);
        if (GAMEUTIL_get_status_continue_time_status_manager(sm) > one1) {
            if (vu0_distSq(&ctl->x1A0, (void *)GetLayoutClass((void *)obj)->worldPos) > noise)
                goto reset;
            if (vu0_dot3(&ctl->x1B0, src + 0x20) < cosv)
                goto reset;
        }
        force = 0;
        goto done;
    reset:
        ctl->x180 = one1;
        st = 0;
        force = 0;
    }
done:
    GAMEUTIL_doit_status_manager(sm, st, force, f);
    doit_double_spring_interp_cntrl(ctl->spring160, 0, ctl->x180, f);
}

/* State machine on w[0] (0 idle, 1 active, 2 releasing) with timers w[1], w[2]; when ctx+0x1838 == 1 it initialises
   both aim rotations instead. The last empty asm keeps that branch's epilogue shared; st is pinned to $4 and s is
   its copy. */
void CAM_doit_view_cut_avoid_cntrl(int *w, CameraWork *ctx, char **pp, float dt)
{
    int flag = ctx->x1838;
    char *c = ctx->visibility;
    char *p = *pp;
    float *wf = (float *)w;
    register int st REGPIN("$4");
    int s;

    if (flag == 1) {
        int *s0 = w + 3;
        int *s1 = w + 0x14;

        w[0] = 0;
        w[2] = 0;
        w[1] = 0;
        initRatio(s0);
        GAMEUTIL_constructor_interp_ratio_cntrl(w + 0xC);
        GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(w + 0xC, 1);
        s0[0] = 0;
        resetAimRot((AimRot *)s0);
        initRatio(s1);
        GAMEUTIL_constructor_interp_ratio_cntrl(w + 0x1D);
        GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(w + 0x1D, 1);
        s1[0] = 1;
        resetAimRot((AimRot *)s1);
        ASM_BARRIER_VOLATILE("");
    } else {
        st = w[0];
        s = st;
        if (st != 1) {
            if (*(int *)(p + 0x6C) == 0x65 && *(int *)(c + 0x44) != 0) {
                w[0] = 1;
                wf[1] = (wf[2] = 0.0f);
            } else if (s == 2) {
                float t = wf[2] + dt;

                wf[2] = t;
                if (*(float *)(p + 0x78) <= t && *(float *)(p + 0x94) <= t) {
                    w[0] = 0;
                    wf[1] = (wf[2] = 0.0f);
                }
            }
        } else {
            if (*(int *)(p + 0x6C) == 0x65) {
                float t = wf[1] + dt;

                wf[1] = t;
                if (!((*(int *)(c + 0x44) == 0) == st && 0.25f <= t))
                    goto done;
            }
            st = 2;
            w[0] = 2;
        done:
            if (st == 2)
                w[2] = 0;
        }
    }
}

/* Tracks the obstacle listed by listBossObstacles: updates its distance, gives a new one the free slot and clears a
   slot whose obstacle has gone; keeps the largest distance and whether it grew. There is one slot, but the Original
   loops over it. */
void CAM_doit_obstacle_avoid_cntrl(ObstacleWork *w, void *cam, void *game, void *coll, float dt)
{
    int n;
    int ids[1];
    int hit[1];
    int i;
    int j;
    int *growing;
    float max;
    float old;

    if (is_reset_or_lws_movie_or_cutout_game_camera(game) == 1) {
        clearSlot(&w->slot[0]);
        w->growing = 0;
        w->max = 0.0f;
        return;
    }
    n = 0;
    hit[0] = 0;
    listBossObstacles(&n, ids);
    for (i = 0; i < n; i++) {
        int found = 0;

        for (j = 0; j < 1; j++) {
            if (w->slot[j].id == ids[i]) {
                trackSlot(&w->slot[0], cam, dt);
                hit[j] = 1;
                found = 1;
                /* Two empty asms lengthen i's life, so it gets $s5 as in the Original. */
                ASM_BARRIER("");
                ASM_BARRIER("");
                break;
            }
        }
        if (!found) {
            for (j = 0; j < 1; j++) {
                ObstacleSlot *s = &w->slot[j];

                if (s->id == 0) {
                    s->dist = occupySlot(s, ids[i], cam);
                    s->time = 0.0f;
                    hit[j] = 1;
                    break;
                }
            }
        }
    }
    for (j = 0; j < 1; j++) {
        if (hit[j] == 0)
            clearSlot(&w->slot[j]);
    }
    w->max = 0.0f;
    growing = &w->growing;
    ASM_BARRIER("" : "+r"(growing)); /* keeps the flag's address in its own register */
    max = w->max;
    old = max;
    if (max < w->slot[0].dist) {
        w->max = w->slot[0].dist;
        max = w->max;
    }
    if (old < max) {
        ASM_BARRIER("" : : "r"(growing)); /* stops the 1 from being loaded before the branch */
        *growing = 1;
    } else {
        *growing = 0;
    }
}

static void updateLookAtVelocity(s128 *out, CameraWork *cam, int mode, float time)
{
    s128 look[1];
    float x[4] __attribute__((aligned(16)));
    float y[4] __attribute__((aligned(16)));
    float *axis = cam->base.dir.f;

    GAMEUTIL_get_camera_target_look_at_position(look, *(int *)((char *)cam + 0x23C));
    if (mode == 1) {
        out[0] = ZeroPoint.q;
        out[1] = ZeroPoint.q;
        out[2] = ZeroVector.q;
        out[3] = ZeroVector.q;
        ((int *)out)[17] = 0;
        ((int *)out)[16] = 0;
        out[0] = look[0];
        out[1] = look[0];
        return;
    }
    out[0] = out[1];
    out[1] = look[0];
    GAMEUTIL_get_vector_velocity_by_diff_move3D(out + 2, out + 2, out, out + 1, time);
    getAxisXY(x, y, axis, *(float *)((char *)cam + 0x1C0));
    GAMEUTIL_get_divide_vector_value((float *)(out + 3), (float *)(out + 3) + 1, (float *)(out + 3) + 2,
                                     (float *)(out + 2), x, y, axis);
}

void CAM_constructor_follow_rot(FollowRot *c)
{
    GAMEUTIL_constructor_interp_ratio_cntrl(c);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(c, 1);
    GAMEUTIL_set_param_interp_ratio_cntrl(c, 0.0f, 0.5f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->ratio20);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(c->ratio20, 1);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->ratio40);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(c->ratio40, 1);
    GAMEUTIL_set_param_interp_ratio_cntrl(c->ratio40, 0.0f, 0.5f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[0].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[0].value, 0.0f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[1].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[1].value, 0.0f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[2].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[2].value, 0.0f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[3].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[3].value, 0.0f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[4].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[4].value, 0.0f);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->axis[5].ratio);
    GAMEUTIL_reset_interp_value_cntrl(c->axis[5].value, 0.0f);
    c->x170.q = ZeroPoint.q;
    c->x180.q = ZeroPoint.q;
    c->x190.q = ZeroPoint.q;
    c->x1A0 = 0.0f;
    c->x1A4 = 0.0f;
    c->x1A8 = 0.0f;
    c->x1AC = 0.0f;
    c->x1B0 = 0.0f;
    c->x1B4 = 0.0f;
    c->x1B8 = 0.0f;
    constructor_double_spring_interp_cntrl3D(c->spring, 0.001f, 0.0f);
    c->x200.q = ZeroVector.q;
}

static void updateFollowAxisWeights(FollowRot *c, CameraWork *b, float t)
{
    int obj;
    char *kind;
    int k;
    float w;

    obj = CAM_get_ground_contact_obj((int *)(b->target));
    if (obj != 0) {
        kind = GAMEUTIL_get_motion_kind((void *)obj);
        if (kind != 0)
            k = *(int *)(kind + 0x6C) & 0xF;
        else
            k = 1;
    } else {
        k = 1;
    }
    w = 0.0f;
    if (k == 1 || k == 2)
        w = 1.0f;
    updateRatioValue(c->axis[0].ratio, c->axis[0].value, w, t);
    w = 0.0f;
    if (k == 1 || k == 3)
        w = 1.0f;
    updateRatioValue(c->axis[1].ratio, c->axis[1].value, w, t);
    w = 0.0f;
    if (k == 1 || k == 4)
        w = 1.0f;
    updateRatioValue(c->axis[2].ratio, c->axis[2].value, w, t);
    w = 0.0f;
    if (k == 1 || k == 5)
        w = 1.0f;
    updateRatioValue(c->axis[3].ratio, c->axis[3].value, w, t);
    w = 0.0f;
    if (k == 1 || k == 6)
        w = 1.0f;
    updateRatioValue(c->axis[4].ratio, c->axis[4].value, w, t);
    w = 0.0f;
    if (k == 1 || k == 7)
        w = 1.0f;
    updateRatioValue(c->axis[5].ratio, c->axis[5].value, w, t);
}

/* Turns the camera towards the look-at points: yaw by the first, pitch by the second. Returns 1 if either changed. */
static int turnTowardLookAt(FollowRot *c, CameraWork *b, char *mode, float t)
{
    FVec4 yawDir;
    FVec4 pitchDir;
    FVec4 d;
    int yawOn;
    int pitchOn;
    char *def = *(char **)b;
    float *cur = (float *)&b->cur;
    float *out = b->base.pos.f;
    int moved;

    updateLookOffsetSpring(c, &b->base.lookAt, (char *)&b->cur.lookAt, *(void **)((char *)b + 0x23C),
                           (SpringParam **)b, mode, t);
    calcFollowPoints(&yawOn, &pitchOn, c, (char **)b, mode, t);
    moved = 0;
    if (yawOn == 1) {
        float yaw;

        vu0_sub3(d, &c->x180, out);
        vu0_normalize3(d, d);
        GAMEUTIL_divide_yaw_pitch_dir(yawDir, 0, d);
        moved = 1;
        yaw = GAMEUTIL_get_yaw_by_direction(yawDir);
        if (*(float *)(def + 0x7C) < 0.0f)
            out[0x30 / 4] = yaw;
        else
            out[0x30 / 4] = GAMEUTIL_increase_yaw_region(
                cur[0x30 / 4], GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(cur[0x30 / 4], yaw), b->xF30,
                *(float *)(def + 0x7C) * 0.017453292519943295f, 0, 0);
    }
    if (pitchOn == 1) {
        vu0_sub3(d, &c->x190, out);
        vu0_normalize3(d, d);
        GAMEUTIL_divide_yaw_pitch_dir(0, pitchDir, d);
        moved = 1;
        out[0x34 / 4] = GAMEUTIL_increase_pitch(
            0, 0, cur[0x34 / 4],
            GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(cur[0x34 / 4], GAMEUTIL_get_pitch_radi(pitchDir)),
            *(float *)(def + 0x84) * 0.017453292519943295f, *(float *)(def + 0x88) * 0.017453292519943295f);
    }
    if (moved == 1)
        GAMEUTIL_get_direction_by_yaw_pitch(out + 0x20 / 4, out[0x30 / 4], out[0x34 / 4]);
    return moved;
}

static void calcLocalLookOffset(void *out, float *pos, float *base, char *lim, void *mtx)
{
    FVec4 d;
    FVec4 dx;
    FVec4 dy;
    FVec4 dz;
    FVec4 loc;

    GAMEUTIL_get_local_directionX(dx, mtx);
    GAMEUTIL_get_local_directionY(dy, mtx);
    GAMEUTIL_get_local_directionZ(dz, mtx);
    vu0_sub3(d, pos, base);
    loc[0] = vu0_dot3(d, dx);
    loc[1] = vu0_dot3(d, dy);
    loc[2] = vu0_dot3(d, dz);
    loc[3] = 0.0f;
    loc[0] = getSignedInterpValue(lim + 0x80, lim + 0xAC, loc[0]);
    loc[1] = getSignedInterpValue(lim + 0xD8, lim + 0x104, loc[1]);
    loc[2] = getSignedInterpValue(lim + 0x130, lim + 0x15C, loc[2]);
    GAMEUTIL_get_offset_position_by_option_space(out, &ZeroVector, loc, 1, dx, dy, dz);
}

static void rotateByTargetAngle(float *dst, FollowRot *w, float *v, char **pp)
{
    float d0[4] __attribute__((aligned(16)));
    float d1[4] __attribute__((aligned(16)));
    float c[4] __attribute__((aligned(16)));
    float m[16] __attribute__((aligned(16)));
    float a0, a1, r;
    ObjLayout *lc;

    a0 = *(float *)(*pp + 0x70) * 0.017453292519943295f;
    a1 = *(float *)(*pp + 0x74) * 0.017453292519943295f;
    *(s128 *)d0 = *(s128 *)((char *)pp + 0xC0);
    d0[1] = 0.0f;
    vu0_normalize3(d0, d0);
    lc = GetLayoutClass((void *)(*(int *)((char *)pp + 0x23C)));
    vu0_sub3(d1, lc->worldPos, (float *)((char *)pp + 0xA0));
    d1[1] = 0.0f;
    vu0_normalize3(d1, d1);
    w->x1B0 = iosGetACosfExact(vu0_dot3(d0, d1));
    if (a0 >= 0.0f && a1 >= 0.0f)
        w->x1B4 = GAMEUTIL_get_dist_ratio(w->x1B0, a0, a1);
    else
        w->x1B4 = 0.0f;
    vu0_cross(c, d0, d1);
    if (c[1] < 0.0f)
        w->x1B4 = -w->x1B4;
    r = w->x1B4 * (*(float *)(*pp + 0x78) * 0.017453292519943295f);
    w->x1B8 = r;
    if (r != 0.0f) {
        iosRotMatrixY(m, r);
        vu0_apply(dst, m, v);
    } else {
        *(s128 *)dst = *(s128 *)v;
    }
}

void setAspect(int unusedMode) {
    int temp_s0;
    int temp_s0_2;
    int temp_v0;
    signed char *temp_v0_2;

    temp_s0 = _optionWorkChk(2);
    set_screen_wide_and_progressive(temp_s0, _optionWorkChk(6));
    temp_v0 = get_main_cameraman();
    if (temp_v0 != 0) {
        temp_v0_2 = get_camera_obj((void *) temp_v0);
        if (temp_v0_2 != NULL) {
            temp_s0_2 = getDrawScreenWidth();
            set_camera_obj_screen_size(temp_v0_2, temp_s0_2, getDrawScreenHeight());
            update_camera_obj(temp_v0_2);
        }
    }
}

void *CAM_get_parent_obj_by_base_space(int type, void *sheet, void *obj, void *cam)
{
    void *o;

    if (type == 1)
        return 0;
    if (type == 2 || type == 8)
        return get_cur_camera_target(cam);
    if (type == 3)
        return GAMEUTIL_get_boss_obj();
    if (type == 4)
        return getBossCloudObj();
    if (type == 7) {
        o = GAMEUTIL_get_boss_obj();
        if (o != 0)
            return o;
        return getBossCloudObj();
    }
    if (type == 5)
        return GAMEUTIL_get_obj_from_stagelayout_sheet(sheet);
    if (type == 6)
        return obj;
    return 0;
}

void CAM_shuffle_lws_base_space_target_boss_interest_axis_X(void)
{
    if (iosGetRandom() < 0.5f) {
        D_0017B680 = 1;
        return;
    }
    D_0017B680 = 0;
}

float CAM_get_yaw_velocity(float a, float b, float target, float cur, float range, float exp)
{
    float limit = range * 0.5f;
    float t = target * 0.0174532925f;
    float c = cur * 0.0174532925f;
    float d;
    float delta;

    limit *= 0.0174532925f;
    d = GAMEUTIL_get_difference_yaw_and_yaw(a, b);
    delta = t - c;
    return c + delta * powf(getLimitRatio(d, limit), exp);
}

float CAM_get_pitch_velocity(float a, float b, float target, float cur, float range, float exp)
{
    float half = range * 0.5f;
    float c = cur * 0.0174532925f;
    float t = target * 0.0174532925f;
    float limit = half * 0.0174532925f;
    float d = GAMEUTIL_get_difference_pitch_and_pitch(a, b);
    float r = (limit <= d) ? 1.0f : d / limit;

    return c + (t - c) * powf(r, exp);
}

int CAM_is_reach_aim_yaw(float *out, int dir, float a, float b, float c, float d)
{
    int r = 0;
    float t;

    if (a == d || c == d) {
        c = d;
        r = 1;
    } else if (dir == 1) {
        t = d;
        if (d < a)
            t = d + 6.283185307179586f;
        if (t < a + b) {
            c = d;
            r = 1;
        }
    } else if (dir == -1) {
        t = d;
        if (a < d)
            t = d - 6.283185307179586f;
        if (a - b < t) {
            c = d;
            r = 1;
        }
    }
    if (out != 0)
        *out = c;
    return r;
}

int CAM_is_reach_aim_pitch(float *out, int dir, float start, float unused, float pitch, float aim)
{
    int reached = 0;

    if (start == aim || pitch == aim) {
        pitch = aim;
        reached = 1;
    } else if (dir == 1) {
        if (aim < pitch) {
            pitch = aim;
            reached = 1;
        }
    } else if (dir == -1) {
        if (pitch < aim) {
            pitch = aim;
            reached = 1;
        }
    }
    if (out != 0) {
        *out = pitch;
    }
    return reached;
}

float CAM_near_to_aim_yaw(int *direction, float from, float step, float aim)
{
    float result = 0.0f;
    int moved = GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(&result, from, step, aim);
    clampYaw(&result, moved, from, result, aim, step);
    if (direction)
        *direction = moved;
    return result;
}

float CAM_near_to_aim_pitch(int *direction, int clip, float from, float step, float aim, float high, float low)
{
    float result = 0.0f;
    int moved = GAMEUTIL_inc_or_dec_for_near_to_aim_pitch(&result, clip, from, step, aim, high, low);
    clampPitch(&result, moved, from, result, aim);
    if (direction)
        *direction = moved;
    return result;
}

void CAM_get_camera_position_by_look_at(float *pos, float *dir, float *look_at, float dist)
{
    float t[4] __attribute__((aligned(16)));
    vu0_scale3(t, dir, -dist);
    vu0_add3(pos, look_at, t);
}

int CAM_get_camera_space_axisXY(float *x, float *y, float *dir, float rot)
{
    FVec4 m[4];
    FVec4 side;
    FVec4 up;

    iosRotMatrixAxis(m[0], rot, dir, 1);
    vu0_cross(side, &YUnitVector, dir);
    vu0_normalize3(side, side);
    if (x != 0)
        iosApplyRotMatrix(x, m[0], side);
    if (y != 0) {
        vu0_cross(up, dir, side);
        iosApplyRotMatrix(y, m[0], up);
    }
    if (dir[1] < 0.0f ? -0.9999f <= dir[1] : dir[1] <= 0.9999f)
        return 1;
    return 0;
}

int CAM_get_new_look_at_posi_from_camera_posi_and_rotXY(float *out, int flag, float *dir, float *pos, float *eye,
                                                         float rotX, float rotY, float len)
{
    FVec4 m[4];
    FVec4 axis;
    FVec4 ofs;
    FVec4 v;
    int nx = !GAMEUTIL_is_nearly_equal_zero(rotX, 0.0001f);
    int ny = !GAMEUTIL_is_nearly_equal_zero(rotY, 0.0001f);

    if (nx == 1 || ny == 1 || flag == 0) {
        memset(v, 0, 16);
        v[2] = 1.0f;
        if (ny) {
            iosRotMatrixY(m[0], rotY);
            iosApplyRotMatrix(v, m[0], v);
        }
        if (nx) {
            vu0_cross(axis, &YUnitVector, v);
            iosRotMatrixAxis(m[0], rotX, axis, 0);
            iosApplyRotMatrix(v, m[0], v);
        }
        create_original_view_matrix(m[0], ZeroPoint.f, eye, YUnitVector.f);
        iosTransposeMatrix(m[0], m[0]);
        iosApplyRotMatrix(v, m[0], v);
        vu0_scale3(ofs, v, len);
        vu0_add3(out, pos, ofs);
        return 1;
    }
    *(u_long128 *)out = *(u_long128 *)dir;
    return 0;
}

float CAM_get_interp_ratio_by_time(int mode, float a, float b, float t, float bias)
{
    float r = 1.0f;

    if (0.0f < t)
        r = GAMEUTIL_get_cos_ratio(a, b, 0.0f, t);
    if (mode == 0)
        r = 1.0f - r;
    if (0.0f < bias)
        r = r * (1.0f - bias) + bias;
    return r;
}

int CAM_act_ray_check_for_camera(void *out, void *a, void *b, void *c, void *d, void *e)
{
    char buf[0x50] __attribute__((aligned(16)));
    int r = camera_collision_check_direct(buf, a, b, c, (int)d, 0, e, 1) == 0;
    if (!r) {
        if (out != 0)
            ConvertFromCollisionPointToDynamics(out, buf);
    }
    return r;
}

void CAM_add_plane_offset_in_position(float *out, float *pos, float *dir, float scale)
{
    float tmp[4] __attribute__((aligned(16)));

    vu0_scale3(tmp, dir, scale);
    vu0_add3(out, pos, tmp);
}

void CAM_get_mul_ratio_offset_per_axis(float *out, float *v, float *x, float *y, float *z,
    float xp, float xm, float yp, float ym, float zp, float zm)
{
    float tmp[4] __attribute__((aligned(16)));
    float r[3];

    GAMEUTIL_get_divide_vector_value(&r[0], &r[1], &r[2], v, x, y, z);
    if (r[0] >= 0.0f) r[0] *= xp; else r[0] *= xm;
    if (r[1] >= 0.0f) r[1] *= yp; else r[1] *= ym;
    if (r[2] >= 0.0f) r[2] *= zp; else r[2] *= zm;
    vu0_scale3(out, x, r[0]);
    vu0_scale3(tmp, y, r[1]);
    vu0_add3(out, out, tmp);
    vu0_scale3(tmp, z, r[2]);
    vu0_add3(out, out, tmp);
}

void CAM_copy_camera_base_data(void *arg0, void *arg1)
{
    (*(EE_LONG *)((char *)(arg0) + 0)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0));
    (*(EE_LONG *)((char *)(arg0) + 8)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 8));
    (*(EE_LONG *)((char *)(arg0) + 0x10)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x10));
    (*(EE_LONG *)((char *)(arg0) + 0x18)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x18));
    (*(EE_LONG *)((char *)(arg0) + 0x20)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x20));
    (*(EE_LONG *)((char *)(arg0) + 0x28)) = (EE_LONG) (*(EE_LONG *)((char *)(arg1) + 0x28));
}

void CAM_set_all_camera_base_data(CameraBaseData *d, CameraVec *pos, CameraVec *target, float x20, float x24, float x28)
{
    d->pos.q = pos->q;
    d->target.q = target->q;
    d->x20 = x20;
    d->x24 = x24;
    d->x28 = x28;
}

void CAM_interp_reset_aim_rot_common(AimRot *arg0)
{
    (arg0->busy) = 1;
}

void CAM_set_clip_max_rot_vel_aim_rot_common(AimRot *p, float f)
{
    p->maxVel = f * 0.0174532925f;
}

void CAM_set_yaw_shortest_rot_flag_aim_rot_common(AimRot *arg0, int arg1)
{
    (arg0->shortest) = arg1;
}

void CAM_set_interp_param_aim_rot_common(AimRot *p, float start, float duration)
{
    if (p->busy == 0) {
        GAMEUTIL_set_param_interp_ratio_cntrl(p->ratio, start, duration);
    }
}

void CAM_set_interp_param_extend_aim_rot_common(AimRot *p, float a, float b, float c)
{
    if (p->busy == 0) {
        GAMEUTIL_set_param_extend_interp_ratio_cntrl(p->ratio, a, b, c);
    }
}

int CAM_is_inside_of_stop_region_aim_rot_common(AimRot *arg0)
{
    return (arg0->done);
}

void CAM_init_aim_angle_rot(AimRot *r, int target)
{
    r->pitch = 0;
    r->active = 0;
    r->done = 0;
    r->maxVel = -1.0f;
    r->shortest = 1;
    r->high = 1.483529806137085f;
    r->low = -1.483529806137085f;
    r->clip = 1;
    r->busy = 0;
    GAMEUTIL_constructor_interp_ratio_cntrl(r->ratio);
    GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(r->ratio, 1);
    r->pitch = target;
    resetAimRot(r);
}

void CAM_reset_aim_angle_rot(AimRot *object)
{
    stopAimRot(object);
    object->busy = 0;
    GAMEUTIL_reset_interp_ratio_cntrl((int *)(object->ratio));
}

int CAM_is_inside_of_region_aim_angle_rot(float *first, float *second, int *mode,
                                        float value, float center, float width)
{
    if (*mode == 0)
        return GAMEUTIL_is_inside_of_region_yaw(first, second, value, center, width);
    return GAMEUTIL_is_inside_of_region_pitch(first, second, value, center, width);
}

void CAM_constructor_target(CameraTarget *t, void *a)
{
    t->obj = 0;
    t->changed = 0;
    GAMEUTIL_constructor_interp_ratio_cntrl(t->ratio);
    t->prevValid = 0;
    t->outValid = 0;
    t->kind = 0;
    t->riding = 0;
    GAMEUTIL_init_record_info(t->record, 4, 30, a, 0);
}

void CAM_destructor_target(CameraTarget *target)
{
    GAMEUTIL_destructor_record_info((RecordInfo *)(target->record));
}

void CAM_doit_target(CameraTarget *cn, void *obj, float dt)
{
    char *s2;
    char *kind;
    int fl;

    cn->obj = obj;
    if (obj == 0)
        return;
    kind = GAMEUTIL_get_motion_kind(obj);
    if (kind != cn->kind) {
        cn->changed = 1;
        s2 = cn->ratio;
        GAMEUTIL_reset_interp_ratio_cntrl(s2);
        if (cn->outValid != 0) {
            cn->prev = cn->out;
            cn->prevValid = 1;
        } else {
            cn->prevValid = 0;
        }
        cn->kind = (MotionParam *)kind;
        if (kind != 0)
            cn->cur = *(MotionParam *)kind;
    } else {
        cn->changed = 0;
        s2 = cn->ratio;
    }
    GAMEUTIL_set_param_interp_ratio_cntrl(s2, 0.0f, 1.0f);
    GAMEUTIL_doit_interp_ratio_cntrl(s2, dt);
    updateMotionParamOutput(cn);
    cn->riding = GAMEUTIL_get_riding_horse_object(cn->obj);
    fl = GAMEUTIL_is_floating_now((void *)CAM_get_ground_contact_obj((int *)cn));
    GAMEUTIL_add_data_record_info(cn->record, &fl);
}

int CAM_is_motion_kind_change_target(CameraTarget *arg0)
{
    return (arg0->changed);
}

float CAM_get_motion_kind_interp_timer_target(CameraTarget *object)
{
    return GAMEUTIL_get_interp_timer_interp_ratio_cntrl(object->ratio);
}

float CAM_get_motion_kind_interp_ratio_target(CameraTarget *object)
{
    return GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(object->ratio);
}

int CAM_motion_kind_is_look_around_motion_target(CameraTarget *arg0)
{
    return ((unsigned int) (arg0->out.x68) >> 0x1C) & 1;
}

int CAM_motion_kind_act_auto_yaw_rot_target(CameraTarget *arg0)
{
    return ((unsigned int) (arg0->out.x68) >> 0x1D) & 1;
}

int CAM_motion_kind_is_accept_auto_rot_motion_target(CameraTarget *arg0)
{
    return ((unsigned int) (arg0->out.x68) >> 0x1E) & 1;
}

unsigned int CAM_motion_kind_is_accept_follow_rot_motion_target(CameraTarget *arg0)
{
    return (unsigned int) (arg0->out.x68) >> 0x1F;
}

int CAM_get_motion_kind_follow_rot_axis_attr_target(int *camera) {
    int temp_v0_2;
    void *temp_v0;

    temp_v0_2 = CAM_get_ground_contact_obj(camera);
    if (temp_v0_2 != 0) {
        temp_v0 = (void *)GAMEUTIL_get_motion_kind((void *)temp_v0_2);
        if (temp_v0 != NULL) {
            return (*(int *)((char *)(temp_v0) + 0x6C)) & 0xF;
        }
    }
    return 1;
}

int CAM_motion_kind_is_mode_lock_target(CameraTarget *arg0)
{
    return ((unsigned int) (arg0->out.x6C) >> 5) & 1;
}

EE_LONG CAM_motion_kind_get_interest_dir_reset_attr_target(MotionCam *cam)
{
    EE_LONG attr = cam->reset;

    if (attr != 0) {
        return attr;
    }
    if (cam->motion != 0 && GAMEUTIL_get_motion_kind(cam->motion) != 0) {
        int r = ((MotionKind *)GAMEUTIL_get_motion_kind(cam->motion))->reset;

        return r;
    }
    return 0;
}

void CAM_set_target_display_flag(int *t, int on)
{
    if (*t != 0) {
        LayoutFlags *l = (LayoutFlags *)GetLayoutClass((void *)(*t))->model;
        l->hide = on == 0;
    }
}

int CAM_get_target_obj(int *arg0)
{
    return *arg0;
}

int CAM_get_target_riding_obj(CameraTarget *arg0)
{
    return (int)arg0->riding;
}

int CAM_get_ground_contact_obj(int *p)
{
    int v = p[0xB2];

    if (v != 0) {
        return v;
    }
    return p[0];
}

int CAM_is_target_float(CameraTarget *camera, int count)
{
    char *records = camera->record;
    int i;

    if (count <= 0 || *(int *)(records + 0xC) < count)
        count = *(int *)(records + 0xC);
    for (i = 0; i < count; i++) {
        if (*GAMEUTIL_get_data_record_info(records, i) == 1)
            return 1;
    }
    return 0;
}

int CAM_is_target_fast_moving(CameraTarget *camera)
{
    void *target;

    if (camera->riding != 0)
        target = camera->riding;
    else
        target = camera->obj;
    if (GAMEUTIL_is_horse_obj(target) == 1) {
        int status = 0;
        GAMEUTIL_get_horse_move_status(&status, target);
        switch ((unsigned int)status) {
        case 3:
        case 4:
            return 1;
        }
        return 0;
    }
    return (camera->out.x6C >> 4) & 1;
}

void CAM_constructor_target_visibility(TargetVisibility *c)
{
    GAMEUTIL_constructor_position_filter((char *)c);
    c->x30 = 0;
    GAMEUTIL_reset_status_manager(c->status, 0);
    c->state = 0;
    GAMEUTIL_reset_collision_info(c->collision);
    GAMEUTIL_reset_collision_info(c->collision2);
    GAMEUTIL_constructor_interp_ratio_cntrl(c->ratio);
    GAMEUTIL_set_param_interp_ratio_cntrl(c->ratio, 0.0f, 1.5f);
    GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(c->ratio);
    c->returning = 0;
}

void CAM_doit_objective_target_visibility(TargetVisibility *ctx, void *from, CameraWork *cam, void *arg, void *to)
{
    char dyn[0x30] __attribute__((aligned(16)));
    char *sub = cam->target;
    int miss;

    updateTargetPosFilter(ctx, (void *)GetLayoutClass(*(void **)sub)->worldPos, cam, arg);
    ctx->state = GAMEUTIL_get_cur_status_status_manager(ctx->status);
    miss = checkHitVisible(dyn, ctx, from, to, sub);
    if (miss == 1) {
        GAMEUTIL_reset_collision_info(ctx->collision);
        ctx->state = 0;
    } else {
        GAMEUTIL_set_data_by_dynamics_collision_info(ctx->collision, dyn, 0);
        if (ctx->state == 0)
            ctx->state = 1;
    }
}

int CAM_is_visible_now_target_visibility(TargetVisibility *arg0)
{
    return (arg0->state) == 0;
}

int CAM_is_return_cam_posi_target_visibility(TargetVisibility *arg0)
{
    return (arg0->returning);
}

void CAM_init_camera_warp_cntrl(WarpCntrl *arg0, int arg1, int arg2, int arg3) {
    (arg0->x0) = arg1;
    (arg0->x14) = 0.087266461f;
    (arg0->xC) = arg2;
    (arg0->x1C) = arg3;
    (arg0->x18) = 0.087266461f;
    CAM_reset_camera_warp_cntrl(arg0);
}

/* For CAM_constructor_look_at_spring; the Original's .rodata has it before the next function's constant. */
static const QuadInit RO_00181070 = { { 2.0f, 2.0f, 2.0f, 0.0f } };

void CAM_reset_camera_warp_cntrl(WarpCntrl *work)
{
    *(int *)&work->x4 = 0;
    *(int *)&work->x8 = 0;
    *(int *)&work->x10 = 0;
    *(int *)&work->x20 = 0;
    work->x24 = 0;
    work->x28 = 0;
    work->x2C = 0;
    work->x30 = work->x34 = work->x38 = 3.4028235e38f;
    work->x3C = 1.0f;
}

void CAM_doit_camera_warp_cntrl(void *a, void *b, float p, float q, float r, float t)
{
    updateTargetMovedAfterReset(a, b);
    updateWarpRatio(a, b, t);
    updateWarpTurn(a, b, p, q, t);
    updateWarpTimer(a, b, r, t);
}

int CAM_act_warp_camera_warp_cntrl(WarpCntrl *w, float x, float y, int unused, int manager)
{
    if (*(int *)(get_game_camera(manager) + 0x40) == 0) {
        if ((0.0f < x && x <= w->x8) || (0.0f < y && y <= w->x10) || 0.0001f <= w->x20 || w->x28 == 1) {
            reset_warp(w);
            return 1;
        }
    }
    return 0;
}

void CAM_set_invisible_warp_apply_range_camera_warp_cntrl(WarpCntrl *p, float f1, float f2)
{
    p->x14 = f1;
    p->x18 = f2;
}

void CAM_act_warp_order_camera_warp_cntrl(WarpCntrl *arg0)
{
    (arg0->x28) = 1;
}

void CAM_reset_view_cut_avoid_cntrl(ViewCut *p, int mode)
{
    p->state = 0;
    p->yawAngle = p->pitchAngle = 0.0f;
    initAimRot(&p->yaw, 0);
    initAimRot(&p->pitch, 1);
    if (mode == 1)
        CAM_set_param_view_cut_avoid_cntrl(p, 0.0f, 0.0f);
}

float CAM_get_update_yaw_by_view_cut_avoid_cntrl(ViewCut *control, void *unused, char **parameters,
                                               float from, float aim, float delta)
{
    char *rotation = (char *)&control->yaw;
    char *parameter = *parameters;
    int on = control->state == 1;
    setExtendedCommon(rotation, control->x94,
                      *(float *)(parameter + 0x74), *(float *)(parameter + 0x78));
    return CAM_doit_aim_angle_rot((AimRot *)rotation, on, from, aim, 0.0f, 0.0f,
                                 *(float *)(parameter + 0x7C), *(float *)(parameter + 0x80),
                                 *(float *)(parameter + 0x84), *(float *)(parameter + 0x88), delta);
}

float CAM_get_update_pitch_by_view_cut_avoid_cntrl(ViewCut *control, CameraWork *camera, char **parameters,
                                                 float from, float aim, float delta)
{
    char *rotation = (char *)&control->pitch;
    char *parameter = *parameters;
    int on = 0;
    if (control->state == 1) {
        int attribute = get_cur_attr_camera_default_angle((CameraDefaultAngle *)((int *)(camera->defaultAngle)));
        if (attribute != 2 || get_attr_camera_target_lost_angle((int *)(camera->lostAngle)) == 2)
            on = 1;
    }
    setExtendedCommon((char *)&control->pitch, control->x98,
                      *(float *)(parameter + 0x90), *(float *)(parameter + 0x94));
    return CAM_doit_aim_angle_rot((AimRot *)rotation, on, from, aim, 0.0f, 0.0f,
                                 *(float *)(parameter + 0x98), *(float *)(parameter + 0x9C),
                                 *(float *)(parameter + 0xA0), *(float *)(parameter + 0xA4), delta);
}

int CAM_is_acting_view_cut_avoid_cntrl(int *arg0)
{
    return *arg0 != 0;
}

void CAM_set_param_view_cut_avoid_cntrl(ViewCut *p, float f1, float f2)
{
    p->x94 = f1;
    p->x98 = f2;
}

void CAM_reset_obstacle_avoid_cntrl(ObstacleWork *pa0)
{
    pa0->slot[0].id = 0;
    pa0->slot[0].dist = 0;
    pa0->slot[0].time = 0;
    pa0->growing = 0;
    pa0->max = 0;
}

int CAM_is_need_obstacle_avoid_ofst(GameCamera *p)
{
    int mode = get_game_camera_cur_mode(PS2_IMPLICIT(p));
    if (mode == 1 && *(int *)(*(char **)((char *)p + 0x2C44) + 0xA8) == mode &&
        *(int *)((char *)p + 0x2AC8) == *(int *)(*(char **)((char *)p + 0x2C44) + 0xA8))
        return 1;
    return 0;
}

int CAM_act_avoid_rot_obstacle_avoid_cntrl(CameraWork *camera, CameraSettings **context)
{
    ObstacleAvoid *avoid = (ObstacleAvoid *)(camera->obstacleAvoid);
    int result;
    if ((*context)->enabled == 0 || avoid->active == 0) {
        result = 0;
    } else {
        float delta = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(camera->xF34,
            camera->base.pitch);
        result = 0;
        if (!(delta <= 0.0f))
            result = 1;
    }
    return result;
}

int CAM_is_use_obstacle_target_ofst_interp_coe(float fparg0, float fparg1)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 < fparg1)) {
        var_v0 = 0;
    }
    return var_v0;
}

void CAM_constructor_base_look_at(BaseLookAt *p)
{
    p->x0.q = ZeroPoint.q;
    p->x10.q = ZeroPoint.q;
    p->x20.q = ZeroVector.q;
    p->x30.q = ZeroVector.q;
    p->x40 = p->x44 = 0.0f;
}

void CAM_doit_base_look_at(void *a, void *b, void *cam, void *d, float t)
{
    updateLookAtVelocity(a, b, is_reset_or_lws_movie_or_cutout_game_camera(cam), t);
    calcViewHalfExtents(a, b, d);
}

void CAM_constructor_look_at_spring(char *c)
{
    QuadInit v = RO_00181070;
    constructor_double_spring_interp_cntrl3D(c, 0.001f, 0.0f);
    constructor_double_spring_interp_cntrl3D(c + 0x40, 0.001f, 0.0f);
    reset_double_spring_interp_cntrl3D(c + 0x40, &v);
}

void CAM_doit_look_at_spring(void *a, int *b, void *c, float f)
{
    int r = is_reset_or_lws_movie_or_cutout_game_camera(c);
    PORT_returnLookAtSpring_8(a, b, *b, r, f);
    stepLookAtSpring(a, b, r, f);
}

void CAM_reset_mode_ratio_follow_rot(FollowRot *control, int mode, FollowRotationParams *parameters)
{
    float ratio = 0.0f;
    float duration = 1.0f;
    switch (mode) {
    case 2:
        ratio = parameters->mode2->ratio;
        duration = parameters->mode2->duration;
        break;
    case 3:
        ratio = parameters->mode3->ratio;
        duration = parameters->mode3->duration;
        break;
    case 4:
        ratio = parameters->mode4->ratio;
        duration = parameters->mode4->duration;
        break;
    case 5:
        ratio = parameters->mode5->ratio;
        duration = parameters->mode5->duration;
        break;
    case 6:
        ratio = parameters->mode6->ratio;
        duration = parameters->mode6->duration;
        break;
    default:
        goto apply;
    }
apply:
    if (duration < 0.1f)
        duration = 0.1f;
    {
        char *ratioControl = control->ratio20;
        GAMEUTIL_reset_interp_ratio_cntrl(ratioControl);
        GAMEUTIL_set_param_interp_ratio_cntrl(ratioControl, ratio, duration);
    }
}

PS2_VOID(int) CAM_doit_follow_rot(FollowRot *c, void *b, void *d, float t)
{
    c->x1A0 = updateHiddenRatio(c, b, t);
    c->x1A4 = updateMode1Ratio(c, d, t);
    c->x1A8 = updateContactRatio(c, b, t);
    c->x1AC = getContactDistRatio(b, d);
    updateFollowAxisWeights(c, b, t);
    PS2_IMPLICIT(return) turnTowardLookAt(c, b, d, t);
}

static float getLimitRatio(float value, float limit)
{
    if (limit <= value)
        return 1.0f;
    return value / limit;
}

static void resetAimRot(AimRot *object)
{
    stopAimRot(object);
    object->busy = 0;
    GAMEUTIL_reset_interp_ratio_cntrl((int *)object->ratio);
}

static void stopAimRot(AimRot *object)
{
    object->active = 0;
}

static int startAimRotOutsideRegion(AimRot *object, float from, float aim, float high, float low)
{
    if (object->active == 0) {
        if (high - low < 0.034906585f)
            high = low + 0.034906585f;
        if (!CAM_is_inside_of_region_aim_angle_rot(0, 0, &object->pitch, from, aim, high)) {
            setAimRotDirection(object, 1, from, aim);
            return 1;
        }
    }
    return 0;
}

static float getNearerAngle(AimRot *object, float a, float b, float center)
{
    float da, db;
    if (object->pitch == 0) {
        da = GAMEUTIL_get_difference_yaw_and_yaw(center, a);
        db = GAMEUTIL_get_difference_yaw_and_yaw(center, b);
    } else {
        da = GAMEUTIL_get_difference_pitch_and_pitch(center, a);
        db = GAMEUTIL_get_difference_pitch_and_pitch(center, b);
    }
    return da < db ? a : b;
}

static void setAimRotDirection(AimRot *object, int force, float from, float aim)
{
    if (object->pitch == 1 || object->shortest == 1) {
        object->active = 1;
    } else if (object->active == 1 || force) {
        int direction = GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(0, from, 1.0f, aim);
        if (direction == 1)
            object->active = 2;
        else if (direction == -1)
            object->active = 3;
        else
            object->active = 0;
    }
}

static void updateMotionParamOutput(CameraTarget *object)
{
    if (object->kind) {
        float ratio = CAM_get_motion_kind_interp_ratio_target(object);
        if (object->prevValid)
            interpMotionParam((MotionParam *)(&object->out), (char *)object,
                         (MotionParam *)(&object->prev),
                         (MotionParam *)(&object->cur), ratio);
        else
            interpMotionParam((MotionParam *)(&object->out), (char *)object, 0,
                         (MotionParam *)(&object->cur), ratio);
        object->outValid = 1;
    } else
        object->outValid = 0;
}

static void interpMotionParam(MotionParam *output, char *camera,
                              MotionParam *previous, MotionParam *current, float ratio)
{
    *output = *current;
}

static void resetTargetOffset(TargetOffset *self)
{
    reset_double_spring_interp_cntrl(self->spring160, 1.0f);
    self->x180 = 1.0f;
    GAMEUTIL_reset_status_manager(self->x184, 0);
    self->x1A0.q = ZeroPoint.q;
    self->x1B0.q = ZUnitVector.q;
}

static void addAvoidOffset(u_long128 *out, TargetOffset *w, u_long128 *src, int unused, CameraWork *a,
                           GameCamera *cam, int c, float rate,
                           float dt)
{
    float v;
    char *sp = w->x40;

    v = 0.0f;
    if (CAM_is_need_obstacle_avoid_ofst(cam) == 1)
        v = rate * *(float *)((char *)a + 0x175C) * *(float *)(*(char **)((char *)cam + 0x2C44) + 0xAC);
    *out = *src;
    set_param_double_spring_interp_common(sp, 5.0f, -1.0f, 2.5f, -1.0f);
    ((float *)out)[1] += PORT_doit_double_spring_interp_cntrl_9(sp, v, c, dt);
}

/* The double branch on one float flag and the dead return 0 come from an ABS macro compared against zero. */
static int hasSideOffset(float *a, int **b)
{
    if ((*b)[1] != 2) {
        if (ABS(a[2]) > 0.0f)
            return 1;
        if (ABS(a[4]) > 0.0f)
            return 1;
    }
    return 0;
}

static int isOffsetMode3Or4(int a) { return (unsigned)(a - 3) < 2; }

static int isOffsetMode1Or2(int a) { return (unsigned)(a - 1) < 2; }

static int isDirRatioMotionKind(void *a, char *b)
{
    ObjPair s;
    ObjPair t;
    int i;

    t.p[0] = a;
    t.p[1] = *(void **)(b + 0x504);
    s = t;
    for (i = 0; i < 2; i++) {
        void *p = s.p[i];
        char *c;

        if (p == 0) {
            continue;
        }
        c = GetCharacterClass(p);
        if (c != 0) {
            char *q = *(char **)(c + 0x578);

            if (q != 0) {
                int v = *(int *)(q + 0x90);

                if (v >= 0x26) { continue; } if (v >= 0x23) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

static int isViewHeightInLimit(CameraHeightView *c, float f)
{
    if (c->x564 == 0 && f <= c->xD8) return 1;
    return 0;
}

static void updateTargetMovedAfterReset(NoiseWork *w, char *obj)
{
    void *target = *(void **)(obj + 0x23C);
    float noise;
    float d;

    if (*(int *)(obj + 0x1838) == 1) {
        w->x2C = 1;
        w->x30 = *(u_long128 *)GetLayoutClass(target)->worldPos;
    } else if (w->x2C == 1) {
        noise = GAMEUTIL_get_object_move_noise(target);
        d = vu0_distSq(GetLayoutClass(target)->worldPos, &w->x30);
        if (noise * noise <= d) {
            w->x2C = 0;
        }
    }
}

static void updateWarpRatio(WarpCntrl *s, CameraWarpView *g, float dt)
{
    float v;
    if (s->x0 == 0 || g->x1834 == 1) {
        v = s->x8 - dt * 0.5f;
        s->x8 = v;
        if (v < 0.0f) s->x8 = 0.0f;
    } else {
        s->x4 = 1.0f;
        s->x8 = s->x8 + dt;
    }
}

static void updateWarpTurn(WarpCntrl *a, CameraWork *b, float yaw, float pitch, float dt)
{
    int r = 0;

    if (a->xC != 0) {
        if (isWarpViewHidden(a, b) != 1) {
            if (is_leave_camera_dist_to_look_at(b) == 1 || a->xC == 1 ||
                (GAMEUTIL_is_nearly_equal_yaw(*(float *)((char *)b + 0x110), yaw, a->x14) &&
                 (a->xC != 3 ||
                  GAMEUTIL_is_nearly_equal_pitch(*(float *)((char *)b + 0x114), pitch, a->x18))))
                r = 1;
        }
    }
    if (r == 1)
        a->x10 += dt;
    else
        a->x10 = 0.0f;
}

/* Warp timer of the camera warp control: while warping is enabled (0x1C) and the distance r is
   inside the limit at 0x118, flags 0x24 and, unless 0x1834 is set, counts the timer at 0x20 up by
   dt; otherwise counts it down by dt, clamped at zero. */
static void updateWarpTimer(WarpCntrl *a, CameraWork *b, float r, float dt)
{
    int up = 0;
    float v;

    a->x24 = 0;
    if (a->x1C != 0 && 0.0f < r && r <= *(float *)((char *)b + 0x118)) {
        a->x24 = 1;
        if (b->x1834 == 0) {
            up = 1;
            a->x20 += dt;
        }
    }
    if (!up) {
        v = a->x20 - dt;
        a->x20 = v;
        if (v < 0.0f)
            a->x20 = 0.0f;
    }
}

static int isWarpViewHidden(void *a, char *b) { return *(int *)(b + 0x564) == 0; }

static float getObstacleDistance(void *obj, void *unused, RegionParam *prm, char *target)
{
    VecQ tgt;
    FVec4 pos;
    FVec4 q;
    float r;

    GAMEUTIL_add_local_offset_root_position(pos, obj, prm->x0, prm->x4, prm->x8);
    GAMEUTIL_get_local_quaternion(q, obj);
    tgt.q = *(u_long128 *)(target + 0xA0);
    tgt.f[1] = (GetLayoutClass(*(void **)(target + 0x23C))->worldPos)[1];
    r = GAMEUTIL_is_inside_of_region_ratio(prm->xC, tgt.f, pos, q, prm->x10, prm->x14, prm->x18, prm->x1C, prm->x20,
                                           prm->x24);
    if (r < 0.0f) {
        r = 0.0f;
    }
    return r;
}

static void listBossObstacles(int *n, int *ids)
{
    void *boss = GAMEUTIL_get_boss_obj();
    char *p;

    *n = 0;
    if (boss != 0) {
        p = GetLayoutClass(boss)->switches;
        if (p != 0 && *(int *)(p + 4) != 0) {
            ids[*n] = (int)boss;
            (*n)++;
        }
    }
}

/* Half extents of the view at the look-at point: the distance from the camera position (b+0xA0)
   to the point (a+0x10) along the view axis (b+0xC0), times tan(fov / 2), gives the height at
   0x44 and, scaled by the aspect ratio, the width at 0x40. */
static void calcViewHalfExtents(char *a, char *b, void *cam)
{
    FVec4 d;
    void *clip;
    float fov;
    float aspect;
    float dist;
    float h;

    clip = get_clip_screen(get_camera_obj(cam));
    fov = get_view_angle(clip);
    aspect = get_aspect_ratio(clip);
    vu0_sub3(d, (float *)(a + 0x10), (float *)(b + 0xA0));
    dist = vu0_dot3((float *)(b + 0xC0), d);
    ASM_BARRIER_VOLATILE(""); /* moves the dot product to $f22 right away, as in the Original */
    h = iosGetTanf(fov * 0.5f * 0.0174532924f) * dist;
    *(float *)(a + 0x44) = h;
    *(float *)(a + 0x40) = aspect * h;
}

static void returnLookAtSpring(void *self, float t, int u1, int u2, int p)
{
    char tmp[0x10];

    memset(tmp, 0, 0x10);
    doit_double_spring_interp_cntrl3D(self, tmp, p, t);
}

/* Look-at spring step: per axis, the spring speed limit is |offset| / (scale * range), at least
   the minimum; then sets the double spring parameters from the camera parameters and steps it. */
static void stepLookAtSpring(void *a, int *b, int reset, float rate)
{
    FVec4 v;
    char *p = (char *)b + 0x14;
    char *q = (char *)b + 0xFC0;
    char *prm = *(char **)b;

    memset(v, 0, sizeof(v));
    v[0] = getSpringSpeedLimit(*(float *)(p + 0x2C) * *(float *)(q + 0x40), *(float *)(q + 0x30), *(float *)(p + 0x20));
    v[1] = getSpringSpeedLimit(*(float *)(p + 0x30) * *(float *)(q + 0x44), *(float *)(q + 0x34), *(float *)(p + 0x24));
    v[2] = getSpringSpeedLimit(*(float *)(p + 0x34) * *(float *)((char *)b + 0xD8), *(float *)(q + 0x38),
                               *(float *)(p + 0x28));
    set_param_double_spring_interp_common((char *)a + 0x40, *(float *)(prm + 0x11C), *(float *)(prm + 0x124),
                                          *(float *)(prm + 0x120), -1.0f);
    doit_double_spring_interp_cntrl3D((char *)a + 0x40, v, reset, rate);
}

static float getSpringSpeedLimit(float a, float b, float min)
{
    float r;
    if (b < 0.0f) {
        r = -b / a;
    } else {
        r = b / a;
    }
    if (r < min) {
        r = min;
    }
    return r;
}

static float updateHiddenRatio(FollowRot *control, void *camera, float delta)
{
    if (*(int *)((char *)camera + 0x564) != 0)
        delta = -delta;
    return GAMEUTIL_doit_interp_ratio_cntrl(control, delta);
}

static float updateMode1Ratio(FollowRot *control, void *camera, float delta)
{
    if (*(int *)((char *)camera + 0x1360) != 1)
        delta = -delta;
    return GAMEUTIL_doit_interp_ratio_cntrl(control->ratio20, delta);
}

static float updateContactRatio(FollowRot *control, void *camera, float delta)
{
    if (*(int *)((char *)camera + 0x3B0) >= 0)
        delta = -delta;
    return GAMEUTIL_doit_interp_ratio_cntrl(control->ratio40, delta);
}

static float getContactDistRatio(void *object, void *unused)
{
    char *camera = object;
    char *definition = *(char **)camera;
    return GAMEUTIL_get_dist_ratio(*(float *)(camera + 0x1A0), 0.0f,
                                  *(float *)(definition + 0x150));
}

static float updateRatioValue(char *ratio, void *value, float target, float delta)
{
    if (GAMEUTIL_get_hope_value_interp_value_cntrl(value) != target) {
        GAMEUTIL_reset_interp_ratio_cntrl((int *)ratio);
        GAMEUTIL_set_param_interp_ratio_cntrl(ratio, 0.0f, 1.0f);
    }
    GAMEUTIL_doit_interp_ratio_cntrl(ratio, delta);
    return GAMEUTIL_doit_interp_value_cntrl(value, ratio, target);
}

static void updateLookOffsetSpring(FollowRot *obj, void *a, void *b, void *c, SpringParam **prm, char *mode, float t)
{
    if (*(int *)(mode + 0x1360) != 1) {
        reset_double_spring_interp_cntrl3D(obj->spring, &ZeroVector);
    } else {
        calcLocalLookOffset(&obj->x200.q, a, b, (char *)obj, c);
        set_param_double_spring_interp_common(obj->spring, (*prm)->x64, -1.0f, (*prm)->x64 * 0.5f, -1.0f);
        doit_double_spring_interp_cntrl3D(obj->spring, &obj->x200.q, 0, t);
    }
}

/* mode is unused, but the caller passes it. */
static void calcFollowPoints(int *outA, int *outB, FollowRot *w, char **p, char *mode, float t)
{
    float v[4] __attribute__((aligned(16)));
    float dir[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    float fa, fb;
    float base;
    float r;
    char *q = (char *)p + 0x60;

    base = w->x1A0 * w->x1A4 * w->x1A8 * w->x1AC;
    fa = base * *(float *)(*p + 0x68);
    fb = base * *(float *)(*p + 0x80);
    if (t == 0.0f)
        *(s128 *)v = ZeroVector.q;
    else
        *(s128 *)v = *(s128 *)&w->spring[0x30];
    calcFollowRatios(&fa, &fb, v, p, fa, fb);
    rotateByTargetAngle(dir, (char *)w, v, p);
    r = getFollowYawRatio(dir, (ViewAngleWork *)p);
    fa = fa * r;
    vu0_scale3(tmp, dir, fa);
    tmp[1] = 0.0f;
    *outA = GAMEUTIL_is_nearly_equal_zero3D(tmp, 0.003f) == 0;
    vu0_add3((float *)(&w->x180.q), (float *)(q + 0x10), tmp);
    vu0_scale3(tmp, v, fb);
    tmp[0] = tmp[2] = 0.0f;
    *outB = GAMEUTIL_is_nearly_equal_zero(tmp[1], 0.003f) == 0;
    vu0_add3((float *)(&w->x190.q), (float *)(q + 0x10), tmp);
    w->x170.q = *(s128 *)(q + 0x10);
}

static float getSignedInterpValue(void *pos, void *neg, float t)
{
    float r;

    if (t == 0.0f)
        return 0.0f;
    if (0.0f < t)
        r = GAMEUTIL_get_interp_value_interp_value_cntrl(pos);
    else
        r = GAMEUTIL_get_interp_value_interp_value_cntrl(neg);
    return GAMEUTIL_mul_ratio(1, t, r);
}

static void calcFollowRatios(float *a, float *b, float *v, char **pp, float fa, float fb)
{
    char *p = *pp;
    float xz;
    float y;
    register float zero REGPIN("$f1") = 0.0f;

    if (*(float *)(p + 0x68) > zero && *(float *)(p + 0x80) > zero) {
        float z = zero;
        do {
            {
                register float zz REGPIN("$f1") = v[2] * v[2];
                xz = v[0] * v[0] + zz;
            }
            y = v[1] * v[1];
            if (xz > z || y > z) {
                if (y < xz) {
                    *b = GAMEUTIL_get_dist_ratio(y / xz, 0.5f, 1.0f) * fb;
                } else {
                    *a = GAMEUTIL_get_dist_ratio(xz / y, 0.5f, 1.0f) * fa;
                }
            }
        } while (0);
    }
}

static float getFollowYawRatio(float *vec, ViewAngleWork *w)
{
    QuadXYZW n;
    QuadXYZW t;
    float r;

    t.x = vec[0];
    t.y = 0.0f;
    t.z = vec[2];
    t.w = 0.0f;
    n = t;
    if (GAMEUTIL_check_and_get_normalize_vector(&n.x, 0, &n.x) == 1) {
        GAMEUTIL_get_direction_by_yaw(&t.x, w->yaw);
        r = GAMEUTIL_convert_from_cos_to_linear_ratio(-vu0_dot3(&n.x, &t.x));
        r = GAMEUTIL_get_dist_ratio(r, 0.4f, 1.0f);
        return GAMEUTIL_get_interp_value(w->param->x6C, 1.0f, r);
    }
    return 1.0f;
}
