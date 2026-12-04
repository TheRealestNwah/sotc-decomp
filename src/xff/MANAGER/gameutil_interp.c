/* GAMEUTIL interpolation helpers: spring and ratio interpolation, the interp ratio and value controllers, the double spring controllers (1D and 3D) and the aim angle controller, in Original address order. */

typedef union { float f[4]; int i[4]; } FU;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    int mode;
    int clip;
    int started;
    float time;
    float ratio;
    float start;
    float duration;
    float backwardScale;
} RatioControl;
typedef union Vector {
    s128 quad;
    float v[4];
} Vector;
typedef struct { int a; int b; int c; float f; int d; } InterpRatio;
typedef struct {
    float start;
    float value;
    float hope;
} InterpValueCntrl;
typedef struct {
    int mode;
    float rate, maximum, current;
} AimAngleControl;

extern int GAMEUTIL_is_nearly_equal_zero(float, float);
extern s128 ZeroVector;
extern float GAMEUTIL_get_difference_value(int, float, float);
extern float powf(float, float);
extern float GAMEUTIL_get_increase_value(int, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2_extend(int, int, float, float);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern int GAMEUTIL_is_reach_aim_yaw_angle(float *out, float a, float b, float aim);
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern int GAMEUTIL_near_to_aim_pitch_angle(float *out, int, int, float, float, float, float, float);
/* Some callers pass these (float, float, int): the prototype order sets the argument setup order. */
#define GAMEUTIL_get_difference_value_ffi ((float (*)(float, float, int))GAMEUTIL_get_difference_value)
#define GAMEUTIL_get_increase_value_ffi ((float (*)(float, float, int))GAMEUTIL_get_increase_value)
#define GAMEUTIL_get_spring_interpolate_value3D_extend_ffi     ((void (*)(float, float, float, float *, float *, float *, float *, float))GAMEUTIL_get_spring_interpolate_value3D_extend)

void GAMEUTIL_get_spring_interpolate_value3D_extend(float *out, float *cur, float *target, int *flag, float k, float max_speed, float eps, float dt);
float GAMEUTIL_doit_interp_ratio_cntrl(void *input, float delta);
float doit_double_spring_interp_cntrl(char *p, int reset, float target, float dt);
float GAMEUTIL_get_dist_ratio(float fparg0, float fparg1, float fparg2);
float GAMEUTIL_get_dist_ratio_by_dist_squ(float distanceSquared, float minimum, float maximum);
float GAMEUTIL_get_cos_ratio(float power, float value, float low, float high);
float GAMEUTIL_get_interp_value(float a, float b, float t);
void GAMEUTIL_get_interp_value3D(Vector *out, Vector *a, Vector *b, float t);
float GAMEUTIL_get_interp_value_ratio_pow(float a, float b, float t, float power);
float GAMEUTIL_get_spring_damp_offset(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float dt);
float GAMEUTIL_get_spring_interpolate_offset(float k, float max_speed, float cur, float target, float eps, float dt);
float GAMEUTIL_get_spring_interpolate_value_extend(int flag, float k, float max_speed, float cur, float target, float eps, float dt);
void GAMEUTIL_get_spring_interpolate_offset3D(float *out, float *cur, float *target, float k, float max_speed, float eps, float dt);
void GAMEUTIL_get_spring_interpolate_value3D(float *out, float *cur, float *target, float k, float max_speed, float eps, float dt);
void GAMEUTIL_constructor_interp_ratio_cntrl(InterpRatio *p);
void GAMEUTIL_reset_interp_ratio_cntrl(int *p);
void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(void *arg0);
float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *arg0);
float GAMEUTIL_get_interp_timer_interp_ratio_cntrl(void *arg0);
void GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(int *arg0, int arg1);
void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *arg0, int arg1);
void GAMEUTIL_set_param_interp_ratio_cntrl(char *input, float start, float duration);
void GAMEUTIL_set_param_extend_interp_ratio_cntrl(void *input, float start, float duration, float reverseDuration);
float GAMEUTIL_reset_interp_value_cntrl(InterpValueCntrl *cntrl, float value);
float GAMEUTIL_doit_interp_value_cntrl(void *input, void *ratioInput, float target);
float GAMEUTIL_get_interp_value_interp_value_cntrl(void *arg0);
float GAMEUTIL_get_hope_value_interp_value_cntrl(void *arg0);
void set_param_double_spring_interp_common(char *p, float f1, float f2, float f3, float f4);
void set_rot_radi_value_flag_double_spring_interp_cntrl(void *arg0, int arg1);
float reset_double_spring_interp_cntrl(char *p, float v);
int is_reach_src_value_double_spring_interp_cntrl(void *control, float target);
void constructor_double_spring_interp_cntrl3D(char *p, float a, float b);
void set_rot_radi_value_flag_double_spring_interp_cntrl3D(char *p, int a1, int a2, int a3);
float *reset_double_spring_interp_cntrl3D(char *p, float *v);
float *doit_double_spring_interp_cntrl3D(char *p, float *target, int reset, float rate);
int is_reach_src_value_double_spring_interp_cntrl3D(void *control, float *target);
void constructor_aim_angle_interp_cntrl(void *arg0, int arg1);
float reset_aim_angle_interp_cntrl(char *p, float f);
float doit_aim_angle_interp_cntrl(AimAngleControl *state, int force, float target, float delta, float parameter);
void set_interp_param_aim_angle_interp_cntrl(char *p, float f1, float f2);

