/* nico_yaw_pitch_cntrl: the yaw/pitch controller of the Nico camera target, with its
 * static helpers (yaw limit, yaw/pitch base move), in Original order. */

#include "gamecore/nico_yaw_pitch_cntrl.h"

#define DEG2RAD(d) ((d) * 3.14159265358979323846 / 180.0f)
#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define PITCH_MAX 1.483529806137085f

extern void *memset(void *, int, unsigned int);
extern float powf(float, float);

extern float GAMEUTIL_increase_yaw(int, float, float);
extern float GAMEUTIL_increase_yaw_limit_clip(int, int, float, float, float, float);
extern float GAMEUTIL_increase_yaw_limit_clip_extend(float, float, float, int, int, int, float, int);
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

typedef struct {
    int count;
    float hist[5][2];
} History;

typedef struct {
    char unknown00[0x44];
    int overMax;
    int underMin;
    char unknown4C[4];
    float result;
    char unknown54[0x14];
    float base;
    char unknown6C[8];
    float unknown74;
    float unknown78;
    char unknown7C[0x28];
    float unknownA4;
    float max;
    float min;
    char unknownB0[0x70];
    float limitMax;
    float limitMin;
} Limiter;

typedef struct {
    char pad0[0x180];
    float dt;
} GcGlobal;

extern GcGlobal gcGlobalVar;
extern float GAMEUTIL_update_and_get_move_angle(void *, float, float);

static float func_0000DEC0(int *direction, void *move, float near, float far, float value, float current, float center, float max, float min);
static float func_0000E010(void *cntrl, float limit);
static float func_0000E0B8(float yaw, void *cntrl);
static float func_0000E158(void *cntrl, float x);
static float func_0000E198(float x, void *cntrl);
static float func_0000E1D8(void *out, int on, int lock, int left, int right, float range, float d, float cur, float accel,
                           float maxv, float brake, int unused, float scale, float angle, float in, float lim);
static float func_0000E370(int on, int lock, int left, int right, float range, float d, float scale);
static float func_0000E3E8(float a, float b, float x, void *cntrl);
static float func_0000E468(float yaw, float add, float base, void *cntrl);

static void func_0000DAF0(void *history);
extern void func_0000DAF0_noarg() __asm__("func_0000DAF0");
static void func_0000DB18(float *a, float *b, float x, float y);
static void func_0000DCF8(History *h, float a, float b);
static void func_0000DD58(float *outA, float *outB, void *history);
static void func_0000DDC0(Limiter *l, float value);

void constructor_nico_yaw_pitch_cntrl(CtorFields *c)
{
    reset_nico_yaw_pitch_cntrl((ResetFields *)c);
    c->f6C = 0.0f;
    c->f70 = 1.0f;
    c->f74 = 0.0f;
    c->f78 = 1.0f;
    c->f7C = 0.0f;
    c->max0 = DEG2RAD(80.0f);
    c->min0 = -DEG2RAD(80.0f);
    GAMEUTIL_constructor_move_angle(c->move0);
    c->fA4 = 0.0f;
    c->max1 = DEG2RAD(80.0f);
    c->min1 = -DEG2RAD(80.0f);
    GAMEUTIL_constructor_move_angle(c->move1);
    c->fCC = 0.0f;
    c->fD0 = DEG2RAD(5.0f);
    c->fD4 = DEG2RAD(10.0f);
    c->fD8 = DEG2RAD(50.0f);
    c->fDC = DEG2RAD(40.0f);
    c->fE0 = DEG2RAD(20.0f);
    c->fE4 = 0.79999995231628418f;
    c->fE8 = 0.0f;
    c->fEC = DEG2RAD(5.0f);
    c->fF0 = DEG2RAD(10.0f);
    c->fF4 = DEG2RAD(30.0f);
    c->fF8 = DEG2RAD(40.0f);
    c->fFC = DEG2RAD(20.0f);
    c->f100 = 0.79999995231628418f;
    c->f10C = 0.0f;
    c->f108 = 0.0f;
    c->f104 = 0.0f;
    c->f110 = 0.0f;
    c->f114 = 0.0f;
    c->f118 = 0.0f;
    c->f11C = 0.0f;
    c->f120 = DEG2RAD(85.0f);
    c->f124 = -DEG2RAD(85.0f);
    c->f128 = DEG2RAD(89.0f);
    c->f12C = -DEG2RAD(89.0f);
    c->f134 = 0.0f;
    c->f130 = 0.0f;
    c->f13C = 1.0f;
    c->f138 = 1.0f;
}

