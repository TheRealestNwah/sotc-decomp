#include "gamecore/camera_slope_cntrl.h"

typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef union {
    char *p;
    float f;
} Word;

typedef union {
    struct {
        float x, y, z, w;
    };
    s128 q;
} Vec;

typedef struct {
    char pad[0x40];
    Vec pos;
} Hit;

typedef struct {
    char pad0[0xE0];
    float xE0;
    float xE4;
    char padE8[4];
    float xEC;
    float xF0;
    float xF4;
    float xF8;
} CamLimit;

typedef struct {
    char pad0[0x20];
    float x20;
    float x24;
    float x28;
    float x2C;
    float x30;
    char pad34[4];
    float x38;
    char pad3C[0x1E8 - 0x3C];
    float x1E8;
    float x1EC;
    float x1F0;
} CamYaw;

extern s128 ZeroPoint;
extern float RO_00181044;
extern void *CAM_get_target_obj(void *);
extern float GAMEUTIL_get_object_move_noise(void *);
extern void GAMEUTIL_set_parameter_col_plane_info_filter(char *, float, float);
extern void GAMEUTIL_doit_col_plane_info_filter(char *, char *, float);
extern void set_param_double_spring_interp_common(char *, float, float, float, float);
extern void doit_double_spring_interp_cntrl(char *, int, float, float);
extern int is_cliff_rise_ok_camera_place_status(void *, void *);
extern int is_cliff_rise_delay_camera_place_status(void *);
extern float GetPlaneSlopeDegree(void *);
extern void *CAM_get_target_riding_obj(void *);
extern int player_collision_check_direct(void *, void *, void *, void *, void *, int);
extern float iosGetTanf(float);
extern float iosGetATanfExact(float);
extern void constructor_double_spring_interp_cntrl(char *, float);
extern void GAMEUTIL_constructor_col_plane_info_filter(char *);
extern float GAMEUTIL_get_yaw_by_direction(void *arg0);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float a, float b);
extern void GAMEUTIL_get_direction_by_yaw(void *out, float yaw);
extern float iosGetACosfExact(float);
extern int player_collision_check_direct_water_surface_plus(void *, void *, void *, void *, void *, int);

static void reset_cliff_rise_probe(void *p);
static void probe_cliff_rise(char *p, char *cam, Vec *dir, void *c, float dt);
static void update_slope_pitch(CamYaw *p, CamLimit **lp);
static void update_cliff_rise_slope(char *p, void *a, void *dir, void *c, float f);
static void update_ground_slope(char *a, Word *b, void *c);
static float get_ground_slope_angle(void *p);
static float get_slope_facing_ratio(void *a, void *b);
static int check_probe_collision(void *a, void *b, void *c, char *cam, void *e);
static float get_scaled_excess_angle(float a, float b, float c);
static float snap_angle_to_step(float ref, float val, float step);

#define I(o) (*(int *)((char *)p + (o)))

#define F(o) (*(float *)((char *)p + (o)))

#define Q(o) (*(s128 *)((char *)p + (o)))

#define V(o) (*(s128 *)(p + (o)))

#define SUB(o, a, b)                                                                     \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                           \
                         "lqc2 vf6, 0x0(%2)\n"                                           \
                         "vsub.xyz vf5, vf5, vf6\n"                                      \
                         "sqc2 vf5, 0x0(%0)\n"                                           \
                         :                                                               \
                         : "r"(o), "r"(a), "r"(b)                                        \
                         : "memory")

#define ADD(o, a, b)                                                                     \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                           \
                         "lqc2 vf6, 0x0(%2)\n"                                           \
                         "vadd.xyz vf5, vf5, vf6\n"                                      \
                         "sqc2 vf5, 0x0(%0)\n"                                           \
                         :                                                               \
                         : "r"(o), "r"(a), "r"(b)                                        \
                         : "memory")

#define SCALE(o, a, s)                                                                   \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                           \
                         "qmtc2 %2, vf6\n"                                               \
                         "vmulx.xyz vf5, vf5, vf6x\n"                                    \
                         "sqc2 vf5, 0x0(%0)\n"                                           \
                         :                                                               \
                         : "r"(o), "r"(a), "r"(s)                                        \
                         : "memory")

