/* nico_yaw_pitch_cntrl: the yaw/pitch controller of the Nico camera target, with its
 * static helpers (yaw limit, yaw/pitch base move), in Original order. */

#include "port.h"
#include "gc_global.h"
#include "gamecore/nico_yaw_pitch_cntrl.h"

#define DEG2RAD(d) ((d) * 3.14159265358979323846 / 180.0f)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define PITCH_MAX 1.483529806137085f

extern void *memset(void *, int, unsigned int);
extern float powf(float, float);

extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_yaw_limit_clip(int, int, float, float, float, float);
extern float GAMEUTIL_increase_yaw_limit_clip_extend(float, float, float, int, int, int, float, int);
#ifdef TARGET_PC
#define GAMEUTIL_increase_yaw_limit_clip_extend(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((float (*)(int, int, int, int, float, float, float, float))GAMEUTIL_increase_yaw_limit_clip_extend)(a3, a4, a5, a7, a0, a1, a2, a6)
#endif
extern float GAMEUTIL_increase_pitch(int, int, float, float, float, float);
extern float GAMEUTIL_increase_pitch_limit_clip(int, int, float, float, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float, float);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_new_velocity(float, float, float, float, float);
extern float GAMEUTIL_get_new_velocity_by_brake_abs(float, float, float, float);
extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern float GAMEUTIL_get_cur_velocity_move_angle(void *);
extern int GAMEUTIL_is_between_yaw_and_yaw(float, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, int, float *);
extern void GAMEUTIL_constructor_move_angle(void *);
extern void GAMEUTIL_begin_move_angle(void *);
extern void GAMEUTIL_set_parameter_move_angle(float *, float, float, float, float, float, float);

extern float GAMEUTIL_update_and_get_move_angle(void *, float, float);

static float getOffsetByInput(int *direction, void *move, float near, float far, float value, float current,
    float center, float max, float min);
static float getMaxBaseYaw(NicoYawPitchCntrl *c, float limit);
static float getMinBaseYaw(float yaw, NicoYawPitchCntrl *c);
static float getMaxBasePitch(NicoYawPitchCntrl *c, float x);
static float getMinBasePitch(float x, NicoYawPitchCntrl *c);
static float updateBaseMoveSpeed(void *out, int on, int lock, int left, int right, float range, float d, float cur,
    float accel, float maxv, float brake, int unused, float scale, float angle, float in, float lim);
static float getBaseMoveTarget(int on, int lock, int left, int right, float range, float d, float scale);
static float addBasePitch(float a, float b, float x, NicoYawPitchCntrl *c);
static float addBaseYaw(float yaw, float add, float base, NicoYawPitchCntrl *c);

static void clearInputHistory(NicoYawPitchCntrl *c);
#ifndef TARGET_PC
extern void func_0000DAF0_noarg() __asm__("clearInputHistory");
#endif
static void normalizeStickInput(float *a, float *b, float x, float y);
static void addInputHistory(NicoYawPitchCntrl *c, float a, float b);
static void getInputHistoryAverage(float *outA, float *outB, NicoYawPitchCntrl *c);
static void setOffsetPitchByInput(NicoYawPitchCntrl *c, float value);

void constructor_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    reset_nico_yaw_pitch_cntrl(c);
    c->yawNear = 0.0f;
    c->yawFar = 1.0f;
    c->pitchNear = 0.0f;
    c->pitchFar = 1.0f;
    c->offsetYawCenter = 0.0f;
    c->offsetYawMax = DEG2RAD(80.0f);
    c->offsetYawMin = -DEG2RAD(80.0f);
    GAMEUTIL_constructor_move_angle(c->yawMove);
    c->offsetPitchCenter = 0.0f;
    c->offsetPitchMax = DEG2RAD(80.0f);
    c->offsetPitchMin = -DEG2RAD(80.0f);
    GAMEUTIL_constructor_move_angle(c->pitchMove);
    c->baseYawEnable = 0;
    c->baseYawSpeed[0] = DEG2RAD(5.0f);
    c->baseYawSpeed[1] = DEG2RAD(10.0f);
    c->baseYawSpeed[2] = DEG2RAD(50.0f);
    c->baseYawSpeed[3] = DEG2RAD(40.0f);
    c->baseYawSlowRange = DEG2RAD(20.0f);
    c->baseYawSlowPower = 0.79999995231628418f;
    c->basePitchEnable = 0;
    c->basePitchSpeed[0] = DEG2RAD(5.0f);
    c->basePitchSpeed[1] = DEG2RAD(10.0f);
    c->basePitchSpeed[2] = DEG2RAD(30.0f);
    c->basePitchSpeed[3] = DEG2RAD(40.0f);
    c->basePitchSlowRange = DEG2RAD(20.0f);
    c->basePitchSlowPower = 0.79999995231628418f;
    c->useMinYaw = 0;
    c->useMaxYaw = 0;
    c->limitYaw = 0;
    c->centerYaw = 0.0f;
    c->maxYaw = 0.0f;
    c->minYaw = 0.0f;
    c->centerPitch = 0.0f;
    c->maxPitch = DEG2RAD(85.0f);
    c->minPitch = -DEG2RAD(85.0f);
    c->maxYawRange = DEG2RAD(89.0f);
    c->minYawRange = -DEG2RAD(89.0f);
    c->flipPitch = 0;
    c->flipYaw = 0;
    c->pitchScale = 1.0f;
    c->yawScale = 1.0f;
}

