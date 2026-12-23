#include "port.h"
#include "vu0.h"
#include "manager/neck_turn.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

extern void *DldSysUndefSymbol;
extern void doit_motion_ik_base(IkInterest *, void *, void *, float);
extern unsigned int *get_type_parameter_segment_motion_ik_base(IkInterest *);
extern void get_animation_designer_node_rotXYZ_motion_ik_base(float *, IkInterest *);
extern void reset_double_spring_interp_cntrl3D(void *, float *);
extern void set_param_double_spring_interp_common(void *, float, float, float, float);
extern void doit_double_spring_interp_cntrl3D(void *, float *, int, float);
extern int GAMEUTIL_is_diff_nearly_equal_zero(float, float, float);
extern int GAMEUTIL_is_between_value(int, float, float, float);
extern void update_node_by_rotXYZ_motion_ik_base(IkInterest *, float *);
extern FVEC YUnitVector;
extern void GetOffsetPositionQuaternion(float *, float *, float *, IkTemp *);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, float *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern float GAMEUTIL_get_interp_yaw(float, float, float);
extern float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float, float);
extern float GAMEUTIL_increase_yaw(int, float, float);
extern void GAMEUTIL_get_direction_by_yaw_pitch(float *, float, float);
extern void convert_from_quater_to_rotXYZ_motion_ik_base(float *, float *, IkInterest *);
extern float iosGetACosfExact(float);
extern NeckVector ZeroVector;
extern void constructor_motion_ik_base(IkInterest *);
extern void constructor_double_spring_interp_cntrl3D(char *, float, float);
extern void init_motion_ik_base(IkInterest *);
extern void *memset(void *, int, unsigned int);

static void func_0003E918(float *, IkInterest *, IkInterest *, float *, float *);
static void func_0003EEB0(IkInterest *);
static void func_0003EEC0(IkInterest *, float *, float *, IkParam *);
static float func_0003F3F8(NeckLimit *, float, float, float);

static inline void *resourceModuleData(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol)
        return *(void **)(module + 0x10);
    return 0;
}

static inline float vecDot(float *a, float *b)
{
    register float r REGPIN("$2");
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &VF(6), sizeof(r)); r = d_; }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni %0, vf6\n"
                         : "=r"(r) : "r"(a), "r"(b) : "memory");
#endif
    return r;
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void doit_motion_ik_interest(IkInterest *ik, void *a1, void *a2, float dt)
{
    FVEC base;
    FVEC rot;
    FVEC last;
    FVEC hi;
    FVEC diff;
    IkParam *param;
    int i;

    if (ik->state == 1) {
        doit_motion_ik_base(ik, a1, a2, dt);
        param = resourceModuleData(get_type_parameter_segment_motion_ik_base(ik));
        get_animation_designer_node_rotXYZ_motion_ik_base(rot, ik);
        func_0003E918(base, ik, ik, a2, rot);
        if (ik->reset == 1) {
            reset_double_spring_interp_cntrl3D(ik->spring, rot);
            ik->reset = 0;
            *(s128 *)ik->targetRot = *(s128 *)rot;
            *(s128 *)ik->last = *(s128 *)rot;
        }
        func_0003EEC0(ik, base, rot, param);
        if (ik->mode == 1) {
            for (i = 0; i < 3; i++) {
                if (ik->done[i] == 1) {
                    ik->cur[i] = rot[i];
                    ik->goal[i] = rot[i];
                }
            }
        }
        set_param_double_spring_interp_common(ik->spring, param->unk0C, param->unk14 * 0.017453293f, param->unk10, -1.0f);
        doit_double_spring_interp_cntrl3D(ik->spring, ik->targetRot, 0, dt);
        if (ik->mode == 1) {
            float tol = ik->speed * 5.0f;
            *(s128 *)last = *(s128 *)ik->last;
            vu0_sub3(diff, rot, ik->last);
            vu0_add3(hi, rot, diff);
            for (i = 0; i < 3; i++) {
                if (ik->done[i] == 0) {
                    if (GAMEUTIL_is_diff_nearly_equal_zero(ik->cur[i], rot[i], tol) == 1
                        || GAMEUTIL_is_between_value(0, ik->cur[i], last[i], hi[i]) == 1)
                        ik->done[i] = 1;
                }
            }
            if (*(s64 *)ik->done == 0x100000001LL && ik->done[2] == 1)
                ik->state = 0;
        } else {
            ik->done[2] = 0;
            ik->done[1] = 0;
            ik->done[0] = 0;
        }
        *(s128 *)ik->last = *(s128 *)rot;
        update_node_by_rotXYZ_motion_ik_base(ik, ik->cur);
    }
}