#define LERP(o, a, b, t)                                                                 \
    __asm__ __volatile__("mfc1 $8, %3\n" "qmtc2 $8, vf7\n"                                               \
                         "lqc2 vf5, 0x0(%1)\n"                                           \
                         "lqc2 vf6, 0x0(%2)\n"                                           \
                         "vsubx.w vf8, vf0, vf7x\n"                                      \
                         "vmulax.xyz ACC, vf5, vf7x\n"                                   \
                         "vmaddw.xyz vf5, vf6, vf8w\n"                                   \
                         "sqc2 vf5, 0x0(%0)\n"                                           \
                         :                                                               \
                         : "r"(o), "r"(a), "r"(b), "f"(t)                                \
                         : "$8", "memory")

#define DISTXZ(r, a, b)                                                                  \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                           \
                         "lqc2 vf6, 0x0(%2)\n"                                           \
                         "vsub.xyzw vf7, vf5, vf6\n"                                     \
                         "vmul.xz vf7, vf7, vf7\n"                                       \
                         "vaddz.x vf7, vf7, vf7z\n"                                      \
                         "vsqrt Q, vf7x\n"                                               \
                         "vwaitq\n"                                                      \
                         "cfc2 $2, $vi22\n"                                              \
                         "mtc1 $2, %0\n"                                                 \
                         : "=f"(r)                                                       \
                         : "r"(a), "r"(b)                                                \
                         : "$2")

#define LENGTH(r, a)                                                                     \
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"                                           \
                         "vmul.xyz vf7, vf7, vf7\n"                                      \
                         "vmulax.w ACC, vf0, vf7x\n"                                     \
                         "vmadday.w ACC, vf0, vf7y\n"                                    \
                         "vmaddz.w vf7, vf0, vf7z\n"                                     \
                         "vsqrt Q, vf7w\n"                                               \
                         "vwaitq\n"                                                      \
                         "cfc2 $2, $vi22\n"                                              \
                         "mtc1 $2, %0\n"                                                 \
                         : "=f"(r)                                                       \
                         : "r"(a)                                                        \
                         : "$2")

static inline void vecNormalize(void *v)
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

static inline void vecNormalizeTo(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) : "memory");
}

static inline int curStatus(char *sm)
{
    return *(int *)(sm + 8);
}

static void reset_cliff_rise_probe(void *p)
{
    I(0x140) = 0;
    I(0x144) = 0;
    F(0x148) = 3.4028235e38f;
    I(0x14C) = 0;
    I(0x150) = 0;
    Q(0x160) = ZeroPoint;
    I(0x170) = 0;
    I(0x174) = 0;
    Q(0x180) = ZeroPoint;
    Q(0x190) = ZeroPoint;
    Q(0x1A0) = ZeroPoint;
    Q(0x1B0) = ZeroPoint;
    I(0x1C0) = 0;
    Q(0x1D0) = ZeroPoint;
    I(0x1E0) = 0;
    I(0x1E4) = 0;
    I(0x1E8) = 0;
    F(0x1EC) = 1.0f;
    I(0x1F0) = 0;
    F(0x1F8) = 1.0f;
    F(0x1F4) = 1.0f;
    I(0x1FC) = 5;
    Q(0x200) = ZeroPoint;
    Q(0x210) = ZeroPoint;
    I(0x220) = 0;
    Q(0x230) = ZeroPoint;
    Q(0x240) = ZeroPoint;
    Q(0x250) = ZeroPoint;
    I(0x260) = 0;
    Q(0x270) = ZeroPoint;
}