static void func_0000C820(YawLimit *p, float dt)
{
    float yaw = p->yaw;
    float min = p->min;
    float max = p->max;
    int limited;
    float r;

    if (p->useMin == 1 || p->useMax == 1)
        limited = 1;
    else
        limited = 0;
    if (limited == 1) {
        int positive;

        if (GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(p->baseYaw, yaw) >= 0.0f)
            positive = 1;
        else
            positive = 0;
        if (positive == 1) {
            if (p->useMin == 1
                && !GAMEUTIL_is_between_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yaw, p->min), p->baseYaw,
                                                    p->minYaw)) {
                min = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, p->minYaw);
                if (min < 0.0f)
                    min = 0.0f;
            }
        } else {
            if (p->useMax == 1
                && !GAMEUTIL_is_between_yaw_and_yaw(GAMEUTIL_increase_yaw(0, yaw, p->max), p->baseYaw,
                                                    p->maxYaw)) {
                max = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, p->maxYaw);
                if (0.0f < max)
                    max = 0.0f;
            }
        }
    }
    r = func_0000DEC0(p->state, p->work, p->p6C, p->p70, dt, p->value, p->p7C, min, max);
    p->atMax = 0;
    p->value = r;
    p->atMin = 0;
    if (min - 0.017453293f <= r)
        p->atMin = 1;
    else if (r <= max + 0.017453293f)
        p->atMax = 1;
}

static inline int isCcw(float d)
{
    if (0.0f <= d)
        return 1;
    return 0;
}

static void func_0000C9E8(char *c, float f, float *v)
{
    float m = 0.0f, am;
    float r = 1.0f;
    float yaw = *(float *)(c + 0x5C);
    int lim;

    if (*(int *)(c + 0x108) == 1 || *(int *)(c + 0x10C) == 1)
        lim = 1;
    else
        lim = 0;
    if (lim == 1) {
        if (isCcw(GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(*(float *)(c + 0x110), yaw)) == 1) {
            if (*(int *)(c + 0x108) == 1) {
                m = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, func_0000E010(c, yaw));
                if (m < 0.0f)
                    m = 0.0f;
            }
        } else if (*(int *)(c + 0x10C) == 1) {
            m = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw, func_0000E0B8(yaw, c));
            if (0.0f < m)
                m = 0.0f;
        }
        if (m != 0.0f) {
            am = m;
            if (m < 0.0f)
                am = -m;
            r = powf(GAMEUTIL_get_dist_ratio(am, 0.0f, *(float *)(c + 0xE0)), *(float *)(c + 0xE4));
        }
    }
    *(float *)(c + 0x58) = func_0000E1D8(c + 0x54, *(int *)(c + 0xCC), *(int *)(c + 0x30), *(int *)(c + 0x34), *(int *)(c + 0x38), *(float *)(c + 0x70), f, *(float *)(c + 0x54), v[0], v[1], v[2], *(int *)(c + 0x3C), v[3], GAMEUTIL_get_cur_velocity_move_angle(c + 0x88), m, r);
    *(float *)(c + 0x58) = update_base_yaw_nico_yaw_pitch_cntrl(c, *(float *)(c + 0x58));
}