static void func_0003E918(float *out, IkInterest *ik, IkInterest *obj, float *target, float *prev)
{
    FVEC zdir;
    FVEC pos;
    FVEC dir;
    FVEC rq;
    FVEC qinv;
    FVEC qbase;
    FVEC qlocal;
    FVEC qtmp;
    FVEC qcur;
    FVEC qaim;
    FVEC qlinv;
    IkTemp tp;
    FVEC ydir;
    float yaw0;
    float pitch0;
    float yaw1;
    float pitch1;
    float p;
    float r;

    get_temp_parameter_motion_ik_base(&tp, obj);
    GetOffsetPositionQuaternion(pos, tp.ofs, tp.pos, &tp);
    vu0_sub3(dir, target, pos);
    vu0_normalize3(dir, dir);
    *(s128 *)qbase = *(s128 *)tp.q;
    vu0_quatConj(qinv, qbase);
    GetQuaternionByAxisDirZY(qlocal, tp.axisZ, tp.axisY);
    vu0_quatMul(qcur, qbase, qlocal);
    vu0_axisZ(zdir, qcur);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw0, &pitch0, zdir);
    GAMEUTIL_get_yaw_pitch_by_direction(&yaw1, &pitch1, dir);
    yaw1 = GAMEUTIL_get_interp_yaw(yaw0, yaw1, 1.0f - GAMEUTIL_get_dist_ratio(ABS(pitch1), tp.ratio_max, 1.553343f));
    r = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(yaw0, yaw1);
    if (ik->reset == 0 && tp.yaw_thr < ABS(r) && r * ik->yaw.speed < 0.0f) {
        if (ik->yaw.speed >= 0.0f)
            r = tp.yaw_max;
        else
            r = tp.yaw_min;
    } else {
        if (tp.yaw_max < r)
            r = tp.yaw_max;
        if (r < tp.yaw_min)
            r = tp.yaw_min;
    }
    yaw1 = GAMEUTIL_increase_yaw(0, yaw0, r);
    if (tp.pitch_max < ABS(pitch1)) {
        if (pitch1 >= 0.0f)
            pitch1 = tp.pitch_max;
        else
            pitch1 = -tp.pitch_max;
    }
    GAMEUTIL_get_direction_by_yaw_pitch(dir, yaw1, pitch1);
    ik->yaw.speed = r;
    GetQuaternionByAxisDirZY(qaim, dir, YUnitVector);
    vu0_quatMul(qtmp, qinv, qaim);
    vu0_quatConj(qlinv, qlocal);
    vu0_quatMul(rq, qtmp, qlinv);
    convert_from_quater_to_rotXYZ_motion_ik_base(out, rq, obj);
    if (tp.blend_max < 1.553343f) {
        vu0_axisY(ydir, qcur);
        vu0_lerp3(out, out, prev, 1.0f - GAMEUTIL_get_dist_ratio(iosGetACosfExact(vecDot(ydir, YUnitVector)), tp.blend_max, 1.553343f));
    }
}

void constructor_motion_ik_interest(IkInterest *ik)
{
    float z = 0.0f;
    constructor_motion_ik_base(ik);
    ik->state = 0;
    ik->mode = 0;
    ik->reset = 0;
    constructor_double_spring_interp_cntrl3D(ik->spring, 0.0001f, z);
    *(s128 *)ik->targetRot = ZeroVector.q;
    ik->yaw.speed = z;
    *(s128 *)ik->last = ZeroVector.q;
    func_0003EEB0(ik);
}

void begin_motion_ik_interest(IkInterest *ik)
{
    if (ik->state == 0) {
        constructor_motion_ik_base(ik);
        ik->state = 0;
        ik->mode = 0;
        ik->reset = 0;
        constructor_double_spring_interp_cntrl3D(ik->spring, 0.0001f, 0.0f);
        *(s128 *)ik->targetRot = ZeroVector.q;
        ik->yaw.bits = 0;
        *(s128 *)ik->last = ZeroVector.q;
        func_0003EEB0(ik);
        init_motion_ik_base(ik);
        ik->state = 1;
        ik->reset = 1;
    } else {
        ik->mode = 0;
    }
}

void request_end_motion_ik_interest(IkInterest *ik)
{
    int v = ik->state;

    if (v != 1) {
        v = 0;
    }
    ik->mode = v;
}

int is_doing_motion_ik_interest(IkInterest *ik)
{
    return ik->state;
}

static void func_0003EEB0(IkInterest *ik)
{
    ik->done[2] = 0;
    ik->done[1] = 0;
    ik->done[0] = 0;
}

