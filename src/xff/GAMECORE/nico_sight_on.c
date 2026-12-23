/* Nico's sight-on control: the aiming camera work used while Wander draws the
 * bow or raises the sword. It wraps a nico_yaw_pitch_cntrl with spring
 * interpolators for the base yaw/pitch, the hope (target) yaw and the radiate
 * direction, turns the player or horse toward the aim, and computes the snipe
 * ray. The file ends with the omake item flag setter and the time attack
 * completion check it calls.
 * Needs -fno-strict-aliasing (config/ee_cflags.json). */

#include "port.h"
#include "motion_class.h"
#include "dld.h"
#include "object_class.h"
#include "vu0.h"
#include "gamecore/nico_sight_on.h"

#ifdef TARGET_PC
#define PORT_updateSnipeRay_1(a0, a1, a2) ((void (*)(int, int, float))updateSnipeRay)(a0, a2, a1)
#else
#define PORT_updateSnipeRay_1 ((void (*)(void *, float, int))updateSnipeRay)
#endif

extern s128 ZeroVector;
extern s128 ZeroPoint;
extern s128 ZUnitVector;
extern float YUnitVector[];
extern struct {
    char pad[0x180];
    float dt;
} gcGlobalVar;
extern int ScriptCtrlDef_SCRPlayerSightOnTurnLeft;
extern int ScriptCtrlDef_SCRHorseSightOnTurnLeft;
extern int ScriptCtrlDef_SCRPlayerSightOnTurnRight;
extern int ScriptCtrlDef_SCRHorseSightOnTurnRight;
extern int ScriptCtrlDef_SCRHorseSightOnTurnNone;
extern TimeAttackItemList SH_TimeAttackItemListDEFAULT;
extern int dispCompleteAlertNormal;
extern int dispCompleteAlertHard;

extern void *memset(void *, int, unsigned int);


extern void constructor_double_spring_interp_cntrl(void *, float);
extern void constructor_double_spring_interp_cntrl3D(void *, float, float);
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern void set_rot_radi_value_flag_double_spring_interp_cntrl3D(void *, int, int, int);
extern void reset_double_spring_interp_cntrl(void *, float);
#ifdef TARGET_PC
#define reset_double_spring_interp_cntrl(a0, a1) ((float (*)(int, float))reset_double_spring_interp_cntrl)(a0, a1)
#endif
extern void reset_double_spring_interp_cntrl3D(void *, void *);
extern void doit_double_spring_interp_cntrl(void *, float, float, int);
#ifdef TARGET_PC
#define doit_double_spring_interp_cntrl(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a3, a1, a2)
#endif
extern void doit_double_spring_interp_cntrl3D(void *, void *, int, float);

extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void get_snipe_position_decide_parameter_game_camera(float *, float *, void *);
extern int get_boss_interest_position_game_camera(void *, void *);
extern void get_look_at_position_game_camera(void *, void *);
extern int CAM_get_camera_space_axisXY(float *, float *, float *, float);