static void func_0000CBA0(char *c, float *v, float f)
{
    float pitch = *(float *)(c + 0x68);
    float up = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(pitch, func_0000E158(c, pitch));
    float dn = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(pitch, func_0000E198(pitch, c));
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
    r = powf(GAMEUTIL_get_dist_ratio(am, 0.0f, *(float *)(c + 0xFC)), *(float *)(c + 0x100));
    *(float *)(c + 0x64) = func_0000E1D8(c + 0x60, *(int *)(c + 0xE8), *(int *)(c + 0x30), *(int *)(c + 0x44), *(int *)(c + 0x48), *(float *)(c + 0x78), f, *(float *)(c + 0x60), v[4], v[5], v[6], *(int *)(c + 0x4C), v[7], GAMEUTIL_get_cur_velocity_move_angle(c + 0xB0), m, r);
    *(float *)(c + 0x64) = update_base_pitch_nico_yaw_pitch_cntrl(c, *(float *)(c + 0x64));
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

int is_predict_to_acting_base_yaw_rot_nico_yaw_pitch_cntrl(char *c, float x, float y)
{
    float a, b;
    float r;
    int en, s30, s34, s38;
    float lim, aa;
    normInput(&a, &b, x, y);
    en = *(int *)(c + 0xCC);
    s30 = *(int *)(c + 0x30);
    s34 = *(int *)(c + 0x34);
    s38 = *(int *)(c + 0x38);
    lim = *(float *)(c + 0x70);
    aa = a;
    if (en == 1 && s30 == 0 && (s34 == 1 || s38 == 1))
        r = GAMEUTIL_get_dist_ratio(ABS(aa), lim, 1.0f);
    else
        r = 0.0f;
    return 0.0f < r;
}

void reset_nico_yaw_pitch_cntrl(ResetFields *c)
{
    func_0000DAF0(c);
    c->f2C = 0;
    c->f30 = 0;
    c->f38 = 0;
    c->f34 = 0;
    c->f3C = 0;
    c->f40 = 0;
    c->f48 = 0;
    c->f44 = 0;
    c->f4C = 0;
    c->f50 = 0;
    c->f54 = 0;
    c->f58 = 0;
    c->f5C = 0;
    c->f60 = 0;
    c->f64 = 0;
    c->f68 = 0;
}

void set_yaw_pitch_input_border_parameter_nico_yaw_pitch_cntrl(char *p, float f1, float f2, float f3, float f4)
{
    *(float *)(p + 0x6C) = f1;
    *(float *)(p + 0x70) = f2;
    *(float *)(p + 0x74) = f3;
    *(float *)(p + 0x78) = f4;
}

/* i is the stack-passed parameter; declaring it const lets its load from the incoming
 * argument area be scheduled behind the offset store (into the first call's delay slot),
 * which also moves the copy of d after the other parameter copies, as in the Original. */
void set_offset_yaw_parameter_nico_yaw_pitch_cntrl(char *p, float a, float b, float c, float d, float e, float f, float g, float h, const float i)
{
    float k = 0.017453293f;
    float t = a * k;
    *(float *)(p + 0x7C) = t;
    *(float *)(p + 0x80) = GAMEUTIL_increase_yaw(0, t, b * k);
    *(float *)(p + 0x84) = GAMEUTIL_increase_yaw(0, *(float *)(p + 0x7C), c * k);
    GAMEUTIL_set_parameter_move_angle((float *)(p + 0x88), d, e, f, g, h, i);
}

void set_offset_pitch_parameter_nico_yaw_pitch_cntrl(OffsetPitchFields *p, float a, float b, float c, float d, float e, float f, float g, float h, float i)
{
    float k = 0.017453293f;
    p->offset = a * k;
    {
        float m = GAMEUTIL_increase_pitch(0, 0, p->offset, b * k, PITCH_MAX, -PITCH_MAX);

        /* Held so the store to max is scheduled after the offset reload. */
        __asm__("" : "+f"(m));
        p->max = m;
    }
    p->min = GAMEUTIL_increase_pitch(0, 0, p->offset, c * k, PITCH_MAX, -PITCH_MAX);
    GAMEUTIL_set_parameter_move_angle(p->move, d, e, f, g, h, i);
}

void set_base_yaw_parameter_nico_yaw_pitch_cntrl(char *p, int mode, float a, float b, float c, float d, float e, float f)
{
    float k = 0.0174532925f;
    *(int *)(p + 0xCC) = mode;
    *(float *)(p + 0xD0) = a * k;
    *(float *)(p + 0xD4) = b * k;
    *(float *)(p + 0xD8) = c * k;
    *(float *)(p + 0xDC) = d * k;
    *(float *)(p + 0xE0) = e * k;
    *(float *)(p + 0xE4) = f;
}

void set_base_pitch_parameter_nico_yaw_pitch_cntrl(char *p, int mode, float a, float b, float c, float d, float e, float f)
{
    float k = 0.0174532925f;
    *(int *)(p + 0xE8) = mode;
    *(float *)(p + 0xEC) = a * k;
    *(float *)(p + 0xF0) = b * k;
    *(float *)(p + 0xF4) = c * k;
    *(float *)(p + 0xF8) = d * k;
    *(float *)(p + 0xFC) = e * k;
    *(float *)(p + 0x100) = f;
}

void set_max_min_yaw_parameter_nico_yaw_pitch_cntrl(char *c, int a, int b, int d, float base, float max, float min)
{
    *(int *)(c + 0x104) = a;
    *(int *)(c + 0x108) = b;
    *(int *)(c + 0x10C) = d;
    *(float *)(c + 0x110) = base * 0.017453293f;
    if (89.0f < max)
        max = 89.0f;
    if (min < -89.0f)
        min = -89.0f;
    *(float *)(c + 0x114) = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), max * 0.017453293f);
    *(float *)(c + 0x118) = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), min * 0.017453293f);
}

