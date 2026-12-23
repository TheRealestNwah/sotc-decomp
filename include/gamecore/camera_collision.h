#ifndef GAMECORE_CAMERA_COLLISION_H
#define GAMECORE_CAMERA_COLLISION_H

#include "camera_work.h"

typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; } Vec4;

typedef struct { Vec4 pos; Vec4 n; Vec4 c; } Dyn;

/* 0x48 bytes: the constructor sets the slide-move ratio pair at +0x40/+0x44. */
typedef struct { int result; int pad; int leave; int warp; Dyn col; float slide_a, slide_b; } Res;

typedef float Vector[4] __attribute__((aligned(16)));

typedef struct { int n; int obj[7]; } JudgeData;

typedef struct { int n; int obj[5]; } JudgeData5;

int get_camera_collision_data(Res *res, CameraWork *cam, Vec4 *from, Vec4 *to, int db, void *t1, float r, float *t2, float dist, int t3, int a8, const int mode, int arg9);
int acted_camera_warp(int arg0);
int camera_collision_check_direct(void *a0, void *a1, void *a2, void *cam, int move, int descend, void *except, int useTarget);
int camera_invisible_collision_check_direct_by_exception_obj(void *a0, void *a1, void *a2, void *player, void *except, int useTarget);
int player_collision_check_direct(void *a0, void *a1, void *a2, void *player, void *except, int useTarget);
int is_hit_cam_opt_leave_collision_attribute(Vector out, Vector from, Vector to, void *camera);
void *create_camera_collisionDB(void *db, void *pos, void *a2, void *except, int useTarget, void *a5, void *a6, float x, float y, float z);
float get_camera_collision_data_base_filter_radius(float r, float a, float b);
int camera_collision_check_with_keep(void *out, CameraWork *cam, void *a2, void *a3, void *tgt, int keep4);
int check_camera_position_float_by_collision(s128 *out, void *dyn, void *db, s128 *pos, void *player, void *except, int useTarget, float f0, float f1);
int get_camera_position_float_by_hit_collision(s128 *out, s128 *to, s128 *from, void *db, void *player, void *except, int useTarget, float f0, float f1);
void constructor_camera_collision_data(Res *arg0);
void reset_camera_collision_data_except_slide_move_ratio(Res *p);
int player_collision_check_direct_water_surface_plus(void *out, float *start, float *end, void *player, void *except, int useTarget);

#endif /* GAMECORE_CAMERA_COLLISION_H */