extern void *GAMEUTIL_get_riding_horse_object(void *);
extern int GAMEUTIL_get_horse_move_status(void *, int);
extern int GAMEUTIL_is_player_obj_standing_on_horse(void *);
extern int GAMEUTIL_is_player_obj(void *);
extern MotionDef *GAMEUTIL_get_motion_kind(int);
extern void GAMEUTIL_get_local_directionZ(void *, void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(void *, void *, void *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(void *, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(void *, int, void *);
extern void GAMEUTIL_get_divide_vector_value(float *, float *, int, void *, float *, float *, float *);
extern void GAMEUTIL_get_offset_position_by_option_space(float *, float *, float *, int, float *, float *, float *);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_get_limit_clip_yaw_abs(int, float, float, float, float);
extern int GAMEUTIL_is_between_yaw_and_yaw_extend_abs(float, float, float, float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
/* Declared with the float before the axis: same registers as the real
   (void *, float *, float), but only this order sets them up as the original does. */
extern void GAMEUTIL_act_axis_rot_root_quaternion_abs(void *, float, float *);
#ifdef TARGET_PC
#define GAMEUTIL_act_axis_rot_root_quaternion_abs(a0, a1, a2) \
    ((void (*)(int, int, float))GAMEUTIL_act_axis_rot_root_quaternion_abs)(a0, a2, a1)
#endif

extern ObjLayout *GetLayoutClass(void *);
extern int CollisionObjectJudgeCallbackExceptOneObj();
extern int CollisionPlaneJudgeCallbackArrow();
extern int ClipCollisionDirectCallBack(ClipResult *, float *, float *, void *, int (*)(), int, int, int (*)(),
                                       void *);
extern void SCRPlayableCharaTurnDirectInput(int, float);
extern void setHorseForceScriptKey(void *, int);
extern void SCRRequestMotionDirect(void *, int);
extern void gameflowSetPauseEnable(int);
extern void *SCRGetGetGeometryPointerLegalParentObj(void *);
extern void gStatGobjDispGflagSet(void *);
extern int getGameHardMode(void);
extern void mcGetCompleteTimeAttack(int *, int *);
extern void mcSetCompleteTimeAttack(int, int);
extern int _omakeGetFlagChk(int);
extern void _omakeGetFlagSet(int);

static void getSightDirection(float *dst, NicoSightOn *s, float *p2, float *p3, float *p4);
static PS2_VOID(float) updateHopeYawOffset(NicoSightOn *s, int reset, float speed PS2_IMPLICIT(, float y));
#ifdef TARGET_PC
#define PORT_updateHopeYawOffset(a0, a1, a2, a3) updateHopeYawOffset(a0, a3, a1, a2)
#else
#define PORT_updateHopeYawOffset ((float (*)(NicoSightOn *, float, float, int))updateHopeYawOffset)
#endif
static void updateSightYawPitch(NicoSightOn *w, float a, float b);
static void updateBaseYawTarget(NicoSightOn *s, float f0, float f1);
static float getObjectYaw(void *obj);
static void setOwnerYaw(NicoSightOn *s, float ang);
static void requestTurnLeft(NicoSightOn *s);
static void requestTurnRight(NicoSightOn *s);
static void updateBaseSpring(NicoSightOn *s, int mode, int flag);
static void requestTurnNone(NicoSightOn *s);
static void requestTurnMotion(NicoSightOn *s, int playerKey, int horseKey);
static void checkTimeAttackComplete(void);

void constructor_nico_sight_on(NicoSightOn *s)
{
    s->mode = 0;
    s->owner = 0;
    s->collision = 0;
    constructor_nico_yaw_pitch_cntrl(&s->yawPitch);
    s->stopBase = 0;
    s->bossDir.q = ZeroVector;
    constructor_double_spring_interp_cntrl3D(&s->bossSpring, 0.0001f, 0.0f);
    set_param_double_spring_interp_common(&s->bossSpring, 9.0f, 3.1415926f, 4.5f, -1.0f);
    set_rot_radi_value_flag_double_spring_interp_cntrl3D(&s->bossSpring, 1, 0, 0);
    s->turning = 0;
    s->hasRidePos = 0;
    s->ridePos.q = ZeroPoint;
    s->start.q = ZeroPoint;
    s->end.q = ZeroPoint;
    s->hit = 0;
    s->aimDir.q = ZUnitVector;
    s->hopeYaw = 0.0f;
    s->aimPitch = 0.0f;
    s->aimYaw = 0.0f;
    constructor_double_spring_interp_cntrl(&s->hopeOffset, 0.0001f);
    set_param_double_spring_interp_common(&s->hopeOffset, 9.0f, -1.0f, 4.5f, -1.0f);
    constructor_double_spring_interp_cntrl(&s->offsetYaw, 0.0001f);
    set_param_double_spring_interp_common(&s->offsetYaw, 12.0f, -1.0f, 6.0f, -1.0f);
    constructor_double_spring_interp_cntrl3D(&s->base, 0.0001f, 0.0f);
    set_param_double_spring_interp_common(&s->base, 12.0f, -1.0f, 6.0f, -1.0f);
    set_rot_radi_value_flag_double_spring_interp_cntrl3D(&s->base, 1, 0, 0);
    s->turnOwner = 0;
    s->eyeHeight = 0.0f;
    s->hopeOffsetMin = 0.0f;
    s->hopeOffsetMax = 0.0f;
    s->hopeOffsetMinus = 0.0f;
    s->hopeOffsetPlus = 0.0f;
    s->freeMin = 0.0f;
    s->freeMax = 0.0f;
    s->baseMin = 0.0f;
    s->baseMax = 0.0f;
    s->hopeMin = 0.0f;
    s->hopeMax = 0.0f;
    s->limitCenter = 0.0f;
    s->flipRideYaw = 0;
    s->limitHopeMin = 0;
    s->limitHopeMax = 0;
    s->limitBase = 0;
    s->bodyMode = 0;
}

/* Snipe ray: from the camera's snipe position along the aim direction, by
   len, clipped against the collision unless noClip. */
static void updateSnipeRay(NicoSightOn *s, int noClip, float len)
{
    Vec4 pos;
    Vec4 param;
    Vec4 ax;
    Vec4 ay;
    Vec4 dir;
    Vec4 fwd;
    Vec4 tmp;
    ClipResult clip;
    void *cam = get_game_camera(get_main_cameraman());

    get_snipe_position_decide_parameter_game_camera(pos.f, param.f, cam);
    get_hope_camera_direction_nico_sight_on(dir.f, s);
    CAM_get_camera_space_axisXY(ax.f, ay.f, dir.f, 0.0f);
    GAMEUTIL_get_offset_position_by_option_space(s->start.f, pos.f, param.f, 1, ax.f, ay.f, dir.f);
    getSightDirection(fwd.f, s, ax.f, ay.f, dir.f);
    vu0_scale3(tmp.f, fwd.f, -param.f[2]);
    vu0_add3(s->start.f, s->start.f, tmp.f);
    vu0_scale3(tmp.f, fwd.f, len);
    vu0_add3(s->end.f, s->start.f, tmp.f);
    s->hit = 0;
    if (noClip == 0) {
        int r = ClipCollisionDirectCallBack(&clip, s->start.f, s->end.f, s->collision,
                                            CollisionObjectJudgeCallbackExceptOneObj, 0, 0,
                                            CollisionPlaneJudgeCallbackArrow,
                                            GAMEUTIL_get_riding_horse_object(s->owner));

        if (r == 1) {
            s->end.q = clip.pos.q;
            s->hit = r;
        }
    }
}

/* Riding camera nudge from the change in player position relative to the horse.
 * The yaw clamp reads -yaw through a pointer to the yaw local (taken just before
 * the multiply), so gcc keeps the scaled yaw in $f20 through the clamp and flip.
 * The pitch scale is copied from the yaw scale after the status call and passed
 * through an empty asm that also reads the yaw scale, so the limit is copied
 * from $f22 rather than $f20. */
static void getSightDirection(float *dst, NicoSightOn *s, float *p2, float *p3, float *p4)
{
    struct {
        Vec d;
        Vec p;
        Vec q;
        int one;
        float yaw;
        float pitch;
    } L __attribute__((aligned(16)));
    int horse;
    int st;
    float f20;
    float f21;
    register float f22 REGPIN("$f22");
    float *yp;
    float yaw;

    f20 = 0.0f;
    L.yaw = f20;
    L.pitch = f20;
    horse = (int)GAMEUTIL_get_riding_horse_object(s->owner);
    if (horse != 0) {
        L.one = 1;
        st = GAMEUTIL_get_horse_move_status(&L.one, horse);
        f22 = f20;
        ASM_BARRIER("" : "+f"(f22) : "f"(f20));
        f21 = f22;
        if (GAMEUTIL_is_player_obj_standing_on_horse((int)s->owner) == 1) {
            f20 = 2.0f;
            f22 = 0.299999985f;
            f21 = 0.015f;
        } else if (st == 1) {
            f22 = 0.19999999f;
            f21 = 0.01f;
            f20 = f22;
        }
        if (0.0f < f21) {
            ObjLayout *layout;

            L.p.q = *(s128 *)GetLayoutClass(s->owner)->worldPos;
            layout = GetLayoutClass((void *)horse);
            vu0_sub3(&L.d, &L.p, layout->worldPos);
            if (s->hasRidePos == 1) {
                vu0_sub3(&L.q, &L.d, s->ridePos.f);
                GAMEUTIL_get_divide_vector_value(&L.yaw, &L.pitch, 0, &L.q, p2, p3, p4);
                yp = &f20;
                f20 = L.yaw * f20;
                L.yaw = f20;
                L.pitch = L.pitch * f22;
                if (f20 < 0.0f ? f21 < -*yp : f21 < f20) {
                    if (0.0f <= f20)
                        L.yaw = f21;
                    else {
                        f20 = -f21;
                        L.yaw = f20;
                    }
                }
                if (L.pitch < 0.0f ? f21 < -L.pitch : f21 < L.pitch) {
                    if (0.0f <= L.pitch)
                        L.pitch = f21;
                    else
                        L.pitch = -f21;
                }
                if (s->flipRideYaw == 1) {
                    f20 = -L.yaw;
                    L.yaw = f20;
                }
            }
            s->hasRidePos = 1;
            s->ridePos.q = L.d.q;
        } else {
            s->hasRidePos = 0;
        }
    } else {
        s->hasRidePos = 0;
    }
    yaw = GAMEUTIL_increase_yaw(0, get_merge_yaw_nico_yaw_pitch_cntrl(&s->yawPitch), L.yaw);
    GAMEUTIL_get_direction_by_yaw_pitch(dst, yaw,
                                        GAMEUTIL_increase_pitch(0, 0,
    get_merge_pitch_nico_yaw_pitch_cntrl(&s->yawPitch),
                                                                L.pitch, 1.4835299f, -1.4835299f));
}

/* Sight-on camera yaw update: takes the actor's local Z direction, aims
 * from the owner's eye height at the end of the snipe ray (aimDir, aimYaw,
 * aimPitch), adds updateHopeYawOffset's offset into hopeYaw and clamps it when
 * limitHopeMax or limitHopeMin is set. Mode 1 resets the offsetYaw and base
 * springs; otherwise they are driven by gcGlobalVar.dt with the free range
 * freeMin..freeMax, then the base yaw is clamped when limitBase is set. The yaw zero store
 * comes before the pitch one. The $f1 pin on the hopeYaw load in the
 * dead-zone-free path is needed. updateHopeYawOffset is called as returning a float
 * (its tail call's result) and with both float arguments in place. */
static void updateHopeAngles(NicoSightOn *s, float a, float b, int mode)
{
    Vec dir;
    Vec v;
    float yaw;
    float pitch;
    float y;
    float lo;
    float hi;
    float d;
    int in;
    float *n = s->aimDir.f;

    {
        int o4 = (int)s->owner;
        yaw = 0.0f;
        pitch = 0.0f;
        GAMEUTIL_get_local_directionZ(&dir, (void *)o4);
    }
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, &dir);
    y = yaw;
    memset(&v, 0, 0x10);
    dir.q = *(s128 *)GetLayoutClass(s->owner)->worldPos;
    dir.v.y += s->eyeHeight;
    vu0_sub3(n, s->end.f, &dir);
    GAMEUTIL_check_and_get_normalize_vector(n, 0, n);
    GAMEUTIL_get_yaw_pitch_by_direction(&s->aimYaw, &s->aimPitch, n);
    s->hopeYaw = GAMEUTIL_increase_yaw(0, s->aimYaw,
                                       PORT_updateHopeYawOffset(s, a, b,
                                                                                                          mode));
    if (s->limitHopeMax == 1 || s->limitHopeMin == 1) {
        lo = GAMEUTIL_increase_yaw(0, y, s->limitCenter);
        hi = GAMEUTIL_increase_yaw(0, y, s->hopeMax);
        s->hopeYaw = GAMEUTIL_get_limit_clip_yaw_abs(0, s->hopeYaw, lo, hi, GAMEUTIL_increase_yaw(0, y, s->hopeMin));
    }
    if (mode == 1) {
        reset_double_spring_interp_cntrl(&s->offsetYaw, 0.0f);
        v.v.x = y;
        reset_double_spring_interp_cntrl3D(&s->base, &v);
        return;
    }
    v.v.y = s->aimPitch;
    if (s->freeMax == 0.0f && s->freeMin == 0.0f) {
        doit_double_spring_interp_cntrl(&s->offsetYaw, 0.0f, gcGlobalVar.dt, 0);
        {
            register float t REGPIN("$f1") = s->hopeYaw;
            v.v.x = t;
        }
        doit_double_spring_interp_cntrl3D(&s->base, &v, 0, gcGlobalVar.dt);
    } else {
        in = 1;
        d = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(s->base.value.f[0], s->hopeYaw);
        if (0.0f <= d) {
            if (d < s->freeMax)
                in = 0;
        } else if (s->freeMin < d)
            in = 0;
        {
            float x = in == 1 ? s->offsetYaw.value : d;
            doit_double_spring_interp_cntrl(&s->offsetYaw, x, gcGlobalVar.dt, 0);
        }
        if (in == 1)
            v.v.x = GAMEUTIL_increase_yaw(0, s->hopeYaw, -s->offsetYaw.value);
        else
            v.v.x = s->base.value.f[0];
        doit_double_spring_interp_cntrl3D(&s->base, &v, 0, gcGlobalVar.dt);
    }
    if (s->limitBase == 1) {
        lo = GAMEUTIL_increase_yaw(0, y, s->limitCenter);
        hi = GAMEUTIL_increase_yaw(0, y, s->baseMax);
        s->base.value.f[0] = GAMEUTIL_get_limit_clip_yaw_abs(0, s->base.value.f[0], lo, hi,
                                                             GAMEUTIL_increase_yaw(0, y, s->baseMin));
    }
}

/* Hope yaw offset spring (hopeOffset): driven toward the turn offset for the base
   yaw rotation direction. is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl
   is called here without its float arguments. */
static PS2_VOID(float) updateHopeYawOffset(NicoSightOn *s, int reset, float speed PS2_IMPLICIT(, float y))
{
    int dir;
    float v;
    NicoYawPitchCntrl *ctl;

    if (reset == 1) {
        PS2_IMPLICIT(return) reset_double_spring_interp_cntrl(&s->hopeOffset, 0.0f);
        PS2_IMPLICIT(;) return PS2_IMPLICIT(0.0f);
    }
    ctl = &s->yawPitch;
    v = 0.0f;
    dir = 0;
    if (s->mode == 1) {
        if (((int (*)(void * PS2_IMPLICIT(, float, float)))is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl)(ctl PS2_IMPLICIT(, speed, y)) == 1) {
            if (v < speed) {
                dir = 1;
            } else {
                dir = -1;
            }
        }
    } else {
        float radi = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(get_base_yaw_nico_yaw_pitch_cntrl(ctl),
                                                              s->bossDir.f[0]);
        if (0.34906587f <= radi) {
            dir = 1;
        } else if (radi <= -0.34906587f) {
            dir = -1;
        }
    }
    if (dir == 1) {
        v = s->hopeOffsetPlus;
    } else if (dir == -1) {
        v = s->hopeOffsetMinus;
    } else {
        float lo = s->hopeOffsetMax;
        float lim = s->hopeOffset.value;
        float hi;
        if (lo < lim) {
            v = lo;
        } else if (lim < (hi = s->hopeOffsetMin)) {
            v = hi;
        } else {
            v = lim;
        }
    }
    PS2_IMPLICIT(return) doit_double_spring_interp_cntrl(&s->hopeOffset, v, gcGlobalVar.dt, 0);
}

/* updateSnipeRay is called with the float before the flag: with its own
   prototype the argument setup order differs from the Original. */
void doit_nico_sight_on(NicoSightOn *s, float f0, float f1, float f2)
{
    int on = is_doing_nico_sight_on(s);

    if (on != 1)
        return;
    updateSightYawPitch(s, f1, f2);
    PORT_updateSnipeRay_1(s, f0, 0);
    updateHopeAngles(s, f1, f2, 0);
    s->stopBase = 0;
    if (s->bodyMode == 2) {
        NicoYawPitchCntrl *q = &s->yawPitch;
        int ok = 0;

        if (s->mode == on) {
            if (!GAMEUTIL_is_nearly_equal_zero(get_base_yaw_move_nico_yaw_pitch_cntrl(q), 0.0003f))
                ok = 1;
        } else {
            if (GAMEUTIL_get_difference_yaw_and_yaw(get_base_yaw_nico_yaw_pitch_cntrl(q), s->bossDir.f[0]) >=
                0.17453293f)
                ok = 1;
        }
        if (ok == 1) {
            float r = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(s->base.value.f[0], s->base.mid.f[0]);

            if (!GAMEUTIL_is_nearly_equal_zero(r, 0.0003f)) {
                if (r > 0.0f)
                    requestTurnRight(s);
                else
                    requestTurnLeft(s);
            }
        }
        setOwnerYaw(s, s->base.value.f[0]);
    } else if (s->bodyMode == on) {
        on = s->limitBase;

        if (on == s->bodyMode) {
            float dir[4];
            float yp[2];
            float zero = 0.0f;

            yp[0] = zero;
            yp[1] = zero;
            GAMEUTIL_get_local_directionZ(dir, s->owner);
            GAMEUTIL_get_yaw_pitch_by_direction(&yp[0], &yp[1], dir);
            if (GAMEUTIL_get_difference_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yp[0], s->limitCenter),
                                                    s->aimYaw) >= 2.268927812576294f)
                s->stopBase = on;
        }
    }
}

/* Sight-on base yaw driver: forces mode 1 when stopBase is set, otherwise runs
 * updateBaseYawTarget, then (while turnOwner is set) picks the turn state through
 * requestTurnRight/requestTurnLeft/requestTurnNone, either from
 * is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl (mode 1) or from the
 * yaw gap to bossDir (15 degree threshold when the motion is still, 10 degrees
 * plus SCRPlayableCharaTurnDirectInput scaled by GAMEUTIL_get_dist_ratio
 * otherwise), records turning, then resets the base yaw from the actor's local Z
 * direction. Mode 2 sets the temporary stop flag before
 * doit_nico_yaw_pitch_cntrl. In the yaw/pitch join block the actor load comes
 * first (the Original copies it into the three branch delay slots) and the dir
 * address is pinned to $4 ahead of the zero stores, held there by an empty asm. */
static void updateSightYawPitch(NicoSightOn *w, float a, float b)
{
    float dir[4];
    float yaw;
    float pitch;
    NicoYawPitchCntrl *c = &w->yawPitch;
    int prev;
    int s;
    float d;
    float r;
    int still;
    int h;
    char *m;

    if (w->stopBase == 1) {
        w->mode = 1;
        goto stop;
    }
    prev = w->mode;
    updateBaseYawTarget(w, a, b);
    if (w->turnOwner == 0) {
        if (w->mode == 2)
            updateBaseSpring(w, prev, 1);
    } else {
        s = w->mode;
        if (s == 1) {
            if (is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(c, a, b) == s) {
                if (a > 0.0f)
                    requestTurnRight(w);
                else if (a < 0.0f)
                    requestTurnLeft(w);
                else
                    requestTurnNone(w);
            } else {
                requestTurnNone(w);
            }
        } else {
            d = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(get_base_yaw_nico_yaw_pitch_cntrl(c), w->bossDir.f[0]);
            h = (int)GAMEUTIL_get_riding_horse_object(w->owner);
            if (h == 0)
                h = (int)w->owner;
            m = GAMEUTIL_get_motion_kind(h);
            if (m != 0 && ((MotionDef *)m)->turnSpeed != 0)
                still = 0;
            else
                still = 1;
            if (prev != 2)
                w->turning = 0;
            if (still == 1) {
                float t = 0.26179937f;
                if (d < 0.0f ? -d > t : d > t) {
                    if (d > 0.0f)
                        requestTurnRight(w);
                    else
                        requestTurnLeft(w);
                    w->turning = 1;
                } else {
                    requestTurnNone(w);
                    w->turning = 0;
                }
            } else {
                r = GAMEUTIL_get_dist_ratio(d < 0.0f ? -d : d, 0.17453293f, 0.6981317f);
                if (d < 0.0f ? d < -0.17453293f : d > 0.17453293f) {
                    if (d > 0.0f) {
                        requestTurnRight(w);
                        SCRPlayableCharaTurnDirectInput((int)w->owner, r);
                    } else {
                        requestTurnLeft(w);
                        SCRPlayableCharaTurnDirectInput((int)w->owner, -r);
                    }
                    w->turning = 1;
                } else {
                    requestTurnNone(w);
                    SCRPlayableCharaTurnDirectInput((int)w->owner, r);
                    w->turning = 0;
                }
            }
            updateBaseSpring(w, prev, 0);
        }
        {
            int o = (int)w->owner;
            register float *dp REGPIN("$4") = dir;
            ASM_BARRIER_VOLATILE("" : : "r"(dp));
            yaw = 0.0f;
            pitch = 0.0f;
            GAMEUTIL_get_local_directionZ(dp, (void *)o);
        }
        GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
        set_base_yaw_nico_yaw_pitch_cntrl(c, yaw);
    }
    if (w->mode == 2) {
stop:
        set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(c, 1);
    } else {
        set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(c, 0);
    }
    doit_nico_yaw_pitch_cntrl(c, a, b);
}

/* Base yaw target: the camera's boss interest direction when the stick is
   idle (mode 2), otherwise zero (mode 1). */
static void updateBaseYawTarget(NicoSightOn *s, float f0, float f1)
{
    struct {
        s128 boss;
        s128 look;
        s128 dir;
    } v;
    NicoYawPitchCntrl *s4 = &s->yawPitch;
    void *cam;
    int a;
    int b;
    int c;
    int d;

    cam = get_game_camera(get_main_cameraman());
    a = is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(s4);
    if (a == 1) {
        b = is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(s4);
        if (b == a && f0 == 0.0f && f1 == 0.0f) {
            c = get_boss_interest_position_game_camera(&v.boss, cam);
            if (c == b) {
                get_look_at_position_game_camera(&v.look, cam);
                vu0_sub3(&v.dir, &v.boss, &v.look);
                d = GAMEUTIL_check_and_get_normalize_vector(&v.dir, 0, &v.dir);
                if (d == c && GAMEUTIL_get_yaw_pitch_by_direction(s->bossDir.f, &s->bossDir.f[1], &v.dir) == d) {
                    s->bossDir.f[0] = GAMEUTIL_increase_yaw(0, s->bossDir.f[0], -s4->offsetYawCenter);
                    s->mode = 2;
                    return;
                }
            }
        }
    }
    {
        s128 z = ZeroVector;

        s->mode = 1;
        s->bossDir.q = z;
    }
}

float get_object_local_merge_yaw_nico_sight_on(NicoSightOn *s)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, s->owner);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return GAMEUTIL_increase_yaw(0, GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, s->base.value.f[0]),
                                 s->offsetYaw.value);
}