void set_max_min_yaw_parameter_extend_nico_yaw_pitch_cntrl(char *c, int a, int b, int d, float base, float max, float min,
                                                           float max2, float min2)
{
    *(int *)(c + 0x104) = a;
    *(int *)(c + 0x108) = b;
    *(int *)(c + 0x10C) = d;
    *(float *)(c + 0x110) = base * 0.017453293f;
    if (89.0f < max)
        max = 89.0f;
    if (min < -89.0f)
        min = -89.0f;
    *(float *)(c + 0x114) = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), max * 0.017453293f);
    *(float *)(c + 0x118) = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), min * 0.017453293f);
    if (89.0f < max2)
        max2 = 89.0f;
    if (min2 < -89.0f)
        min2 = -89.0f;
    *(float *)(c + 0x128) = max2 * 0.017453293f;
    *(float *)(c + 0x12C) = min2 * 0.017453293f;
}

void set_max_min_pitch_parameter_nico_yaw_pitch_cntrl(char *c, float max, float min)
{
    *(float *)(c + 0x11C) = 0.0f;
    *(float *)(c + 0x120) = GAMEUTIL_increase_pitch_limit_clip(0, 0, *(float *)(c + 0x11C), max * 0.017453293f, 1.483529806137085f, -1.483529806137085f);
    *(float *)(c + 0x124) = GAMEUTIL_increase_pitch_limit_clip(0, 0, *(float *)(c + 0x11C), min * 0.017453293f, 1.483529806137085f, -1.483529806137085f);
}

void set_reverse_input_yaw_flag_nico_yaw_pitch_cntrl(int *c, int flag)
{
    if (*(int *)((char *)c + 0x130) != flag) {
        c[0] = 0;
        memset(c + 1, 0, 0x28);
        *(int *)((char *)c + 0x130) = flag;
    }
}

void set_reverse_input_pitch_flag_nico_yaw_pitch_cntrl(int *c, int flag)
{
    if (*(int *)((char *)c + 0x134) != flag) {
        c[0] = 0;
        memset(c + 1, 0, 0x28);
        *(int *)((char *)c + 0x134) = flag;
    }
}

void set_yaw_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x138)) = fparg0;
}

void set_pitch_parameter_effective_ratio_nico_yaw_pitch_cntrl(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x13C)) = fparg0;
}

void set_base_vel_nico_yaw_pitch_cntrl(char *p, float f1, float f2)
{
    *(float *)(p + 0x54) = f1;
    *(float *)(p + 0x60) = f2;
}

void begin_nico_yaw_pitch_cntrl(void *arg0, float fparg0, float fparg1)
{
    func_0000DAF0_noarg();
    (*(int *)((char *)(arg0) + 0x2C)) = 1;
    (*(float *)((char *)(arg0) + 0x40)) = (float) (*(float *)((char *)(arg0) + 0x7C));
    (*(float *)((char *)(arg0) + 0x50)) = (float) (*(float *)((char *)(arg0) + 0xA4));
    (*(float *)((char *)(arg0) + 0x5C)) = fparg0;
    (*(float *)((char *)(arg0) + 0x68)) = fparg1;
    (*(int *)((char *)(arg0) + 0x30)) = 0;
    (*(int *)((char *)(arg0) + 0x38)) = 0;
    (*(int *)((char *)(arg0) + 0x34)) = 0;
    (*(int *)((char *)(arg0) + 0x3C)) = 0;
    (*(int *)((char *)(arg0) + 0x48)) = 0;
    (*(int *)((char *)(arg0) + 0x44)) = 0;
    (*(int *)((char *)(arg0) + 0x4C)) = 0;
    (*(int *)((char *)(arg0) + 0x54)) = 0;
    (*(int *)((char *)(arg0) + 0x58)) = 0;
    (*(int *)((char *)(arg0) + 0x60)) = 0;
    (*(int *)((char *)(arg0) + 0x64)) = 0;
    GAMEUTIL_begin_move_angle(arg0 + 0x88);
    GAMEUTIL_begin_move_angle(arg0 + 0xB0);
}

