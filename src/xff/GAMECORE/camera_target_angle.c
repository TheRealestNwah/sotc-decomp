#include "gamecore/camera_target_angle.h"

typedef float Vec[4] __attribute__((aligned(16)));
typedef CameraAngleVector Vec4;

typedef struct {
    char pad0[0x30];
    float yaw;
    float pitch;
} Dir;

typedef struct {
    char pad0[0x23C];
    char riding[0x520 - 0x23C];
    Vec4 eye;
} Camera;

extern Vec4 ZUnitVector;
extern Vec4 ZeroPoint;
extern float GAMEUTIL_get_difference_pitch_and_pitch(float, float);
extern float GAMEUTIL_get_difference_yaw_and_yaw(float, float);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern float RO_00181048;
extern float get_mode_common_data_filter_base_dist_to_look_at(Camera *);
extern int CAM_act_ray_check_for_camera(void *, void *, void *, void *, int, void *);
extern int CAM_get_ground_contact_obj(void *);
extern int CAM_is_acting_view_cut_avoid_cntrl(void *);
extern int CAM_is_target_float(void *, int);
extern int CAM_is_visible_now_target_visibility(void *);
extern int GAMEUTIL_check_and_get_normalize_vector(float *, int, float *);
extern int GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(float *, float *, void *, void *, float, void *);
extern int GAMEUTIL_get_cur_status_status_manager(void *);
extern int GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, float *);
extern int GAMEUTIL_is_between_yaw_and_yaw(float, float, float);
extern int GAMEUTIL_is_boss_obj(int, int);
extern int GAMEUTIL_is_nearly_equal_pitch(float a, float b, float tol);
extern int GAMEUTIL_is_nearly_equal_yaw(float a, float b, float tol);
extern int get_cur_attr_camera_default_angle(void *);
extern int is_must_reach_normal_default_angle(char *, char *);
extern void *CAM_get_target_riding_obj(void *);
extern void CAM_act_warp_order_camera_warp_cntrl(void *);
extern void CAM_get_camera_position_by_look_at(void *, void *, void *, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern void GAMEUTIL_set_data_by_dynamics_collision_info(void *, void *, int);
extern void qsort(void *, unsigned int, unsigned int, int (*)(const void *, const void *));

static int func_000DB048(LostTarget *p);
static int func_000DB080(LostTarget *a, char *b);
static void func_000DB130(LostTarget *out, void *target, char *cam, void *coll, float yawDefault);
static void func_000DB2F8(Vec4 *out, float *yaw, float *pitch, float *from, float *to, float yawDefault);
static int func_000DB328(Vec4 *out, float *outYaw, float *outPitch, float *dir, float yawDefault);
static int func_000DB418(LostTarget *obj, Camera *cam, void *coll);
static int func_000DB558(float *yaw, float *pitch, LostTarget *t, char *cam);
static void func_000DB6C0(VisibleAngleManager *m, char *cam, void *coll);
static void func_000DBC18(int *count, VisibleAngleEntry **list, VisibleAngleManager *mgr);
static int func_000DBC88(int n, VisibleAngleEntry **items, VisibleAngleManager *mgr, char *cam);
static int func_000DBD88(float unused, float pitch, VisibleAngleEntry *pos, VisibleAngleManager *mgr, char *tgt);
static int func_000DBE70(const void *lhs, const void *rhs);

static inline void vecSub(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

/* The original inlines this calculation in func_000DB130. Wrapping the
   out-of-line copy in func_000DB328 changes its return register. */
static inline int calcDir(Vec4 *out, float *outYaw, float *outPitch, float *dir, float yawDefault)
{
    Vec4 n;
    float yaw;
    float pitch;

    if (GAMEUTIL_check_and_get_normalize_vector(n.f, 0, dir) == 1) {
        if (GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, n.f) == 0)
            yaw = yawDefault;
        if (pitch > 1.48352981f)
            pitch = 1.48352981f;
        if (pitch < -1.48352981f)
            pitch = -1.48352981f;
        GAMEUTIL_get_direction_by_yaw_pitch(n.f, yaw, pitch);
        out->q = n.q;
        *outYaw = yaw;
        *outPitch = pitch;
        return 1;
    }
    return 0;
}

static inline void vecScale(float *out, float *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float distSq(float *a, float *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void vecLerpI(float *out, float *a, float *b, int t)
{
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(t) : "memory");
}

static inline void clearEntry(VisibleAngleEntry *entry)
{
    entry->hit = 0;
    entry->pitch = 0.0f;
    entry->yaw = 0.0f;
    entry->elapsed = 0.0f;
    entry->p0.q = ZeroPoint.q;
    entry->p1.q = ZeroPoint.q;
}

void doit_camera_target_lost_angle(LostTarget *st, char *cam, char *tgt, void *coll)
{
    char *m = cam + 0x520;
    s128 hit[3];
    s128 col[6];

    if (*(int *)(m + 0x44) == 0) {
        if (st->state != 1 || *(int *)(tgt + 0x1360) != 1 || CAM_is_acting_view_cut_avoid_cntrl(cam + 0x16B0) == 0)
            st->state = 0;
        return;
    }
    if (func_000DB080(st, cam) == 1) {
        if (get_cur_attr_camera_default_angle(cam + 0x730) == 2 && func_000DB048(st) == 1)
            CAM_act_warp_order_camera_warp_cntrl(cam + 0x1840);
        st->state = 0;
        return;
    }
    if (is_must_reach_normal_default_angle(cam, tgt) == 0 && GAMEUTIL_get_cur_status_status_manager(cam + 0x554) == 0
        && *(int *)(m + 0x44) == 1) {
        func_000DB130(st, cam + 0x570, cam, coll, *(float *)(cam + 0x90));
        return;
    }
    if (st->state != 0) {
        void *ride = CAM_get_target_riding_obj(cam + 0x23C);
        if (CAM_act_ray_check_for_camera(hit, m, st->pos.f, coll, 0, ride) == 0) {
            GAMEUTIL_set_data_by_dynamics_collision_info(col, hit, 0);
            func_000DB130(st, col, cam, coll, st->yaw);
        } else {
            func_000DB2F8(&st->dir, &st->yaw, &st->pitch, st->pos.f, (float *)m, st->yaw);
        }
    }
}

void constructor_camera_target_lost_angle(LostTarget *p)
{
    p->state = 0;
    p->dir.q = ZUnitVector.q;
    p->yaw = p->pitch = 0.0f;
    p->pos.q = ZeroPoint.q;
}

int get_yaw_pitch_camera_target_lost_angle(float *yaw, float *pitch, LostTarget *t, char *cam, float y,
                                           float p)
{
    float tmp[4];

    *yaw = y;
    *pitch = p;
    if (t->state == 1) {
        func_000DB558(yaw, tmp, t, cam);
        return 1;
    }
    if (t->state == 2) {
        *yaw = t->yaw;
        if (t->pitch < *pitch)
            *pitch = t->pitch;
        return 1;
    }
    return 0;
}

int get_attr_camera_target_lost_angle(LostTarget *t)
{
    return t->state;
}

int is_exist_camera_target_lost_angle(LostTarget *t)
{
    return t->state != 0;
}

static int func_000DB048(LostTarget *p)
{
    if (p->state == 2 && p->pitch <= -1.0471975f) {
        return 1;
    }
    return 0;
}

static int func_000DB080(LostTarget *a, char *b)
{
    Dir *d;

    if (a->state != 0) {
        d = (Dir *)(b + 0x60);
        if (a->state == 1) {
            if (GAMEUTIL_get_difference_yaw_and_yaw(d->yaw, a->yaw) <= 0.034906585f) {
                return 1;
            }
        } else if (GAMEUTIL_get_difference_yaw_and_yaw(d->yaw, a->yaw) <= 0.034906585f
                   && GAMEUTIL_get_difference_pitch_and_pitch(d->pitch, a->pitch) <= 0.034906585f) {
            return 1;
        }
    }
    return 0;
}

static void func_000DB130(LostTarget *out, void *target, char *cam, void *coll, float yawDefault)
{
    Vec4 v;
    int r;
    int ok;

    if (GAMEUTIL_is_boss_obj(CAM_get_ground_contact_obj(cam + 0x23C), 1) == 1) {
        out->state = 0;
        return;
    }
    vecSub(v.f, (float *)(cam + 0x520), (float *)(cam + 0x530));
    if (*(int *)target == 2)
        vecSub(v.f, v.f, (float *)((char *)target + 0x50));
    ok = calcDir(&out->dir, &out->yaw, &out->pitch, v.f, yawDefault);
    if (ok == 1) {
        r = func_000DB418(out, (Camera *)cam, coll);
        if (r == 1) {
            if (CAM_is_target_float(cam + 0x23C, -1) == r)
                out->state = 2;
            else
                out->state = r;
        } else
            out->state = 0;
    } else
        out->state = 0;
}

static void func_000DB2F8(Vec4 *out, float *yaw, float *pitch, float *from, float *to, float yawDefault)
{
    float d[4] __attribute__((aligned(16)));

    vecSub(d, to, from);
    func_000DB328(out, yaw, pitch, d, yawDefault);
}

static int func_000DB328(Vec4 *out, float *outYaw, float *outPitch, float *dir, float yawDefault)
{
    Vec4 n;
    float yaw;
    float pitch;

    if (GAMEUTIL_check_and_get_normalize_vector(n.f, 0, dir) == 1) {
        if (GAMEUTIL_get_yaw_pitch_by_direction(&yaw, &pitch, n.f) == 0)
            yaw = yawDefault;
        if (pitch > 1.48352981f)
            pitch = 1.48352981f;
        if (pitch < -1.48352981f)
            pitch = -1.48352981f;
        GAMEUTIL_get_direction_by_yaw_pitch(n.f, yaw, pitch);
        out->q = n.q;
        *outYaw = yaw;
        *outPitch = pitch;
        return 1;
    }
    return 0;
}

static int func_000DB418(LostTarget *obj, Camera *cam, void *coll)
{
    struct { Vec4 pos; char pad10[0x20]; } hit;
    Vec4 target;
    Vec4 tmp;
    float f;
    float *eye = cam->eye.f;

    f = -get_mode_common_data_filter_base_dist_to_look_at(cam);
    vecScale(tmp.f, obj->dir.f, f);
    vecAdd(target.f, eye, tmp.f);
    if (CAM_act_ray_check_for_camera(&hit, eye, &target, coll, 0,
                                     CAM_get_target_riding_obj(cam->riding)) == 1) {
        obj->pos.q = target.q;
        return 1;
    }
    if (0.02f * 0.02f <= distSq(eye, hit.pos.f)) {
        vecScale(tmp.f, obj->dir.f, 0.01f);
        vecAdd(obj->pos.f, hit.pos.f, tmp.f);
        return 1;
    }
    return 0;
}

static int func_000DB558(float *yaw, float *pitch, LostTarget *t, char *cam)
{
    Vec pos;
    Vec mid;
    Vec v;
    float coef;
    float dist;
    float y;
    float p;
    char *c60;
    float *target = (float *)(cam + 0x520);
    float *look;

    if (t->state != 0) {
        c60 = cam + 0x60;
        vecScale(v, t->dir.f, -1.0f);
        vecAdd(pos, target, v);
        look = (float *)(cam + 0x70);
        GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(&coef, &dist, look, target, *(float *)(c60 + 0x38), pos);
        /* Keep the midpoint address in v1 across the two VU operations. */
        do {
            register int c8 __asm__("$8");
            float *mp = mid;

            /* Pass the coefficient bits to VU0 through t0. */
            __asm__("mfc1 %0, %1" : "=r"(c8) : "f"(coef));
            vecLerpI(mp, pos, target, c8);
            vecSub(v, look, mid);
        } while (0);
        {
            register float *v1 __asm__("$4") = v;
            register float *v2 __asm__("$6") = v;

            /* Leave a1 for the call delay slot. */
            __asm__ __volatile__("");
            if (GAMEUTIL_check_and_get_normalize_vector(v1, 0, v2) == 1) {
                GAMEUTIL_get_yaw_pitch_by_direction(&y, &p, v);
                if (1.48352981f < p)
                    p = 1.48352981f;
                if (p < -1.48352981f)
                    p = -1.48352981f;
                *yaw = y;
                *pitch = p;
                return 1;
            }
        }
    }
    return 0;
}

static void func_000DB6C0(VisibleAngleManager *m, char *cam, void *coll)
{
    Vec pos;
    Vec dir;
    char *c60 = cam + 0x60;
    char *target = cam + 0x520;
    float yaw = *(float *)(cam + 0xA94);
    float pitch = *(float *)(cam + 0xAA4);
    float d;
    VisibleAngleEntry *e;
    int n;
    int r;

    if (m->count >= m->max)
        m->count = 0;
    n = m->count;
    d = m->step * (float)((n + 2) / 2);
    if (n % 2 == 1)
        d = -d;
    yaw = GAMEUTIL_increase_yaw(0, yaw, d);
    GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw, pitch);
    CAM_get_camera_position_by_look_at(pos, dir, cam + 0x70, *(float *)(c60 + 0x38));
    /* Scale the slot before adding the manager base to preserve operand order. */
    e = (VisibleAngleEntry *)(m->count * sizeof(*e) + (int)m + 0x10);
    clearEntry(e);
    r = CAM_act_ray_check_for_camera(0, target, pos, coll, 0, CAM_get_target_riding_obj(cam + 0x23C));
    e->hit = r;
    if (r == 1) {
        e->yaw = yaw;
        e->pitch = pitch;
        e->elapsed = 0;
        e->p0.q = *(s128 *)target;
        /* Copy the camera position through v1 after storing the target. */
        __asm__ __volatile__("" ::: "memory");
        {
            register s128 x __asm__("$3") = *(s128 *)pos;
            e->p1.q = x;
        }
    }
    m->count++;
}

/* Select a neighbor in the sorted list, wrapping at either end. */
int begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(float *out1, float *out2,
                                                                      VisibleAngleManager *mgr, char *cam,
                                                                      float yaw, float pitch)
{
    VisibleAngleEntry *list[20];
    int n;
    float **po;
    int prev;
    float ref;
    register int cur asm("$17");
    int idx;
    int next;

    n = 0;
    /* Taking the address keeps out1 in the original stack slot. */
    po = &out1;
    ref = *(float *)(cam + 0xA94);
    **po = yaw;
    *out2 = pitch;
    func_000DBC18(&n, list, mgr);
    cur = func_000DBC88(n, list, mgr, cam);
    if (cur >= 0) {
        idx = cur;
        if (n != 1) {
            /* Keep the unwrapped right neighbor separate so the compiler
               computes prev first without swapping the two registers. */
            register int right asm("$18");

            prev = idx - 1;
            right = idx + 1;
            next = right;
            if (prev < 0)
                prev = n - 1;
            if (!(next < n))
                next = 0;
            if (prev == next) {
                idx = GAMEUTIL_is_between_yaw_and_yaw(ref, list[idx]->yaw, list[next]->yaw) != 1 ? next : idx;
            } else {
                VisibleAngleEntry **pc = &list[idx];
                idx = next;
                if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)->yaw, list[prev]->yaw) != 1) {
                    idx = prev;
                    if (GAMEUTIL_is_between_yaw_and_yaw(ref, (*pc)->yaw, list[next]->yaw) != 1) {
                        VisibleAngleEntry *previous = list[prev];
                        VisibleAngleEntry *center = *pc;
                        float d1, d2;

                        /* Keep the center pointer in v0 for the first comparison. */
                        __asm__("" : "+r"(center));
                        d1 = GAMEUTIL_get_difference_yaw_and_yaw(previous->yaw, center->yaw);
                        d2 = GAMEUTIL_get_difference_yaw_and_yaw(list[next]->yaw, (*pc)->yaw);
                        if (!(d1 < d2))
                            idx = next;
                    }
                }
            }
        }
        if (func_000DBD88(yaw, pitch, list[idx], mgr, cam) == 1) {
            *out1 = mgr->yaw;
            return 1;
        }
        {
            VisibleAngleEntry *p = list[idx];
            mgr->yaw = p->yaw;
            mgr->pitch = p->pitch;
            *out1 = mgr->yaw;
            mgr->active = 1;
        }
        return 1;
    }
    return 0;
}