static inline float dead_zone(float x, float min, float max)
{
    if (max < x) {
        return x - max;
    }
    if (x < min) {
        return x - min;
    }
    return 0.0f;
}

static inline float spring_step(float e, float k, float dt)
{
    register float step __asm__("$f12") = -e;
    register float ne __asm__("$f2") = step;
    float as;

    if (0.0f <= k) {
        step = step * (k * dt);
    }
    as = step;
    if (step < 0.0f) as = -step;
    if (e < 0.0f ? ne < as : e < as) {
        if (step != 0.0f) {
            float r = e / step;
            float t = step * (r < 0.0f ? -r : r);
            __asm__("" : "+f"(t));
            step = t;
        }
    }
    return step;
}

static inline float limit_speed(float v, float max, float dt)
{
    if (0.0f < max) {
        float lim = max * dt;
        if (0.0f <= v) {
            if (lim < v) {
                v = lim;
            }
        } else if (lim < -v) {
            v = -lim;
        }
    }
    return v;
}

static inline void vsub3(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float vlen3(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

static inline void vscale3(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void resetRatio(int *p)
{
    p[2] = 1;
    p[3] = 0;
    if (p[0] == 1)
        *(float *)&p[4] = 0.0f;
    else
        *(float *)&p[4] = 1.0f;
}

static inline float distRatio(float value, float low, float high)
{
    float result = 0.0f;
    if (!(value <= low)) {
        result = 1.0f;
        if (!(high <= value))
            result = (value - low) / (high - low);
    }
    return result;
}

static inline float dead_zone2(float x, float min, float max)
{
    if (max < x) {
        return x - max;
    }
    if (x < min) {
        return x - min;
    }
    return max;
}

static inline float value_extend(float k, float max_speed, float cur, int flag, float target, float eps, float dt)
{
    float d = GAMEUTIL_get_difference_value(flag, cur, target);
    register float w __asm__("$f1") = 0.0f;
    float x = w - d;
    register float res __asm__("$f21") = w;
    float e;
    w = -w;
    if (res < x) {
        e = x - res;
    } else if (x < w) {
        e = x - w;
    } else {
        e = res;
    }

    if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
        res += spring_step(e, k, dt);
    }
    if (0.0f < max_speed) {
        float lim = max_speed * dt;
        if (0.0f <= res) {
            if (lim < res) {
                res = lim;
            }
        } else if (lim < -res) {
            res = -lim;
        }
    }
    return GAMEUTIL_get_increase_value_ffi(cur, res, flag);
}

static inline float reset_double_spring_interp_cntrl_inline(char *p, float v)
{
    float *b = (float *)(p + 0x18);
    float *a = (float *)(p + 0x1C);
    float t[1];
    int i;

    t[0] = v;
    for (i = 0; i < 1; i++) {
        float f = t[i];
        a[i] = f;
        b[i] = f;
    }
    return *a;
}

static inline float sqrtF(float x)
{
    float result;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(result) : "f"(x));
    return result;
}

static inline float resetValue(InterpValueCntrl *cntrl, float value)
{
    cntrl->start = value;
    cntrl->value = value;
    cntrl->hope = value;
    return GAMEUTIL_get_interp_value_interp_value_cntrl(cntrl);
}

static inline float interpolate(float a, float b, float t)
{
    if (t <= 0.0f) return b;
    if (t >= 1.0f) return a;
    if (a == b) return a;
    return (t * a) + ((1.0f - t) * b);
}

static inline float *reset_double_spring_interp_cntrl3D_inline(char *p, float *v)
{
    float *b = (float *)(p + 0x20);
    float *a = (float *)(p + 0x30);
    int i;
    for (i = 0; i < 3; i++) {
        float f = v[i];
        a[i] = f;
        b[i] = f;
    }
    return a;
}

/* Storing out[] through a float/int union keeps the flag loads after each store as in the
   Original. The mtc1 of the vector length sits inside the vlen3 asm, so the f12/f13 argument
   moves for GAMEUTIL_is_nearly_equal_zero(len, eps) keep source order. Passing d to vsub3
   through a pointer temporary gives the Original's diff/vel address setup order. */

void GAMEUTIL_get_spring_interpolate_value3D_extend(float *out, float *cur, float *target, int *flag, float k, float max_speed,
                                                    float eps, float dt)
{
    float vel[4] __attribute__((aligned(16)));
    float d[4] __attribute__((aligned(16)));
    float diff[4] __attribute__((aligned(16)));
    float len;
    float *pv;
    float *pd;

    d[0] = GAMEUTIL_get_difference_value_ffi(cur[0], target[0], flag[0]);
    d[1] = GAMEUTIL_get_difference_value_ffi(cur[1], target[1], flag[1]);
    d[2] = GAMEUTIL_get_difference_value_ffi(cur[2], target[2], flag[2]);
    d[3] = 0.0f;
    pv = vel;
    pd = d;
    vsub3(diff, pd, (float *)&ZeroVector);
    len = vlen3(diff);
    if (!GAMEUTIL_is_nearly_equal_zero(len, eps)) {
        register float w __asm__("$f0") = 0.0f;
        register float x __asm__("$f1") = w - len;
        register float res __asm__("$f21") = w;
        float e;

        w = -w;
        if (res < x) {
            e = x - res;
        } else {
            if (x < w)
                e = x - w;
            else
                e = res;
        }

        if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
            res += spring_step(e, k, dt);
        }
        res = limit_speed(res, max_speed, dt);
        vscale3(pv, diff, res / len);
        pv[3] = 0.0f;
    } else {
        *(s128 *)vel = ZeroVector;
    }
    ((FU *)out)->f[0] = GAMEUTIL_get_increase_value_ffi(cur[0], vel[0], flag[0]);
    ((FU *)out)->f[1] = GAMEUTIL_get_increase_value_ffi(cur[1], vel[1], flag[1]);
    ((FU *)out)->f[2] = GAMEUTIL_get_increase_value_ffi(cur[2], vel[2], flag[2]);
    ((FU *)out)->f[3] = cur[3];
}