void get_radiate_direction_nico_sight_on(void *out, NicoSightOn *s)
{
    float yaw = GAMEUTIL_increase_yaw(0, s->base.value.f[0], s->offsetYaw.value);
    float pitch =
        GAMEUTIL_increase_pitch(0, 0, s->base.value.f[1], 0.0f, 1.483529806137085f, -1.483529806137085f);

    GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, pitch);
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

int is_enable_reach_src_yaw_nico_sight_on(float *out, NicoSightOn *s, float yaw)
{
    float dir[4];
    float y;
    float p;
    float center;
    float left;
    float right;
    float yv;

    if (out != 0)
        *out = 0;
    if (s->limitBase == 1) {
        y = 0.0f;
        p = 0.0f;
        GAMEUTIL_get_local_directionZ(dir, s->owner);
        GAMEUTIL_get_yaw_pitch_by_direction(&y, &p, dir);
        yv = y;
        center = GAMEUTIL_increase_yaw(0, yv, s->limitCenter);
        if (s->limitHopeMax == 1)
            left = GAMEUTIL_increase_yaw(0, yv, s->hopeMax);
        else
            left = GAMEUTIL_increase_yaw(0, yv, s->baseMax);
        if (s->limitHopeMin == 1)
            right = GAMEUTIL_increase_yaw(0, yv, s->hopeMin);
        else
            right = GAMEUTIL_increase_yaw(0, yv, s->baseMin);
        if (GAMEUTIL_is_between_yaw_and_yaw_extend_abs(yaw, center, left, right))
            return 1;
        if (out != 0) {
            float d1 = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(left, yaw);
            float d2 = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(right, yaw);

            if (ABS(d1) < ABS(d2))
                *out = d1;
            else
                *out = d2;
        }
        return 0;
    }
    return 1;
}