void doit_nico_yaw_pitch_cntrl(NicoYawPitchCntrl *c, float yaw, float pitch)
{
    float m[8];
    float a, b, y, p;

    if (c->active == 1) {
        pitch = -pitch;
        m[0] = c->yawScale * c->yawVec[0];
        m[1] = c->yawScale * c->yawVec[1];
        m[2] = c->yawScale * c->yawVec[2];
        m[3] = c->yawScale * c->yawVec[3];
        m[4] = c->pitchScale * c->pitchVec[0];
        m[5] = c->pitchScale * c->pitchVec[1];
        m[6] = c->pitchScale * c->pitchVec[2];
        m[7] = c->pitchScale * c->pitchVec[3];
        if (c->flipYaw == 1)
            yaw = -yaw;
        if (c->flipPitch == 1)
            pitch = -pitch;
        func_0000DB18(&a, &b, yaw, pitch);
        do {
            func_0000DCF8(c, a, b);
            func_0000DD58(&y, &p, c);
            func_0000C820((YawLimit *)c, y);
            func_0000DDC0(c, p);
        } while (0);
        func_0000C9E8((char *)c, a, m);
        func_0000CBA0((char *)c, m, b);
    }
}

void end_nico_yaw_pitch_cntrl(char *c)
{
    func_0000DAF0(c);
    *(int *)(c + 0x2C) = 0;
    *(int *)(c + 0x30) = 0;
    *(int *)(c + 0x38) = 0;
    *(int *)(c + 0x34) = 0;
    *(int *)(c + 0x3C) = 0;
    *(int *)(c + 0x40) = 0;
    *(int *)(c + 0x48) = 0;
    *(int *)(c + 0x44) = 0;
    *(int *)(c + 0x4C) = 0;
    *(int *)(c + 0x50) = 0;
    *(int *)(c + 0x54) = 0;
    *(int *)(c + 0x58) = 0;
    *(int *)(c + 0x5C) = 0;
    *(int *)(c + 0x60) = 0;
    *(int *)(c + 0x64) = 0;
    *(int *)(c + 0x68) = 0;
}

int is_doing_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0x2C));
}

void set_temp_stop_base_rot_flag_nico_yaw_pitch_cntrl(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x30)) = arg1;
}

void update_offset_yaw_pitch_another_factor_nico_yaw_pitch_cntrl(void *arg0, float fparg0, float fparg1)
{
    (*(float *)((char *)(arg0) + 0x40)) = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2((*(float *)((char *)(arg0) + 0x5C)), fparg0);
    (*(float *)((char *)(arg0) + 0x50)) = GAMEUTIL_get_move_radi_from_pitch1_to_pitch2((*(float *)((char *)(arg0) + 0x68)), fparg1);
}

float update_base_yaw_nico_yaw_pitch_cntrl(void *arg0, float fparg0) {
    float temp_f0;
    float temp_f20;

    if (is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(arg0) == 1) {
        temp_f20 = (*(float *)((char *)(arg0) + 0x5C));
        temp_f0 = func_0000E468(temp_f20, fparg0, temp_f20, arg0);
        (*(float *)((char *)(arg0) + 0x5C)) = temp_f0;
        return GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(temp_f20, temp_f0);
    }
    return 0.0f;
}

float update_base_pitch_nico_yaw_pitch_cntrl(void *arg0, float fparg0) {
    float temp_f0;
    float temp_f20;

    if (is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(arg0) == 1) {
        temp_f20 = (*(float *)((char *)(arg0) + 0x68));
        temp_f0 = func_0000E3E8(temp_f20, fparg0, temp_f20, arg0);
        (*(float *)((char *)(arg0) + 0x68)) = temp_f0;
        return GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(temp_f20, temp_f0);
    }
    return 0.0f;
}