static void setOffsetYawByInput(NicoYawPitchCntrl *p, float dt)
{
    float yaw = p->baseYaw;
    float max = p->offsetYawMax;
    float min = p->offsetYawMin;
    int limited;
    float r;

    if (p->useMaxYaw == 1 || p->useMinYaw == 1)
        limited = 1;
    else
        limited = 0;
    if (limited == 1) {
        int positive;

        if (GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(p->centerYaw, yaw) >= 0.0f)
            positive = 1;
        else
            positive = 0;
        if (positive == 1) {
            if (p->useMaxYaw == 1
                && !GAMEUTIL_is_between_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yaw, p->offsetYawMax), p->centerYaw,
                                                    p->maxYaw)) {
                max = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, p->maxYaw);
                if (max < 0.0f)
                    max = 0.0f;
            }
        } else {
            if (p->useMinYaw == 1
                && !GAMEUTIL_is_between_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yaw, p->offsetYawMin), p->centerYaw,
                                                    p->minYaw)) {
                min = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, p->minYaw);
                if (0.0f < min)
                    min = 0.0f;
            }
        }
    }
    r = getOffsetByInput(&p->yawDir, p->yawMove, p->yawNear, p->yawFar, dt, p->offsetYaw, p->offsetYawCenter, max, min);
    p->yawAtMin = 0;
    p->offsetYaw = r;
    p->yawAtMax = 0;
    if (max - 0.017453293f <= r)
        p->yawAtMax = 1;
    else if (r <= min + 0.017453293f)
        p->yawAtMin = 1;
}

static inline int isCcw(float d)
{
    if (0.0f <= d)
        return 1;
    return 0;
}

static void updateBaseYawMove(NicoYawPitchCntrl *c, float f, float *v)
{
    float m = 0.0f, am;
    float r = 1.0f;
    float yaw = c->baseYaw;
    int lim;

    if (c->useMaxYaw == 1 || c->useMinYaw == 1)
        lim = 1;
    else
        lim = 0;
    if (lim == 1) {
        if (isCcw(GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(c->centerYaw, yaw)) == 1) {
            if (c->useMaxYaw == 1) {
                m = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, getMaxBaseYaw(c, yaw));
                if (m < 0.0f)
                    m = 0.0f;
            }
        } else if (c->useMinYaw == 1) {
            m = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, getMinBaseYaw(yaw, c));
            if (0.0f < m)
                m = 0.0f;
        }
        if (m != 0.0f) {
            am = m;
            if (m < 0.0f)
                am = -m;
            r = powf(GAMEUTIL_get_dist_ratio(am, 0.0f, c->baseYawSlowRange), c->baseYawSlowPower);
        }
    }
    c->baseYawMove = updateBaseMoveSpeed(&c->baseYawVel, c->baseYawEnable, c->stopBase, c->yawAtMax, c->yawAtMin,
                                         c->yawFar,
        f, c->baseYawVel, v[0], v[1], v[2], c->yawDir, v[3], GAMEUTIL_get_cur_velocity_move_angle(c->yawMove), m, r);
    c->baseYawMove = update_base_yaw_nico_yaw_pitch_cntrl(c, c->baseYawMove);
}