void CAM_doit_slope_cntrl(char *w, char *cam, int mode, float dt)
{
    Vec4 dir;
    void *obj;
    char *p;

    obj = CAM_get_target_obj(cam + 0x23C);
    dir.q = *(s128 *)(cam + 0xC0);
    dir.f[1] = 0.0f;
    vecNormalize(&dir);
    GAMEUTIL_set_parameter_col_plane_info_filter(w + 0x40, GAMEUTIL_get_object_move_noise(obj), 0.5f);
    GAMEUTIL_set_parameter_col_plane_info_filter(w + 0xC0, GAMEUTIL_get_object_move_noise(obj), 0.5f);
    GAMEUTIL_doit_col_plane_info_filter(w + 0x40, cam + 0x1440, dt);
    GAMEUTIL_doit_col_plane_info_filter(w + 0xC0, cam + 0x1440, dt);
    update_cliff_rise_slope(w, cam, dir.f, mode, dt);
    update_ground_slope(w, cam, dir.f);
    update_slope_pitch(w, cam);
    p = *(char **)cam;
    set_param_double_spring_interp_common(w, *(float *)(p + 0xD4), *(float *)(p + 0xDC), *(float *)(p + 0xD8), -1.0f);
    doit_double_spring_interp_cntrl(w, 0, *(float *)(w + 0x38), dt);
}

/* Cliff-rise camera probe: a state machine on p+0x140. State 0 copies the cliff-rise parameters (angles
 * converted to radians, distances scaled by 0.6 while delayed) and casts a probe forward from the
 * target position; state 1 steps along the probe, ray-casting downward at 60 degrees through
 * check_probe_collision and keeping the steepest rise angle; state 2 casts toward the highest hit to find the
 * camera point and its weight; state 3 checks the step beyond it. States 4 and 5 publish the result to
 * p+0x160 and arm the hold timer at p+0x150. The step count at prm+0x114 is read through an int/float
 * union so gcc keeps it after the float copies, and LERP moves its factor through $t0 inside the asm. */