float GAMEUTIL_doit_interp_ratio_cntrl(void *input, float delta)
{
    RatioControl *control = input;
    if (control->mode == 1) {
        if (control->time > 0.0f)
            control->started = 0;
        if (delta >= 0.0f)
            control->time += delta;
        else
            control->time += delta * control->backwardScale;
        if (control->clip == 1) {
            if (control->time < 0.0f)
                control->time = 0.0f;
            if (control->time > control->start + control->duration)
                control->time = control->start + control->duration;
        }
        control->ratio = distRatio(control->time, control->start, control->start + control->duration);
        return control->ratio;
    }
    resetRatio((int *)control);
    return control->ratio;
}

/* The dead-zone zero is pinned to $f1 and the result to
 * $f21, and GAMEUTIL_get_increase_value is declared (float, float, int) so
 * the tail call sets $a0 last, as in GAMEUTIL_get_spring_interpolate_value_extend.
 * Loading the second spring's k from 0x8 before an empty asm and the 0x18
 * store gives the Original's order. */

float doit_double_spring_interp_cntrl(char *p, int reset, float target, float dt)
{
    float k2;
    float v;

    if (reset == 1) {
        return reset_double_spring_interp_cntrl_inline(p, target);
    }
    v = value_extend(*(float *)(p + 0x0), *(float *)(p + 0x4), *(float *)(p + 0x18), *(int *)(p + 0x14), target, *(float *)(p + 0x10), dt);
    k2 = *(float *)(p + 0x8);
    __asm__ volatile("");
    *(float *)(p + 0x18) = v;
    v = value_extend(k2, *(float *)(p + 0xC), *(float *)(p + 0x1C), *(int *)(p + 0x14), v, *(float *)(p + 0x10), dt);
    *(float *)(p + 0x1C) = v;
    return v;
}

