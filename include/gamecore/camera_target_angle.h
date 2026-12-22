#ifndef GAMECORE_CAMERA_TARGET_ANGLE_H
#define GAMECORE_CAMERA_TARGET_ANGLE_H

#include "common.h"

typedef union {
    s128 q;
    float f[4];
} CameraAngleVector;

typedef struct {
    int state;
    char pad04[0xC];
    CameraAngleVector dir;
    float yaw;
    float pitch;
    char pad28[8];
    CameraAngleVector pos;
} LostTarget;

typedef struct {
    int hit;
    float yaw;
    float pitch;
    float elapsed;
    CameraAngleVector p0;
    CameraAngleVector p1;
} VisibleAngleEntry;

typedef struct {
    int count;
    char pad04[0xC];
    VisibleAngleEntry entries[20];
    int active;
    float yaw;
    float pitch;
    int max;
    float angle;
    float limit;
    float step;
} VisibleAngleManager;

void doit_camera_target_lost_angle(LostTarget *st, char *cam, char *tgt, void *coll);
void constructor_camera_target_lost_angle(LostTarget *p);
int get_yaw_pitch_camera_target_lost_angle(float *yaw, float *pitch, LostTarget *t, char *cam, float y,
                                           float p);
int get_attr_camera_target_lost_angle(LostTarget *t);
int is_exist_camera_target_lost_angle(LostTarget *t);
int begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(float *out1, float *out2,
                                                                      VisibleAngleManager *mgr, char *cam,
                                                                      float yaw, float pitch);
int is_exist_camera_target_visible_angle(VisibleAngleEntry *entry);
void constructor_camera_target_visible_angle_manager(VisibleAngleManager *p);
void set_parameter_camera_target_visible_angle_manager(VisibleAngleManager *m, int count, float degrees, float limit);
void reset_camera_target_visible_angle_manager(VisibleAngleManager *mgr);
void doit_camera_target_visible_angle_manager(VisibleAngleManager *mgr, char *cam, void *unused, void *coll, float dt);
void end_get_yaw_pitch_camera_target_visible_angle_manager(VisibleAngleManager *mgr);

#endif /* GAMECORE_CAMERA_TARGET_ANGLE_H */