static void probe_cliff_rise(char *p, char *cam, Vec *dir, void *c, float dt)
{
    Hit hit;
    Vec b;
    Vec a;
    Vec t;
    Vec u;
    int ok;
    int s;
    int done;
    int fail;
    int n;
    int r;
    char *q;
    char *prm;
    float d;
    float h;
    float e;
    float lo;
    float k;

    ok = is_cliff_rise_ok_camera_place_status(cam + 0x1270, cam);
    if (ok == 1) {
        s = I(0x140);
        done = 0;
        if (s == 0) {
            q = p + 0xC0;
            if (*(int *)(q + 8) == 1) {
                if (GetPlaneSlopeDegree(p + 0xE0) <= 80.0f) {
                    prm = *(char **)cam;
                    k = 0.0174532925f;
                    F(0x1E8) = *(float *)(prm + 0x100) * k;
                    F(0x1EC) = *(float *)(prm + 0x104);
                    F(0x1F0) = *(float *)(prm + 0x108) * k;
                    F(0x1F4) = *(float *)(prm + 0x10C);
                    F(0x1F8) = *(float *)(prm + 0x110);
                    I(0x1FC) = ((union { int i; float f; } *)(prm + 0x114))->i;
                    if (is_cliff_rise_delay_camera_place_status(cam + 0x1270) == 1) {
                        F(0x1F4) = F(0x1F4) * 0.6f;
                        F(0x1F8) = F(0x1F8) * 0.6f;
                    }
                    V(0x180) = *(s128 *)(q + 0x40);
                    SCALE(&t, dir, F(0x1F4));
                    ADD(p + 0x190, p + 0x180, &t);
                    if (player_collision_check_direct(&hit, p + 0x180, p + 0x190, c, CAM_get_target_riding_obj(cam + 0x23C), 1) == 1)
                        LERP(p + 0x190, &hit.pos, p + 0x180, 0.95f);
                    I(0x140) = 1;
                    V(0x1A0) = *(s128 *)(q + 0x30);
                    I(0x144) = 0;
                    F(0x1C0) = 0.0f;
                } else {
                    reset_cliff_rise_probe(p);
                }
            }
        } else if (s == 1) {
            n = I(0x144);
            fail = 0;
            if (n < I(0x1FC)) {
                SUB(&u, p + 0x190, p + 0x180);
                SCALE(&u, &u, (float)(I(0x144) + 1) / (float)I(0x1FC));
                ADD(&a, p + 0x180, &u);
                DISTXZ(d, p + 0x180, &a);
                k = iosGetTanf(1.04719755f);
                b.q = a.q;
                b.y = F(0x1A4) - d * k;
                if (check_probe_collision(&hit, &a, &b, cam, c) == 1) {
                    h = F(0x1A4) - hit.pos.y;
                    if (0.0f < h) {
                        float at = iosGetATanfExact(h / d);
                        if (F(0x1C0) < at) {
                            F(0x1C0) = at;
                            V(0x1B0) = hit.pos.q;
                        }
                    }
                    V(0x230) = hit.pos.q;
                    I(0x220) = 1;
                } else {
                    fail = 1;
                    F(0x1C0) = 1.04719755f;
                    V(0x1B0) = b.q;
                    I(0x220) = 0;
                }
                V(0x210) = b.q;
                V(0x200) = a.q;
                I(0x144) = I(0x144) + 1;
                n = I(0x144);
            }
            if (n >= I(0x1FC))
                fail = 1;
            if (fail == 1) {
                if (F(0x1C0) > F(0x1E8))
                    I(0x140) = 2;
                else
                    I(0x140) = 5;
            }
        } else if (s == 2) {
            b.q = V(0x1A0);
            b.y = b.y - 0.1f;
            a.q = V(0x1B0);
            {
                float tn = iosGetTanf(F(0x1E8));
                float dd;
                DISTXZ(dd, p + 0x1A0, p + 0x1B0);
                a.y = F(0x1A4) - tn * dd - 0.1f;
            }
            if (player_collision_check_direct(&hit, &a, &b, c, CAM_get_target_riding_obj(cam + 0x23C), 1) == 1) {
                V(0x1D0) = hit.pos.q;
            } else {
                SUB(&t, &b, &a);
                SCALE(&t, &t, 0.99f);
                ADD(p + 0x1D0, &a, &t);
            }
            {
                float dd;
                DISTXZ(dd, p + 0x1A0, p + 0x1D0);
                lo = F(0x1F8);
                if (dd <= lo)
                    F(0x1E0) = 1.0f;
                else
                    F(0x1E0) = 1.0f - (dd - lo) / (F(0x1F4) - lo);
            }
            F(0x1E4) = F(0x1C0);
            I(0x140) = 3;
            V(0x240) = a.q;
            V(0x250) = b.q;
            I(0x260) = 1;
            V(0x270) = V(0x1D0);
        } else if (s == 3) {
            e = F(0x1F4) / (float)I(0x1FC);
            SUB(&t, p + 0x1B0, p + 0x1A0);
            t.y = 0.0f;
            {
                float ln;
                LENGTH(ln, &t);
                SCALE(&t, &t, e / ln);
            }
            ADD(&b, p + 0x1D0, &t);
            b.y = b.y - iosGetTanf(F(0x1E8)) * e;
            r = player_collision_check_direct(&hit, p + 0x1D0, &b, c, CAM_get_target_riding_obj(cam + 0x23C), 1);
            if (r == 1) {
                I(0x140) = 5;
                I(0x2A0) = r;
                V(0x2B0) = hit.pos.q;
            } else {
                I(0x2A0) = 0;
                I(0x140) = 4;
            }
            V(0x280) = V(0x1D0);
            V(0x290) = b.q;
        }
        s = I(0x140);
        if (s == 4) {
            done = 1;
        } else if (s == 5) {
            done = 1;
            V(0x1D0) = ZeroPoint;
            F(0x1E0) = 0.0f;
            F(0x1E4) = 0.0f;
        }
        if (done == 1) {
            I(0x14C) = 1;
            V(0x160) = V(0x1D0);
            F(0x170) = F(0x1E0);
            F(0x174) = F(0x1E4);
            F(0x150) = 0.0f;
            I(0x140) = 0;
        } else if (I(0x14C) == 1) {
            F(0x150) = F(0x150) + dt;
            if (1.0f <= F(0x150)) {
                I(0x14C) = 0;
                F(0x150) = 0.0f;
            }
        } else {
            F(0x150) = 0.0f;
        }
    } else {
        reset_cliff_rise_probe(p);
    }
}