static void updateBasePitchMove(NicoYawPitchCntrl *c, float *v, float f)
{
    float pitch = c->basePitch;
    float up = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(pitch, getMaxBasePitch(c, pitch));
    float dn = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(pitch, getMinBasePitch(pitch, c));
    float m = 0.0f, am, r;

    if (up < 0.0f)
        up = 0.0f;
    if (dn > 0.0f)
        dn = 0.0f;
    m = up;
    if (!(m <= -dn))
        m = dn;
    am = m;
    if (m < 0.0f)
        am = -m;
    r = powf(GAMEUTIL_get_dist_ratio(am, 0.0f, c->basePitchSlowRange), c->basePitchSlowPower);
    c->basePitchMove = updateBaseMoveSpeed(&c->basePitchVel, c->basePitchEnable, c->stopBase, c->pitchAtMax,
                                           c->pitchAtMin,
        c->pitchFar, f, c->basePitchVel, v[4], v[5], v[6], c->pitchDir, v[7],
        GAMEUTIL_get_cur_velocity_move_angle(c->pitchMove), m, r);
    c->basePitchMove = update_base_pitch_nico_yaw_pitch_cntrl(c, c->basePitchMove);
}

static inline void normInput(float *a, float *b, float x, float y)
{
    float v[4] __attribute__((aligned(16)));
    float m;

    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = 0.0f;
    if (GAMEUTIL_check_and_get_normalize_vector(v, 0, v) == 1) {
        m = ABS(v[0]);
        if (m < ABS(v[1]))
            m = ABS(v[1]);
        m = 1.0f / m;
        *a = m * x;
        *b = m * y;
        if (ABS(*a) > 1.0f) {
            if (*a >= 0.0f)
                *a = 1.0f;
            else
                *a = -1.0f;
        }
        if (ABS(*b) > 1.0f) {
            if (*b >= 0.0f)
                *b = 1.0f;
            else
                *b = -1.0f;
        }
    } else {
        *a = x;
        *b = y;
    }
}

int is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float x, float y)
{
    float a, b;
    float r;
    int en, s30, s34, s38;
    float lim, aa;
    normInput(&a, &b, x, y);
    en = c->baseYawEnable;
    s30 = c->stopBase;
    s34 = c->yawAtMax;
    s38 = c->yawAtMin;
    lim = c->yawFar;
    aa = a;
    if (en == 1 && s30 == 0 && (s34 == 1 || s38 == 1))
        r = GAMEUTIL_get_dist_ratio(ABS(aa), lim, 1.0f);
    else
        r = 0.0f;
    return 0.0f < r;
}

void reset_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    clearInputHistory(c);
    c->active = 0;
    c->stopBase = 0;
    c->yawAtMin = 0;
    c->yawAtMax = 0;
    c->yawDir = 0;
    c->offsetYaw = 0.0f;
    c->pitchAtMin = 0;
    c->pitchAtMax = 0;
    c->pitchDir = 0;
    c->offsetPitch = 0.0f;
    c->baseYawVel = 0.0f;
    c->baseYawMove = 0.0f;
    c->baseYaw = 0.0f;
    c->basePitchVel = 0.0f;
    c->basePitchMove = 0.0f;
    c->basePitch = 0.0f;
}

void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float f1, float f2, float f3,
    float f4)
{
    p->yawNear = f1;
    p->yawFar = f2;
    p->pitchNear = f3;
    p->pitchFar = f4;
}

/* i is the stack-passed parameter; declaring it const lets its load from the incoming
 * argument area be scheduled behind the offset store (into the first call's delay slot),
 * which also moves the copy of d after the other parameter copies, as in the Original. */
void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float a, float b, float c, float d, float e,
    float f, float g, float h, const float i)
{
    float k = 0.017453293f;
    float t = a * k;
    p->offsetYawCenter = t;
    p->offsetYawMax = GAMEUTIL_increase_yaw(0, t, b * k);
    p->offsetYawMin = GAMEUTIL_increase_yaw(0, p->offsetYawCenter, c * k);
    GAMEUTIL_set_parameter_move_angle((float *)(p->yawMove), d, e, f, g, h, i);
}

