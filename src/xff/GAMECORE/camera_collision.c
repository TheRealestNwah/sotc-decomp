/* Camera collision queries (GAMECORE 0xD4920..0xD5BC0): the main camera/collision-DB sweep,
 * the "check direct" wrappers that build an exception list for ClipCollisionDirectCallBack,
 * and the CameraCollisionData reset/constructor.
 *
 * get_camera_collision_data's signature is load-bearing: the float parameters in the middle and
 * the const stack-passed mode order the parameter copies and the mode load (see its comment). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { Vec4 pos; Vec4 n; Vec4 c; } Dyn;
/* 0x48 bytes: the constructor sets the slide-move ratio pair at +0x40/+0x44. */
typedef struct { int result; int pad; int leave; int warp; Dyn col; float slide_a, slide_b; } Res;
typedef float Vector[4] __attribute__((aligned(16)));
typedef struct { int n; int obj[7]; } JudgeData;
typedef struct { int n; int obj[5]; } JudgeData5;

#define ADD_OBJ(d, o) ((d)->obj[(d)->n] = (int)(o), (d)->n++)

extern void ConstructorCollisionDynamics(void *);
extern void FilterCopyCollisionDynamics(void *, void *);
extern void CopyCollisionDynamics(void *, void *);
extern void ConstructorCollisionObjectJudgeCallbackData(void *);
extern void *get_cur_camera_target();
extern int get_camera_move_collision_group(void *);
extern int get_camera_visible_collision_group(void *);
extern int get_player_collision_group_cameraman(void *);
extern int is_leave_camera_dist_to_look_at(char *);
extern void *CAM_get_target_riding_obj(void *);
extern int CAM_get_warp_position(void *, void *, void *, float *, int, int, float, float, void *, void *, int);
extern int CollisionObjectJudgeCallbackExceptPluralObj();
extern int CollisionObjectJudgeCallbackExceptDescendPluralObj();
extern int CollisionPlaneJudgeCallbackCameraMove();
extern int CollisionPlaneJudgeCallbackCameraVisibility();
extern int CollisionPlaneJudgeCallbackCameraLeave();
extern int playerPlaneJudgeFuncCameraFilter();
extern int ClipCollisionDirectCallBack(void *, void *, void *, int, int (*)(), int, int, int (*)(), void *);
extern void GetCollisionDBCallBack(void *, int, void *, void *, float, int (*)(), int, int, int (*)(), void *);
extern int ClipCollisionFinderWithVariableKeep4DCB(void *, void *, void *, void *, int (*)(), int, int, void *);
extern int ClipCollisionFinderWithVariableKeepCB(void *, void *, void *, void *, int (*)(), int, int, void *);
extern float func_000D5FD0(Vec4 *, Vec4 *, int);
extern float func_000D5FF0(Vec4 *, Vec4 *, Vec4 *, int);
extern float func_000D6020(Vec4 *, Vec4 *, int);
extern int func_000D6040(float);
extern void GAMEUTIL_get_answer_of_2jihouteishiki(float *, float *, float, float, float);
extern int func_000D5C28();
extern int func_000D5C88();
extern int func_000D5CA8();
extern int func_000D5CF0(Res *, char *, float *, int, int, float, float, float);
extern int func_000D5E80(int *, void *, void *, float *, void *);
extern float get_camera_collision_data_base_filter_radius(float, float, float);
extern void reset_camera_collision_data_except_slide_move_ratio(Res *);

static int func_000D4DA0(Vec4 *, Vec4 *, Vec4 *, Vec4 *, float);