void set_parameter_nico_sight_on(NicoSightOn *s, int turnOwner, int bodyMode, int flipRideYaw, int limitBase,
                                 int limitHopeMax, int limitHopeMin, float eyeHeight, float hopeOffsetMax,
                                 float hopeOffsetMin, float hopeOffsetPlus, float hopeOffsetMinus, float freeMax,
                                 float freeMin, float limitCenter, float y0, float y1, float y2, float y3, float bd1,
                                 float bd3, float oy0, float oy1, float oy2, float oy3, float oy4, float oy5,
                                 float oy6, float oy7, float oy8, int byMode, float by0, float by1, float by2,
                                 float by3, float by4, float by5, float op1, float op2, float op3, float op4,
                                 float op5, float op6, float op7, float op8, int bpMode, float bp0, float bp1,
                                 float bp2, float bp3, float bp4, float bp5)
{
    NicoYawPitchCntrl *c;

    s->turnOwner = turnOwner;
    s->bodyMode = bodyMode;
    s->flipRideYaw = flipRideYaw;
    s->limitBase = limitBase;
    s->limitHopeMax = limitHopeMax;
    s->limitHopeMin = limitHopeMin;
    s->hopeOffsetMax = hopeOffsetMax * 0.017453292519943295f;
    s->hopeOffsetMinus = hopeOffsetMinus * 0.017453292519943295f;
    s->freeMax = freeMax * 0.017453292519943295f;
    s->freeMin = freeMin * 0.017453292519943295f;
    s->limitCenter = limitCenter * 0.017453292519943295f;
    s->hopeOffsetMin = hopeOffsetMin * 0.017453292519943295f;
    s->hopeOffsetPlus = hopeOffsetPlus * 0.017453292519943295f;
    s->eyeHeight = eyeHeight;
    s->hopeMax = GAMEUTIL_increase_yaw(0, s->limitCenter, y0 * 0.017453292519943295f);
    s->hopeMin = GAMEUTIL_increase_yaw(0, s->limitCenter, y1 * 0.017453292519943295f);
    s->baseMax = GAMEUTIL_increase_yaw(0, s->limitCenter, y2 * 0.017453292519943295f);
    s->baseMin = GAMEUTIL_increase_yaw(0, s->limitCenter, y3 * 0.017453292519943295f);
    c = &s->yawPitch;
    set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(c, 0.0f, bd1, 0.0f, bd3);
    set_offset_yaw_parameter_nico_yaw_pitch_cntrl(c, oy0, oy1, oy2, oy3, oy4, oy5, oy6, oy7, oy8);
    if (s->turnOwner == 0)
        set_base_yaw_parameter_nico_yaw_pitch_cntrl(c, byMode, by0, by1, by2, by3, by4, by5);
    else
        set_base_yaw_parameter_nico_yaw_pitch_cntrl(c, byMode, 0.0f, 0.0f, 0.0f, 0.0f, by4, by5);
    set_offset_pitch_parameter_nico_yaw_pitch_cntrl(c, 0.0f, op1, op2, op3, op4, op5, op6, op7, op8);
    set_base_pitch_parameter_nico_yaw_pitch_cntrl(c, bpMode, bp0, bp1, bp2, bp3, bp4, bp5);
    set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(c, 80.0f, -80.0f);
}