void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float a, float b, float c, float d,
    float e, float f, float g, float h, float i)
{
    float k = 0.017453293f;
    p->offsetPitchCenter = a * k;
    {
        float m = GAMEUTIL_increase_pitch(0, 0, p->offsetPitchCenter, b * k, PITCH_MAX, -PITCH_MAX);

        /* Held so the store to max is scheduled after the offset reload. */
        ASM_BARRIER("" : "+f"(m));
        p->offsetPitchMax = m;
    }
    p->offsetPitchMin = GAMEUTIL_increase_pitch(0, 0, p->offsetPitchCenter, c * k, PITCH_MAX, -PITCH_MAX);
    GAMEUTIL_set_parameter_move_angle(p->pitchMove, d, e, f, g, h, i);
}

void set_base_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, int mode, float a, float b, float c, float d,
    float e, float f)
{
    float k = 0.0174532925f;
    p->baseYawEnable = mode;
    p->baseYawSpeed[0] = a * k;
    p->baseYawSpeed[1] = b * k;
    p->baseYawSpeed[2] = c * k;
    p->baseYawSpeed[3] = d * k;
    p->baseYawSlowRange = e * k;
    p->baseYawSlowPower = f;
}

void set_base_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, int mode, float a, float b, float c, float d,
    float e, float f)
{
    float k = 0.0174532925f;
    p->basePitchEnable = mode;
    p->basePitchSpeed[0] = a * k;
    p->basePitchSpeed[1] = b * k;
    p->basePitchSpeed[2] = c * k;
    p->basePitchSpeed[3] = d * k;
    p->basePitchSlowRange = e * k;
    p->basePitchSlowPower = f;
}

void set_max_min_yaw_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int a, int b, int d, float base, float max,
    float min)
{
    c->limitYaw = a;
    c->useMaxYaw = b;
    c->useMinYaw = d;
    c->centerYaw = base * 0.017453293f;
    if (89.0f < max)
        max = 89.0f;
    if (min < -89.0f)
        min = -89.0f;
    c->maxYaw = GAMEUTIL_increase_yaw(0, c->centerYaw, max * 0.017453293f);
    c->minYaw = GAMEUTIL_increase_yaw(0, c->centerYaw, min * 0.017453293f);
}

void set_max_min_yaw_parameter_extend_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int a, int b, int d, float base,
    float max, float min,
                                                           float max2, float min2)
{
    c->limitYaw = a;
    c->useMaxYaw = b;
    c->useMinYaw = d;
    c->centerYaw = base * 0.017453293f;
    if (89.0f < max)
        max = 89.0f;
    if (min < -89.0f)
        min = -89.0f;
    c->maxYaw = GAMEUTIL_increase_yaw(0, c->centerYaw, max * 0.017453293f);
    c->minYaw = GAMEUTIL_increase_yaw(0, c->centerYaw, min * 0.017453293f);
    if (89.0f < max2)
        max2 = 89.0f;
    if (min2 < -89.0f)
        min2 = -89.0f;
    c->maxYawRange = max2 * 0.017453293f;
    c->minYawRange = min2 * 0.017453293f;
}

void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float max, float min)
{
    c->centerPitch = 0.0f;
    c->maxPitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, c->centerPitch, max * 0.017453293f, 1.483529806137085f,
        -1.483529806137085f);
    c->minPitch = GAMEUTIL_increase_pitch_limit_clip(0, 0, c->centerPitch, min * 0.017453293f, 1.483529806137085f,
        -1.483529806137085f);
}

void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int flag)
{
    if (c->flipYaw != flag) {
        c->histCount = 0;
        memset(c->hist, 0, sizeof(c->hist));
        c->flipYaw = flag;
    }
}

void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int flag)
{
    if (c->flipPitch != flag) {
        c->histCount = 0;
        memset(c->hist, 0, sizeof(c->hist));
        c->flipPitch = flag;
    }
}

void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0)
{
    c->yawScale = fparg0;
}

void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0)
{
    c->pitchScale = fparg0;
}

void set_base_vel_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p, float f1, float f2)
{
    p->baseYawVel = f1;
    p->basePitchVel = f2;
}

void begin_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0, float fparg1)
{
#ifdef TARGET_PC
    clearInputHistory(c);
#else
    func_0000DAF0_noarg();
#endif
    c->active = 1;
    c->offsetYaw = c->offsetYawCenter;
    c->offsetPitch = c->offsetPitchCenter;
    c->baseYaw = fparg0;
    c->basePitch = fparg1;
    c->stopBase = 0;
    c->yawAtMin = 0;
    c->yawAtMax = 0;
    c->yawDir = 0;
    c->pitchAtMin = 0;
    c->pitchAtMax = 0;
    c->pitchDir = 0;
    c->baseYawVel = 0.0f;
    c->baseYawMove = 0.0f;
    c->basePitchVel = 0.0f;
    c->basePitchMove = 0.0f;
    GAMEUTIL_begin_move_angle(c->yawMove);
    GAMEUTIL_begin_move_angle(c->pitchMove);
}

