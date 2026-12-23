#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"
#include "vu0.h"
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
#ifdef TARGET_PC
#define GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(a0, a1, a2, a3, a4, a5) \
    ((int (*)(float, int, int, int, int, int))GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor)(a4, a0, a1, a2, a3, a5)
#endif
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

static int isLostTargetFarBelow(LostTarget *p);
static int isFacingLostTarget(LostTarget *a, char *b);
static void updateLostTarget(LostTarget *out, void *target, CameraWork *cam, void *coll, float yawDefault);
static void getYawPitchToPoint(Vec4 *out, float *yaw, float *pitch, float *from, float *to, float yawDefault);
static int getYawPitchOfVector(Vec4 *out, float *outYaw, float *outPitch, float *dir, float yawDefault);
static int checkLostTargetBlocked(LostTarget *obj, Camera *cam, void *coll);
static int getLostTargetAngles(float *yaw, float *pitch, LostTarget *t, CameraWork *cam);
static void scanVisibleAngles(VisibleAngleManager *m, CameraWork *cam, void *coll);
static void listVisibleAngles(int *count, VisibleAngleEntry **list, VisibleAngleManager *mgr);
static int findNearestVisibleAngle(int n, VisibleAngleEntry **items, VisibleAngleManager *mgr, CameraWork *cam);
static int isVisibleAngleUsable(float unused, float pitch, VisibleAngleEntry *pos, VisibleAngleManager *mgr, char *tgt);
static int compareVisibleAngleYaw(const void *lhs, const void *rhs);

/* The original inlines this calculation in updateLostTarget. Wrapping the
   out-of-line copy in getYawPitchOfVector changes its return register. */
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

