/*
 * GAMECORE camera distance to the look-at point (updateDistRewind .. getWantedDist): a spring to the wanted
 * distance, and the rewind that pulls the camera in while its target is hidden.
 */
#include "gamecore/camera_dist_to_look_at.h"
#include "vu0.h"

extern CameraVec ZeroPoint;
extern CameraVec ZUnitVector;

extern void iosGetExceptAxisVector(void *, void *, void *);
extern float GAMEUTIL_get_status_continue_time_status_manager(void *);
extern int GAMEUTIL_is_diff_nearly_equal_zero(float, float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_value(float, float, float);
extern float GAMEUTIL_get_object_move_noise(void *);
extern void constructor_double_spring_interp_cntrl(void *, float);
extern void reset_double_spring_interp_cntrl(void *, float);
#ifdef TARGET_PC
#define reset_double_spring_interp_cntrl(a0, a1) ((float (*)(int, float))reset_double_spring_interp_cntrl)(a0, a1)
#endif
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern void doit_double_spring_interp_cntrl(void *, int, float, float);
#ifdef TARGET_PC
#define doit_double_spring_interp_cntrl(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a1, a2, a3)
#endif
extern void *CAM_get_target_obj(void *);
extern void *CAM_get_target_riding_obj(void *);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);
extern int CAM_is_return_cam_posi_target_visibility(void *);
extern int CAM_is_visible_now_target_visibility(void *);
extern int camera_invisible_collision_check_direct_by_exception_obj(void *, void *, void *, void *, void *, int);
extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
extern char *get_cur_using_lws_anime_mode_base_class(void *);
extern int acted_camera_warp(int);

static int getTargetHiddenState(int *state, Camera *cam, CameraManagerView *mgr, void *coll);
static int canEndRewind(DistRewind *r, Camera *cam, CameraManagerView *mgr, float dt);
static void startRewind(DistRewind *r, Camera *cam);
static float getWantedDist(DistToLookAt *d, Camera *cam, CameraManagerView *mgr, float dt);

/* Updates the rewind: it begins when the target has been hidden too long and ends when canEndRewind lets it. */
static void updateDistRewind(DistRewind *r, Camera *cam, CameraManagerView *mgr, void *coll, float dt)
{
    int hidden;
    int begin;
    float t;

    if (is_reset_or_lws_movie_or_cutout_game_camera(mgr) == 1) {
        r->state = 0;
        r->beginDist = 1.0f;
        r->time = 0.0f;
        r->target.q = ZeroPoint.q;
        r->dir.q = ZUnitVector.q;
        r->visibleTime = 0;
        return;
    }
    if ((u32)r->state < 2U) {
        hidden = getTargetHiddenState(&r->state, cam, mgr, coll);
        if (hidden != 0) {
            CameraVisibility *vis = &cam->vis;

            t = r->time + dt;
            r->time = t;
            begin = 0;
            if (hidden != 1 || vis->state == 2 || cam->hiddenTime <= t)
                begin = 1;
            if (begin == 1) {
                r->state = 2;
                r->beginDist = vu0_dist3(&cam->now, vis);
                startRewind(r, cam);
                r->time = 0.0f;
                return;
            }
            r->state = 1;
            return;
        }
        r->time = 0.0f;
        return;
    }
    if (getTargetHiddenState(&r->state, cam, mgr, coll) != 0) {
        startRewind(r, cam);
        return;
    }
    if (canEndRewind(r, cam, mgr, dt) == 1)
        r->state = 0;
}

void constructor_camera_dist_to_look_at(DistToLookAt *d)
{
    DistRewind *r;

    constructor_double_spring_interp_cntrl(d, 0.001f);
    reset_double_spring_interp_cntrl(d, 4.5f);
    d->goal = 4.5f;
    r = &d->rewind;
    r->state = 0;
    r->beginDist = 1.0f;
    r->time = 0;
    r->target.q = ZeroPoint.q;
    r->dir.q = ZUnitVector.q;
    r->visibleTime = 0;
    reset_time_interp_param_camera_dist_to_look_at(d);
    d->stretchPhase = 0;
}

void doit_camera_dist_to_look_at(DistToLookAt *d, Camera *cam, CameraManagerView *mgr, void *coll, float dt)
{
    CameraPosture *base = &cam->base;
    CameraParam *param;

    d->dist = base->dist;
    d->goal = getWantedDist(d, cam, mgr, dt);
    updateDistRewind(&d->rewind, cam, mgr, coll, dt);
    if (is_leave_camera_dist_to_look_at(cam) == 1)
        d->goal = base->dist;
    else if (d->rewind.state == 2)
        d->goal = 0.1f;
    param = cam->param;
    set_param_double_spring_interp_common(d, param->springA, param->springB, param->springC, -1.0f);
    doit_double_spring_interp_cntrl(d, is_reset_or_lws_movie_or_cutout_game_camera(mgr), d->goal, dt);
    if (GAMEUTIL_is_diff_nearly_equal_zero(base->dist, d->dist, 0.001f) == 0) {
        float dist = d->dist;

        base->dist = dist;
        CAM_get_camera_position_by_look_at(base, &base->dir, &base->target, dist);
    }
}

