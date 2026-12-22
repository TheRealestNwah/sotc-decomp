/*
 * GAMECORE camera default angle (constructor_camera_default_angle .. func_000D7138): the yaw and pitch the camera
 * returns
 * to by itself.
 */
#include "gamecore/camera_default_angle.h"
#include "vu0.h"

extern CameraVec ZUnitVector;
extern CameraVec ZUnitVectorInv;
extern CameraVec IdentityQuaternion;
extern CameraVec ZeroPoint;

extern int GetSkeletonFocusNode(int *);
extern void *GetCharacterClass(void *);
extern void GetCharacterClassControlFrontDirection(CameraVec *, void *);
extern void nico_playerSightOnDirection(CameraVec *, void *);
extern void iosGetInverseVectorXYZ(CameraVec *, CameraVec *);

extern void GAMEUTIL_reset_status_manager(void *, int);
extern void GAMEUTIL_doit_status_manager(void *, int, int, float);
extern int GAMEUTIL_get_cur_status_status_manager(void *);
extern int GAMEUTIL_is_status_change_status_manager(void *);
extern float GAMEUTIL_get_status_continue_time_status_manager(void *);
extern void GAMEUTIL_constructor_interp_ratio_cntrl(void *);
extern void GAMEUTIL_reset_interp_ratio_cntrl(void *);
extern void GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(void *, int);
extern void GAMEUTIL_set_param_interp_ratio_cntrl(void *, float, float);
extern void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(void *);
extern float GAMEUTIL_doit_interp_ratio_cntrl(void *, float);
extern float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_interp_pitch(float, float, float);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, void *);
extern float GAMEUTIL_get_yaw_by_direction(CameraVec *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern int GAMEUTIL_is_yaw_pitch_get_direction(void *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch_limit_clip(int, int, float, float, float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(CameraVec *, int, CameraVec *);
extern int GAMEUTIL_get_node_quaternion_posi_by_id_extend(CameraVec *, CameraVec *, void *, int, int, int);
extern int GAMEUTIL_get_node_posi_by_id(CameraVec *, void *, int);
extern void GAMEUTIL_get_local_directionX(CameraVec *, void *);
extern void GAMEUTIL_get_local_directionY(CameraVec *, void *);
extern void GAMEUTIL_get_local_directionZ(CameraVec *, void *);
extern void GAMEUTIL_get_local_quaternion(CameraVec *, void *);
extern void *GAMEUTIL_get_parent_object(void *);
extern void *GAMEUTIL_get_boss_obj(void);
extern int GAMEUTIL_is_boss_obj(void *, int);

extern void constructor_aim_angle_interp_cntrl(void *, int);
extern void reset_aim_angle_interp_cntrl(void *, float);
extern void set_interp_param_aim_angle_interp_cntrl(void *, float, float);
extern void doit_aim_angle_interp_cntrl(void *, float, float, int, float);

extern void *CAM_get_target_obj(void *);
extern void *CAM_get_target_riding_obj(void *);
extern void *CAM_get_ground_contact_obj(void *);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);
extern int CAM_act_ray_check_for_camera(void *, void *, void *, void *, int, void *);
extern void CAM_reset_slope_cntrl(void *);
extern void CAM_doit_slope_cntrl(void *, void *, void *, float);
extern float CAM_get_interp_slope_pitch_ofst(void *, void *);
extern int CAM_is_need_obstacle_avoid_ofst(void *);
extern int is_reset_or_lws_movie_or_cutout_game_camera(void *);
extern int is_base_default_dir_attr_change_game_camera_param_manager(void *);
extern float get_interp_time_game_camera_param_manager(void *);
extern int get_place_status_camera_place_status(void *);
extern void *get_manage_obj_camera_place_status(void *);
extern int is_cut_default_pitch_interp_camera_target_approach(void *);
extern float get_upper_limit_clip_default_pitch_camera_target_approach(void *, float);
extern int get_yaw_pitch_camera_target_lost_angle(void *, void *, void *, void *, float, float);
extern void constructor_camera_target_visible_angle_manager(void *);
extern int begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(void *, void *, void *, void *, float,
                                        float);
extern void end_get_yaw_pitch_camera_target_visible_angle_manager(void *);
extern void doit_camera_target_visible_angle_manager(void *, void *, void *, void *, float);
extern void reset_camera_target_visible_angle_manager(void *, void *, void *, void *, float);

static void func_000D6410(CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr, char *coll, int reset, float dt);
static int func_000D6A98(CameraVec *out, int id, int *node, Camera *cam);
static void func_000D6C60(CameraDefaultAngle *c);
static void func_000D6C88(CameraDefaultAngle *c, Camera *cam);
static void func_000D6D18(CameraVec *out, CameraDefaultAngle *c, Camera *cam);
static void func_000D6E48(float *yaw, float *pitch, CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr,
                          char *coll, float baseYaw, float basePitch);
static void func_000D6F28(CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr, char *coll, int mode, float yaw,
                          float pitch, float dt);
static void *func_000D6FF0(int id, Camera *cam);
static void func_000D70B8(CameraDefaultAngle *c, void *unused, int reset, float yaw, float pitch, float dt);
static void func_000D7138(CameraDefaultAngle *c, Camera *cam, void *coll, int mode, float dt);

#define DEG 0.0174532924f

static inline void quatAxisZ(CameraVec *out, CameraVec *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatAxisY(CameraVec *out, CameraVec *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void vecLerp(float *out, float *a, float *b, float t)
{
    __asm__ __volatile__(".set noreorder\n"
                         "mfc1 $8, %0\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%3)\n"
                         ".set reorder\n"
                         : : "f"(t), "r"(a), "r"(b), "r"(out) : "memory", "$8");
}

static inline void vecNormalize(float *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

void constructor_camera_default_angle(CameraDefaultAngle *c)
{
    GAMEUTIL_reset_status_manager(c, 0);
    constructor_aim_angle_interp_cntrl(&c->yawAim, 1);
    constructor_aim_angle_interp_cntrl(&c->pitchAim, 2);
    c->yaw = c->pitch = 0.0f;
    c->fromYaw = c->fromPitch = 0.0f;
    c->outYaw = c->outPitch = 0.0f;
    c->dir.q = ZUnitVector.q;
    GAMEUTIL_constructor_interp_ratio_cntrl(c->ratio);
    c->x80 = 0;
    CAM_reset_slope_cntrl(c->slope);
    c->wantYaw = c->wantPitch = 0.0f;
    constructor_aim_angle_interp_cntrl(&c->wantYawAim, 0);
    constructor_aim_angle_interp_cntrl(&c->wantPitchAim, 2);
    func_000D6C60(c);
    constructor_camera_target_visible_angle_manager(c->visibleAngle);
    c->baseFlag = 0;
    c->baseQuat.q = IdentityQuaternion.q;
    c->basePos.q = ZeroPoint.q;
    c->baseFlag2 = 0;
    c->base4.q = ZeroPoint.q;
    c->base5.q = ZeroPoint.q;
    c->checkPos.q = ZeroPoint.q;
}

void doit_camera_default_angle(CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr, char *coll, float dt)
{
    int reset = is_reset_or_lws_movie_or_cutout_game_camera(mgr);
    char *ratio;
    char *param;
    CameraPosture *base;
    AimAngle *yawAim;
    AimAngle *pitchAim;
    int cutPitch;
    int cutYaw;

    if (reset == 1)
        CAM_reset_slope_cntrl(c->slope);
    else
        CAM_doit_slope_cntrl(c->slope, cam, coll, dt);
    func_000D6410(c, cam, mgr, coll, reset, dt);
    if (reset == 1) {
        GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(c->ratio, 0);
        reset_aim_angle_interp_cntrl(&c->yawAim, c->yaw);
        reset_aim_angle_interp_cntrl(&c->pitchAim, c->pitch);
    } else {
        ratio = c->ratio;
        param = mgr->param;
        GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(ratio, 1);
        base = &cam->base;
        cutYaw = 0;
        cutPitch = 0;
        if (is_base_default_dir_attr_change_game_camera_param_manager(param) == 1) {
            GAMEUTIL_reset_interp_ratio_cntrl(ratio);
            GAMEUTIL_set_param_interp_ratio_cntrl(ratio, 0.0f, get_interp_time_game_camera_param_manager(param));
            c->fromYaw = c->outYaw;
            c->fromPitch = c->outPitch;
        }
        yawAim = &c->yawAim;
        set_interp_param_aim_angle_interp_cntrl(yawAim, cam->param->yawRate, cam->param->yawMax * 0.017453294f);
        pitchAim = &c->pitchAim;
        set_interp_param_aim_angle_interp_cntrl(pitchAim, cam->param->pitchRate,
                                        cam->param->pitchSpeedMax * 0.017453294f);
        if (GAMEUTIL_get_cur_status_status_manager(c) == 2) {
            if (GAMEUTIL_is_status_change_status_manager(c) == 1) {
                cutPitch = 1;
                cutYaw = 1;
            }
        }
        if (cutYaw == 1 || cam->yawInterp == 0)
            reset_aim_angle_interp_cntrl(yawAim, c->yaw);
        else
            doit_aim_angle_interp_cntrl(yawAim, c->yaw, base->yaw, 0, dt);
        if (is_cut_default_pitch_interp_camera_target_approach(cam->approach) == 1)
            cutPitch = 1;
        if (cutPitch == 1 || cam->pitchInterp == 0)
            reset_aim_angle_interp_cntrl(pitchAim, c->pitch);
        else
            doit_aim_angle_interp_cntrl(pitchAim, c->pitch, base->pitch, 0, dt);
        if (cam->param->keepInterp == 0 || GAMEUTIL_get_cur_status_status_manager(c) == 2)
            GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(ratio);
        GAMEUTIL_doit_interp_ratio_cntrl(ratio, dt);
    }
    func_000D6C88(c, cam);
}

/*
 * Works out the default yaw and pitch. The status is 2 while the target is lost, 3 while a visible angle is used, and 1
 * when the target is hidden at the default angles.
 */
static void func_000D6410(CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr, char *coll, int reset, float dt)
{
    CameraVec dir;
    float ang[4] __attribute__((aligned(16)));
    register CameraParam *param __asm__("$3");
    int state = 0;
    float zero = 0.0f;
    float p;

    ang[2] = zero;
    ang[3] = zero;
    func_000D6D18(&dir, c, cam);
    GAMEUTIL_get_yaw_pitch_by_direction(&ang[0], &ang[1], &dir);
    param = cam->param;
    if (param->flatPitch == 1) {
        ang[1] = zero;
    }
    func_000D6E48(&ang[2], &ang[3], c, cam, mgr, coll, ang[0], ang[1]);
    {
        float y = GAMEUTIL_increase_yaw(0, ang[0], ang[2]);
        float k = 0.017453293f;
        register CameraParam *clip __asm__("$2");

        c->yaw = y;
        clip = cam->param;
        p = GAMEUTIL_increase_pitch_limit_clip(0, 0, ang[1], ang[3], clip->pitchMin * k, clip->pitchMax * k);
    }
    c->pitch = p;
    p = get_upper_limit_clip_default_pitch_camera_target_approach(cam->approach, p);
    c->pitch = p;
    {
        register float pitch __asm__("$f13") = p;

        func_000D6F28(c, cam, mgr, coll, reset, c->yaw, pitch, dt);
    }
    {
        int avoid = cam->param->avoidHidden;
        if (avoid == 1) {
            float *yaw = &c->yaw;
            float *pitch = &c->pitch;
            if (get_yaw_pitch_camera_target_lost_angle(yaw, pitch, cam->lostAngle, cam, *yaw, *pitch) == avoid) {
                state = 2;
            } else if (c->visible != avoid) {
                int r = is_must_reach_normal_default_angle(cam, mgr);
                if (r == avoid) {
                    state = 3;
                    if (begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(yaw, pitch,
                        c->visibleAngle, cam, *yaw, *pitch) != r) {
                        state = 1;
                    }
                } else {
                    state = 1;
                }
            }
        } else {
            state = c->visible != 1;
        }
    }
    if (state != 3) {
        end_get_yaw_pitch_camera_target_visible_angle_manager(c->visibleAngle);
    }
    GAMEUTIL_doit_status_manager(c, state, 0, dt);
}

#define PITCH_MAX 1.4835299f /* 85 degrees */

/*
 * The camera's default direction for param->dirMode: 1 = away from the camera's place status, 2 = the front of a focus
 * node, 3 = from one node to another, and otherwise a direction of the object itself (0 = character front,
 * 4-6 = local axes, 7 = player sight, 8 = the reverse of the local Y axis, leaning towards Z when it is steep).
 * Returns 1 if out was set.
 */
int get_base_default_direction(CameraVec *out, int *flag, void *a2, void *a3, int *flag2, void *a5, void *a6,
                               CameraParam *param, Camera *cam)
{
    CameraVec q;
    CameraVec y;
    CameraVec z;
    CameraVec t;
    CameraVec u;
    float yaw;
    float pitch;
    int ret = 0;
    int mode = param->dirMode;
    int id = param->dirObj;
    int id2 = param->dirObj2;
    int skel = param->dirNode;
    int skel2 = param->dirNode2;

    if (flag)
        *flag = 0;
    if (flag2)
        *flag2 = 0;
    if (mode == 1) {
        char *place = cam->place;

        if (get_place_status_camera_place_status(cam->placeStatus) == 2)
            place = cam->place2;
        if (*(int *)(place + 8) != 0) {
            vu0_scale3(out, place + 0x20, -1.0f);
            out->f[3] = 0.0f;
            ret = 1;
        }
    } else if (mode == 2) {
        void *obj = func_000D6FF0(id, cam);

        if (GAMEUTIL_get_node_quaternion_posi_by_id_extend(&q, &y, obj, GetSkeletonFocusNode((int *)skel), 1, 1) == 1) {
            quatAxisZ(out, &q);
            ret = 1;
        }
    } else if (mode == 3) {
        if (func_000D6A98(&q, id, (int *)skel, cam) == 1 && func_000D6A98(&y, id2, (int *)skel2, cam) == 1) {
            vu0_sub3(out, &y, &q);
            if (GAMEUTIL_check_and_get_normalize_vector(out, 0, out) == 1)
                ret = 1;
        }
    } else {
        void *obj = func_000D6FF0(id, cam);

        if (obj != 0) {
            void *chr;
            float steep;
            float ratio;

            ret = 1;
            switch (mode) {
            case 0:
                chr = GetCharacterClass(obj);
                if (chr != 0)
                    GetCharacterClassControlFrontDirection(out, chr);
                else
                    ret = 0;
                break;
            case 4:
                GAMEUTIL_get_local_directionX(out, obj);
                break;
            case 5:
                GAMEUTIL_get_local_directionY(out, obj);
                break;
            case 6:
                GAMEUTIL_get_local_directionZ(out, obj);
                break;
            case 7:
                nico_playerSightOnDirection(out, obj);
                break;
            case 8:
                GAMEUTIL_get_local_quaternion(&q, obj);
                quatAxisY(&y, &q);
                iosGetInverseVectorXYZ(&y, &y);
                quatAxisZ(&z, &q);
                GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, &y);
                steep = pitch;
                if (steep < 0.0f)
                    steep = -steep;
                ratio = GAMEUTIL_get_dist_ratio(steep, 0.87266463f, 1.3962634f);
                if (ratio > 0.0f) {
                    vu0_scale3(&t, &y, (float)(1.0 - ratio));
                    vu0_scale3(&u, &z, ratio);
                    vu0_add3(&t, &t, &u);
                    t.f[1] = 0.0f;
                    if (GAMEUTIL_check_and_get_normalize_vector(&t, 0, &t) == 1)
                        yaw = GAMEUTIL_get_yaw_by_direction(&t);
                    else
                        ret = 0;
                }
                if (pitch > PITCH_MAX)
                    pitch = PITCH_MAX;
                if (pitch < -PITCH_MAX)
                    pitch = -PITCH_MAX;
                GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, pitch);
                break;
            default:
                __asm__ __volatile__("break 0");
                break;
            }
        }
    }
    return ret;
}

/* The position of a node of the object id names (see func_000D6FF0), or the look-at point. */
static int func_000D6A98(CameraVec *out, int id, int *skel, Camera *cam)
{
    char *place;
    void *obj;
    int node;

    if (id == 0x69) {
        out->q = cam->now.target.q;
        return 1;
    }
    place = cam->placeStatus;
    node = GetSkeletonFocusNode(skel);
    obj = 0;
    switch (id) {
    case 100:
        break;
    case 101:
        obj = CAM_get_target_obj(cam->targetObj);
        break;
    case 102:
        if (get_place_status_camera_place_status(place) == 2) {
            obj = get_manage_obj_camera_place_status(place);
        } else {
            obj = GAMEUTIL_get_parent_object(CAM_get_target_obj(cam->targetObj));
        }
        break;
    case 103:
        obj = get_manage_obj_camera_place_status(place);
        break;
    case 104:
        obj = GAMEUTIL_get_boss_obj();
        break;
    case 105:
        break;
    }
    return GAMEUTIL_get_node_posi_by_id(out, obj, node);
}

int get_cur_attr_camera_default_angle(CameraDefaultAngle *c)
{
    return GAMEUTIL_get_cur_status_status_manager(c);
}

int is_safety_camera_default_angle(CameraDefaultAngle *c)
{
    return GAMEUTIL_get_cur_status_status_manager(c) != 1;
}

int is_must_reach_normal_default_angle(Camera *cam, CameraManagerView *mgr)
{
    if (GAMEUTIL_is_boss_obj(CAM_get_ground_contact_obj(cam->targetObj), 1) == 1 || cam->param->x4 == 2)
        return 1;
    return 0;
}

static void func_000D6C60(CameraDefaultAngle *c)
{
    c->visible = 1;
    GAMEUTIL_reset_status_manager(c->visibleStatus, 1);
}

/* Blends the angles from where the last change began to the aimed ones, or snaps them when no blend is running. */
static void func_000D6C88(CameraDefaultAngle *c, Camera *cam)
{
    float r;
    float yaw;
    float pitch;

    if (*(int *)c->ratio == 1) {
        r = GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(c->ratio);
        c->outYaw = GAMEUTIL_get_interp_yaw(c->fromYaw, c->yawAim.value, r);
        c->outPitch = GAMEUTIL_get_interp_pitch(c->fromPitch, c->pitchAim.value, r);
    } else {
        yaw = c->yawAim.value;
        pitch = c->pitchAim.value;
        c->fromYaw = yaw;
        c->fromPitch = pitch;
        c->outYaw = yaw;
        c->outPitch = pitch;
    }
}

/* The default direction; near the poles it is mixed with the last one, or replaced by it. */
static void func_000D6D18(CameraVec *out, CameraDefaultAngle *c, Camera *cam)
{
    CameraVec *prev = &c->dir;
    CameraVec tmp;
    void *cls;

    if (!get_base_default_direction(out, &c->baseFlag, &c->baseQuat, &c->basePos, &c->baseFlag2, &c->base4,
                                    &c->base5, cam->param, cam)) {
        cls = GetCharacterClass(CAM_get_target_obj(cam->targetObj));
        if (cls)
            GetCharacterClassControlFrontDirection(out, cls);
        else
            out->q = ZUnitVectorInv.q;
    }
    if (!GAMEUTIL_is_yaw_pitch_get_direction(out)) {
        vecLerp(tmp.f, out->f, prev->f, 0.5f);
        vecNormalize(tmp.f);
        if (GAMEUTIL_is_yaw_pitch_get_direction(tmp.f) == 1)
            out->q = tmp.q;
        else
            out->q = prev->q;
    }
    c->dir.q = out->q;
}

/* What the slope, the avoided obstacles and the parameters add to the default angles. */
static void func_000D6E48(float *yaw, float *pitch, CameraDefaultAngle *c, Camera *cam, CameraManagerView *mgr,
                          char *coll, float baseYaw,
                          float basePitch)
{
    *yaw = *pitch = 0.0f;
    *pitch += CAM_get_interp_slope_pitch_ofst(c->slope, cam);
    if (CAM_is_need_obstacle_avoid_ofst(mgr) == 1)
        *pitch += cam->avoidRatio * (mgr->cur->pitchMax * DEG);
    *yaw += cam->param->yawOffset * DEG;
    *pitch += cam->param->pitchOffset * DEG;
}

/*
 * Updates the wanted angles and whether the target is visible from there, then the visible angles. c is pinned to $20
 * and
 * the arguments of the last call to their registers, set up ahead of the branch as in the Original.
 */
static void func_000D6F28(CameraDefaultAngle *c_, Camera *cam_, CameraManagerView *mgr_, char *coll_, int mode,
                          float yaw, float pitch, float dt)
{
    register CameraDefaultAngle *c __asm__("$20") = c_;
    void *cam = cam_;
    void *mgr = mgr_;
    void *coll = coll_;

    func_000D70B8(c, mgr, mode, yaw, pitch, dt);
    func_000D7138(c, cam, coll, mode, dt);
    {
        register char *p __asm__("$4") = c->visibleAngle;
        register void *x __asm__("$5") = cam;
        register void *y __asm__("$6") = mgr;
        register void *z __asm__("$7") = coll;
        register float r __asm__("$f12") = dt;

        if (mode == 1) {
            reset_camera_target_visible_angle_manager(p, x, y, z, r);
            return;
        }
        {
            int off = 0x390;

            doit_camera_target_visible_angle_manager((char *)c + off, x, y, z, r);
        }
    }
}

/* The object id names: 101 the target, 102 what it is on, 103 the object of the place, 104 the boss. */
static void *func_000D6FF0(int id, Camera *cam)
{
    void *r = 0;
    char *ps = cam->placeStatus;

    switch (id) {
    case 100:
        break;
    case 101:
        r = CAM_get_target_obj(cam->targetObj);
        break;
    case 102:
        if (get_place_status_camera_place_status(ps) == 2) {
            r = get_manage_obj_camera_place_status(ps);
        } else {
            r = GAMEUTIL_get_parent_object(CAM_get_target_obj(cam->targetObj));
        }
        break;
    case 103:
        r = get_manage_obj_camera_place_status(ps);
        break;
    case 104:
        r = GAMEUTIL_get_boss_obj();
        break;
    case 105:
        break;
    }
    return r;
}

static void func_000D70B8(CameraDefaultAngle *c, void *unused, int reset, float yaw, float pitch, float dt)
{
    c->wantYaw = yaw;
    c->wantPitch = pitch;
    doit_aim_angle_interp_cntrl(&c->wantYawAim, yaw, 0, reset, dt);
    doit_aim_angle_interp_cntrl(&c->wantPitchAim, pitch, 0, reset, dt);
}

/*
 * Checks with a ray whether the target can be seen from the camera position at the wanted angles, and keeps the answer
 * once
 * it has held for a second. The pins give the Original's saved registers, and the empty asm keeps the ray check's
 * result
 * from being scheduled together with the next call's arguments.
 */
static void func_000D7138(CameraDefaultAngle *c_, Camera *cam_, void *coll, int mode, float dt)
{
    CameraVec dir;
    register Camera *cam __asm__("$16") = cam_;
    register CameraDefaultAngle *c __asm__("$17") = c_;
    register char *sm __asm__("$18") = c->visibleStatus;
    register CameraPosture *now __asm__("$19") = &cam->now;
    register char *ride __asm__("$20") = cam->targetObj;
    register CameraVec *pos __asm__("$22") = &c->checkPos;
    register CameraVec *ray __asm__("$23") = &cam->vis.pos;
    int status;

    if (mode == 1) {
        c->visible = mode;
        GAMEUTIL_reset_status_manager(sm, 1);
        return;
    }
    GAMEUTIL_get_direction_by_yaw_pitch(&dir, c->wantYawAim.value, c->wantPitchAim.value);
    CAM_get_camera_position_by_look_at(pos, &dir, &cam->now.target, now->dist);
    status = CAM_act_ray_check_for_camera(0, ray, pos, coll, 0, CAM_get_target_riding_obj(ride));
    __asm__("" : "+r"(status));
    GAMEUTIL_doit_status_manager(sm, status, 0, dt);
    if (GAMEUTIL_get_status_continue_time_status_manager(sm) >= 1.0f)
        c->visible = GAMEUTIL_get_cur_status_status_manager(sm);
}