float GAMEUTIL_get_dist_ratio(float fparg0, float fparg1, float fparg2)
{
    float var_f0;

    var_f0 = 0.0f;
    if (!(fparg0 <= fparg1)) {
        var_f0 = 1.0f;
        if (!(fparg2 <= fparg0)) {
            var_f0 = (fparg0 - fparg1) / (fparg2 - fparg1);
        }
    }
    return var_f0;
}

float GAMEUTIL_get_dist_ratio_by_dist_squ(float distanceSquared, float minimum, float maximum)
{
    if (distanceSquared <= minimum * minimum)
        return 0.0f;
    if (maximum * maximum <= distanceSquared)
        return 1.0f;
    return (sqrtF(distanceSquared) - minimum) / (maximum - minimum);
}

float GAMEUTIL_get_cos_ratio(float power, float value, float low, float high)
{
    float ratio;
    if (value <= low) {
        ratio = 0.0f;
    }
    else if (high <= value) {
        ratio = 1.0f;
    }
    else {
        ratio = (value - low) / (high - low);
    }
    if (power != 1.0f && 0.0f < ratio && ratio < 1.0f) {
        if (ratio <= 0.5f) {
            ratio = powf(ratio + ratio, power) * 0.5f;
        } else {
            float offset = ratio - 0.5f;
            ratio = (1.0f - powf(1.0f - (offset + offset), power)) * 0.5f + 0.5f;
        }
    }
    return ratio;
}

float GAMEUTIL_get_interp_value(float a, float b, float t)
{
    if (t <= 0.0f) return b;
    if (t >= 1.0f) return a;
    if (a == b) return a;
    return (t * a) + ((1.0f - t) * b);
}

void GAMEUTIL_get_interp_value3D(Vector *out, Vector *a, Vector *b, float t)
{
    if (t <= 0.0f) {
        out->quad = b->quad;
        return;
    }
    if (t >= 1.0f ||
        (a->v[0] == b->v[0] && a->v[1] == b->v[1] && a->v[2] == b->v[2])) {
        out->quad = a->quad;
        return;
    }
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

float GAMEUTIL_get_interp_value_ratio_pow(float a, float b, float t, float power)
{
    float ratio = powf(t, power);
    float result;

    if (ratio <= 0.0f) {
        result = b;
        goto done;
    }
    if (ratio >= 1.0f) {
        result = a;
        goto done;
    }
    if (a == b) {
        result = a;
        goto done;
    }
    result = (ratio * a) + ((1.0f - ratio) * b);

done:
    return result;
}

/* Spring step and speed limit as in GAMEUTIL_get_spring_interpolate_offset,
 * with the accumulator pinned to $f21 and a dead zone of +-half the width. */

float GAMEUTIL_get_spring_damp_offset(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float dt)
{
    float d = a3 - a1;
    float half = a2 * 0.5f;
    register float res __asm__("$f21") = 0.0f;
    float low = -half;
    float e;

    if (half < d) e = d - half; else if (d < low) e = d - low; else e = 0.0f;

    if (!GAMEUTIL_is_nearly_equal_zero(e, a7)) {
        res += spring_step(e, a0, dt);
    }
    if (a4 != 0.0f) {
        res += a4 * a5 * dt;
    }
    return limit_speed(res, a6, dt);
}

/* The dead-zone zero is pinned to $f0 and negated in place (-w), with the
 * dead zone written out, so its registers and scheduling match. */

float GAMEUTIL_get_spring_interpolate_offset(float k, float max_speed, float cur, float target, float eps, float dt)
{
    register float w __asm__("$f0") = 0.0f;
    register float res __asm__("$f21") = w;
    float x = cur - target;
    float e;
    w = -w;
    if (res < x) e = x - res; else if (x < w) e = x - w; else e = res;

    if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
        res += spring_step(e, k, dt);
    }
    return limit_speed(res, max_speed, dt);
}