static void func_0003EEC0(IkInterest *obj, float *in, float *src, IkParam *lim)
{
    volatile s128 old;
    int i;

    if (obj->mode == 1) {
        *(s128 *)obj->targetRot = *(s128 *)src;
        return;
    }
    old = *(s128 *)obj->targetRot;
    for (i = 0; i < 3; i++) {
        float v = in[i];
        float max = lim[i].max * 0.0174532935f;
        float min = lim[i].min * 0.0174532935f;
        if (v >= 0.0f) {
            if (max < v)
                v = max;
        } else if (v < min) {
            v = min;
        }
        obj->targetRot[i] = v;
    }
}

static void func_0003EF60(s128 *out, NeckState *st, float *in, NeckLimit *lim, float dt)
{
    float goal[4];
    float sp;
    float diff[3];
    float *o;
    int i;
    int done;

    memset(goal, 0, 0x10);
    memset(diff, 0, 0xC);
    *out = st->cur.q;
    for (i = 0; i < 3; i++) {
        float range = lim[i].range * 0.0174532925f;
        float min = lim[i].min * 0.0174532925f;
        float max = lim[i].max * 0.0174532925f;
        float x = in[i];

        if (3.14159265358979f - range < x || x < range + -3.14159265358979f) {
            if (0.0f < st->cur.f[i])
                goal[i] = max;
            else
                goal[i] = min;
        } else if (max < x) {
            goal[i] = max;
        } else if (x < min) {
            goal[i] = min;
        } else {
            goal[i] = x;
        }
    }
    for (i = 0; i < 3; i++) {
        float *dest = &diff[i];
        float d = goal[i] - st->cur.f[i];
        if (d < 0.0f)
            d = -d;
        *dest = d;
    }
    if (st->moving == 0) {
        for (i = 0; i < 3; i++) {
            if (lim[i].start * 0.0174532925f <= diff[i]) {
                st->speed.q = ZeroVector.q;
                st->moving = 1;
                break;
            }
        }
    }
    if (st->moving == 1) {
        o = (float *)out;
        done = 1;
        for (i = 0; i < 3; i++) {
            sp = st->speed.f[i];
            st->speed.f[i] = func_0003F3F8(&lim[i], sp, diff[i], dt);
            if (goal[i] > st->cur.f[i]) {
                o[i] += st->speed.f[i] * dt;
                if (goal[i] < o[i])
                    o[i] = goal[i];
            } else if (goal[i] < st->cur.f[i]) {
                o[i] -= st->speed.f[i] * dt;
                if (o[i] < goal[i])
                    o[i] = goal[i];
            } else {
                o[i] = goal[i];
            }
            {
                float d = o[i] - goal[i];
                if ((d < 0.0f ? -d : d) > 0.0f)
                    done = 0;
            }
        }
        if (done)
            st->moving = 0;
    }
}

void constructor_neck_turn(NeckState *neck)
{
    neck->moving = 0;
    neck->speed.q = ZeroVector.q;
    neck->cur.q = ZeroVector.q;
    neck->active = 0;
    neck->ending = 0;
}

void begin_neck_turn(NeckState *neck)
{
    if (neck->active == 0) {
        neck->moving = 0;
        neck->speed.q = ZeroVector.q;
        neck->cur.q = ZeroVector.q;
        neck->active = 1;
    }
    neck->ending = 0;
}

void request_end_neck_turn(NeckState *neck)
{
    if (neck->active != 0) {
        neck->ending = 1;
        return;
    }
    neck->ending = 0;
}

int is_doit_neck_turn_need(NeckState *neck)
{
    return neck->active;
}

void doit_neck_turn(NeckState *neck, s128 *a, s128 *b, unsigned int *reference, float dt)
{
    s128 target[1];
    s128 out;

    if (neck->active) {
        if (neck->ending)
            target[0] = *b;
        else
            target[0] = *a;
        func_0003EF60(&out, neck, (float *)target, resourceModuleData(reference), dt);
        neck->cur.q = out;
        if (neck->ending && neck->moving == 0)
            neck->active = 0;
    }
}

static float func_0003F3F8(NeckLimit *l, float x, float y, float z)
{
    float a = l->v[0] * 0.0174532925f;
    float b = l->v[1] * 0.0174532925f;
    float c = l->v[2] * 0.0174532925f;
    float d = l->v[3] * 0.0174532925f;
    float e = l->v[4] * 0.0174532925f;
    float r, t;

    t = d;
    if (x < a)
        r = a;
    else
        r = x + b * z;
    if (y < c) {
        float u = y / c;
        t = u * d + (1.0f - u) * e;
    }
    if (t < r)
        r = t;
    return r;
}