void doit_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw, float pitch)
{
    float m[8];
    float a, b, y, p;

    if (c->active == 1) {
        pitch = -pitch;
        m[0] = c->yawScale * c->baseYawSpeed[0];
        m[1] = c->yawScale * c->baseYawSpeed[1];
        m[2] = c->yawScale * c->baseYawSpeed[2];
        m[3] = c->yawScale * c->baseYawSpeed[3];
        m[4] = c->pitchScale * c->basePitchSpeed[0];
        m[5] = c->pitchScale * c->basePitchSpeed[1];
        m[6] = c->pitchScale * c->basePitchSpeed[2];
        m[7] = c->pitchScale * c->basePitchSpeed[3];
        if (c->flipYaw == 1)
            yaw = -yaw;
        if (c->flipPitch == 1)
            pitch = -pitch;
        normalizeStickInput(&a, &b, yaw, pitch);
        do {
            addInputHistory(c, a, b);
            getInputHistoryAverage(&y, &p, c);
            setOffsetYawByInput(c, y);
            setOffsetPitchByInput(c, p);
        } while (0);
        updateBaseYawMove(c, a, m);
        updateBasePitchMove(c, m, b);
    }
}

void end_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    clearInputHistory(c);
    c->active = 0;
    c->stopBase = 0;
    c->yawAtMin = 0;
    c->yawAtMax = 0;
    c->yawDir = 0;
    c->offsetYaw = 0.0f;
    c->pitchAtMin = 0;
    c->pitchAtMax = 0;
    c->pitchDir = 0;
    c->offsetPitch = 0.0f;
    c->baseYawVel = 0.0f;
    c->baseYawMove = 0.0f;
    c->baseYaw = 0.0f;
    c->basePitchVel = 0.0f;
    c->basePitchMove = 0.0f;
    c->basePitch = 0.0f;
}

int is_doing_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->active;
}

void set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, int arg1)
{
    c->stopBase = arg1;
}

void update_offset_yaw_pitch_another_factor_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0, float fparg1)
{
    c->offsetYaw = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(c->baseYaw, fparg0);
    c->offsetPitch = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(c->basePitch, fparg1);
}

float update_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0) {
    float temp_f0;
    float temp_f20;

    if (is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(c) == 1) {
        temp_f20 = c->baseYaw;
        temp_f0 = addBaseYaw(temp_f20, fparg0, temp_f20, c);
        c->baseYaw = temp_f0;
        return GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(temp_f20, temp_f0);
    }
    return 0.0f;
}

float update_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0) {
    float temp_f0;
    float temp_f20;

    if (is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(c) == 1) {
        temp_f20 = c->basePitch;
        temp_f0 = addBasePitch(temp_f20, fparg0, temp_f20, c);
        c->basePitch = temp_f0;
        return GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(temp_f20, temp_f0);
    }
    return 0.0f;
}

float get_max_min_clip_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw)
{
    float base = c->centerYaw;
    float max, min, r;

    if (c->limitYaw == 1) {
        if (c->useMaxYaw == 1)
            max = getMaxBaseYaw(c, base);
        else
            max = GAMEUTIL_increase_yaw(0, base, c->maxYawRange);
        if (c->useMinYaw == 1)
            min = getMinBaseYaw(base, c);
        else
            min = GAMEUTIL_increase_yaw(0, c->centerYaw, c->minYawRange);
        r = GAMEUTIL_increase_yaw_limit_clip(0, 0, yaw, 0.0f, max, min);
    } else
        r = GAMEUTIL_increase_yaw(0, yaw, 0.0f);
    return r;
}

static inline float clip_pitch(NicoYawPitchCntrl *c, float pitch)
{
    float max = getMaxBasePitch(c, 0.0f);
    float min = getMinBasePitch(0.0f, c);

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, pitch, 0.0f, max, min);
}

float get_max_min_clip_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float pitch)
{
    return clip_pitch(c, pitch);
}

float get_offset_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->offsetYaw;
}

float get_offset_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->offsetPitch;
}

int is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->baseYawEnable;
}

