#ifndef GAMECORE_CAMERA_DIST_TO_LOOK_AT_H
#define GAMECORE_CAMERA_DIST_TO_LOOK_AT_H

#include "gamecore/camera_default_angle.h"

/* GAMECORE camera distance to the look-at point (src/xff/GAMECORE/camera_dist_to_look_at.c). Descriptive names. */

/* Pulling the camera in when its target is hidden, and letting it go back (the rewind). */
typedef struct {
    int state; /* 0 idle, 1 hidden, 2 pulled in */
    float time;
    float beginDist;
    int xC;
    CameraVec target; /* look-at point and direction when it was pulled in */
    CameraVec dir;
    float visibleTime;
    int pad34[3];
} DistRewind;

typedef struct {
    char spring[0x1C];
    float dist;
    float goal;
    int pad24[3];
    DistRewind rewind;
    float interpTime;
    float interpElapsed;
    float interpFrom;
    float stretchPhase;
} DistToLookAt;

void constructor_camera_dist_to_look_at(DistToLookAt *d);
void doit_camera_dist_to_look_at(DistToLookAt *d, Camera *cam, CameraManagerView *mgr, void *coll, float dt);
void reset_time_interp_param_camera_dist_to_look_at(DistToLookAt *d);
void begin_time_interp_camera_dist_to_look_at(DistToLookAt *d, float time, float from);
void set_stretch_phase_ratio_camera_dist_to_look_at(DistToLookAt *d, float ratio);
float get_stretch_phase_ratio_camera_dist_to_look_at(DistToLookAt *d);
int is_acting_rewind_camera_dist_to_look_at(DistToLookAt *d);
float get_rewind_begin_dist_to_target_camera_dist_to_look_at(DistToLookAt *d, float dist);
void end_rewind_camera_dist_to_look_at(DistToLookAt *d);
int is_leave_camera_dist_to_look_at(Camera *cam);

#endif /* GAMECORE_CAMERA_DIST_TO_LOOK_AT_H */