/* GAMEUTIL_get_increase_value is declared (float, float, int) here: with the
 * flag argument last, gcc sets $a0 after $f12/$f13 in the tail call, like the
 * Original. */

float GAMEUTIL_get_spring_interpolate_value_extend(int flag, float k, float max_speed, float cur, float target, float eps, float dt)
{
    float d = GAMEUTIL_get_difference_value(flag, cur, target);
    register float w __asm__("$f1") = 0.0f;
    float x = w - d;
    register float res __asm__("$f21") = w;
    float e;
    w = -w;
    if (res < x) {
        e = x - res;
    } else if (x < w) {
        e = x - w;
    } else {
        e = res;
    }

    if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
        res += spring_step(e, k, dt);
    }
    return GAMEUTIL_get_increase_value_ffi(cur, limit_speed(res, max_speed, dt), flag);
}

/* The dead-zone zero is pinned to $f0 and negated in place, and vlen3 moves
 * the square root into an FPR inside its asm (as matched GAMECORE length
 * helpers do). */

void GAMEUTIL_get_spring_interpolate_offset3D(float *out, float *cur, float *target, float k, float max_speed, float eps,
                                              float dt)
{
    float diff[4] __attribute__((aligned(16)));
    float len;

    vsub3(diff, target, cur);
    len = vlen3(diff);
    if (!GAMEUTIL_is_nearly_equal_zero(len, eps)) {
        register float w __asm__("$f0") = 0.0f;
        float x = w - len;
        register float res __asm__("$f21") = w;
        float e;
        w = -w;
        if (res < x) e = x - res; else if (x < w) e = x - w; else e = res;

        if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
            res += spring_step(e, k, dt);
        }
        res = limit_speed(res, max_speed, dt);
        vscale3(out, diff, res / len);
        out[3] = 0.0f;
    } else {
        *(s128 *)out = ZeroVector;
    }
}

/* The dead-zone zero is pinned to $f0 and negated in place, and vlen3 moves
 * the square root into an FPR inside its asm, as in
 * GAMEUTIL_get_spring_interpolate_offset3D. */

void GAMEUTIL_get_spring_interpolate_value3D(float *out, float *cur, float *target, float k, float max_speed, float eps,
                                             float dt)
{
    float vel[4] __attribute__((aligned(16)));
    float diff[4] __attribute__((aligned(16)));
    float len;
    float *pv = vel;

    vsub3(diff, target, cur);
    len = vlen3(diff);
    if (!GAMEUTIL_is_nearly_equal_zero(len, eps)) {
        register float w __asm__("$f0") = 0.0f;
        float x = w - len;
        register float res __asm__("$f21") = w;
        float e;
        w = -w;
        if (res < x) e = x - res; else if (x < w) e = x - w; else e = res;

        if (!GAMEUTIL_is_nearly_equal_zero(e, eps)) {
            res += spring_step(e, k, dt);
        }
        res = limit_speed(res, max_speed, dt);
        vscale3(pv, diff, res / len);
        pv[3] = 0.0f;
    } else {
        *(s128 *)vel = ZeroVector;
    }
    vadd3(out, cur, vel);
}

void GAMEUTIL_constructor_interp_ratio_cntrl(InterpRatio *p)
{
    p->f = 0.0f;
    p->a = 1;
    p->c = 1;
    p->b = 0;
    p->d = 0;
    GAMEUTIL_set_param_interp_ratio_cntrl(p, p->f, 1.0f);
}

