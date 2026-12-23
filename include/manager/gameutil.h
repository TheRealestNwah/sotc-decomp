#ifndef MANAGER_GAMEUTIL_H
#define MANAGER_GAMEUTIL_H

#include "port.h"
#include "common.h"

/* MANAGER game utilities: yaw/pitch arithmetic, direction regions, motion limits and object queries
 * (src/xff/MANAGER/gameutil.c). Type and field names are descriptive; xNN fields are not understood yet. */

typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef union {
    s128 q[4];
    float f[16];
    Vec4 v[4];
} Matrix;

/* Plain float vectors: the alignment changes how gcc builds them on the stack. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) Vec4s;

/* What GetLayoutClass returns (the fields used here). */
typedef struct {
    char pad0[0xC0];
    char geometry[0x124 - 0xC0];
    int parentFlag;
    char pad128[0x134 - 0x128];
    Vec4 *pos;
    char pad138[0x13C - 0x138];
    Vec4 *quat;
} GameutilLayout;

/* What GetCharacterClass returns (the fields used here). */
typedef struct {
    char pad0[0x470];
    Vec4 rootQuat;
    char pad480[0x578 - 0x480];
    int motionKind;
    char pad57C[0x6A0 - 0x57C];
    float parentPlane[4];
} GameutilCharacter;

/* Settings of GAMEUTIL_is_inside: with a non-zero method both points are flattened along the axis. */
typedef struct {
    int method;
    char pad4[0x10 - 0x4];
    Vec4 axis;
} InsideCheck;

/* The object GAMEUTIL_get_segment_num_and_data reads through a dld handle. */
typedef struct {
    char pad0[0xC];
    int num;
    void *data;
} GameutilSegment;

float GAMEUTIL_increase_yaw_limit_extend(float yaw, float delta, float upper, float lower, int *moved,
    int upperEnabled, int lowerEnabled, int option);
float GAMEUTIL_get_limit_clip_yaw_rel(int *clipped, float yaw, float center, float left, float right);
float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2_extend(int *inner, int mode, float a, float b, float c);
int GAMEUTIL_is_between_yaw_and_yaw_extend_rel(float yaw, float base, float extend1, float extend2);
int GAMEUTIL_is_inside_of_region_pitch(float *lo, float *hi, float pitch, float center, float range);
int GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(float *out, float from, float step, float aim);
int GAMEUTIL_inc_or_dec_for_near_to_aim_pitch(float *out, int clamp, float from, float step, float aim, float max,
    float min);
float GAMEUTIL_get_interp_pitch(float from, float to, float t);
int GAMEUTIL_act_yaw_rot_region_check(Vec4 *out, Vec4 *in, Vec4 *center, int clip, float angle, float limit);
int GAMEUTIL_act_pitch_rot(Vec4 *out, Vec4 *cur, float speed, float lo, float hi, int clip);
int GAMEUTIL_act_pitch_rot_limit_clip(Vec4 *out, Vec4 *cur, int axis, float speed, float lo, float hi);
int GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(Vec4 *out, Vec4 *cur, float speed, Vec4 *aim);
int GAMEUTIL_near_to_aim_pitch_dir(Vec4 *out, int *rot, Vec4 *cur, Vec4 *aim, int axis, float speed, float a, float b);
int GAMEUTIL_is_nearly_equal_zero(float value, float tolerance);
int GAMEUTIL_is_nearly_equal_zero3D(float *value, float tolerance);
int GAMEUTIL_is_diff_nearly_equal_zero(float value, float other, float tolerance);
int GAMEUTIL_is_diff_nearly_equal_zero3D(Vec4 *a, Vec4 *b, float eps);
int GAMEUTIL_get_answer_of_2jihouteishiki(float *x1, float *x2, float a, float b, float c);
int GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(float dist, float *t0, float *t1, float *p, float *q,
    float *r);
void GAMEUTIL_get_xyz_axis_from_quaternion(Vec4 *a0, Vec4 *a1, Vec4 *a2, Vec4 *a3);
void *GAMEUTIL_get_segment_num_and_data(int *count, int *handle);
int GAMEUTIL_check_parent_flag(void *actor);
int GAMEUTIL_get_parent_collision_attribute(EE_LONG *out, char *object);
void *GAMEUTIL_get_parent_object(void *actor);
float *GAMEUTIL_get_parent_plane(void *object, int characterPlane);
void GAMEUTIL_get_local_quaternion(Vec4 *out, void *object);
void GAMEUTIL_get_local_directionX(Vec4 *out, void *object);
void GAMEUTIL_get_local_directionY(Vec4 *out, void *object);
void GAMEUTIL_get_local_directionZ(Vec4 *out, void *object);
int GAMEUTIL_get_offset_position_by_option_space(Vec4 *out, Vec4 *base, float *offset, int space, Vec4 *ax, Vec4 *ay,
    Vec4 *az);