int is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->basePitchEnable;
}

float get_base_yaw_move_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->baseYawMove;
}

float get_base_pitch_move_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->basePitchMove;
}

void set_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0)
{
    c->baseYaw = fparg0;
}

void set_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float fparg0)
{
    c->basePitch = fparg0;
}

float get_base_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->baseYaw;
}

float get_base_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    return c->basePitch;
}

float get_merge_yaw_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c)
{
    int limit;
    if (c->useMaxYaw == 1 || c->useMinYaw == 1)
        limit = 1;
    else
        limit = 0;
    if (limit == 1)
        return GAMEUTIL_increase_yaw_limit_clip_extend(c->baseYaw, c->offsetYaw, c->maxYaw, 0, c->useMaxYaw,
            c->useMinYaw, c->minYaw, 0);
    return GAMEUTIL_increase_yaw(0, c->baseYaw, c->offsetYaw);
}

float get_merge_pitch_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *p)
{
    return GAMEUTIL_increase_pitch(0, 0, p->basePitch, p->offsetPitch, p->maxPitch, p->minPitch);
}

/* Clears the input history. */
static void clearInputHistory(NicoYawPitchCntrl *c)
{
    c->histCount = 0;
    memset(c->hist, 0, sizeof(c->hist));
}

/* Differs from the inline normInput above, so both stay. */
static void normalizeStickInput(float *a, float *b, float x, float y)
{
    float v[4] __attribute__((aligned(16)));
    float m;

    v[0] = x;
    v[1] = y;
    v[2] = 0.0f;
    v[3] = 0.0f;
    if (GAMEUTIL_check_and_get_normalize_vector(v, 0, v) == 1) {
        m = ABS(v[0]);
        if (m < ABS(v[1]))
            m = ABS(v[1]);
        m = 1.0f / m;
        *a = m * x;
        *b = m * y;
        if (ABS(*a) > 1.0f) {
            if (*a >= 0.0f)
                *a = 1.0f;
            else
                *a = -1.0f;
        }
        if (ABS(*b) > 1.0f) {
            if (*b >= 0.0f)
                *b = 1.0f;
            else
                *b = -1.0f;
        }
    } else {
        *a = x;
        *b = y;
    }
}

static void addInputHistory(NicoYawPitchCntrl *c, float a, float b)
{
    int i;

    if (c->histCount < 5)
        c->histCount++;
    for (i = c->histCount - 1; i > 0; i--) {
        c->hist[i][0] = c->hist[i - 1][0];
        c->hist[i][1] = c->hist[i - 1][1];
    }
    c->hist[0][0] = a;
    c->hist[0][1] = b;
}

/* Average of the input history. */
static void getInputHistoryAverage(float *outA, float *outB, NicoYawPitchCntrl *c)
{
    float a = 0.0f;
    float b = 0.0f;
    int n = c->histCount;
    int i;
    float (*p)[2];

    if (n > 0) {
        p = c->hist;
        for (i = n; i != 0; i--) {
            a += (*p)[0];
            b += (*p)[1];
            p++;
        }
    }
    *outA = a / n;
    *outB = b / c->histCount;
}

static void setOffsetPitchByInput(NicoYawPitchCntrl *c, float value)
{
    float base = c->basePitch;
    float max = c->offsetPitchMax;
    float min = c->offsetPitchMin;
    float result;

    if (c->maxPitch < base + max) {
        max = c->maxPitch - base;
        if (max < 0)
            max = 0;
    }
    if (base + min < c->minPitch) {
        min = c->minPitch - base;
        if (0 < min)
            min = 0;
    }
    result = getOffsetByInput(&c->pitchDir, c->pitchMove, c->pitchNear, c->pitchFar, value, c->offsetPitch,
        c->offsetPitchCenter, max,
                              min);
    c->pitchAtMin = 0;
    c->offsetPitch = result;
    c->pitchAtMax = 0;
    if (max - 0.0174532925f <= result)
        c->pitchAtMax = 1;
    else if (result <= min + 0.0174532925f)
        c->pitchAtMin = 1;
}