void GAMEUTIL_reset_interp_ratio_cntrl(int *p)
{
    p[2] = 1;
    p[3] = 0;
    if (p[0] == 1)
        *(float *)&p[4] = 0.0f;
    else
        *(float *)&p[4] = 1.0f;
}

void GAMEUTIL_forward_timer_still_one_ratio_time_interp_ratio_cntrl(void *arg0)
{
    (*(float *)((char *)(arg0) + 0xC)) = (float) ((*(float *)((char *)(arg0) + 0x14)) + (*(float *)((char *)(arg0) + 0x18)));
}

float GAMEUTIL_get_interp_ratio_interp_ratio_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0x10));
}

float GAMEUTIL_get_interp_timer_interp_ratio_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 0xC));
}

void GAMEUTIL_set_act_interp_flag_interp_ratio_cntrl(int *arg0, int arg1)
{
    *arg0 = arg1;
}

void GAMEUTIL_set_act_max_zero_clip_flag_interp_ratio_cntrl(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 4)) = arg1;
}

static int func_000096E8(RatioControl *, float, float);
static void func_00009730(RatioControl *, int);
void GAMEUTIL_set_param_interp_ratio_cntrl(char *input, float start, float duration)
{
    RatioControl *control = (void *)input;
    int changed;
    if (start < 0.0f)
        start = 0.0f;
    changed = func_000096E8(control, start, duration);
    control->start = start;
    control->duration = duration;
    control->backwardScale = 1.0f;
    func_00009730(control, changed);
}
void GAMEUTIL_set_param_extend_interp_ratio_cntrl(void *input, float start, float duration, float reverseDuration)
{
    RatioControl *control = input;
    int changed;
    if (start < 0.0f)
        start = 0.0f;
    changed = func_000096E8(control, start, duration);
    control->start = start;
    control->duration = duration;
    if (duration > 0.0f && reverseDuration > 0.0f)
        control->backwardScale = duration / reverseDuration;
    else
        control->backwardScale = 1.0f;
    func_00009730(control, changed);
}
static int func_000096E8(RatioControl *control, float start, float duration)
{
    if (control->time > 0.0f &&
        (control->start != start || control->duration != duration))
        return 1;
    return 0;
}

/* After the range changed, moves time to the same ratio of the new range. */
static void func_00009730(RatioControl *control, int changed)
{
    if (changed != 1)
        return;
    if (control->ratio <= 0.0f) {
        if (control->time > control->start)
            control->time = control->start;
    } else if (control->ratio >= 1.0f)
        control->time = control->start + control->duration;
    else
        control->time = interpolate(control->start + control->duration, control->start, control->ratio);
}

float GAMEUTIL_reset_interp_value_cntrl(InterpValueCntrl *cntrl, float value)
{
    cntrl->start = value;
    cntrl->value = value;
    cntrl->hope = value;
    return GAMEUTIL_get_interp_value_interp_value_cntrl(cntrl);
}

float GAMEUTIL_doit_interp_value_cntrl(void *input, void *ratioInput, float target)
{
    InterpValueCntrl *value = input;
    RatioControl *ratio = ratioInput;
    if (ratio->mode == 1) {
        if (ratio->started == 1)
            value->start = value->value;
        value->hope = target;
        value->value = interpolate(target, value->start, ratio->ratio);
    } else
        resetValue(value, target);
    return GAMEUTIL_get_interp_value_interp_value_cntrl(value);
}

float GAMEUTIL_get_interp_value_interp_value_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 4));
}

float GAMEUTIL_get_hope_value_interp_value_cntrl(void *arg0)
{
    return (*(float *)((char *)(arg0) + 8));
}

void set_param_double_spring_interp_common(char *p, float f1, float f2, float f3, float f4)
{
    *(float *)(p + 0x0) = f1;
    *(float *)(p + 0x4) = f2;
    *(float *)(p + 0x8) = f3;
    *(float *)(p + 0xC) = f4;
}

void constructor_double_spring_interp_cntrl(signed char *arg0, float fparg0) {
    (*(int *)((char *)(arg0) + 0x14)) = 0;
    (*(int *)((char *)(arg0) + 0x1C)) = 0;
    (*(int *)((char *)(arg0) + 0x18)) = 0;
    set_param_double_spring_interp_common(arg0, 2.0f, -1.0f, 1.0f, -1.0f);
    (*(float *)((char *)(arg0) + 0x10)) = fparg0;
}