static void update_slope_pitch(CamYaw *p, CamLimit **lp)
{
    CamLimit *l = *lp;
    float t;
    float c;
    float z = 0.0f;
    float k;

    t = get_scaled_excess_angle(p->x2C, p->x1E8, p->x1EC);
    p->x30 = snap_angle_to_step(p->x30, t, p->x1F0);
    if (p->x28 >= z)
        c = l->xF0;
    else
        c = l->xF4;
    k = 0.017453293f;
    t = get_scaled_excess_angle(p->x20, l->xEC * k, c);
    p->x24 = snap_angle_to_step(p->x24, p->x28 * t, l->xF8 * k);
    p->x38 = p->x30 + p->x24;
    if (l->xE0 * k < p->x38)
        p->x38 = l->xE0 * k;
    if (p->x38 < l->xE4 * k)
        p->x38 = l->xE4 * k;
}

void CAM_reset_slope_cntrl(char *c)
{
    constructor_double_spring_interp_cntrl(c, 0.0001f);
    *(int *)(c + 0x20) = 0;
    *(int *)(c + 0x24) = 0;
    *(int *)(c + 0x28) = 0;
    *(int *)(c + 0x2C) = 0;
    *(int *)(c + 0x30) = 0;
    *(int *)(c + 0x34) = 0;
    *(int *)(c + 0x38) = 0;
    GAMEUTIL_constructor_col_plane_info_filter(c + 0x40);
    GAMEUTIL_constructor_col_plane_info_filter(c + 0xC0);
    reset_cliff_rise_probe(c);
}

float CAM_get_interp_slope_pitch_ofst(void *arg0)
{
    return -(*(float *)((char *)(arg0) + 0x1C));
}

static void update_cliff_rise_slope(char *p, void *a, void *dir, void *c, float f)
{
    float dirv[4] __attribute__((aligned(16)));
    float yaw = GAMEUTIL_get_yaw_by_direction(dir);
    float cur = *(float *)(p + 0x148);

    if (cur == RO_00181044 || GAMEUTIL_get_difference_yaw_and_yaw(cur, yaw) >= 0.0523598753f)
        *(float *)(p + 0x148) = yaw;
    GAMEUTIL_get_direction_by_yaw(dirv, *(float *)(p + 0x148));
    *(int *)(p + 0x2C) = 0;
    *(int *)(p + 0x34) = 0;
    probe_cliff_rise(p, a, dir, c, f);
    if (*(int *)(p + 0x14C) == 1) {
        *(float *)(p + 0x2C) = *(float *)(p + 0x174);
        *(float *)(p + 0x34) = *(float *)(p + 0x170);
    }
}

static void update_ground_slope(char *a, Word *b, void *c)
{
    char *sm = a + 0x40;

    *(float *)(a + 0x20) = 0.0f;
    *(float *)(a + 0x28) = 0.0f;
    if (*(int *)(b->p + 0xE8) == 1 && curStatus(sm) == 1) {
        Vec4 *dir = (Vec4 *)(a + 0x60);
        float d = get_ground_slope_angle(dir);

        *(float *)(a + 0x20) = d;
        if (0.0f < d && d <= 1.39626348f) {
            Vec4 v;

            v.q = dir->q;
            v.f[1] = 0.0f;
            vecNormalizeTo(v.f, v.f);
            *(float *)(a + 0x28) = get_slope_facing_ratio(&v, c);
        }
    }
}

static float get_ground_slope_angle(void *p)
{
    return GetPlaneSlopeDegree(p) * 0.017453293f;
}

static float get_slope_facing_ratio(void *a, void *b)
{
    float dot;

    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         ".set reorder\n"
                         : "=r"(dot) : "r"(a), "r"(b));
    return (1.5707963f - iosGetACosfExact(dot)) / 1.5707963f;
}

static int check_probe_collision(void *a, void *b, void *c, char *cam, void *e)
{
    return player_collision_check_direct_water_surface_plus(a, b, c, e, CAM_get_target_riding_obj(cam + 0x23C), 1);
}

static float get_scaled_excess_angle(float a, float b, float c)
{
    a -= b;
    if (a < 0.0f)
        a = 0.0f;
    return c * a;
}

static float snap_angle_to_step(float ref, float val, float step)
{
    float q;
    float base;
    float ret;
    int n;

    ret = val;
    if (step != 0.0f) {
        q = ref / step;
        n = q;
        if (q - (float)n <= 0.5f) {
            base = step * (float)n;
        } else {
            base = step * (float)(n + 1);
        }
        ret = base + (float)(int)((val - base) / step) * step;
    }
    return ret;
}