static inline void vecLerpI(float *out, float *a, float *b, int t)
{
#ifdef TARGET_PC
    {
        EeReg o0 = EE_REG(out);
        EeReg o1 = EE_REG(a);
        EeReg o2 = EE_REG(b);
        EeReg o3 = EE_REG(t);
        vu0_qmtc2(7, o3);
        vu0_load(5, EE_ADDR(o1, 0x0));
        vu0_load(6, EE_ADDR(o2, 0x0));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
        vu0_store(EE_ADDR(o0, 0x0), 5);
    }
#else
    __asm__ __volatile__("qmtc2.ni %3, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "r"(t) : "memory");
#endif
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

void doit_camera_target_lost_angle(LostTarget *st, CameraWork *cam, GameCamera *tgt, void *coll)
{
    char *m = cam->visibility;
    s128 hit[3];
    s128 col[6];

    if (*(int *)(m + 0x44) == 0) {
        if (st->state != 1 || tgt->mode != 1 || CAM_is_acting_view_cut_avoid_cntrl(cam->viewCut) == 0)
            st->state = 0;
        return;
    }
    if (isFacingLostTarget(st, cam) == 1) {
        if (get_cur_attr_camera_default_angle(cam->defaultAngle) == 2 && isLostTargetFarBelow(st) == 1)
            CAM_act_warp_order_camera_warp_cntrl(cam->warp);
        st->state = 0;
        return;
    }
    if (is_must_reach_normal_default_angle(cam, tgt) == 0 && GAMEUTIL_get_cur_status_status_manager(cam->visibility + 0x34) == 0
        && *(int *)(m + 0x44) == 1) {
        updateLostTarget(st, cam->visibility + 0x50, cam, coll, *(float *)((char *)cam + 0x90));
        return;
    }
    if (st->state != 0) {
        void *ride = CAM_get_target_riding_obj(cam->target);
        if (CAM_act_ray_check_for_camera(hit, m, st->pos.f, coll, 0, ride) == 0) {
            GAMEUTIL_set_data_by_dynamics_collision_info(col, hit, 0);
            updateLostTarget(st, col, cam, coll, st->yaw);
        } else {
            getYawPitchToPoint(&st->dir, &st->yaw, &st->pitch, st->pos.f, (float *)m, st->yaw);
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
        getLostTargetAngles(yaw, tmp, t, cam);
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

static int isLostTargetFarBelow(LostTarget *p)
{
    if (p->state == 2 && p->pitch <= -1.0471975f) {
        return 1;
    }
    return 0;
}

static int isFacingLostTarget(LostTarget *a, char *b)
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

static void updateLostTarget(LostTarget *out, void *target, CameraWork *cam, void *coll, float yawDefault)
{
    Vec4 v;
    int r;
    int ok;

    if (GAMEUTIL_is_boss_obj(CAM_get_ground_contact_obj(cam->target), 1) == 1) {
        out->state = 0;
        return;
    }
    vu0_sub3(v.f, (float *)(cam->visibility), (float *)(cam->visibility + 0x10));
    if (*(int *)target == 2)
        vu0_sub3(v.f, v.f, (float *)((char *)target + 0x50));
    ok = calcDir(&out->dir, &out->yaw, &out->pitch, v.f, yawDefault);
    if (ok == 1) {
        r = checkLostTargetBlocked(out, (Camera *)cam, coll);
        if (r == 1) {
            if (CAM_is_target_float(cam->target, -1) == r)
                out->state = 2;
            else
                out->state = r;
        } else
            out->state = 0;
    } else
        out->state = 0;
}

static void getYawPitchToPoint(Vec4 *out, float *yaw, float *pitch, float *from, float *to, float yawDefault)
{
    float d[4] __attribute__((aligned(16)));

    vu0_sub3(d, to, from);
    getYawPitchOfVector(out, yaw, pitch, d, yawDefault);
}

static int getYawPitchOfVector(Vec4 *out, float *outYaw, float *outPitch, float *dir, float yawDefault)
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

static int checkLostTargetBlocked(LostTarget *obj, Camera *cam, void *coll)
{
    struct { Vec4 pos; char pad10[0x20]; } hit;
    Vec4 target;
    Vec4 tmp;
    float f;
    float *eye = cam->eye.f;

    f = -get_mode_common_data_filter_base_dist_to_look_at(cam);
    vu0_scale3(tmp.f, obj->dir.f, f);
    vu0_add3(target.f, eye, tmp.f);
    if (CAM_act_ray_check_for_camera(&hit, eye, &target, coll, 0,
                                     CAM_get_target_riding_obj(cam->riding)) == 1) {
        obj->pos.q = target.q;
        return 1;
    }
    if (0.02f * 0.02f <= vu0_distSq(eye, hit.pos.f)) {
        vu0_scale3(tmp.f, obj->dir.f, 0.01f);
        vu0_add3(obj->pos.f, hit.pos.f, tmp.f);
        return 1;
    }
    return 0;
}

static int getLostTargetAngles(float *yaw, float *pitch, LostTarget *t, CameraWork *cam)
{
    Vec pos;
    Vec mid;
    Vec v;
    float coef;
    float dist;
    float y;
    float p;
    char *c60;
    float *target = (float *)(cam->visibility);
    float *look;

    if (t->state != 0) {
        c60 = (char *)&cam->cur;
        vu0_scale3(v, t->dir.f, -1.0f);
        vu0_add3(pos, target, v);
        look = cam->cur.lookAt.f;
        GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(&coef, &dist, look, target, *(float *)(c60 + 0x38), pos);
        /* Keep the midpoint address in v1 across the two VU operations. */
        do {
            register int c8 REGPIN("$8");
            float *mp = mid;

            /* Pass the coefficient bits to VU0 through t0. */
#ifdef TARGET_PC
            {
                EeReg o0 = {{0}};
                EeReg o1 = EE_REG((float)(coef));
                o0 = o1;
                EE_OUT(c8, o0);
            }
#else
            __asm__("mfc1 %0, %1" : "=r"(c8) : "f"(coef));
#endif
            vecLerpI(mp, pos, target, c8);
            vu0_sub3(v, look, mid);
        } while (0);
        {
            register float *v1 REGPIN("$4") = v;
            register float *v2 REGPIN("$6") = v;

            /* Leave a1 for the call delay slot. */
            ASM_BARRIER_VOLATILE("");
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

static void scanVisibleAngles(VisibleAngleManager *m, CameraWork *cam, void *coll)
{
    Vec pos;
    Vec dir;
    char *c60 = (char *)&cam->cur;
    char *target = cam->visibility;
    float yaw = cam->xA94;
    float pitch = cam->xAA4;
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
    CAM_get_camera_position_by_look_at(pos, dir, (char *)&cam->cur.lookAt, *(float *)(c60 + 0x38));
    /* Scale the slot before adding the manager base to preserve operand order. */
    e = (VisibleAngleEntry *)(m->count * sizeof(*e) + (int)m + 0x10);
    clearEntry(e);
    r = CAM_act_ray_check_for_camera(0, target, pos, coll, 0, CAM_get_target_riding_obj(cam->target));
    e->hit = r;
    if (r == 1) {
        e->yaw = yaw;
        e->pitch = pitch;
        e->elapsed = 0;
        e->p0.q = *(s128 *)target;
        /* Copy the camera position through v1 after storing the target. */
        ASM_BARRIER_VOLATILE("" ::: "memory");
        {
            register s128 x REGPIN("$3") = *(s128 *)pos;
            e->p1.q = x;
        }
    }
    m->count++;
}

/* Select a neighbor in the sorted list, wrapping at either end. */
int begin_and_update_get_yaw_pitch_camera_target_visible_angle_manager(float *out1, float *out2,
                                                                      VisibleAngleManager *mgr, CameraWork *cam,
                                                                      float yaw, float pitch)
{
    VisibleAngleEntry *list[20];
    int n;
    float **po;
    int prev;
    float ref;
    register int cur REGPIN("$17");
    int idx;
    int next;

    n = 0;
    /* Taking the address keeps out1 in the original stack slot. */
    po = &out1;
    ref = cam->xA94;
    **po = yaw;
    *out2 = pitch;
    listVisibleAngles(&n, list, mgr);
    cur = findNearestVisibleAngle(n, list, mgr, cam);
    if (cur >= 0) {
        idx = cur;
        if (n != 1) {
            /* Keep the unwrapped right neighbor separate so the compiler
               computes prev first without swapping the two registers. */
            register int right REGPIN("$18");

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
                        ASM_BARRIER("" : "+r"(center));
                        d1 = GAMEUTIL_get_difference_yaw_and_yaw(previous->yaw, center->yaw);
                        d2 = GAMEUTIL_get_difference_yaw_and_yaw(list[next]->yaw, (*pc)->yaw);
                        if (!(d1 < d2))
                            idx = next;
                    }
                }
            }
        }
        if (isVisibleAngleUsable(yaw, pitch, list[idx], mgr, cam) == 1) {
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
    scanVisibleAngles(mgr, cam, coll);
}

void end_get_yaw_pitch_camera_target_visible_angle_manager(VisibleAngleManager *mgr)
{
    mgr->active = 0;
}

static void listVisibleAngles(int *count, VisibleAngleEntry **list, VisibleAngleManager *mgr)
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
    qsort(list, *count, sizeof(*list), compareVisibleAngleYaw);
}

static int findNearestVisibleAngle(int n, VisibleAngleEntry **items, VisibleAngleManager *mgr, CameraWork *cam)
{
    float best = RO_00181048;
    int idx = -1;
    float yaw = cam->xA94;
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

static int isVisibleAngleUsable(float unused, float pitch, VisibleAngleEntry *pos, VisibleAngleManager *mgr, char *tgt)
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

static int compareVisibleAngleYaw(const void *lhs, const void *rhs)
{
    VisibleAngleEntry *const *a = lhs;
    VisibleAngleEntry *const *b = rhs;

    if ((*a)->yaw > (*b)->yaw) {
        return 1;
    }
    return -1;
}