void reset_time_interp_param_camera_dist_to_look_at(DistToLookAt *d)
{
    d->interpFrom = 1.0f;
    d->interpElapsed = 0;
    d->interpTime = 0;
}

void begin_time_interp_camera_dist_to_look_at(DistToLookAt *d, float time, float from)
{
    d->interpFrom = from;
    d->interpTime = time;
    d->interpElapsed = 0;
}

void set_stretch_phase_ratio_camera_dist_to_look_at(DistToLookAt *d, float ratio)
{
    d->stretchPhase = ratio;
}

float get_stretch_phase_ratio_camera_dist_to_look_at(DistToLookAt *d)
{
    return d->stretchPhase;
}

static inline int isRewinding(DistToLookAt *d)
{
    return d->rewind.state == 2;
}

int is_acting_rewind_camera_dist_to_look_at(DistToLookAt *d)
{
    return isRewinding(d);
}

/* The distance the rewind began at, or dist when none is running. */
float get_rewind_begin_dist_to_target_camera_dist_to_look_at(DistToLookAt *d, float dist)
{
    if (isRewinding(d))
        dist = d->rewind.beginDist;
    return dist;
}

void end_rewind_camera_dist_to_look_at(DistToLookAt *d)
{
    d->rewind.state = 0;
}

int is_leave_camera_dist_to_look_at(Camera *cam)
{
    return cam->param->leaveDist == 2;
}

/* Whether the target is hidden: 0 no, 1 yes, 2 yes and the rewind should begin at once. */
static int getTargetHiddenState(int *state, Camera *cam, CameraManagerView *mgr, void *coll)
{
    char hit[0x50];
    CameraVisibility *vis = &cam->vis;
    int visible;

    if (*state != 2 && (mgr->x1364 == 1 || mgr->x1360 == 1) && mgr->cur->x4 != 1)
        goto check;
    if (CAM_is_return_cam_posi_target_visibility(vis) == 1)
        return 1;
    if (CAM_is_visible_now_target_visibility(vis))
        goto check;
    if (!is_safety_camera_default_angle((CameraDefaultAngle *)cam->defaultAngle))
        return 2;
    if (GAMEUTIL_get_status_continue_time_status_manager(vis->status) >= 3.0f)
        return 2;
check:
    if (mgr->x1360 == 1 && mgr->cur->x8 == 1) {
        visible = CAM_is_visible_now_target_visibility(vis);
        if (visible == 1) {
            if (camera_invisible_collision_check_direct_by_exception_obj(hit, vis, &cam->now, coll,
                                                                         CAM_get_target_riding_obj(cam->targetObj), 1)
                == visible)
                return 2;
        }
    }
    return 0;
}

/* Whether the rewind may end: the target has been visible for a while, or the look-at point has moved aside. */
static int canEndRewind(DistRewind *r, Camera *cam, CameraManagerView *mgr, float dt)
{
    CameraVec v;
    int visible;
    float noise;

    visible = CAM_is_visible_now_target_visibility(&cam->vis);
    if (acted_camera_warp(cam->warp) == 1)
        return 1;
    if (visible == 1)
        r->visibleTime += dt;
    else
        r->visibleTime = 0;
    if (r->visibleTime >= 0.2f)
        return 1;
    if (visible == 1) {
        CameraPosture *now = &cam->now;
        void *target = CAM_get_target_obj(cam->targetObj);

        noise = GAMEUTIL_get_object_move_noise(target);
        noise = noise * noise;
        vu0_sub3(&v, &r->target, now);
        iosGetExceptAxisVector(&v, &v, &r->dir);
        return vu0_lengthSq3(&v) >= noise;
    }
    return 0;
}

/* Remembers the look-at point and direction the rewind started from. */
static void startRewind(DistRewind *r, Camera *cam)
{
    CameraPosture *now = &cam->now;

    r->target.q = now->target.q;
    r->dir.q = now->dir.q;
    r->visibleTime = 0;
}

/* The wanted distance: that of the camera movie, or the timed blend to the camera's own. */
static float getWantedDist(DistToLookAt *d, Camera *cam, CameraManagerView *mgr, float dt)
{
    char *movie;
    float r;

    movie = get_cur_using_lws_anime_mode_base_class(mgr);
    if (is_reset_or_lws_movie_or_cutout_game_camera(mgr) == 1)
        reset_time_interp_param_camera_dist_to_look_at(d);
    if (movie) {
        r = vu0_dist3(movie + 0x230, movie + 0x240);
    } else {
        d->interpElapsed += dt;
        r = GAMEUTIL_get_dist_ratio(d->interpElapsed, 0, d->interpTime);
        r = GAMEUTIL_get_interp_value(cam->dist, d->interpFrom, r);
    }
    return r;
}