void set_option_parameter_nico_sight_on(NicoSightOn *s, int yaw, int pitch, float ratio)
{
    NicoYawPitchCntrl *control;

    control = &s->yawPitch;
    set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(control, yaw);
    set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(control, pitch);
    set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(control, ratio);
    set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(control, ratio);
}

void begin_nico_sight_on(NicoSightOn *s, void *target, int arg, float f)
{
    Vec4a v2;
    Vec4a v;
    NicoYawPitchCntrl *yp = &s->yawPitch;

    memset(&v, 0, sizeof(v));
    v.x = getObjectYaw(target);
    s->mode = 1;
    s->owner = target;
    s->collision = arg;
    v2 = v;
    begin_nico_yaw_pitch_cntrl(yp, getObjectYaw(target), 0.0f);
    s->stopBase = 0;
    s->bossDir.q = ZeroVector;
    reset_double_spring_interp_cntrl3D(&s->bossSpring, &v2);
    s->turning = 0;
    s->hasRidePos = 0;
    s->ridePos.q = ZeroPoint;
    updateSnipeRay(s, 1, f);
    updateHopeAngles(s, 0.0f, 0.0f, 1);
}

void end_nico_sight_on(NicoSightOn *s)
{
    s->mode = 0;
    s->owner = 0;
    s->collision = 0;
    end_nico_yaw_pitch_cntrl(&s->yawPitch);
}