static inline void vecScale(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float distSq(Vec4 *a, Vec4 *b)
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

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void subtract3(Vector out, Vector a, Vector b)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n" "lqc2 vf6, 0(%2)\n"
        "vsub.xyz vf5, vf5, vf6\n" "sqc2 vf5, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline float length3(Vector a)
{
    float result;
    __asm__ __volatile__("lqc2 vf7, 0(%1)\n" "vmul.xyz vf7, vf7, vf7\n"
        "vmulax.w ACC, vf0, vf7x\n" "vmadday.w ACC, vf0, vf7y\n" "vmaddz.w vf7, vf0, vf7z\n" "vsqrt Q, vf7w\n" "vwaitq\n" "cfc2 $2, $vi22\n" "mtc1 $2, %0\n"
        : "=f"(result) : "r"(a) : "$2");
    return result;
}

static inline void scale3(Vector out, Vector a, float t)
{
    __asm__ __volatile__("lqc2 vf5, 0(%1)\n" "qmtc2 %2, vf6\n"
        "vmulx.xyz vf5, vf5, vf6x\n" "sqc2 vf5, 0(%0)\n"
        : : "r"(out), "r"(a), "r"(t) : "memory");
}

int get_camera_collision_data(Res *res, char *cam, Vec4 *from, Vec4 *to, int db, void *t1, float r, float *t2, float dist, int t3, int a8, const int mode, int arg9)
{
    float range[2];
    Vec4 start;
    Vec4 end;
    Vec4 ofs;
    Vec4 cur;
    Dyn hitd;
    Vec4 p;
    Vec4 q;
    Vec4 s;
    int hit;
    int i;
    int ok;
    int r2;
    float *rp = range;

    start.q = from->q;
    end.q = to->q;
    res->result = 0;
    res->pad = 0;
    res->leave = 0;
    res->warp = 0;
    rp[0] = 0.1f;
    rp[1] = 0.4f;
    ConstructorCollisionDynamics(&res->col);
    res->result = ClipCollisionFinderWithVariableKeep4DCB(&res->col, &start, &end, (void *)db, func_000D5CA8, 0, 0, rp);
    if (res->result == 1) {
        FilterCopyCollisionDynamics(&res->col, &res->col);
        if (mode == 1) {
            func_000D5CF0(res, cam, t2, t3, arg9, dist, 0.1f, 0.4f);
        } else if (is_leave_camera_dist_to_look_at(cam) == 1) {
            func_000D5E80(&res->leave, &ofs, &res->col, t2, &end);
        } else {
            cur.q = end.q;
            ok = 1;
            r2 = 0;
            for (i = 0; i < 2; i++) {
                hit = 0;
                vecScale(&ofs, &res->col.n, 0.01f);
                vecAdd(&p, &res->col.pos, &ofs);
                if (func_000D5E80(&hit, &q, &res->col, t2, &cur) == 0 || (i != 0 && res->leave != hit)) {
                    func_000D5CF0(res, cam, t2, t3, arg9, dist, 0.1f, 0.4f);
                    ok = 0;
                    break;
                }
                res->leave = hit;
                if (func_000D4DA0(&q, &p, &q, t1, r) == 1) {
                    r2 = ClipCollisionFinderWithVariableKeepCB(&hitd, &p, &q, (void *)db, func_000D5CA8, 0, 0, range);
                    if (r2 == 1) {
                        FilterCopyCollisionDynamics(&res->col, &hitd);
                    } else {
                        res->col.pos.q = q.q;
                        break;
                    }
                } else {
                    if (i == 0)
                        ok = 0;
                    break;
                }
                cur.q = q.q;
            }
            if (ok == 1) {
                if (r2 == 1) {
                    vecScale(&ofs, &res->col.n, 0.01f);
                    vecAdd(&s, &res->col.pos, &ofs);
                } else {
                    s.q = res->col.pos.q;
                }
                if (ClipCollisionFinderWithVariableKeepCB(&hitd, &s, &end, (void *)db, func_000D5CA8, 0, 0, range) == 1)
                    FilterCopyCollisionDynamics(&res->col, &hitd);
                else
                    res->col.pos.q = end.q;
            }
        }
    } else if (mode == 1) {
        CAM_get_warp_position(&res->col, &res->col, &end, t2, t3, arg9, 0.1f, 0.4f, CAM_get_target_riding_obj(cam + 0x23C), cam + 0x1814, 1);
        res->result = 1;
        res->leave = 1;
        res->warp = 1;
    }
    return res->result;
}

static int func_000D4DA0(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *c, float r)
{
    int hit = 0;
    float r2;
    float a0, a1, a2, b0, b1, b2, c0, c1, c2;
    float ans[2];
    float t;

    r -= 0.01f;
    r2 = 0.0f;
    if (r < r2) {
        r = r2;
    }
    r2 = r * r;
    if (r2 <= distSq(c, a)) {
        out->q = a->q;
    } else if (distSq(c, b) <= r2) {
        out->q = b->q;
        hit = 1;
    } else {
        t = -1.0f;
        a0 = func_000D5FD0(a, b, 0);
        b0 = func_000D5FF0(a, b, c, 0);
        c0 = func_000D6020(b, c, 0);
        a1 = func_000D5FD0(a, b, 1);
        b1 = func_000D5FF0(a, b, c, 1);
        c1 = func_000D6020(b, c, 1);
        a2 = func_000D5FD0(a, b, 2);
        b2 = func_000D5FF0(a, b, c, 2);
        c2 = func_000D6020(b, c, 2);
        GAMEUTIL_get_answer_of_2jihouteishiki(&ans[0], &ans[1], a0 + a1 + a2, b0 + b1 + b2, c0 + c1 + c2 - r2);
        if (func_000D6040(ans[0])) {
            t = ans[0];
        } else if (func_000D6040(ans[1])) {
            t = ans[1];
        }
        if (func_000D6040(t) == 1) {
            lerpXYZ(out, a, b, t);
            hit = 1;
        } else {
            out->q = a->q;
        }
    }
    return hit;
}

int acted_camera_warp(int arg0)
{
    return arg0 == 1;
}

int camera_collision_check_direct(void *a0, void *a1, void *a2, void *cam, int move, int descend, void *except,
                                  int useTarget)
{
    JudgeData data;
    JudgeData *d = &data;
    void *o;
    int (*objcb)();
    int (*planecb)();
    int group;

    ConstructorCollisionObjectJudgeCallbackData(d);
    if (except != 0)
        ADD_OBJ(d, except);
    if (useTarget == 1) {
        o = get_cur_camera_target(cam);
        if (o != 0)
            ADD_OBJ(d, o);
    }
    if (descend == 1)
        objcb = CollisionObjectJudgeCallbackExceptDescendPluralObj;
    else
        objcb = CollisionObjectJudgeCallbackExceptPluralObj;
    if (move == 1) {
        group = get_camera_move_collision_group(cam);
        planecb = CollisionPlaneJudgeCallbackCameraMove;
    } else {
        group = get_camera_visible_collision_group(cam);
        planecb = CollisionPlaneJudgeCallbackCameraVisibility;
    }
    return ClipCollisionDirectCallBack(a0, a1, a2, group, objcb, 0, 0, planecb, d);
}

int camera_invisible_collision_check_direct_by_exception_obj(void *a0, void *a1, void *a2, void *player, void *except, int useTarget)
{
    JudgeData data;
    JudgeData *d = &data;
    void *o;

    ConstructorCollisionObjectJudgeCallbackData(d);
    if (except != 0)
        ADD_OBJ(d, except);
    if (useTarget == 1) {
        o = get_cur_camera_target(player);
        if (o != 0)
            ADD_OBJ(d, o);
    }
    return ClipCollisionDirectCallBack(a0, a1, a2, get_camera_move_collision_group(player),
                                       func_000D5C28, 0, 0, 0, d);
}

int player_collision_check_direct(void *a0, void *a1, void *a2, void *player, void *except, int useTarget)
{
    JudgeData data;
    JudgeData *d = &data;
    void *o;

    ConstructorCollisionObjectJudgeCallbackData(d);
    if (except != 0)
        ADD_OBJ(d, except);
    if (useTarget == 1) {
        o = get_cur_camera_target(player);
        if (o != 0)
            ADD_OBJ(d, o);
    }
    return ClipCollisionDirectCallBack(a0, a1, a2, get_player_collision_group_cameraman(player),
                                       CollisionObjectJudgeCallbackExceptPluralObj, 0, 0,
                                       playerPlaneJudgeFuncCameraFilter, d);
}

int is_hit_cam_opt_leave_collision_attribute(Vector out, Vector from, Vector to, void *camera)
{
    Vector result[5];
    Vector start, end, delta;
    int hit;
    subtract3(delta, to, from);
    scale3(delta, delta, 0.5f / length3(delta));
    subtract3(start, from, delta);
    vecAdd(end, to, delta);
    hit = ClipCollisionDirectCallBack(result, start, end,
        get_player_collision_group_cameraman(camera), func_000D5C88, 0, 0,
        CollisionPlaneJudgeCallbackCameraLeave, 0);
    if (hit == 1) {
        *(s128 *)out = *(s128 *)result[4];
        return 1;
    }
    return 0;
}

void *create_camera_collisionDB(void *db, void *pos, void *a2, void *except, int useTarget, void *a5, void *a6, float x, float y, float z)
{
    JudgeData5 data;
    JudgeData5 *d = &data;

    void *o;

    ConstructorCollisionObjectJudgeCallbackData(d);

    if (except != 0)
        ADD_OBJ(d, except);
    o = pos;
    if (useTarget == 1) {
        o = get_cur_camera_target();
        if (o != 0)
            ADD_OBJ(d, o);
    }
    return ((void *(*)(void *, void *, void *, void *, void *, int, int, void *, float, void *))GetCollisionDBCallBack)(db, a2, a5, a6, CollisionObjectJudgeCallbackExceptPluralObj, 0, 0,
                                  CollisionPlaneJudgeCallbackCameraMove,
                                  ((float (*)(void *, float, float, float))get_camera_collision_data_base_filter_radius)(o, x, y, z), d);
}

float get_camera_collision_data_base_filter_radius(float r, float a, float b)
{
    if (a < b)
        a = b;
    a += 0.1f;
    if (r < a)
        r = a;
    return r;
}

int camera_collision_check_with_keep(void *out, char *cam, void *a2, void *a3, void *tgt, int keep4)
{
    float range[2];
    JudgeData data;
    JudgeData *d;
    char *db = cam + 0x1800;
    int group;
    void *ride;
    void *o;
    float r;
    float *rp = range;

    rp[0] = 0.1f;
    rp[1] = 0.4f;
    group = get_camera_move_collision_group(tgt);
    ride = CAM_get_target_riding_obj(cam + 0x23C);
    d = &data;
    ConstructorCollisionObjectJudgeCallbackData(d);
    if (ride != 0)
        ADD_OBJ(d, ride);
    o = get_cur_camera_target(tgt);
    if (o != 0)
        ADD_OBJ(d, o);
    r = get_camera_collision_data_base_filter_radius(0.1f, 0.1f, 0.4f);
    GetCollisionDBCallBack(db, group, a2, a3, r, CollisionObjectJudgeCallbackExceptPluralObj, 0, 0,
                           CollisionPlaneJudgeCallbackCameraMove, d);
    if (keep4 == 1)
        return ClipCollisionFinderWithVariableKeep4DCB(out, a2, a3, db, func_000D5CA8, 0, 0, rp);
    return ClipCollisionFinderWithVariableKeepCB(out, a2, a3, db, func_000D5CA8, 0, 0, rp);
}

int check_camera_position_float_by_collision(s128 *out, void *dyn, void *db, s128 *pos, void *player, void *except, int useTarget, float f0, float f1)
{
    s128 res[3];
    float fl[4];
    float r;
    JudgeData data;
    JudgeData *d;
    void *o;
    int group;

    group = get_camera_move_collision_group(player);
    fl[0] = f0;
    fl[1] = f1;
    d = &data;
    ConstructorCollisionObjectJudgeCallbackData(d);
    if (except != 0)
        ADD_OBJ(d, except);
    if (useTarget == 1) {
        o = get_cur_camera_target(player);
        if (o != 0)
            ADD_OBJ(d, o);
    }
    r = get_camera_collision_data_base_filter_radius(0.1f, f0, f1);
    GetCollisionDBCallBack(db, group, pos, pos, r, CollisionObjectJudgeCallbackExceptPluralObj, 0, 0,
                           CollisionPlaneJudgeCallbackCameraMove, d);
    if (ClipCollisionFinderWithVariableKeepCB(res, pos, pos, db, func_000D5CA8, 0, 0, fl) == 1) {
        *out = res[0];
        if (dyn != 0)
            CopyCollisionDynamics(dyn, res);
        return 1;
    }
    *out = *pos;
    return 0;
}

/* Steps the camera point 0.01 units from `from` toward `to` and clips it
 * against the collision DB, skipping `except` and optionally the camera target. */
int get_camera_position_float_by_hit_collision(s128 *out, s128 *to, s128 *from, void *db, void *player, void *except, int useTarget, float f0, float f1)
{
    s128 pt[1];
    s128 seg[1];
    s128 res[3];
    float fl[2];
    float len;
    float r;
    JudgeData data;
    JudgeData *d;
    void *o;
    int group;
    s128 *p;

    group = get_camera_move_collision_group(player);
    fl[0] = f0;
    fl[1] = f1;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(to), "r"(from), "r"(seg) : "memory");
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len) : "r"(seg) : "$2", "memory");
    r = 0.01f / len;
    __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni $2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(seg), "f"(r) : "$2", "memory");
    p = pt;
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(from), "r"(seg), "r"(p) : "memory");
    d = &data;
    ConstructorCollisionObjectJudgeCallbackData(d);
    if (except != 0)
        ADD_OBJ(d, except);
    if (useTarget == 1) {
        o = get_cur_camera_target(player);
        if (o != 0)
            ADD_OBJ(d, o);
    }
    r = get_camera_collision_data_base_filter_radius(0.1f, f0, f1);
    GetCollisionDBCallBack(db, group, p, p, r, CollisionObjectJudgeCallbackExceptPluralObj, 0, 0,
                           CollisionPlaneJudgeCallbackCameraMove, d);
    if (ClipCollisionFinderWithVariableKeepCB(res, pt, pt, db, func_000D5CA8, 0, 0, fl) == 1) {
        *out = res[0];
        return 1;
    }
    *out = pt[0];
    return 0;
}

void constructor_camera_collision_data(Res *arg0)
{
    reset_camera_collision_data_except_slide_move_ratio(arg0);
    arg0->slide_a = -1.0f;
    arg0->slide_b = 1.0f;
}

void reset_camera_collision_data_except_slide_move_ratio(Res *p)
{
    p->result = 0;
    p->pad = 0;
    p->leave = 0;
    p->warp = 0;
    ConstructorCollisionDynamics(&p->col);
}