void GAMEUTIL_add_local_offset_root_position(Vec4 *out, void *obj, float x, float y, float z);
int GAMEUTIL_get_node_posi_by_id(Vec4 *out, void *o, int id);
int GAMEUTIL_get_node_quaternion_posi_by_id(Vec4 *quat, Vec4 *pos, void *object, int id);
int GAMEUTIL_get_node_quaternion_posi_by_id_extend(Vec4 *quat, Vec4 *pos, void *object, int id, int toolCoord,
    int extToolCoord);
float GAMEUTIL_is_inside_of_region_ratio(int type, Vec4 *pos, Vec4 *center, Vec4 *quat, float x0, float y0, float z0,
    float x1, float y1, float z1);
float GAMEUTIL_get_new_velocity(float vel, float min, float accel, float max, float dt);
float GAMEUTIL_get_new_velocity_by_brake(float v, float b, float minimum, float delta);
float GAMEUTIL_get_new_velocity_by_brake_abs(float speed, float brake, float minimum, float delta);
float GAMEUTIL_get_velocity_by_diff_move(int absolute, float fallback, float from, float to, float time);
float GAMEUTIL_get_velocity_by_diff_move3D(Vec4 *to, Vec4 *from, float fallback, float time);
void GAMEUTIL_get_vector_velocity_by_diff_move3D(Vec4 *out, Vec4 *fallback, Vec4 *from, Vec4 *to, float time);
int GAMEUTIL_check_and_get_normalize_vector(Vec4 *out, float *magnitude, Vec4 *vector);
float GAMEUTIL_get_move_limit_position(float *ratio, float cur, float target, float speed, float dt);
int GAMEUTIL_get_move_limit_position3D(Vec4 *out, float *ratio, Vec4 *cur, Vec4 *target, float speed, float dt);
float GAMEUTIL_get_vel_limit_position(float cur, float target, float speed, float dt);
int GAMEUTIL_is_inverse_move_direction(Vec4 *a, Vec4 *b, Vec4 *c);
float GAMEUTIL_mul_ratio(int clamp, float a, float r);
int GAMEUTIL_get_motion_kind(void *obj);
void GAMEUTIL_get_divide_vector_value(float *a, float *b, float *c, Vec4 *v, Vec4 *x, Vec4 *y, Vec4 *z);
void GAMEUTIL_get_except_axis_vector(Vec4 *out, Vec4 *value, Vec4 *axis);
float GAMEUTIL_convert_from_cos_to_linear_ratio(float c);
void GAMEUTIL_act_axis_rot_root_quaternion(void *obj, Vec4 *axis, float angle);
void GAMEUTIL_act_axis_rot_root_quaternion_abs(void *q, Vec4 *axis, float ang);
float GAMEUTIL_get_difference_value(int mode, float a, float b);
float GAMEUTIL_get_increase_value(int mode, float a, float b);
int GAMEUTIL_is_between_value(int mode, float value, float first, float second);
int GAMEUTIL_is_max_input(float x, float y);
void GAMEUTIL_convert_from_lw_to_game_coord(Vec4 *v);
float GAMEUTIL_increase_yaw(int *moved, float yaw, float delta);
float GAMEUTIL_increase_yaw_limit(int *moved, int option, float yaw, float delta, float upper, float lower);
PS2_VOID(float) GAMEUTIL_increase_yaw_region(float yaw, float delta, float center, float width, int *moved, int option);
float GAMEUTIL_increase_yaw_limit_clip(int *moved, int option, float yaw, float delta, float upper, float lower);
float GAMEUTIL_increase_yaw_limit_clip_extend(int *out, int clipMin, int clipMax, int option, float yaw, float add,
    float min, float max);
