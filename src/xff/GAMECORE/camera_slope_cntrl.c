#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "vu0.h"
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
#ifdef TARGET_PC
#define doit_double_spring_interp_cntrl(a0, a1, a2, a3) \
    ((float (*)(int, int, float, float))doit_double_spring_interp_cntrl)(a0, a1, a2, a3)
#endif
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
static void probe_cliff_rise(SlopeCntrl *p, CameraWork *cam, Vec *dir, void *c, float dt);
static void update_slope_pitch(CamYaw *p, CamLimit **lp);
static void update_cliff_rise_slope(SlopeCntrl *p, void *a, void *dir, void *c, float f);
static void update_ground_slope(SlopeCntrl *a, Word *b, void *c);
static float get_ground_slope_angle(void *p);
static float get_slope_facing_ratio(void *a, void *b);
static int check_probe_collision(void *a, void *b, void *c, CameraWork *cam, void *e);
static float get_scaled_excess_angle(float a, float b, float c);
static float snap_angle_to_step(float ref, float val, float step);

static inline int curStatus(char *sm)
{
    return *(int *)(sm + 8);
}

static void reset_cliff_rise_probe(void *p)
{
    *(int *)((char *)p + 0x140) = 0;
    *(int *)((char *)p + 0x144) = 0;
    *(float *)((char *)p + 0x148) = 3.4028235e38f;
    *(int *)((char *)p + 0x14C) = 0;
    *(int *)((char *)p + 0x150) = 0;
    *(s128 *)((char *)p + 0x160) = ZeroPoint;
    *(int *)((char *)p + 0x170) = 0;
    *(int *)((char *)p + 0x174) = 0;
    *(s128 *)((char *)p + 0x180) = ZeroPoint;
    *(s128 *)((char *)p + 0x190) = ZeroPoint;
    *(s128 *)((char *)p + 0x1A0) = ZeroPoint;
    *(s128 *)((char *)p + 0x1B0) = ZeroPoint;
    *(int *)((char *)p + 0x1C0) = 0;
    *(s128 *)((char *)p + 0x1D0) = ZeroPoint;
    *(int *)((char *)p + 0x1E0) = 0;
    *(int *)((char *)p + 0x1E4) = 0;
    *(int *)((char *)p + 0x1E8) = 0;
    *(float *)((char *)p + 0x1EC) = 1.0f;
    *(int *)((char *)p + 0x1F0) = 0;
    *(float *)((char *)p + 0x1F8) = 1.0f;
    *(float *)((char *)p + 0x1F4) = 1.0f;
    *(int *)((char *)p + 0x1FC) = 5;
    *(s128 *)((char *)p + 0x200) = ZeroPoint;
    *(s128 *)((char *)p + 0x210) = ZeroPoint;
    *(int *)((char *)p + 0x220) = 0;
    *(s128 *)((char *)p + 0x230) = ZeroPoint;
    *(s128 *)((char *)p + 0x240) = ZeroPoint;
    *(s128 *)((char *)p + 0x250) = ZeroPoint;
    *(int *)((char *)p + 0x260) = 0;
    *(s128 *)((char *)p + 0x270) = ZeroPoint;
}

void CAM_doit_slope_cntrl(SlopeCntrl *w, CameraWork *cam, int mode, float dt)
{
    Vec4 dir;
    void *obj;
    char *p;

    obj = CAM_get_target_obj(cam->target);
    dir.q = *(s128 *)((char *)cam + 0xC0);
    dir.f[1] = 0.0f;
    vu0_unit3(&dir);
    GAMEUTIL_set_parameter_col_plane_info_filter(w->x040, GAMEUTIL_get_object_move_noise(obj), 0.5f);
    GAMEUTIL_set_parameter_col_plane_info_filter(w->x0C0, GAMEUTIL_get_object_move_noise(obj), 0.5f);
    GAMEUTIL_doit_col_plane_info_filter(w->x040, cam->colPlane, dt);
    GAMEUTIL_doit_col_plane_info_filter(w->x0C0, cam->colPlane, dt);
    update_cliff_rise_slope(w, cam, dir.f, mode, dt);
    update_ground_slope(w, cam, dir.f);
    update_slope_pitch(w, cam);
    p = *(char **)cam;
    set_param_double_spring_interp_common(w, *(float *)(p + 0xD4), *(float *)(p + 0xDC), *(float *)(p + 0xD8), -1.0f);
    doit_double_spring_interp_cntrl(w, 0, w->x038, dt);
}