void set_rot_radi_value_flag_double_spring_interp_cntrl(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0x14)) = arg1;
}

float reset_double_spring_interp_cntrl(char *p, float v)
{
    float *b = (float *)(p + 0x18);
    float *a = (float *)(p + 0x1C);
    float t[1];
    int i;

    t[0] = v;
    for (i = 0; i < 1; i++) {
        float f = t[i];
        a[i] = f;
        b[i] = f;
    }
    return *a;
}

int is_reach_src_value_double_spring_interp_cntrl(void *control, float target)
{
    return GAMEUTIL_is_nearly_equal_zero(
        GAMEUTIL_get_difference_value(*(int *)((char *)control + 0x14),
                                      *(float *)((char *)control + 0x1C), target),
        *(float *)((char *)control + 0x10) * 3.0f);
}

void constructor_double_spring_interp_cntrl3D(char *p, float a, float b)
{
    float *x = (float *)(p + 0x14);
    float *y = (float *)(p + 0x20);
    int *z = (int *)(p + 0x30);
    int i;

    for (i = 0; i < 3; i++) {
        x[i] = 0.0f;
        y[i] = 0.0f;
        z[i] = 0;
    }
    set_param_double_spring_interp_common(p, 2.0f, -1.0f, 1.0f, -1.0f);
    *(float *)(p + 0x10) = a;
    *(float *)(p + 0x3C) = b;
    *(float *)(p + 0x2C) = b;
}

void set_rot_radi_value_flag_double_spring_interp_cntrl3D(char *p, int a1, int a2, int a3)
{
    *(int *)(p + 0x14) = a1;
    *(int *)(p + 0x18) = a2;
    *(int *)(p + 0x1C) = a3;
}

float *reset_double_spring_interp_cntrl3D(char *p, float *v)
{
    float *b = (float *)(p + 0x20);
    float *a = (float *)(p + 0x30);
    int i;
    for (i = 0; i < 3; i++) {
        float f = v[i];
        a[i] = f;
        b[i] = f;
    }
    return a;
}

float *doit_double_spring_interp_cntrl3D(char *p, float *target, int reset, float rate)
{
    float *mid;
    float *vel;
    float *out;

    if (reset == 1) {
        return reset_double_spring_interp_cntrl3D_inline(p, target);
    }
    mid = (float *)(p + 0x20);
    vel = (float *)(p + 0x14);
    out = (float *)(p + 0x30);
    GAMEUTIL_get_spring_interpolate_value3D_extend_ffi(*(float *)(p + 0x0), *(float *)(p + 0x4), *(float *)(p + 0x10), mid, mid, target, vel, rate);
    GAMEUTIL_get_spring_interpolate_value3D_extend_ffi(*(float *)(p + 0x8), *(float *)(p + 0xC), *(float *)(p + 0x10), out, out, mid, vel, rate);
    return out;
}

int is_reach_src_value_double_spring_interp_cntrl3D(void *control, float *target)
{
    char *state = control;
    int *mode = (int *)(state + 0x14);
    float *value = (float *)(state + 0x30);
    int i = 0;
    int reached = 1;
    do {
        float a = *value++;
        float b = *target++;
        int m = *mode++;
        float difference = GAMEUTIL_get_difference_value(m, a, b);
        if (!GAMEUTIL_is_nearly_equal_zero(difference, *(float *)(state + 0x10) * 3.0f)) {
            reached = 0;
            break;
        }
    } while (++i < 3);
    return reached;
}

void constructor_aim_angle_interp_cntrl(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0)) = arg1;
    (*(float *)((char *)(arg0) + 4)) = 4.0f;
    (*(float *)((char *)(arg0) + 8)) = 1.5707963f;
    (*(int *)((char *)(arg0) + 0xC)) = 0;
}

float reset_aim_angle_interp_cntrl(char *p, float f)
{
    *(float *)(p + 0xC) = f;
    return f;
}