int is_exist_camera_target_visible_angle(VisibleAngleEntry *entry)
{
    return entry->hit;
}

void constructor_camera_target_visible_angle_manager(VisibleAngleManager *p)
{
    reset_camera_target_visible_angle_manager(p);
    set_parameter_camera_target_visible_angle_manager(p, 0xF, 180.0f, 2.0f);
}

void set_parameter_camera_target_visible_angle_manager(VisibleAngleManager *m, int count, float degrees, float limit)
{
    m->max = count;
    if (count / 2 * 2 == count - 1) {
        m->max = count + 1;
    }
    if (m->max > 20) {
        m->max = 20;
    }
    m->limit = limit;
    m->angle = degrees * 0.0174532925f;
    m->step = m->angle / m->max;
}

void reset_camera_target_visible_angle_manager(VisibleAngleManager *mgr)
{
    VisibleAngleEntry *entry;
    int i;

    mgr->count = 0;
    entry = mgr->entries;
    for (i = 19; i >= 0; i--) {
        clearEntry(entry);
        entry++;
    }
    mgr->active = 0;
    mgr->yaw = mgr->pitch = 0.0f;
}

void doit_camera_target_visible_angle_manager(VisibleAngleManager *mgr, char *cam, void *unused, void *coll, float dt)
{
    VisibleAngleEntry *entry = mgr->entries;
    int i;
    int on = 1;

    for (i = 19; i >= 0; i--) {
        float lim = mgr->limit;

        if (entry->hit == on) {
            entry->elapsed += dt;
            if (lim <= entry->elapsed) {
                clearEntry(entry);
            }
        }
        entry++;
    }
    func_000DB6C0(mgr, cam, coll);
}