float get_max_min_clip_base_yaw_nico_yaw_pitch_cntrl(char *c, float yaw)
{
    float base = *(float *)(c + 0x110);
    float max, min, r;

    if (*(int *)(c + 0x104) == 1) {
        if (*(int *)(c + 0x108) == 1)
            max = func_0000E010(c, base);
        else
            max = GAMEUTIL_increase_yaw(0, base, *(float *)(c + 0x128));
        if (*(int *)(c + 0x10C) == 1)
            min = func_0000E0B8(base, c);
        else
            min = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), *(float *)(c + 0x12C));
        r = GAMEUTIL_increase_yaw_limit_clip(0, 0, yaw, 0.0f, max, min);
    } else
        r = GAMEUTIL_increase_yaw(0, yaw, 0.0f);
    return r;
}

static inline float clip_pitch(void *cntrl, float pitch)
{
    float max = func_0000E158(cntrl, 0.0f);
    float min = func_0000E198(0.0f, cntrl);

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, pitch, 0.0f, max, min);
}

float get_max_min_clip_base_pitch_nico_yaw_pitch_cntrl(void *cntrl, float pitch)
{
    return clip_pitch(cntrl, pitch);
}

float get_offset_yaw_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x40));
}

float get_offset_pitch_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x50));
}

int is_enable_base_yaw_rot_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0xCC));
}

int is_enable_base_pitch_rot_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0xE8));
}

float get_base_yaw_move_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x58));
}

float get_base_pitch_move_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x64));
}

void set_base_yaw_nico_yaw_pitch_cntrl(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x5C)) = fparg0;
}

void set_base_pitch_nico_yaw_pitch_cntrl(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x68)) = fparg0;
}

float get_base_yaw_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x5C));
}

float get_base_pitch_nico_yaw_pitch_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x68));
}

float get_merge_yaw_nico_yaw_pitch_cntrl(MergeYawFields *c)
{
    int limit;
    if (c->mode0 == 1 || c->mode1 == 1)
        limit = 1;
    else
        limit = 0;
    if (limit == 1)
        return GAMEUTIL_increase_yaw_limit_clip_extend(c->yaw, c->add, c->min, 0, c->mode0, c->mode1, c->max, 0);
    return GAMEUTIL_increase_yaw(0, c->yaw, c->add);
}

float get_merge_pitch_nico_yaw_pitch_cntrl(char *p)
{
    return GAMEUTIL_increase_pitch(0, 0, *(float *)(p + 0x68), *(float *)(p + 0x50), *(float *)(p + 0x120), *(float *)(p + 0x124));
}

/* Clears the input history. */
static void func_0000DAF0(void *history)
{
    History *h = history;

    h->count = 0;
    memset(h->hist, 0, sizeof(h->hist));
}

/* Differs from the inline normInput above, so both stay. */
static void func_0000DB18(float *a, float *b, float x, float y)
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

static void func_0000DCF8(History *h, float a, float b)
{
    int i;

    if (h->count < 5)
        h->count++;
    for (i = h->count - 1; i > 0; i--) {
        h->hist[i][0] = h->hist[i - 1][0];
        h->hist[i][1] = h->hist[i - 1][1];
    }
    h->hist[0][0] = a;
    h->hist[0][1] = b;
}

/* Average of the input history. */
static void func_0000DD58(float *outA, float *outB, void *history)
{
    History *h = history;
    float a = 0.0f;
    float b = 0.0f;
    int n = h->count;
    int i;
    float (*p)[2];

    if (n > 0) {
        p = h->hist;
        for (i = n; i != 0; i--) {
            a += (*p)[0];
            b += (*p)[1];
            p++;
        }
    }
    *outA = a / n;
    *outB = b / h->count;
}