int is_doing_nico_sight_on(NicoSightOn *s)
{
    return s->mode != 0;
}

float get_ofst_yaw_nico_sight_on(NicoSightOn *s)
{
    return s->offsetYaw.value;
}

float get_ofst_pitch_nico_sight_on(void)
{
    return 0.0f;
}

float get_base_yaw_nico_sight_on(NicoSightOn *s)
{
    return s->base.value.f[0];
}

float get_object_local_base_yaw_nico_sight_on(NicoSightOn *s)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, s->owner);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, s->base.value.f[0]);
}

float get_base_pitch_nico_sight_on(NicoSightOn *s)
{
    return s->base.value.f[1];
}

float get_merge_yaw_nico_sight_on(NicoSightOn *s)
{
    return GAMEUTIL_increase_yaw(0, s->base.value.f[0], s->offsetYaw.value);
}

float get_merge_pitch_nico_sight_on(NicoSightOn *s)
{
    return GAMEUTIL_increase_pitch(0, 0, s->base.value.f[1], 0.0f, 1.48352985f, -1.48352985f);
}

float get_hope_yaw_nico_sight_on(NicoSightOn *s)
{
    return s->hopeYaw;
}

float get_hope_pitch_nico_sight_on(NicoSightOn *s)
{
    return s->aimPitch;
}