/* Cliff-rise camera probe: a state machine on p+0x140. State 0 copies the cliff-rise parameters (angles
 * converted to radians, distances scaled by 0.6 while delayed) and casts a probe forward from the
 * target position; state 1 steps along the probe, ray-casting downward at 60 degrees through
 * check_probe_collision and keeping the steepest rise angle; state 2 casts toward the highest hit to find the
 * camera point and its weight; state 3 checks the step beyond it. States 4 and 5 publish the result to
 * p+0x160 and arm the hold timer at p+0x150. The step count at prm+0x114 is read through an int/float
 * union so gcc keeps it after the float copies, and LERP moves its factor through $t0 inside the asm. */
static void probe_cliff_rise(SlopeCntrl *p, CameraWork *cam, Vec *dir, void *c, float dt)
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

    ok = is_cliff_rise_ok_camera_place_status(cam->placeStatus, cam);
    if (ok == 1) {
        s = p->x140;
        done = 0;
        if (s == 0) {
            q = p->x0C0;
            if (*(int *)(q + 8) == 1) {
                if (GetPlaneSlopeDegree(p->x0C0 + 0x20) <= 80.0f) {
                    prm = *(char **)cam;
                    k = 0.0174532925f;
                    p->x1E8 = *(float *)(prm + 0x100) * k;
                    p->x1EC = *(float *)(prm + 0x104);
                    p->x1F0 = *(float *)(prm + 0x108) * k;
                    p->x1F4 = *(float *)(prm + 0x10C);
                    p->x1F8 = *(float *)(prm + 0x110);
                    p->x1FC = ((union { int i; float f; } *)(prm + 0x114))->i;
                    if (is_cliff_rise_delay_camera_place_status(cam->placeStatus) == 1) {
                        p->x1F4 = p->x1F4 * 0.6f;
                        p->x1F8 = p->x1F8 * 0.6f;
                    }
                    p->x180.q = *(s128 *)(q + 0x40);
                    vu0_scale3(&t, dir, p->x1F4);
                    vu0_add3(p->x190, (char *)&p->x180, &t);
                    if (player_collision_check_direct(&hit, &p->x180, p->x190, c, CAM_get_target_riding_obj(cam->target), 1) == 1)
                        vu0_lerp3(p->x190, &hit.pos, (char *)&p->x180, 0.95f);
                    p->x140 = 1;
                    p->x1A0.q = *(s128 *)(q + 0x30);
                    p->x144 = 0;
                    p->x1C0 = 0.0f;
                } else {
                    reset_cliff_rise_probe(p);
                }
            }
        } else if (s == 1) {
            n = p->x144;
            fail = 0;
            if (n < p->x1FC) {
                vu0_sub3(&u, p->x190, (char *)&p->x180);
                vu0_scale3(&u, &u, (float)(p->x144 + 1) / (float)p->x1FC);
                vu0_add3(&a, (char *)&p->x180, &u);
                d = vu0_distXZ(&p->x180, &a);
                k = iosGetTanf(1.04719755f);
                b.q = a.q;
                b.y = p->x1A0.f[1] - d * k;
                if (check_probe_collision(&hit, &a, &b, cam, c) == 1) {
                    h = p->x1A0.f[1] - hit.pos.y;
                    if (0.0f < h) {
                        float at = iosGetATanfExact(h / d);
                        if (p->x1C0 < at) {
                            p->x1C0 = at;
                            p->x1B0.q = hit.pos.q;
                        }
                    }
                    p->x230.q = hit.pos.q;
                    p->x220 = 1;
                } else {
                    fail = 1;
                    p->x1C0 = 1.04719755f;
                    p->x1B0.q = b.q;
                    p->x220 = 0;
                }
                p->x210.q = b.q;
                p->x200.q = a.q;
                p->x144 = p->x144 + 1;
                n = p->x144;
            }
            if (n >= p->x1FC)
                fail = 1;
            if (fail == 1) {
                if (p->x1C0 > p->x1E8)
                    p->x140 = 2;
                else
                    p->x140 = 5;
            }
        } else if (s == 2) {
            b.q = p->x1A0.q;
            b.y = b.y - 0.1f;
            a.q = p->x1B0.q;
            {
                float tn = iosGetTanf(p->x1E8);
                float dd;
                dd = vu0_distXZ(&p->x1A0, &p->x1B0);
                a.y = p->x1A0.f[1] - tn * dd - 0.1f;
            }
            if (player_collision_check_direct(&hit, &a, &b, c, CAM_get_target_riding_obj(cam->target), 1) == 1) {
                p->x1D0.q = hit.pos.q;
            } else {
                vu0_sub3(&t, &b, &a);
                vu0_scale3(&t, &t, 0.99f);
                vu0_add3((char *)&p->x1D0, &a, &t);
            }
            {
                float dd;
                dd = vu0_distXZ(&p->x1A0, &p->x1D0);
                lo = p->x1F8;
                if (dd <= lo)
                    p->x1E0 = 1.0f;
                else
                    p->x1E0 = 1.0f - (dd - lo) / (p->x1F4 - lo);
            }
            p->x1E4 = p->x1C0;
            p->x140 = 3;
            p->x240.q = a.q;
            p->x250.q = b.q;
            p->x260 = 1;
            p->x270.q = p->x1D0.q;
        } else if (s == 3) {
            e = p->x1F4 / (float)p->x1FC;
            vu0_sub3(&t, (char *)&p->x1B0, (char *)&p->x1A0);
            t.y = 0.0f;
            {
                float ln;
                ln = vu0_length3(&t);
                vu0_scale3(&t, &t, e / ln);
            }
            vu0_add3(&b, (char *)&p->x1D0, &t);
            b.y = b.y - iosGetTanf(p->x1E8) * e;
            r = player_collision_check_direct(&hit, &p->x1D0, &b, c, CAM_get_target_riding_obj(cam->target), 1);
            if (r == 1) {
                p->x140 = 5;
                p->x2A0 = r;
                p->x2B0.q = hit.pos.q;
            } else {
                p->x2A0 = 0;
                p->x140 = 4;
            }
            p->x280.q = p->x1D0.q;
            p->x290.q = b.q;
        }
        s = p->x140;
        if (s == 4) {
            done = 1;
        } else if (s == 5) {
            done = 1;
            p->x1D0.q = ZeroPoint;
            p->x1E0 = 0.0f;
            p->x1E4 = 0.0f;
        }
        if (done == 1) {
            p->x14C = 1;
            p->x160.q = p->x1D0.q;
            p->x170 = p->x1E0;
            p->x174 = p->x1E4;
            p->x150 = 0.0f;
            p->x140 = 0;
        } else if (p->x14C == 1) {
            p->x150 = p->x150 + dt;
            if (1.0f <= p->x150) {
                p->x14C = 0;
                p->x150 = 0.0f;
            }
        } else {
            p->x150 = 0.0f;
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

void CAM_reset_slope_cntrl(SlopeCntrl *c)
{
    constructor_double_spring_interp_cntrl(c, 0.0001f);
    *(int *)&c->x020 = 0;
    c->x024 = 0;
    *(int *)&c->x028 = 0;
    c->x02C = 0;
    c->x030 = 0;
    c->x034 = 0;
    *(int *)&c->x038 = 0;
    GAMEUTIL_constructor_col_plane_info_filter(c->x040);
    GAMEUTIL_constructor_col_plane_info_filter(c->x0C0);
    reset_cliff_rise_probe(c);
}

float CAM_get_interp_slope_pitch_ofst(void *arg0)
{
    return -(*(float *)((char *)(arg0) + 0x1C));
}

static void update_cliff_rise_slope(SlopeCntrl *p, void *a, void *dir, void *c, float f)
{
    float dirv[4] __attribute__((aligned(16)));
    float yaw = GAMEUTIL_get_yaw_by_direction(dir);
    float cur = p->x148;

    if (cur == RO_00181044 || GAMEUTIL_get_difference_yaw_and_yaw(cur, yaw) >= 0.0523598753f)
        p->x148 = yaw;
    GAMEUTIL_get_direction_by_yaw(dirv, p->x148);
    p->x02C = 0;
    p->x034 = 0;
    probe_cliff_rise(p, a, dir, c, f);
    if (p->x14C == 1) {
        *(float *)&p->x02C = p->x174;
        *(float *)&p->x034 = p->x170;
    }
}

static void update_ground_slope(SlopeCntrl *a, Word *b, void *c)
{
    char *sm = a->x040;

    a->x020 = 0.0f;
    a->x028 = 0.0f;
    if (*(int *)(b->p + 0xE8) == 1 && curStatus(sm) == 1) {
        Vec4 *dir = (Vec4 *)(a->x060);
        float d = get_ground_slope_angle(dir);

        a->x020 = d;
        if (0.0f < d && d <= 1.39626348f) {
            Vec4 v;

            v.q = dir->q;
            v.f[1] = 0.0f;
            vu0_normalize3(v.f, v.f);
            a->x028 = get_slope_facing_ratio(&v, c);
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

#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        o0 = vu0_qmfc2(6);
        EE_OUT(dot, o0);
    }
#else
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
#endif
    return (1.5707963f - iosGetACosfExact(dot)) / 1.5707963f;
}

static int check_probe_collision(void *a, void *b, void *c, CameraWork *cam, void *e)
{
    return player_collision_check_direct_water_surface_plus(a, b, c, e, CAM_get_target_riding_obj(cam->target), 1);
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