static float func_000097E0(int, float, float, float, float, float, float);
static float func_000099A0(float, float, float, float, float, float);
float doit_aim_angle_interp_cntrl(AimAngleControl *state, int force,
                                  float target, float delta, float parameter)
{
    if (force == 1 || state->rate < 0.0f || state->maximum < 0.0f) {
        state->current = target;
    } else {
        switch ((unsigned int)state->mode) {
        case 0:
        case 1:
            state->current = func_000097E0(state->mode, state->current, target,
                delta, state->rate, state->maximum, parameter);
            break;
        case 2:
            state->current = func_000099A0(state->current, target, delta,
                state->rate, state->maximum, parameter);
            break;
        }
    }
    return state->current;
}

/* Eases an aim yaw towards the target, with the step scaled by rate * parameter and the result
   clamped to maximum * parameter. Register pins put diff, v and step where the Original has them;
   step * |diff / step| goes through a laundered $f0 temporary, and the -diff compare reads a copy
   of the unscaled step pinned to $f2. */
static float func_000097E0(int mode, float cur, float target, float delta, float rate, float maximum, float parameter)
{
    float out = cur;
    register float diff __asm__("$f20") = 0.0f;
    register float v __asm__("$f21") = diff;
    float d, a, nd;
    register float step __asm__("$f12");
    register float cp __asm__("$f2");
    d = 0.0f - GAMEUTIL_get_move_radi_from_yaw1_to_yaw2_extend(0, mode == 1, cur, target);
    nd = -diff;
    if (diff < d) diff = d - diff;
    else if (d < nd) diff = d - nd;
    if (!GAMEUTIL_is_nearly_equal_zero(diff, 0.0001f)) {
        step = -diff;
        cp = step;
        if (0.0f <= rate) step = step * (rate * parameter);
        a = step;
        if (step < 0.0f) a = -step;
        if (diff < 0.0f ? cp < a : diff < a) {
            if (step != 0.0f) {
                a = diff / step;
                if (a < 0.0f) a = -a;
                {
                    register float t __asm__("$f0") = step * a;
                    __asm__("" : "+f"(t));
                    step = t;
                }
            }
        }
        v += step;
    }
    if (0.0f < maximum) {
        float lim = maximum * parameter;
        if (0.0f <= v) {
            if (lim < v) v = lim;
        } else if (lim < -v) v = -lim;
    }
    out = GAMEUTIL_increase_yaw(0, cur, v);
    GAMEUTIL_is_reach_aim_yaw_angle(&out, cur, out, target);
    return out;
}

/* The pitch counterpart of func_000097E0, clamped to +-85 degrees by
   GAMEUTIL_near_to_aim_pitch_angle. */
static float func_000099A0(float cur, float target, float delta, float rate, float maximum, float parameter)
{
    float out = cur;
    float v, diff, d, a, nd;
    register float step __asm__("$f12");
    register float cp __asm__("$f2");
    d = 0.0f - GAMEUTIL_get_difference_pitch_and_pitch(cur, target);
    { float z = 0.0f; nd = -z; v = z; }
    if (v < d) diff = d - v;
    else if (d < nd) diff = d - nd;
    else diff = v;
    if (!GAMEUTIL_is_nearly_equal_zero(diff, 0.0001f)) {
        step = -diff;
        cp = step;
        if (0.0f <= rate) step = step * (rate * parameter);
        a = step;
        if (step < 0.0f) a = -step;
        if (diff < 0.0f ? cp < a : diff < a) {
            if (step != 0.0f) {
                a = diff / step;
                if (a < 0.0f) a = -a;
                {
                    register float t __asm__("$f0") = step * a;
                    __asm__("" : "+f"(t));
                    step = t;
                }
            }
        }
        v += step;
    }
    if (0.0f < maximum) {
        float lim = maximum * parameter;
        if (0.0f <= v) {
            if (lim < v) v = lim;
        } else if (lim < -v) v = -lim;
    }
    GAMEUTIL_near_to_aim_pitch_angle(&out, 0, 0, cur, v, target, 1.48352981f, -1.48352981f);
    return out;
}

void set_interp_param_aim_angle_interp_cntrl(char *p, float f1, float f2)
{
    *(float *)(p + 0x4) = f1;
    *(float *)(p + 0x8) = f2;
}