float GAMEUTIL_get_limit_clip_yaw_abs(int *clipped, float yaw, float center, float left, float right);
float GAMEUTIL_increase_pitch(int *changed, int clamp, float pitch, float add, float max, float min);
float GAMEUTIL_increase_pitch_limit_clip(int *changed, int clamp, float pitch, float add, float max, float min);
float GAMEUTIL_get_difference_yaw_and_yaw(float a, float b);
float GAMEUTIL_get_difference_yaw_and_yaw_extend(int *inner, int mode, float a, float b, float c);
float GAMEUTIL_get_difference_pitch_and_pitch(float a, float b);
float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float a, float b);
float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float from, float to);
int GAMEUTIL_is_between_yaw_and_yaw(float yaw, float yaw0, float yaw1);
int GAMEUTIL_is_between_yaw_and_yaw_extend_abs(float yaw, float base, float yaw1, float yaw2);
int GAMEUTIL_is_between_pitch_and_pitch(float value, float first, float second);
int GAMEUTIL_is_inside_of_region_yaw(float *lo, float *hi, float yaw, float center, float range);
int GAMEUTIL_is_reach_aim_yaw_angle(float *out, float a, float b, float aim);
int GAMEUTIL_is_reach_aim_pitch_angle(float from, float next, float aim, float *out);
int GAMEUTIL_near_to_aim_yaw_angle(float *cur, int *dir, float from, float step, float aim);
int GAMEUTIL_near_to_aim_pitch_angle(float *out, int *direction, int clip, float from, float step, float aim,
    float high, float low);
void GAMEUTIL_get_yaw_matrix(Matrix *matrix, float yaw);
void GAMEUTIL_get_pitch_matrix(Matrix *out, Vec4 *dir, float pitch);
void GAMEUTIL_get_direction_by_yaw(Vec4 *out, float yaw);
void GAMEUTIL_get_direction_by_yaw_pitch(Vec4 *out, float yaw, float pitch);
float GAMEUTIL_get_yaw_by_direction(Vec4 *dir);
int GAMEUTIL_get_yaw_pitch_by_direction(float *yaw, float *pitch, Vec4 *dir);
int GAMEUTIL_is_yaw_pitch_get_direction(Vec4 *dir);
float GAMEUTIL_get_interp_yaw(float from, float to, float t);
float GAMEUTIL_get_pitch_radi(Vec4 *dir);
void GAMEUTIL_get_pitch_dir(Vec4 *out, float pitch);
int GAMEUTIL_divide_yaw_pitch_dir(Vec4 *yaw, Vec4 *pitch, Vec4 *dir);
void GAMEUTIL_get_yaw_pitch_merge_dir(Vec4 *out, Vec4 *dir, Vec4 *pitch_dir);
int GAMEUTIL_act_yaw_rot(Vec4 *out, Vec4 *vector, float angle);
int GAMEUTIL_is_yaw_dir_sandwich(Vec4 *a, Vec4 *b, Vec4 *c);
int GAMEUTIL_is_pitch_dir_sandwich(Vec4 *pa, Vec4 *pb, Vec4 *pc);
int GAMEUTIL_is_yaw_dir_inside_of_region(Vec4 *left, Vec4 *right, Vec4 *dir, Vec4 *center, float range);
int GAMEUTIL_is_pitch_dir_inside_of_region(Vec4 *out0, Vec4 *out1, Vec4 *dir, Vec4 *base, float range);
float GAMEUTIL_get_difference_radi_yaw_dir(Vec4 *a, Vec4 *b);
float GAMEUTIL_get_difference_radi_pitch_dir(Vec4 *a, Vec4 *b);
float GAMEUTIL_get_move_radi_yaw_dir(Vec4 *dir, Vec4 *aim);
float GAMEUTIL_get_move_radi_pitch_dir(Vec4 *dir, Vec4 *aim);
int GAMEUTIL_get_rot_dir_for_near_to_aim_pitch_dir(Vec4 *out, Vec4 *cur, float speed, Vec4 *aim, float a, float b,
    int axis);
int GAMEUTIL_is_reach_aim_yaw_dir(Vec4 *out, Vec4 *cur, Vec4 *next, Vec4 *aim);
int GAMEUTIL_is_reach_aim_pitch_dir(Vec4 *out, Vec4 *cur, Vec4 *next, Vec4 *aim);
int GAMEUTIL_near_to_aim_yaw_dir(Vec4 *out, int *rot, Vec4 *cur, float speed, Vec4 *aim);
int GAMEUTIL_is_nearly_equal_yaw(float a, float b, float tolerance);
int GAMEUTIL_is_nearly_equal_pitch(float a, float b, float tolerance);
void GAMEUTIL_set_inside_check_method(InsideCheck *check, int method, Vec4 *axis);
int GAMEUTIL_is_inside(InsideCheck *check, Vec4 *a, Vec4 *b, float radiusA, float radiusB);

#endif /* MANAGER_GAMEUTIL_H */