void get_snipe_position_nico_sight_on(char *dst, NicoSightOn *s)
{
    *(s128 *)(dst + 0x0) = s->start.q;
}

int get_predict_hit_position_nico_sight_on(Vec4 *out, NicoSightOn *s)
{
    out->q = s->end.q;
    return s->hit;
}

void get_hope_camera_direction_nico_sight_on(void *out, NicoSightOn *s)
{
    float yaw;
    NicoYawPitchCntrl *c;

    c = &s->yawPitch;
    yaw = get_base_yaw_nico_yaw_pitch_cntrl(c);
    GAMEUTIL_get_direction_by_yaw_pitch(out, yaw, get_base_pitch_nico_yaw_pitch_cntrl(c));
}

static float getObjectYaw(void *obj)
{
    float dir[4];
    float yaw;
    float pitch;

    yaw = 0.0f;
    pitch = 0.0f;
    GAMEUTIL_get_local_directionZ(dir, obj);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, dir);
    return yaw;
}

/* Turns the horse being ridden (or the actor) to the given yaw. */
static void setOwnerYaw(NicoSightOn *s, float ang)
{
    void *h = GAMEUTIL_get_riding_horse_object(s->owner);

    GAMEUTIL_act_axis_rot_root_quaternion_abs(h != 0 ? h : s->owner, ang, YUnitVector);
}