static float getOffsetByInput(int *direction, void *move, float near, float far, float value, float current,
                              float center,
                              float max, float min)
{
    float ratio = GAMEUTIL_get_dist_ratio(value < 0 ? -value : value, near, far);
    float target;
    float diff;

    if (value >= 0) {
        if (max <= center)
            target = max;
        else
            target = center + ratio * (max - center);
    } else {
        if (center <= min)
            target = min;
        else
            target = center + ratio * (min - center);
    }
    diff = target - current;
    if (diff < 0 ? -0.0017453292f < diff : diff < 0.0017453292f)
        *direction = 0;
    else if (0 < diff)
        *direction = 1;
    else
        *direction = -1;
    return current + GAMEUTIL_update_and_get_move_angle(move, diff, gcGlobalVar.gameDelta);
}

static float getMaxBaseYaw(NicoYawPitchCntrl *c, float limit)
{
    if (c->useMaxYaw == 1 && isCcw(GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(c->centerYaw, limit)) == 1)
        return GAMEUTIL_increase_yaw_limit_clip(0, 0, c->maxYaw, -c->offsetYawMax, c->maxYaw,
                                                limit);
    return GAMEUTIL_increase_yaw(0, c->maxYaw, -c->offsetYawMax);
}

static float getMinBaseYaw(float yaw, NicoYawPitchCntrl *c)
{
    if (c->useMinYaw == 1) {
        int ok = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(c->centerYaw, yaw) >= 0.0f;

        if (!ok)
            return GAMEUTIL_increase_yaw_limit_clip(0, 0, c->minYaw, -c->offsetYawMin,
                                                    c->minYaw, yaw);
    }
    return GAMEUTIL_increase_yaw(0, c->minYaw, -c->offsetYawMin);
}

static float getMaxBasePitch(NicoYawPitchCntrl *c, float x)
{
    return GAMEUTIL_increase_pitch_limit_clip(0, 0, c->maxPitch, -c->offsetPitchMax, DEG2RAD(85.0f), x);
}

static float getMinBasePitch(float x, NicoYawPitchCntrl *c)
{
    return GAMEUTIL_increase_pitch_limit_clip(0, 0, c->minPitch, -c->offsetPitchMin, x, -DEG2RAD(85.0f));
}

static float updateBaseMoveSpeed(void *out, int on, int lock, int left, int right, float range, float d, float cur,
    float accel,
                                 float maxv, float brake, int unused, float scale, float angle, float in, float lim)
{
    float spd = cur;
    float target;
    float vel;
    float dir;

    if (cur < 0.0f)
        spd = -cur;
    target = getBaseMoveTarget(on, lock, left, right, range, d, scale);
    if (spd <= target)
        vel = GAMEUTIL_get_new_velocity(spd, accel, maxv, target, gcGlobalVar.gameDelta);
    else
        vel = GAMEUTIL_get_new_velocity_by_brake_abs(spd, brake, target, gcGlobalVar.gameDelta);
    if (target <= 0.0f && 0.0f < spd)
        dir = cur;
    else
        dir = d;
    if (!GAMEUTIL_is_nearly_equal_zero(in, 0.0001f) && 0.0f <= dir * in) {
        if (lim * scale < vel)
            vel = lim * scale;
    }
    *(float *)out = vel;
    if (dir < 0.0f)
        *(float *)out = -vel;
    return *(float *)out * gcGlobalVar.gameDelta;
}

static float getBaseMoveTarget(int on, int lock, int left, int right, float range, float d, float scale)
{
    if (on == 1 && lock == 0 && (left == 1 || right == 1))
        return GAMEUTIL_get_dist_ratio(d < 0.0f ? -d : d, range, 1.0f) * scale;
    return 0.0f;
}

static float addBasePitch(float a, float b, float x, NicoYawPitchCntrl *c)
{
    float hi = getMaxBasePitch(c, x);
    float lo = getMinBasePitch(x, c);

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, a, b, hi, lo);
}

static float addBaseYaw(float yaw, float add, float base, NicoYawPitchCntrl *c)
{
    float max, min;

    if (c->limitYaw == 1) {
        if (c->useMaxYaw == 1)
            max = getMaxBaseYaw(c, base);
        else
            max = GAMEUTIL_increase_yaw(0, c->centerYaw, c->maxYawRange);
        if (c->useMinYaw == 1)
            min = getMinBaseYaw(base, c);
        else
            min = GAMEUTIL_increase_yaw(0, c->centerYaw, c->minYawRange);
        return GAMEUTIL_increase_yaw_limit_clip(0, 0, yaw, add, max, min);
    }
    return GAMEUTIL_increase_yaw(0, yaw, add);
}