static void func_0000DDC0(Limiter *l, float value)
{
    float base = l->base;
    float max = l->max;
    float min = l->min;
    float result;

    if (l->limitMax < base + max) {
        max = l->limitMax - base;
        if (max < 0)
            max = 0;
    }
    if (base + min < l->limitMin) {
        min = l->limitMin - base;
        if (0 < min)
            min = 0;
    }
    result = func_0000DEC0((int *)&l->unknown4C, l->unknownB0, l->unknown74, l->unknown78, value, l->result, l->unknownA4, max,
                           min);
    l->underMin = 0;
    l->result = result;
    l->overMax = 0;
    if (max - 0.0174532925f <= result)
        l->overMax = 1;
    else if (result <= min + 0.0174532925f)
        l->underMin = 1;
}

static float func_0000DEC0(int *direction, void *move, float near, float far, float value, float current, float center,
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
    return current + GAMEUTIL_update_and_get_move_angle(move, diff, gcGlobalVar.dt);
}

static float func_0000E010(void *cntrl, float limit)
{
    char *c = cntrl;

    if (*(int *)(c + 0x108) == 1 && isCcw(GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(*(float *)(c + 0x110), limit)) == 1)
        return GAMEUTIL_increase_yaw_limit_clip(0, 0, *(float *)(c + 0x114), -*(float *)(c + 0x80), *(float *)(c + 0x114),
                                                limit);
    return GAMEUTIL_increase_yaw(0, *(float *)(c + 0x114), -*(float *)(c + 0x80));
}

static float func_0000E0B8(float yaw, void *cntrl)
{
    char *c = cntrl;

    if (*(int *)(c + 0x10C) == 1) {
        int ok = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(*(float *)(c + 0x110), yaw) >= 0.0f;

        if (!ok)
            return GAMEUTIL_increase_yaw_limit_clip(0, 0, *(float *)(c + 0x118), -*(float *)(c + 0x84),
                                                    *(float *)(c + 0x118), yaw);
    }
    return GAMEUTIL_increase_yaw(0, *(float *)(c + 0x118), -*(float *)(c + 0x84));
}

static float func_0000E158(void *cntrl, float x)
{
    char *c = cntrl;

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, *(float *)(c + 0x120), -*(float *)(c + 0xA8), DEG2RAD(85.0f), x);
}

static float func_0000E198(float x, void *cntrl)
{
    char *c = cntrl;

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, *(float *)(c + 0x124), -*(float *)(c + 0xAC), x, -DEG2RAD(85.0f));
}

static float func_0000E1D8(void *out, int on, int lock, int left, int right, float range, float d, float cur, float accel,
                           float maxv, float brake, int unused, float scale, float angle, float in, float lim)
{
    float spd = cur;
    float target;
    float vel;
    float dir;

    if (cur < 0.0f)
        spd = -cur;
    target = func_0000E370(on, lock, left, right, range, d, scale);
    if (spd <= target)
        vel = GAMEUTIL_get_new_velocity(spd, accel, maxv, target, gcGlobalVar.dt);
    else
        vel = GAMEUTIL_get_new_velocity_by_brake_abs(spd, brake, target, gcGlobalVar.dt);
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
    return *(float *)out * gcGlobalVar.dt;
}

static float func_0000E370(int on, int lock, int left, int right, float range, float d, float scale)
{
    if (on == 1 && lock == 0 && (left == 1 || right == 1))
        return GAMEUTIL_get_dist_ratio(d < 0.0f ? -d : d, range, 1.0f) * scale;
    return 0.0f;
}

static float func_0000E3E8(float a, float b, float x, void *cntrl)
{
    float hi = func_0000E158(cntrl, x);
    float lo = func_0000E198(x, cntrl);

    return GAMEUTIL_increase_pitch_limit_clip(0, 0, a, b, hi, lo);
}

static float func_0000E468(float yaw, float add, float base, void *cntrl)
{
    char *c = cntrl;
    float max, min;

    if (*(int *)(c + 0x104) == 1) {
        if (*(int *)(c + 0x108) == 1)
            max = func_0000E010(c, base);
        else
            max = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), *(float *)(c + 0x128));
        if (*(int *)(c + 0x10C) == 1)
            min = func_0000E0B8(base, c);
        else
            min = GAMEUTIL_increase_yaw(0, *(float *)(c + 0x110), *(float *)(c + 0x12C));
        return GAMEUTIL_increase_yaw_limit_clip(0, 0, yaw, add, max, min);
    }
    return GAMEUTIL_increase_yaw(0, yaw, add);
}