static void requestTurnLeft(NicoSightOn *s)
{
    requestTurnMotion(s, ScriptCtrlDef_SCRPlayerSightOnTurnLeft, ScriptCtrlDef_SCRHorseSightOnTurnLeft);
}

static void requestTurnRight(NicoSightOn *s)
{
    requestTurnMotion(s, ScriptCtrlDef_SCRPlayerSightOnTurnRight, ScriptCtrlDef_SCRHorseSightOnTurnRight);
}

/* Sets the camera spring target from the base yaw and pitch (resetting the
 * spring unless mode is 2, else storing the target directly), steps it, then
 * moves the base yaw (when flag is 1) and pitch toward it. The pinned `two` in
 * a2 is reused for the compare and the call argument; the target copy goes
 * through two 64-bit halves pinned to v1 and v0, as in the Original. */
static void updateBaseSpring(NicoSightOn *s, int mode, int flag)
{
    Vec4f v, src;
    register int two REGPIN("$6");
    src.f[0] = get_base_yaw_nico_yaw_pitch_cntrl(&s->yawPitch);
    src.f[1] = get_base_pitch_nico_yaw_pitch_cntrl(&s->yawPitch);
    src.f[2] = 0;
    src.f[3] = 0;
    two = 2;
    {
        register EE_LONG a REGPIN("$3") = src.l[0];
        register EE_LONG b REGPIN("$2") = src.l[1];
        v.l[0] = a;
        v.l[1] = b;
    }
    if (mode != two) {
        ((void (*)(void *, void *, int))reset_double_spring_interp_cntrl3D)(&s->bossSpring, &v, two);
    } else {
        s->bossSpring.value.q = *(s128 *)&v;
    }
    doit_double_spring_interp_cntrl3D(&s->bossSpring, s->bossDir.f, 0, gcGlobalVar.dt);
    if (flag == 1) {
        update_base_yaw_nico_yaw_pitch_cntrl(&s->yawPitch,
                                             GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(
                                                 get_base_yaw_nico_yaw_pitch_cntrl(&s->yawPitch),
                                                 s->bossSpring.value.f[0]));
    }
    update_base_pitch_nico_yaw_pitch_cntrl(&s->yawPitch,
                                           GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(
                                               get_base_pitch_nico_yaw_pitch_cntrl(&s->yawPitch),
                                               s->bossSpring.value.f[1]));
}

static void requestTurnNone(NicoSightOn *s)
{
    requestTurnMotion(s, 0, ScriptCtrlDef_SCRHorseSightOnTurnNone);
}

/* Requests the turn motion: on the horse when riding, else on the player. */
static void requestTurnMotion(NicoSightOn *s, int playerKey, int horseKey)
{
    void *horse;

    if (GAMEUTIL_is_player_obj(s->owner) == 1) {
        horse = GAMEUTIL_get_riding_horse_object(s->owner);
        if (horse) {
            setHorseForceScriptKey(horse, horseKey);
        } else {
            SCRRequestMotionDirect(s->owner, playerKey);
        }
    }
}

/* Raises the time attack completion alert once every item of the current
   difficulty has been collected. */
static void checkTimeAttackComplete(void)
{
    TimeAttackItemList *list = &SH_TimeAttackItemListDEFAULT;
    int count = list->count;
    TimeAttackItem *e = list->items;
    int i;
    int hard = getGameHardMode();
    int normalOk;
    int hardOk;
    int done[2];

    dispCompleteAlertNormal = dispCompleteAlertHard = 0;
    normalOk = hard == 0;
    hardOk = hard != 0;
    mcGetCompleteTimeAttack(&done[0], &done[1]);
    for (i = 0; i < count; i++) {
        if (hard == 0) {
            if (normalOk && e[i].normalFlag && !_omakeGetFlagChk(e[i].normalFlag)) {
                normalOk = 0;
            }
        } else {
            if (hardOk && e[i].hardFlag && !_omakeGetFlagChk(e[i].hardFlag)) {
                hardOk = 0;
            }
        }
    }
    if (done[0] == 0) {
        if (normalOk || hardOk) {
            dispCompleteAlertNormal = done[0] = 1;
        }
    } else if (done[1] == 0) {
        if (normalOk || hardOk) {
            dispCompleteAlertHard = done[1] = 1;
        }
    }
    mcSetCompleteTimeAttack(done[0], done[1]);
}

void nico_setOmakeItemFlag(void *obj)
{
    ObjLayout *c = GetLayoutClass(obj);
    ObjLayout *g;
    unsigned int *s;
    int *it;
    int f;

    gameflowSetPauseEnable(0);
    g = GetLayoutClass(SCRGetGetGeometryPointerLegalParentObj(c->parentPoint));
    s = (unsigned int *)dldResolve((unsigned int *)((char *)g->releaseArg + 0x10));
    gStatGobjDispGflagSet(s);
    it = (int *)dldResolveReload(s);
    if (getGameHardMode())
        f = it[2];
    else
        f = it[0];
    if (f != 0) {
        _omakeGetFlagSet(f);
        checkTimeAttackComplete();
    }
}