void end_get_yaw_pitch_camera_target_visible_angle_manager(VisibleAngleManager *mgr)
{
    mgr->active = 0;
}

static void func_000DBC18(int *count, VisibleAngleEntry **list, VisibleAngleManager *mgr)
{
    VisibleAngleEntry *p = mgr->entries;
    int i;

    *count = 0;
    for (i = 0; i < 20; i++, p++) {
        if (p->hit == 1) {
            list[*count] = p;
            (*count)++;
        }
    }
    qsort(list, *count, sizeof(*list), func_000DBE70);
}

static int func_000DBC88(int n, VisibleAngleEntry **items, VisibleAngleManager *mgr, char *cam)
{
    float best = RO_00181048;
    int idx = -1;
    float yaw = *(float *)(cam + 0xA94);
    int i;

    for (i = 0; i < n; i++) {
        float diff = GAMEUTIL_get_difference_yaw_and_yaw(items[i]->yaw, yaw);

        if (mgr->active == 1
            && GAMEUTIL_is_between_yaw_and_yaw(yaw, items[i]->yaw, mgr->yaw) == 1)
            diff += 0.0872664626f;
        if (diff < best) {
            best = diff;
            idx = i;
        }
    }
    return idx;
}

static int func_000DBD88(float unused, float pitch, VisibleAngleEntry *pos, VisibleAngleManager *mgr, char *tgt)
{
    Dir *ang;
    int r;

    if (mgr->active == 1) {
        ang = (Dir *)(tgt + 0x60);
        if (!CAM_is_visible_now_target_visibility(tgt + 0x520)) {
            r = GAMEUTIL_is_nearly_equal_yaw(mgr->yaw, ang->yaw, 0.034906585f);
            if (r == 1 && GAMEUTIL_is_nearly_equal_pitch(pitch, ang->pitch, 0.034906585f) == r) {
                return 0;
            }
        }
        if (GAMEUTIL_get_difference_yaw_and_yaw(pos->yaw, mgr->yaw) <= mgr->step * 1.2f) {
            return 1;
        }
    }
    return 0;
}

static int func_000DBE70(const void *lhs, const void *rhs)
{
    VisibleAngleEntry *const *a = lhs;
    VisibleAngleEntry *const *b = rhs;

    if ((*a)->yaw > (*b)->yaw) {
        return 1;
    }
    return -1;
}
