/* MANAGER game utilities (0x1CD0 to 0x7A48): yaw/pitch arithmetic, direction regions, motion limits and
 * object queries. */

#include "manager/gameutil.h"

#include "vu0.h"

extern Vec4 XUnitVector;

extern Vec4 YUnitVector;

extern Vec4 ZUnitVector;

extern int DldSysUndefSymbol;

extern float iosGetACosfExact(float);

extern void iosRotMatrixX(void *, float);

extern void iosRotMatrixY(void *, float);

extern void iosApplyRotMatrix(void *, void *, void *);

extern void iosGetExceptAxisVector(void *, void *, void *);

extern void SetQuaternionByAxisRotate(Vec4 *, short, float, float, float);

extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, short, void *);

extern GameutilLayout *GetLayoutClass(void *);

extern GameutilCharacter *GetCharacterClass(void *);

extern void *GetLayoutParentObj(void *);

extern float *GetGeometryPointerSurfacePlane(char *);

extern int GetParentCharColAttr(long *, char *);

extern void SetCharacterClassRootQuaternionWithInterpolationGeometry(void *, void *);

extern void SetLayoutClassRootQuaternion(void *, void *);

extern void GetOffsetPositionAxis(Vec4 *, Vec4 *, float *, Vec4 *, Vec4 *, Vec4 *);

extern void GetMotionNodePos(Vec4 *, void *, int, int);

extern void GetMotionNodeQuaternionPos(Vec4 *, Vec4 *, void *, int, int);

extern void GetMotionNodeQuaternionPosToolCoord(Vec4 *, Vec4 *, void *, int, int);

extern float GAMEUTIL_get_dist_ratio(float, float, float);

extern float GetRateInOutEllipticalSphereVolume(Vec4 *, Vec4 *, Vec4 *, Vec4 *);

extern float GetRateInOutCubeVolume(Vec4 *, Vec4 *, Vec4 *, Vec4 *);

static void func_000078C8(void *obj, void *quat);

static float func_00007948(float a);

static float func_000079E8(float x);

static float func_00007A48(float a, float b, float x);

static inline int isNearlyZero(float x, float eps)
{
    if (x < 0.0f) {
        if (-x <= eps) {
            goto yes;
        } else {
            goto no;
        }
    } else {
        if (x <= eps) {
            goto yes;
        } else {
            goto no;
        }
    }
yes:
    return 1;
no:
    return 0;
}

static inline float increaseYaw(int *moved, float yaw, float delta)
{
    int m = 0;
    float y = yaw;

    if (isNearlyZero(delta, 0.0001f) == 0) {
        y = func_00007948(yaw + delta);
        m = 1;
    }
    if (moved != 0) {
        *moved = m;
    }
    return y;
}

float GAMEUTIL_increase_yaw_limit_extend(float yaw, float delta, float upper, float lower,
    int *moved, int upperEnabled, int lowerEnabled, int option)
{
    int m = 0;
    float next = increaseYaw(&m, yaw, delta);
    float result = next;
    float d;
    int enabled;
    int dir;

    if (m == 1) {
        if (GAMEUTIL_is_between_yaw_and_yaw(yaw, upper, lower) == 1) {
            if (!GAMEUTIL_is_between_yaw_and_yaw(next, upper, lower)) {
                d = GAMEUTIL_get_difference_yaw_and_yaw(next, upper);
                if (d <= GAMEUTIL_get_difference_yaw_and_yaw(next, lower)) {
                    if (upperEnabled == 1)
                        result = upper;
                } else if (lowerEnabled == 1) {
                    result = lower;
                }
            }
        } else {
            d = GAMEUTIL_get_difference_yaw_and_yaw(yaw, upper);
            enabled = upperEnabled;
            if (GAMEUTIL_get_difference_yaw_and_yaw(yaw, lower) < d) {
                enabled = lowerEnabled;
                upper = lower;
            }
            if (enabled == 1) {
                dir = GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(0, yaw, 1.0f, upper);
                if ((dir == 1 && delta < 0.0f) || (dir == -1 && 0.0f < delta)) {
                    result = yaw;
                    m = 0;
                } else if (option == 1) {
                    if (GAMEUTIL_is_between_yaw_and_yaw(upper, yaw, next) == option)
                        result = upper;
                }
            }
        }
    }
    if (moved != 0)
        *moved = m;
    return result;
}

float GAMEUTIL_get_limit_clip_yaw_rel(int *clipped, float yaw, float center, float left, float right)
{
    float l = center;
    float r;

    if (isNearlyZero(left, 0.0001f) == 0)
        l = func_00007948(center + left);
    r = center;
    if (isNearlyZero(right, 0.0001f) == 0)
        r = func_00007948(center + right);
    return GAMEUTIL_get_limit_clip_yaw_abs(clipped, yaw, center, l, r);
}

static inline float diff_yaw(float a, float b)
{
    float d = b - a;
    if (d < 0.0f)
        d = -d;
    if (3.14159255f < d)
        d = 6.2831851f - d;
    return d;
}

static inline float diffExtend(int *inner, int mode, float a, float b, float c)
{
    int ok = 1;
    float d = diff_yaw(a, b);

    if (mode == 1 && !GAMEUTIL_is_between_yaw_and_yaw(c, a, b)) {
        float d1 = diff_yaw(a, c);
        float d2 = diff_yaw(b, c);
        if (d2 < d1)
            d1 = d2;
        if (3.14159255f < d + d1) {
            ok = 0;
            d = 6.2831851f - d;
        }
    }
    if (inner != 0)
        *inner = ok;
    return d;
}

static inline float moveRadi(float a, float b)
{
    float d = b - a;
    int pos;
    if (d < 0.0f)
        d = -d;
    pos = 1;
    if (b < a)
        pos = 0;
    if (3.1415926f < d) {
        pos = !pos;
        d = 6.2831852f - d;
    }
    if (pos)
        return d;
    return -d;
}

float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2_extend(int *inner, int mode, float a, float b, float c)
{
    int ok = 1;
    float move = moveRadi(a, b);

    if (mode == 1) {
        float d = diffExtend(&ok, mode, a, b, c);

        if (!ok) {
            if (0.0f <= move)
                move = -d;
            else
                move = d;
        }
    }
    if (inner != 0)
        *inner = ok;
    return move;
}

int GAMEUTIL_is_between_yaw_and_yaw_extend_rel(float yaw, float base, float extend1, float extend2)
{
    float yaw1 = increaseYaw(0, base, extend1);
    float yaw2 = increaseYaw(0, base, extend2);
    return GAMEUTIL_is_between_yaw_and_yaw_extend_abs(yaw, base, yaw1, yaw2);
}

static inline float inc_pitch(float pitch, float add, float max, float min)
{
    float out = pitch;
    if (isNearlyZero(add, 0.0001f) == 0) {
        if (max > 1.4835299f) {
            max = 1.4835299f;
        } else if (min < -1.4835299f) {
            min = -1.4835299f;
        }
        if (max < pitch) {
            if (add < 0.0f)
                out = pitch + add;
        } else if (pitch < min) {
            if (add > 0.0f)
                out = pitch + add;
        } else {
            out = pitch + add;
            if (max < out)
                out = max;
            else if (out < min)
                out = min;
        }
    }
    return out;
}

int GAMEUTIL_is_inside_of_region_pitch(float *lo, float *hi, float pitch, float center, float range)
{
    float h = range * 0.5f;
    float a = inc_pitch(center, h, 1.4835299f, -1.4835299f);
    float b = inc_pitch(center, -h, 1.4835299f, -1.4835299f);
    if (lo != 0)
        *lo = a;
    if (hi != 0)
        *hi = b;
    if ((a <= pitch && pitch <= b) || (b <= pitch && pitch <= a))
        return 1;
    return 0;
}

static inline float yawDistance(float a, float b)
{
    float d = a - b;

    if (d < 0.0f)
        d = -d;
    if (d > 3.14159251f)
        d = 6.28318501f - d;
    return d;
}

int GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(float *out, float from, float step, float aim)
{
    int dir = 0;
    float result = from;
    float delta;
    float plus;
    float minus;

    if (from != aim) {
        delta = func_000079E8(step);
        plus = from;
        if (isNearlyZero(delta, 0.0001f) == 0)
            plus = func_00007948(from + delta);
        minus = from;
        if (isNearlyZero(-delta, 0.0001f) == 0)
            { float neg = -delta; minus = func_00007948(from + neg); }
        if (yawDistance(aim, plus) < yawDistance(aim, minus)) {
            result = plus;
            dir = 1;
        } else {
            result = minus;
            dir = -1;
        }
        result = func_00007A48(result, from, step);
    }
    if (out != 0)
        *out = result;
    return dir;
}

static inline float increase_pitch(int clamp, float pitch, float add, float max, float min)
{
    float out;
    out = pitch;
    if (isNearlyZero(add, 0.0001f) == 0) {
        if (max > 1.4835299f) {
            max = 1.4835299f;
        } else if (min < -1.4835299f) {
            min = -1.4835299f;
        }
        if (max < pitch) {
            if (add < 0.0f) {
                out = pitch + add;
                if (out < max && clamp != 0) {
                    out = max;
                }
            }
        } else if (pitch < min) {
            if (add > 0.0f) {
                out = pitch + add;
                if (min < out && clamp != 0) {
                    out = min;
                }
            }
        } else {
            out = pitch + add;
            if (max < out) {
                out = max;
            } else if (out < min) {
                out = min;
            }
        }
    }
    return out;
}

/* Steps a pitch toward aim by +step or -step (1.0 when step is nearly zero),
 * whichever lands nearer, within [min, max]; returns the direction taken. */
int GAMEUTIL_inc_or_dec_for_near_to_aim_pitch(float *out, int clamp, float from, float step, float aim, float max,
    float min)
{
    int dir = 0;
    float result = from;
    float add;
    float plus;
    float minus;
    float d1;
    float d2;

    if (from != aim) {
        int zero = isNearlyZero(step, 0.0001f);
        add = 1.0f;
        if (zero == 0)
            add = step;
        plus = increase_pitch(clamp, from, add, max, min);
        minus = increase_pitch(clamp, from, -add, max, min);
        d1 = aim - plus;
        if (d1 < 0.0f)
            d1 = -d1;
        d2 = aim - minus;
        if (d2 < 0.0f)
            d2 = -d2;
        if (d1 < d2) {
            result = plus;
            dir = 1;
        } else {
            result = minus;
            dir = -1;
        }
        if (isNearlyZero(step, 0.0001f) != 0)
            result = from;
    }
    if (out != 0)
        *out = result;
    return dir;
}

static inline int isNearZeroAbs(float x, float eps)
{
    if ((x < 0.0f ? -x : x) <= eps) {
        return 1;
    }
    return 0;
}

static inline float add_pitch_limit(float cur, float add, float max, float min)
{
    float res = cur;

    if (isNearZeroAbs(add, 0.0001f)) {
        return res;
    }
    if (max > 1.48352981f) {
        max = 1.48352981f;
    } else if (min < -1.48352981f) {
        min = -1.48352981f;
    }
    if (max < cur) {
        if (add < 0.0f) {
            res = cur + add;
        }
    } else if (cur < min) {
        if (add > 0.0f) {
            res = cur + add;
        }
    } else {
        res = cur + add;
        if (max < res) {
            res = max;
        } else if (res < min) {
            res = min;
        }
    }
    return res;
}

float GAMEUTIL_get_interp_pitch(float from, float to, float t)
{
    if (t <= 0.0f) {
        return from;
    }
    if (1.0f <= t) {
        return to;
    }
    return add_pitch_limit(from, t * (to - from), 1.48352981f, -1.48352981f);
}

static inline void rotApplyY(Matrix *mm, Vec4 *out, float a, Vec4 *in)
{
    iosRotMatrixY(mm->f, a);
    iosApplyRotMatrix(out, mm, in);
}

int GAMEUTIL_act_yaw_rot_region_check(Vec4 *out, Vec4 *in, Vec4 *center, int clip, float angle, float limit)
{
    Vec4 v0;
    Vec4 *pv = &v0;
    Vec4 v10;
    Vec4 v20;
    Matrix m;
    int r;

    v0.q = in->q;
    if (isNearlyZero(angle, 0.0001f) == 1) {
        out->q = pv->q;
        r = 0;
    } else {
        rotApplyY(&m, out, angle, pv);
        r = 1;
    }
    if (r == 1) {
        if (GAMEUTIL_is_yaw_dir_inside_of_region(&v10, &v20, &v0, center, limit) == r) {
            if (GAMEUTIL_is_yaw_dir_sandwich(&v10, &v0, out) == r) {
                out->q = v10.q;
            } else if (GAMEUTIL_is_yaw_dir_sandwich(&v20, &v0, out) == r) {
                out->q = v20.q;
            }
        } else {
            float d1 = GAMEUTIL_get_difference_radi_yaw_dir(&v0, &v10);
            float d2 = GAMEUTIL_get_difference_radi_yaw_dir(&v0, &v20);
            float zero;
            int rd;

            if (d1 < d2)
                m.q[0] = v10.q;
            else
                m.q[0] = v20.q;
            zero = 0.0f;
            rd = GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(0, &v0, zero, m.v);
            if ((rd == 1 && angle < zero) || (rd == -1 && zero < angle)) {
                r = 0;
                out->q = v0.q;
            } else if (clip != 0) {
                if (GAMEUTIL_is_yaw_dir_sandwich(m.v, &v0, out) == 1)
                    out->q = m.q[0];
            }
        }
    }
    return r;
}

static inline float getPitch(Vec4 *v)
{
    float p = iosGetACosfExact(v->f[2]);
    if (v->f[1] < 0.0f)
        p = -p;
    if (p > 1.4835299f)
        p = 1.4835299f;
    else if (p < -1.4835299f)
        p = -1.4835299f;
    return p;
}

/* Inline helpers taking the matrix by pointer keep gcc from caching its
   stack address in a saved register across the two calls. */
static inline void rotApplyX(Matrix *mm, Vec4 *out, float a, Vec4 *in)
{
    iosRotMatrixX(mm->f, a);
    iosApplyRotMatrix(out, mm, in);
}

static inline void rotApplyXZ(Matrix *mm, Vec4 *out, float a)
{
    iosRotMatrixX(mm->f, a);
    iosApplyRotMatrix(out, mm, &ZUnitVector);
}

static inline void getPitchDir(Vec4 *out, float pitch)
{
    Matrix m;
    if (isNearlyZero(pitch, 0.0001f) == 1) {
        out->q = ZUnitVector.q;
    } else {
        if (pitch > 1.4835299f)
            pitch = 1.4835299f;
        else if (pitch < -1.4835299f)
            pitch = -1.4835299f;
        iosRotMatrixX(m.f, -pitch);
        iosApplyRotMatrix(out, &m, &ZUnitVector);
    }
}

/* Shares the function-scope matrix, so the limit paths cross-jump into one copy. */
#define applyLimitShared(L) ({                        \
    float limit = (L);                          \
    if (isNearlyZero(limit, 0.0001f) == 1) {      \
        out->q = ZUnitVector.q;                 \
    } else {                                    \
        if (limit > 1.4835299f)                 \
            limit = 1.4835299f;                 \
        else if (limit < -1.4835299f)           \
            limit = -1.4835299f;                \
        rotApplyXZ(&m2, out, -limit);            \
    }                                           \
})

int GAMEUTIL_act_pitch_rot(Vec4 *out, Vec4 *cur, float speed, float lo, float hi, int clip)
{
    int r = 0;
    Vec4 tmp;
    Matrix m;
    Matrix m2;
    float p, p2;

    if (isNearlyZero(speed, 0.0001f) == 1) {
        out->q = cur->q;
    } else {
        if (1.4835299f < lo)
            lo = 1.4835299f;
        else if (hi < -1.4835299f)
            hi = -1.4835299f;
        tmp.q = cur->q;
        p = getPitch(&tmp);
        r = 1;
        rotApplyX(&m, out, -speed, &tmp);
        if (lo < p) {
            if (0.0f <= speed) {
                out->q = tmp.q;
                r = 0;
            } else if (clip) {
                p2 = getPitch(out);
                if (p2 < lo)
                    applyLimitShared(lo);
            }
        } else if (p < hi) {
            if (speed <= 0.0f) {
                out->q = tmp.q;
                r = 0;
            } else if (clip) {
                p2 = getPitch(out);
                if (hi < p2)
                    applyLimitShared(hi);
            }
        } else {
            p2 = getPitch(out);
            if (lo < p2)
                applyLimitShared(lo);
            else if (p2 < hi)
                getPitchDir(out, hi);
        }
    }
    return r;
}

/* Clamp limit to +-85 deg and re-aim out at it; a macro so the matrix is addressed from $sp at each use. */
#define applyLimit(L) ({                          \
    float limit = (L);                            \
    if (isNearlyZero(limit, 0.0001f) == 1) {        \
        out->q = ZUnitVector.q;                   \
    } else {                                      \
        if (1.4835299f < limit)                   \
            limit = 1.4835299f;                   \
        else if (limit < -1.4835299f)             \
            limit = -1.4835299f;                  \
        iosRotMatrixX(m.f, -limit);               \
        iosApplyRotMatrix(out, &m, &ZUnitVector); \
    }                                             \
})

int GAMEUTIL_act_pitch_rot_limit_clip(Vec4 *out, Vec4 *cur, int axis, float speed, float lo, float hi)
{
    Matrix m;
    int r = GAMEUTIL_act_pitch_rot(out, cur, speed, lo, hi, axis);
    float zero = 0.0f;
    float p = iosGetACosfExact(out->f[2]);

    if (out->f[1] < zero)
        p = -p;
    if (1.4835299f < p)
        p = 1.4835299f;
    else if (p < -1.4835299f)
        p = -1.4835299f;
    if (lo < p) {
        applyLimit(lo);
        r = 1;
    } else if (p < hi) {
        applyLimit(hi);
        r = 1;
    }
    return r;
}

static inline int actYawRot(Vec4 *out, Vec4 *vector, float angle)
{
    Matrix matrix;

    if (isNearlyZero(angle, 0.0001f) == 1) {
        out->q = vector->q;
        return 0;
    } else {
        iosRotMatrixY(matrix.f, angle);
        iosApplyRotMatrix(out, &matrix, vector);
        return 1;
    }
}

int GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(Vec4 *out, Vec4 *cur, float speed, Vec4 *aim)
{
    Vec4 cross;
    float dot;
    int dir = 0;

    vu0_cross(&cross, cur, aim);
    if (cross.f[1] > 0.0f) {
        dir = 1;
    } else if (cross.f[1] < 0.0f) {
        dir = -1;
    } else {
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vaddw.x vf7, vf0, vf0w\n"
                             "vmul.xyz vf6, vf5, vf6\n"
                             "vaddax.x ACC, vf0, vf6x\n"
                             "vmadday.x ACC, vf7, vf6y\n"
                             "vmaddz.x vf6, vf7, vf6z\n"
                             "qmfc2.ni %0, vf6\n"
                             : "=r"(dot) : "r"(cur), "r"(aim));
        if (dot < 0.0f)
            dir = 1;
    }
    if (out != 0) {
        if (dir == 0)
            out->q = cur->q;
        else if (dir == 1)
            actYawRot(out, cur, speed);
        else
            actYawRot(out, cur, -speed);
    }
    return dir;
}

/* vu0_cross as a macro: the inline function gives near_to_aim_yaw_dir other registers. */
#define OUTER_PRODUCT(d, a, b) \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vopmula.xyz ACC, vf5, vf6\n" \
                         "vopmsub.xyz vf7, vf6, vf5\n" \
                         "vsub.w vf7, vf7, vf7\n" \
                         "sqc2 vf7, 0x0(%0)\n" \
                         : : "r"(d), "r"(a), "r"(b) : "memory")

static inline int is_sandwich(Vec4s *xa, Vec4s *xc, Vec4s *xb)
{
    Vec4 t1;
    Vec4 t2;
    Vec4 t3;
    register int r __asm__("$3");

    OUTER_PRODUCT(&t1, xb, xa);
    OUTER_PRODUCT(&t2, xb, xc);
    r = 0;
    if (t1.f[1] * t2.f[1] > 0.0f) {
        OUTER_PRODUCT(&t3, xa, xc);
        r = (t2.f[1] * t3.f[1]) > 0.0f;
    }
    return r;
}

int GAMEUTIL_near_to_aim_pitch_dir(Vec4 *out, int *rot, Vec4 *cur, Vec4 *aim, int axis, float speed, float a, float b)
{
    Vec4 v;
    int r;

    v.q = cur->q;
    {
        Vec4s c = {v.f[1], 0, v.f[2], 0};
        Vec4s t = {aim->f[1], 0, aim->f[2], 0};

        r = GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(0, (Vec4 *)&c, 0.0f, (Vec4 *)&t);
        if (out != 0) {
            if (r == 0)
                out->q = v.q;
            else if (r == 1)
                GAMEUTIL_act_pitch_rot(out, &v, speed, a, b, axis);
            else
                GAMEUTIL_act_pitch_rot(out, &v, -speed, a, b, axis);
        }
        if (rot != 0)
            *rot = r;
        {
            Vec4s unused; /* the Original has one more stack slot here */
            Vec4s xa = {aim->f[1], 0, aim->f[2], 0};
            Vec4s xb = {v.f[1], 0, v.f[2], 0};
            Vec4s xc = {out->f[1], 0, out->f[2], 0};
            Vec4s *pa = &xa;
            Vec4s *pb = &xb;
            Vec4s *pc = &xc;
            int s = is_sandwich(pa, pc, pb);
            register int one asm("$2") = 1;

            if (s == one) {
                if (out == 0)
                    return one;
                {
                    register s128 q asm("$2") = aim->q;
                    out->q = q;
                    __asm__("" : : "r"(q));
                }
                return 1;
            }
            return 0;
        }
    }
}

int GAMEUTIL_is_nearly_equal_zero(float value, float tolerance)
{
    return isNearlyZero(value, tolerance);
}

int GAMEUTIL_is_nearly_equal_zero3D(float *value, float tolerance)
{
    if (value[0] < 0.0f) {
        if (-value[0] <= tolerance) {
            goto checkY;
        } else {
            goto notNearZero;
        }
    } else {
        if (value[0] <= tolerance) {
            goto checkY;
        } else {
            goto notNearZero;
        }
    }

checkY:
    if (value[1] < 0.0f) {
        if (-value[1] <= tolerance) {
            goto checkZ;
        } else {
            goto notNearZero;
        }
    } else {
        if (value[1] <= tolerance) {
            goto checkZ;
        } else {
            goto notNearZero;
        }
    }

checkZ:
    if (value[2] < 0.0f) {
        if (-value[2] <= tolerance) {
            goto nearZero;
        } else {
            goto notNearZero;
        }
    } else {
        if (value[2] <= tolerance) {
            goto nearZero;
        } else {
            goto notNearZero;
        }
    }

nearZero:
    return 1;
notNearZero:
    return 0;
}

int GAMEUTIL_is_diff_nearly_equal_zero(float value, float other, float tolerance)
{
    value -= other;
    if (value < 0.0f) {
        if (-value <= tolerance) {
            goto nearZero;
        } else {
            goto notNearZero;
        }
    } else {
        if (value <= tolerance) {
            goto nearZero;
        } else {
            goto notNearZero;
        }
    }

nearZero:
    return 1;
notNearZero:
    return 0;
}

int GAMEUTIL_is_diff_nearly_equal_zero3D(Vec4 *a, Vec4 *b, float eps)
{
    Vec4 d;
    float *dp;
    vu0_sub3(&d, a, b);
    dp = d.f;
    if ((dp[0] < 0.0f ? -dp[0] : dp[0]) <= eps && (dp[1] < 0.0f ? -dp[1] : dp[1]) <= eps &&
        (dp[2] < 0.0f ? -dp[2] : dp[2]) <= eps) return 1;
    return 0;
}

static inline float sqrtF(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

int GAMEUTIL_get_answer_of_2jihouteishiki(float *x1, float *x2, float a, float b, float c)
{
    float d = b * b - a * 4.0f * c;
    int ok = 1;
    float t;
    if (d < 0.0f) ok = 0;
    d = sqrtF(d);
    *x1 = (d - b) / (a + a);
    *x2 = (-b - d) / (a + a);
    t = *x1;
    if (t < *x2) {
        *x1 = *x2;
        *x2 = t;
    }
    return ok;
}

/* Solves the quadratic for where the line p..q (direction q..r) is dist away: writes the two
   coefficients in descending order and returns whether real roots exist. The empty asms keep the
   zero initialisations as separate copies of a, as in the Original. */
int GAMEUTIL_get_cross_position_coefficient_t_by_dist_factor(float dist, float *t0, float *t1, float *p, float *q,
    float *r)
{
    float a, b, c;
    float d;
    float s;
    float e;
    int i;
    int ok;

    i = a = 0.0f;
    b = i;
    __asm__("" : "+f"(b));
    __asm__("" : "=f"(c) : "0"(a));
    for (i = 0; i < 3; i++) {
        float u = r[i] - q[i];
        float v = q[i] - p[i];
        c += v * v;
        a += u * u;
        b += (u + u) * v;
    }
    c -= dist * dist;
    d = b * b - a * 4.0f * c;
    ok = 1;
    if (d < 0.0f) {
        ok = 0;
    }
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(d) : "f"(d)); s = d;
    c = a;
    *t0 = (s - b) / (c + c);
    *t1 = (-b - s) / (c + c);
    e = *t0;
    if (e < *t1) {
        *t0 = *t1;
        *t1 = e;
    }
    return ok;
}

void GAMEUTIL_get_xyz_axis_from_quaternion(Vec4 *a0, Vec4 *a1, Vec4 *a2, Vec4 *a3)
{
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%3)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubz.x vf6, vf7, vf7z\n"
        "vaddx.y vf6, vf0, vf6x\n"
        "vsuby.x vf6, vf0, vf5y\n"
        "vsubz.x vf6, vf6, vf5z\n"
        "vaddw.z vf6, vf8, vf8w\n"
        "vsub.w vf6, vf6, vf6\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.x vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%0)\n"
        "lqc2 vf4, 0x0(%3)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vaddy.z vf6, vf0, vf7y\n"
        "vsubw.z vf6, vf6, vf7w\n"
        "vsubx.y vf6, vf0, vf5x\n"
        "vsubz.y vf6, vf6, vf5z\n"
        "vaddz.x vf6, vf7, vf7z\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.y vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%1)\n"
        "lqc2 vf4, 0x0(%3)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubx.z vf6, vf0, vf5x\n"
        "vsuby.z vf6, vf6, vf5y\n"
        "vaddw.y vf6, vf7, vf7w\n"
        "vsuby.x vf6, vf8, vf8y\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.z vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%2)\n"
        ".set reorder\n"
        : : "r"(a0), "r"(a1), "r"(a2), "r"(a3) : "memory");
}

static inline int dldCount(int *h)
{
    int off = *h & 0x3FFFF;
    GameutilSegment *t = off != 0 ? *(GameutilSegment **)((char *)h - off) : 0;
    return (t != 0 && t != (GameutilSegment *)DldSysUndefSymbol) ? t->num : 0;
}

static inline void *dldObj(int *h)
{
    int off = *h & 0x3FFFF;
    GameutilSegment *t = off != 0 ? *(GameutilSegment **)((char *)h - off) : 0;
    return (t != 0 && t != (GameutilSegment *)DldSysUndefSymbol) ? t->data : 0;
}

void *GAMEUTIL_get_segment_num_and_data(int *count, int *handle)
{
    if (count) *count = dldCount(handle);
    return dldObj(handle);
}

int GAMEUTIL_check_parent_flag(void *actor)
{
    GameutilLayout *l = GetLayoutClass(actor);
    if (l == 0)
        goto no;
    if (l->parentFlag == 0)
        goto no;
    return 1;
no:
    return 0;
}

int GAMEUTIL_get_parent_collision_attribute(long *out, char *object)
{
    return GetParentCharColAttr(out, object);
}

void *GAMEUTIL_get_parent_object(void *actor)
{
    void *l = GetLayoutClass(actor);
    if (l == 0)
        return 0;
    return GetLayoutParentObj(l);
}

float *GAMEUTIL_get_parent_plane(void *object, int characterPlane)
{
    GameutilLayout *layout = GetLayoutClass(object);
    if (layout && layout->parentFlag) {
        if (characterPlane) {
            GameutilCharacter *character = GetCharacterClass(object);
            if (character) return character->parentPlane;
        }
        return GetGeometryPointerSurfacePlane(layout->geometry);
    }
    return 0;
}

void GAMEUTIL_get_local_quaternion(Vec4 *out, void *object) {
    s128 quat;
    GameutilCharacter *character;

    character = GetCharacterClass(object);
    if (character != NULL) {
        quat = character->rootQuat.q;
    } else {
        quat = GetLayoutClass(object)->quat->q;
    }
    out->q = quat;
}

void GAMEUTIL_get_local_directionX(Vec4 *out, void *object) { 
    s128 quaternion;
    s128 quat;
    GameutilCharacter *character;

    character = GetCharacterClass(object);
    if (character != NULL) {
        quat = character->rootQuat.q;
    } else {
        quat = GetLayoutClass(object)->quat->q;
    }
    quaternion = quat;
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubz.x vf6, vf7, vf7z\n"
        "vaddx.y vf6, vf0, vf6x\n"
        "vsuby.x vf6, vf0, vf5y\n"
        "vsubz.x vf6, vf6, vf5z\n"
        "vaddw.z vf6, vf8, vf8w\n"
        "vsub.w vf6, vf6, vf6\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.x vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(&quaternion) : "memory");
}

void GAMEUTIL_get_local_directionY(Vec4 *out, void *object) { 
    s128 quaternion;
    s128 quat;
    GameutilCharacter *character;

    character = GetCharacterClass(object);
    if (character != NULL) {
        quat = character->rootQuat.q;
    } else {
        quat = GetLayoutClass(object)->quat->q;
    }
    quaternion = quat;
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vaddy.z vf6, vf0, vf7y\n"
        "vsubw.z vf6, vf6, vf7w\n"
        "vsubx.y vf6, vf0, vf5x\n"
        "vsubz.y vf6, vf6, vf5z\n"
        "vaddz.x vf6, vf7, vf7z\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.y vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(&quaternion) : "memory");
}

void GAMEUTIL_get_local_directionZ(Vec4 *out, void *object) { 
    s128 quaternion;
    s128 quat;
    GameutilCharacter *character;

    character = GetCharacterClass(object);
    if (character != NULL) {
        quat = character->rootQuat.q;
    } else {
        quat = GetLayoutClass(object)->quat->q;
    }
    quaternion = quat;
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%1)\n"
        "vmul.xyzw vf5, vf4, vf4\n"
        "vmr32.xyzw vf6, vf4\n"
        "vmul.xyzw vf7, vf6, vf4\n"
        "vmr32.xyzw vf6, vf6\n"
        "vmul.xyzw vf8, vf6, vf4\n"
        "vsubx.z vf6, vf0, vf5x\n"
        "vsuby.z vf6, vf6, vf5y\n"
        "vaddw.y vf6, vf7, vf7w\n"
        "vsuby.x vf6, vf8, vf8y\n"
        "vsub.w vf6, vf0, vf0\n"
        "vadd.w vf5, vf0, vf0\n"
        "vmulw.xyz vf6, vf6, vf5w\n"
        "vaddw.z vf6, vf6, vf0w\n"
        "sqc2 vf6, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(&quaternion) : "memory");
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

static inline int isZeroVector(float *v)
{
    float eps = 0.001f;

    if (ABS(v[0]) <= eps && ABS(v[1]) <= eps && ABS(v[2]) <= eps) {
        return 1;
    }
    return 0;
}

int GAMEUTIL_get_offset_position_by_option_space(Vec4 *out, Vec4 *base, float *offset, int space, Vec4 *ax,
    Vec4 *ay, Vec4 *az)
{
    Vec4 axes[3];

    if (!isZeroVector(offset)) {
        if (space == 1) {
            axes[0].q = ax->q;
            axes[1].q = ay->q;
            axes[2].q = az->q;
        } else {
            axes[0].q = XUnitVector.q;
            axes[1].q = YUnitVector.q;
            axes[2].q = ZUnitVector.q;
        }
        GetOffsetPositionAxis(out, base, offset, &axes[0], &axes[1], &axes[2]);
        return 1;
    }
    out->q = base->q;
    return 0;
}

void GAMEUTIL_add_local_offset_root_position(Vec4 *out, void *obj, float x, float y, float z)
{
    struct { float off[4]; Vec4 q; Vec4 ax; Vec4 ay; Vec4 az; } L;
    GameutilCharacter *cc;
    Vec4 *p0;
    Vec4 *p1;
    Vec4 *p2;

    L.off[0] = x;
    L.off[1] = y;
    L.off[2] = z;
    L.off[3] = 0;
    cc = GetCharacterClass(obj);
    if (cc != 0)
        L.q.q = cc->rootQuat.q;
    else
        L.q.q = GetLayoutClass(obj)->quat->q;
    p2 = &L.ax;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubz.x vf6, vf7, vf7z\n"
                         "vaddx.y vf6, vf0, vf6x\n"
                         "vsuby.x vf6, vf0, vf5y\n"
                         "vsubz.x vf6, vf6, vf5z\n"
                         "vaddw.z vf6, vf8, vf8w\n"
                         "vsub.w vf6, vf6, vf6\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.x vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(p2), "r"(&L.q) : "memory");
    p1 = &L.ay;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(p1), "r"(&L.q) : "memory");
    p0 = &L.az;
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(p0), "r"(&L.q) : "memory");
    GAMEUTIL_get_offset_position_by_option_space(out, GetLayoutClass(obj)->pos, L.off, 1, p2, p1, p0);
}

int GAMEUTIL_get_node_posi_by_id(Vec4 *out, void *o, int id)
{
    if (o == 0)
        return 0;
    if (id == -1)
        out->q = GetLayoutClass(o)->pos->q;
    else
        GetMotionNodePos(out, o, id, 1);
    return 1;
}

int GAMEUTIL_get_node_quaternion_posi_by_id(Vec4 *quat, Vec4 *pos, void *object, int id)
{
    return GAMEUTIL_get_node_quaternion_posi_by_id_extend(quat, pos, object, id, 0, 0);
}

static inline int isExtendId(int id)
{
    int ret = 0;
    if (id > 0) {
        if (id & 0x10000) ret = 1;
    }
    return ret;
}

int GAMEUTIL_get_node_quaternion_posi_by_id_extend(Vec4 *quat, Vec4 *pos, void *object, int id, int toolCoord,
    int extToolCoord)
{
    if (object == 0) {
        return 0;
    }
    if (id == -1) {
        GameutilCharacter *cc = GetCharacterClass(object);
        if (cc != 0) {
            quat->q = cc->rootQuat.q;
        } else {
            quat->q = GetLayoutClass(object)->quat->q;
        }
        pos->q = GetLayoutClass(object)->pos->q;
    } else if (isExtendId(id) == 1) {
        if (extToolCoord == 1) {
            GetMotionNodeQuaternionPosToolCoord(quat, pos, object, id, 1);
        } else {
            GetMotionNodeQuaternionPos(quat, pos, object, id, 1);
        }
    } else if (toolCoord == 1) {
        GetMotionNodeQuaternionPosToolCoord(quat, pos, object, id, toolCoord);
    } else {
        GetMotionNodeQuaternionPos(quat, pos, object, id, 1);
    }
    return 1;
}

static inline float distanceXYZ(Vec4 *to, Vec4 *from)
{
    float length;
    __asm__ __volatile__(
        "lqc2 vf5, 0(%1)\n"
        "lqc2 vf6, 0(%2)\n"
        "vsub.xyzw vf7, vf5, vf6\n"
        "vmul.xyz vf7, vf7, vf7\n"
        "vmulax.w ACC, vf0, vf7x\n"
        "vmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\n"
        "vsqrt Q, vf7w\n"
        "vwaitq\n"
        "cfc2 $2, $vi22\n"
        "mtc1 $2, %0\n"
        : "=f"(length) : "r"(to), "r"(from) : "$2");
    return length;
}

static inline void quatPosToMatrix(Vec4 *m, Vec4 *qp, Vec4 *pos)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pos), "r"(qp));
}

float GAMEUTIL_is_inside_of_region_ratio(int type, Vec4 *pos, Vec4 *center, Vec4 *quat,
                                         float x0, float y0, float z0, float x1, float y1, float z1)
{
    float r = 0.0f;
    Vec4 m[4];

    if (type == 0) {
        r = 1.0f - GAMEUTIL_get_dist_ratio(distanceXYZ(pos, center), x0, x1);
    } else {
        register Vec4 *mp __asm__("$2") = m;
        __asm__ volatile("");
        __asm__("" : "+r"(mp));
        quatPosToMatrix(mp, quat, center);
        if (type == 1) {
            Vec4 ein = {.f = {x0, y0, z0, 1.0f}};
            Vec4 eout = {.f = {x1, y1, z1, 1.0f}};
            r = GetRateInOutEllipticalSphereVolume(m, pos, &ein, &eout);
        } else if (type == 2) {
            __asm__ __volatile__("break 0");
        } else if (type == 3) {
            Vec4 cin = {.f = {x0, y0, z0, 1.0f}};
            Vec4 cout = {.f = {x1, y1, z1, 1.0f}};
            r = GetRateInOutCubeVolume(m, pos, &cin, &cout);
        } else {
            __asm__ __volatile__("break 0");
        }
    }
    return r;
}

float GAMEUTIL_get_new_velocity(float vel, float min, float accel, float max, float dt)
{
    float v = min;
    float d = vel - min;

    if (d >= 0.0f || isNearlyZero(d, 0.01f) == 1) {
        v = vel + accel * dt;
    }
    if (max < v) {
        v = max;
    }
    return v;
}

float GAMEUTIL_get_new_velocity_by_brake(float v, float b, float minimum, float delta)
{
    float r = GAMEUTIL_get_new_velocity_by_brake_abs(v < 0.0f ? -v : v, b, minimum, delta);
    if (v >= 0.0f) return r;
    return -r;
}

float GAMEUTIL_get_new_velocity_by_brake_abs(float speed, float brake, float minimum, float delta)
{
    float result;

    result = minimum;
    if (brake >= 0.0f) {
        result = speed - (brake * delta);
        if (result < minimum) {
            result = minimum;
        }
    }
    return result;
}

float GAMEUTIL_get_velocity_by_diff_move(int absolute, float fallback, float from, float to, float time)
{
    float result;

    result = fallback;
    if (time != 0.0f) {
        result = (to - from) / time;
        if ((absolute != 0) && (result < 0.0f)) {
            result = -result;
        }
    }
    return result;
}

float GAMEUTIL_get_velocity_by_diff_move3D(Vec4 *to, Vec4 *from,
                                           float fallback, float time)
{
    if (time == 0.0f)
        return fallback;
    return distanceXYZ(to, from) / time;
}

void GAMEUTIL_get_vector_velocity_by_diff_move3D(Vec4 *out, Vec4 *fallback,
                                               Vec4 *from, Vec4 *to,
                                               float time)
{
    if (time <= 0.0f) {
        out->q = fallback->q;
    } else {
        vu0_sub3(out, to, from);
        vu0_scale3(out, out, 1.0f / time);
    }
}

float GAMEUTIL_get_move_limit_position(float *ratio, float cur, float target, float speed, float dt)
{
    float diff = target - cur;
    float step;

    if (diff < 0.0f) {
        step = speed * dt;
        if (-diff <= step) {
            goto reach;
        }
        goto move;
    }
    step = speed * dt;
    if (diff <= step) {
reach:
        if (ratio != 0) {
            if (dt != 0.0f) {
                speed = diff / dt;
                if (speed < 0.0f) {
                    speed = -speed;
                }
            }
            *ratio = speed;
        }
        return target;
    }
move:
    if (ratio != 0) {
        *ratio = speed;
    }
    if (diff > 0.0f) {
        return cur + step;
    }
    return cur - step;
}

static inline float lengthSquareXYZ(Vec4 *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2 $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

int GAMEUTIL_get_move_limit_position3D(Vec4 *out, float *ratio, Vec4 *cur, Vec4 *target, float speed, float dt)
{
    Vec4 from;
    Vec4 diff;
    Vec4 step;
    float limit;
    float lengthSquare;

    from.q = cur->q;
    limit = speed * dt;
    vu0_sub3(&diff, target, &from);
    lengthSquare = lengthSquareXYZ(&diff);
    if (lengthSquare <= limit * limit) {
        out->q = target->q;
        if (ratio != 0) {
            if (dt != 0.0f) {
                speed = distanceXYZ(&from, out) / dt;
            }
            *ratio = speed;
        }
        return 0;
    }
    vu0_scale3(&step, &diff, limit / sqrtF(lengthSquare));
    vu0_add3(out, &from, &step);
    if (ratio != 0) {
        *ratio = speed;
    }
    return 1;
}

float GAMEUTIL_get_vel_limit_position(float cur, float target, float speed, float dt)
{
    float d;
    if (0.0f <= speed) {
        d = target - cur;
        speed *= dt;
        if ((d < 0.0f ? -d : d) <= speed)
            return target;
        if (0.0f <= d)
            return cur + speed;
        return cur - speed;
    }
    return target;
}

int GAMEUTIL_is_inverse_move_direction(Vec4 *a, Vec4 *b, Vec4 *c)
{
    Vec4 d1;
    Vec4 d2;
    float r;
    vu0_sub3(&d1, b, a);
    vu0_sub3(&d2, c, b);
    r = vu0_dot3(&d1, &d2);
    if (r < 0.0f) return 1;
    return 0;
}

float GAMEUTIL_mul_ratio(int clamp, float a, float r)
{
    if (clamp != 0) {
        if (r <= 0.0f)
            return 0.0f;
        if (1.0f <= r)
            return a;
    }
    return r * a;
}

int GAMEUTIL_check_and_get_normalize_vector(Vec4 *out, float *magnitude,
                                           Vec4 *vector)
{
    float length = vu0_length3(vector);

    if (magnitude)
        *magnitude = length;
    if (!isNearlyZero(length, 0.0001f)) {
        vu0_scale3(out, vector, 1.0f / length);
        return 1;
    }
    return 0;
}

int GAMEUTIL_get_motion_kind(void *obj)
{
    GameutilCharacter *c = GetCharacterClass(obj);

    if (c != 0) {
        return c->motionKind;
    }
    return (int)c;
}

void GAMEUTIL_get_divide_vector_value(float *a, float *b, float *c, Vec4 *v, Vec4 *x, Vec4 *y, Vec4 *z)
{
    if (a != 0) *a = vu0_dot3(v, x);
    if (b != 0) *b = vu0_dot3(v, y);
    if (c != 0) *c = vu0_dot3(v, z);
}

void GAMEUTIL_get_except_axis_vector(Vec4 *out, Vec4 *value, Vec4 *axis)
{
    iosGetExceptAxisVector(out, value, axis);
}

float GAMEUTIL_convert_from_cos_to_linear_ratio(float c)
{
    return 1.0f - iosGetACosfExact(c) / 3.1415926f;
}

void GAMEUTIL_act_axis_rot_root_quaternion(void *obj, Vec4 *axis, float angle)
{
    Vec4 v[2];
    GameutilLayout *cls = GetLayoutClass(obj);

    SetQuaternionByAxisRotate(&v[0], -(int)(angle * 32768.0f / 3.14159262f), axis->f[0], axis->f[1], axis->f[2]);
    vu0_quatMul(&v[1], cls->quat, &v[0]);
    func_000078C8(obj, &v[1]);
}

void GAMEUTIL_act_axis_rot_root_quaternion_abs(void *q, Vec4 *axis, float ang)
{
    Vec4 r;
    SetQuaternionByAxisRotate(&r, -(int)(ang * 32768.0f / 3.1415926f), axis->f[0], axis->f[1], axis->f[2]);
    func_000078C8(q, &r);
}

float GAMEUTIL_get_difference_value(int mode, float a, float b)
{
    if (mode == 1)
        return GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(a, b);
    return b - a;
}

float GAMEUTIL_get_increase_value(int mode, float a, float b)
{
    if (mode == 1)
        return GAMEUTIL_increase_yaw(0, a, b);
    return a + b;
}

int GAMEUTIL_is_between_value(int mode, float value, float first, float second)
{
    if (mode == 1)
        return GAMEUTIL_is_between_yaw_and_yaw(value, first, second);
    return GAMEUTIL_is_between_pitch_and_pitch(value, first, second);
}

int GAMEUTIL_is_max_input(float x, float y)
{
    int result;

    result = 1;
    if (!(((x * x) + (y * y)) > 0.98999995f)) {
        result = 0;
    }
    return result;
}

void GAMEUTIL_convert_from_lw_to_game_coord(Vec4 *v)
{
    v->f[0] = -v->f[0];
    v->f[2] = -v->f[2];
}

float GAMEUTIL_increase_yaw(int *moved, float yaw, float delta)
{
    return increaseYaw(moved, yaw, delta);
}

float GAMEUTIL_increase_yaw_limit(int *moved, int option, float yaw, float delta,
                                     float upper, float lower)
{
    return GAMEUTIL_increase_yaw_limit_extend(yaw, delta, upper, lower, moved, 1, 1, option);
}

void GAMEUTIL_increase_yaw_region(float yaw, float delta, float center, float width, int *moved, int option)
{
    float half = width * 0.5f;
    float neg;
    float upper = center;

    if (!isNearlyZero(half, 0.0001f)) {
        upper = func_00007948(center + half);
    }
    width = center;
    neg = -half;
    if (!isNearlyZero(neg, 0.0001f)) {
        width = func_00007948(center + neg);
    }
    GAMEUTIL_increase_yaw_limit_extend(yaw, delta, upper, width, 0, 1, 1, option);
    moved = 0;
}

float GAMEUTIL_increase_yaw_limit_clip(int *moved, int option, float yaw, float delta,
                                     float upper, float lower)
{
    return GAMEUTIL_increase_yaw_limit_clip_extend(moved, 1, 1, option, yaw, delta, upper, lower);
}

float GAMEUTIL_increase_yaw_limit_clip_extend(int *out, int clipMin, int clipMax, int option, float yaw, float add,
    float min, float max)
{
    int flag = 0;
    float r;
    float dmin;

    r = GAMEUTIL_increase_yaw_limit_extend(yaw, add, min, max, &flag, clipMin, clipMax, option);
    if (!GAMEUTIL_is_between_yaw_and_yaw(r, min, max)) {
        dmin = GAMEUTIL_get_difference_yaw_and_yaw(r, min);
        if (dmin <= GAMEUTIL_get_difference_yaw_and_yaw(r, max)) {
            if (clipMin == 1) {
                flag = clipMin;
                r = min;
            }
        } else if (clipMax == 1) {
            flag = clipMax;
            r = max;
        }
    }
    if (out != 0)
        *out = flag;
    return r;
}

float GAMEUTIL_get_limit_clip_yaw_abs(int *clipped, float yaw, float center, float left, float right)
{
    int changed = 0;
    if (!GAMEUTIL_is_between_yaw_and_yaw_extend_abs(yaw, center, left, right)) {
        float movement = GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(center, yaw);
        yaw = left;
        if (!(0.0f <= movement)) yaw = right;
        changed = 1;
    }
    if (clipped) *clipped = changed;
    return yaw;
}

float GAMEUTIL_increase_pitch(int *changed, int clamp, float pitch, float add, float max, float min)
{
    int r;
    float out;
    r = 0;
    out = pitch;
    if (isNearlyZero(add, 0.0001f) == 0) {
        if (max > 1.4835299f) {
            max = 1.4835299f;
        } else if (min < -1.4835299f) {
            min = -1.4835299f;
        }
        if (max < pitch) {
            if (add < 0.0f) {
                out = pitch + add;
                if (out < max && clamp != 0) {
                    out = max;
                }
                r = 1;
            }
        } else if (pitch < min) {
            if (add > 0.0f) {
                out = pitch + add;
                if (min < out && clamp != 0) {
                    out = min;
                }
                r = 1;
            }
        } else {
            out = pitch + add;
            if (max < out) {
                out = max;
            } else if (out < min) {
                out = min;
            }
            r = 1;
        }
    }
    if (changed != 0) {
        *changed = r;
    }
    return out;
}

static inline float increasePitchChanged(int *changed, int clamp, float pitch, float add, float max, float min)
{
    int r;
    float out;
    r = 0;
    out = pitch;
    if (isNearlyZero(add, 0.0001f) == 0) {
        if (max > 1.4835299f) {
            max = 1.4835299f;
        } else if (min < -1.4835299f) {
            min = -1.4835299f;
        }
        if (max < pitch) {
            if (add < 0.0f) {
                out = pitch + add;
                if (out < max && clamp != 0) {
                    out = max;
                }
                r = 1;
            }
        } else if (pitch < min) {
            if (add > 0.0f) {
                out = pitch + add;
                if (min < out && clamp != 0) {
                    out = min;
                }
                r = 1;
            }
        } else {
            out = pitch + add;
            if (max < out) {
                out = max;
            } else if (out < min) {
                out = min;
            }
            r = 1;
        }
    }
    if (changed != 0) {
        *changed = r;
    }
    return out;
}

float GAMEUTIL_increase_pitch_limit_clip(int *changed, int clamp, float pitch, float add, float max, float min)
{
    int r;
    float out;
    r = 0;
    out = increasePitchChanged(&r, clamp, pitch, add, max, min);
    if (max < out) {
        out = max;
        r = 1;
    } else if (out < min) {
        out = min;
        r = 1;
    }
    if (changed != 0) {
        *changed = r;
    }
    return out;
}

float GAMEUTIL_get_difference_yaw_and_yaw(float a, float b)
{
    float d = b - a;
    if (d < 0.0f)
        d = -d;
    if (3.1415926f < d)
        d = 6.2831852f - d;
    return d;
}

float GAMEUTIL_get_difference_yaw_and_yaw_extend(int *inner, int mode, float a, float b, float c)
{
    return diffExtend(inner, mode, a, b, c);
}

float GAMEUTIL_get_difference_pitch_and_pitch(float a, float b)
{
    float d;

    d = b - a;
    if (d < 0.0f) {
        d = -d;
    }
    return d;
}

float GAMEUTIL_get_move_radi_from_yaw1_to_yaw2(float a, float b)
{
    return moveRadi(a, b);
}

float GAMEUTIL_get_move_radi_from_pitch1_to_pitch2(float from, float to)
{
    return to - from;
}

static inline int between_yaw(float yaw, float yaw0, float yaw1)
{
    float diff = yaw0 - yaw1;
    int wrap = 0;

    if (diff < 0.0f) {
        if (diff < -3.1415926f) {
            goto wrapped;
        }
    } else if (diff > 3.1415926f) {
    wrapped:
        wrap = 1;
    }
    if ((yaw0 <= yaw && yaw <= yaw1) || (yaw1 <= yaw && yaw <= yaw0)) {
        if (wrap) {
            return 0;
        }
        return 1;
    }
    if (wrap) {
        return 1;
    }
    return 0;
}

/* Returns whether yaw lies between yaw0 and yaw1, taking the short way around
   the circle: when the two bounds are more than PI apart the result inverts. */
int GAMEUTIL_is_between_yaw_and_yaw(float yaw, float yaw0, float yaw1)
{
    return between_yaw(yaw, yaw0, yaw1);
}

int GAMEUTIL_is_between_yaw_and_yaw_extend_abs(float yaw, float base, float yaw1, float yaw2)
{
    if (between_yaw(yaw, base, yaw1) == 1 || between_yaw(yaw, base, yaw2) == 1) {
        return 1;
    }
    return 0;
}

static inline int is_between(float value, float first, float second)
{
    if (((first <= value) && (value <= second)) || ((second <= value) && (value <= first))) {
        return 1;
    }
    return 0;
}

int GAMEUTIL_is_between_pitch_and_pitch(float value, float first, float second)
{
    return is_between(value, first, second);
}

static inline int is_over_pi(float d)
{
    int r = 0;
    if (d < 0.0f) {
        if (d < -3.1415926f)
            goto yes;
        goto no;
    }
    if (3.1415926f < d)
        goto yes;
    goto no;
yes:
    r = 1;
no:
    return r;
}

static inline float addYaw(float yaw, float delta)
{
    float y = yaw;

    if (isNearlyZero(delta, 0.0001f) == 0) {
        y = func_00007948(yaw + delta);
    }
    return y;
}

int GAMEUTIL_is_inside_of_region_yaw(float *lo, float *hi, float yaw, float center, float range)
{
    float h = range * 0.5f;
    float a = addYaw(center, h);
    float b = addYaw(center, -h);
    float d;
    int wrap;

    if (lo != 0)
        *lo = a;
    if (hi != 0)
        *hi = b;
    d = a - b;
    wrap = is_over_pi(d); __asm__("" : "+r"(wrap));
    if ((a <= yaw && yaw <= b) || (b <= yaw && yaw <= a))
        return wrap == 0;
    return wrap != 0;
}

static inline int is_reach(float *out, float a, float b, float aim)
{
    float d = a - b;
    int wrap = 0;
    int r;

    if (d < 0.0f ? d < -3.14159255f : d > 3.14159255f) {
        wrap = 1;
    }
    if ((a <= aim && aim <= b) || (b <= aim && aim <= a)) {
        r = wrap == 0;
    } else {
        r = wrap != 0;
    }
    if (r == 1) {
        goto hit;
    }
    d = aim - b;
    if (d < 0.0f) {
        d = -d;
    }
    if (d > 3.14159255f) {
        d = 6.2831851f - d;
    }
    r = isNearZeroAbs(d, 0.0001f);
    if (r == 1) {
    hit:
        if (out != 0) {
            *out = aim;
        }
        return 1;
    }
    if (out != 0) {
        *out = b;
    }
    return 0;
}

int GAMEUTIL_is_reach_aim_yaw_angle(float *out, float a, float b, float aim)
{
    return is_reach(out, a, b, aim);
}

static inline int reaches_pitch(float from, float next, float aim, float *out)
{
    int reached;
    float delta;
    reached = is_between(aim, from, next);
    if (reached != 1) {
        delta = aim - next;
        if (delta < 0.0f) {
            delta = -delta;
        }
        reached = isNearlyZero(delta, 0.0001f);
    }
    if (reached == 1) {
        if (out != 0) {
            *out = aim;
        }
        return 1;
    }
    if (out != 0) {
        *out = next;
    }
    return 0;
}

int GAMEUTIL_is_reach_aim_pitch_angle(float from, float next, float aim, float *out)
{
    return reaches_pitch(from, next, aim, out);
}

int GAMEUTIL_near_to_aim_yaw_angle(float *cur, int *dir, float from, float step, float aim)
{
    int d = GAMEUTIL_inc_or_dec_for_near_to_aim_yaw(cur, from, step, aim);

    if (dir != 0) {
        *dir = d;
    }
    return is_reach(cur, from, *cur, aim);
}

int GAMEUTIL_near_to_aim_pitch_angle(float *out, int *direction, int clip,
                                    float from, float step, float aim, float high, float low)
{
    int result = GAMEUTIL_inc_or_dec_for_near_to_aim_pitch(out, clip, from, step, aim, high, low);

    if (direction != 0) {
        *direction = result;
    }
    return reaches_pitch(from, *out, aim, out);
}

void GAMEUTIL_get_yaw_matrix(Matrix *matrix, float yaw)
{
    iosRotMatrixY(matrix, yaw);
}

void GAMEUTIL_get_pitch_matrix(Matrix *out, Vec4 *dir, float pitch)
{
    Vec4 axis;
    Vec4 rotation;
    vu0_cross(&axis, &YUnitVector, dir);
    SetQuaternionByAxisRotateVWithNoRegularize(&rotation, (int)(pitch * 32768.0f / 3.1415926f), &axis);
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
        "lqc2 vf11, 0x0(%0)\n"
        "vmr32.w vf14, vf0\n"
        "vmr32.w vf15, vf0\n"
        "vmr32.w vf16, vf0\n"
        "vopmula.xyz ACC, vf11, vf12\n"
        "vmadd.xyz vf11, vf0, vf0\n"
        "vmadd.xyz vf10, vf11, vf12\n"
        "vmul.xyz vf13, vf11, vf10\n"
        "vopmula.xyz ACC, vf11, vf10\n"
        "vmaddw.xyz vf15, vf10, vf11w\n"
        "vmsubw.xyz vf16, vf10, vf11w\n"
        "vopmula.xyz ACC, vf13, vf12\n"
        "vmadd.xyz vf17, vf13, vf12\n"
        "vopmula.xyz ACC, vf15, vf12\n"
        "vmadd.xyz vf15, vf0, vf0\n"
        "vsub.xyz vf14, vf12, vf17\n"
        "vmove.yz vf17, vf14\n"
        "vmove.y vf14, vf16\n"
        "vmove.y vf16, vf15\n"
        "vmove.y vf15, vf17\n"
        "vmove.z vf14, vf15\n"
        "vmove.z vf15, vf16\n"
        "vmove.z vf16, vf17\n"
        "sqc2 vf14, 0x0(%1)\n"
        "sqc2 vf15, 0x10(%1)\n"
        "sqc2 vf16, 0x20(%1)\n"
        ".set reorder\n"
        : : "r"(rotation.f), "r"(out) );
    __asm__ __volatile__("sqc2 vf0, 0(%0)\n" : : "r"(&out->v[3]) : "memory");
}

void GAMEUTIL_get_direction_by_yaw(Vec4 *out, float yaw)
{
    Matrix m;
    iosRotMatrixY(&m, yaw);
    iosApplyRotMatrix(out, &m, &ZUnitVector);
}

static inline void quatToMatrix(Vec4 *m, Vec4 *quat)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         : : "r"(quat));
    __asm__ __volatile__("sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m + 3) : "memory");
}

static inline void rotateYaw(Vec4 *out, float yaw)
{
    Vec4 m[4];

    iosRotMatrixY(m, yaw);
    iosApplyRotMatrix(out, m, &ZUnitVector);
}

static inline void pitchMatrix(Vec4 *rot, Vec4 *dir, float pitch)
{
    Vec4 axis;
    Vec4 quat;

    vu0_cross(&axis, &YUnitVector, dir);
    SetQuaternionByAxisRotateVWithNoRegularize(&quat, (int)(pitch * 32768.0f / 3.14159262f), &axis);
    quatToMatrix(rot, &quat);
}

void GAMEUTIL_get_direction_by_yaw_pitch(Vec4 *out, float yaw, float pitch)
{
    Vec4 rot[4];

    rotateYaw(out, yaw);
    pitchMatrix(rot, out, pitch);
    iosApplyRotMatrix(out, rot, out);
}

float GAMEUTIL_get_yaw_by_direction(Vec4 *dir)
{
    float var_f2;

    var_f2 = iosGetACosfExact(dir->f[2]);
    if (dir->f[0] < 0.0f) {
        var_f2 = -var_f2;
    }
    return var_f2;
}

int GAMEUTIL_get_yaw_pitch_by_direction(float *yaw, float *pitch, Vec4 *dir)
{
    Vec4s v __attribute__((aligned(16)));

    v = (Vec4s){dir->f[0], 0.0f, dir->f[2], 0.0f};
    vu0_normalize3(&v.x, &v.x);
    {
        float a = iosGetACosfExact(v.z);
        if (v.x < 0.0f) {
            a = -a;
        }
        *yaw = a;
    }
    *pitch = iosGetACosfExact(vu0_dot3(&v.x, dir));
    if (dir->f[1] < 0.0f) {
        *pitch = -*pitch;
    }
    return GAMEUTIL_is_yaw_pitch_get_direction(dir);
}

int GAMEUTIL_is_yaw_pitch_get_direction(Vec4 *dir)
{
    float y = dir->f[1];

    if (y < 0.0f) {
        if (-0.9999f <= y) {
            goto ok;
        } else {
            goto ng;
        }
    } else {
        if (y <= 0.9999f) {
            goto ok;
        } else {
            goto ng;
        }
    }

ok:
    return 1;
ng:
    return 0;
}

float GAMEUTIL_get_interp_yaw(float from, float to, float t)
{
    float d;
    float diff;
    int pos;

    if (t <= 0.0f) {
        return from;
    }
    if (1.0f <= t) {
        return to;
    }
    d = to - from;
    if (d < 0.0f) {
        d = -d;
    }
    pos = 1;
    if (to < from) {
        pos = 0;
    }
    if (3.1415925026f < d) {
        d = 6.28318501f - d;
        pos = !pos;
    }
    if (pos) {
        diff = d;
    } else {
        diff = -d;
    }
    return increaseYaw(0, from, t * diff);
}

float GAMEUTIL_get_pitch_radi(Vec4 *dir)
{
    float var_f2;

    var_f2 = iosGetACosfExact(dir->f[2]);
    if (dir->f[1] < 0.0f) {
        var_f2 = -var_f2;
    }
    if (var_f2 > 1.4835298061370849609375f) {
        var_f2 = 1.4835298061370849609375f;
    } else if (var_f2 < -1.4835298061370849609375f) {
        var_f2 = -1.4835298061370849609375f;
    }
    return var_f2;
}

void GAMEUTIL_get_pitch_dir(Vec4 *out, float pitch)
{
    Matrix matrix;
    if (isNearlyZero(pitch, 0.0001f) == 1) {
        out->q = ZUnitVector.q;
    } else {
        if (pitch > 1.483529806137085f) {
            pitch = 1.483529806137085f;
        }
        else if (pitch < -1.483529806137085f) {
            pitch = -1.483529806137085f;
        }
        iosRotMatrixX(&matrix, -pitch);
        iosApplyRotMatrix(out, &matrix, &ZUnitVector);
    }
}

static inline int is_divisible(float y)
{
    if (y < 0.0f) {
        if (-0.9999f <= y) {
            goto yes;
        } else {
            goto no;
        }
    } else {
        if (y <= 0.9999f) {
            goto yes;
        } else {
            goto no;
        }
    }
yes:
    return 1;
no:
    return 0;
}

int GAMEUTIL_divide_yaw_pitch_dir(Vec4 *yaw, Vec4 *pitch, Vec4 *dir)
{
    if (is_divisible(dir->f[1]) == 1) {
        Vec4 t;
        t.q = dir->q;
        t.i[1] = 0;
        vu0_normalize3(t.f, t.f);
        if (yaw != 0) {
            yaw->q = t.q;
        }
        if (pitch != 0) {
            pitch->i[0] = 0;
            pitch->f[1] = dir->f[1];
            pitch->f[2] = vu0_dot3(dir, t.f);
            pitch->i[3] = 0;
        }
        return 1;
    }
    if (yaw != 0) {
        yaw->q = ZUnitVector.q;
    }
    if (pitch != 0) {
        pitch->q = ZUnitVector.q;
    }
    return 0;
}

typedef float Mtx4[4][4] __attribute__((aligned(16)));

static inline void quatToMatrixM0(float (*m)[4], Vec4 *q, float (*m0)[4])
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(q) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(m0[3]) : "memory");
}

void GAMEUTIL_get_yaw_pitch_merge_dir(Vec4 *out, Vec4 *dir, Vec4 *pitch_dir)
{
    Vec4 axis;
    Vec4 q;
    Mtx4 m;
    float ang;

    vu0_cross(&axis, &YUnitVector, dir);
    ang = iosGetACosfExact(pitch_dir->f[2]);
    if (pitch_dir->f[1] < 0.0f) {
        ang = -ang;
    }
    if (1.48352981f < ang) {
        ang = 1.48352981f;
    } else if (ang < -1.48352981f) {
        ang = -1.48352981f;
    }
    SetQuaternionByAxisRotateVWithNoRegularize(&q, (short)(int)(ang * 32768.0f / 3.14159255f), &axis);
    { float (*mm)[4] = m; __asm__("" : "+r"(mm) : : "$2"); quatToMatrixM0(mm, &q, m); }
    iosApplyRotMatrix(out, m, dir);
}

int GAMEUTIL_act_yaw_rot(Vec4 *out, Vec4 *vector, float angle)
{
    Matrix matrix;

    if (isNearlyZero(angle, 0.0001f) == 1) {
        out->q = vector->q;
        return 0;
    } else {
        iosRotMatrixY(matrix.f, angle);
        iosApplyRotMatrix(out, &matrix, vector);
        return 1;
    }
}

static inline int is_yaw_dir_sandwich(Vec4 *a, Vec4 *b, Vec4 *c)
{
    Vec4 t1;
    Vec4 t2;
    Vec4 t3;
    vu0_cross(&t1, b, a);
    vu0_cross(&t2, b, c);
    if (t1.f[1] * t2.f[1] > 0.0f) {
        vu0_cross(&t3, a, c);
        if (t2.f[1] * t3.f[1] > 0.0f) return 1;
    }
    return 0;
}

int GAMEUTIL_is_yaw_dir_sandwich(Vec4 *a, Vec4 *b, Vec4 *c)
{
    return is_yaw_dir_sandwich(a, b, c);
}

int GAMEUTIL_is_pitch_dir_sandwich(Vec4 *pa, Vec4 *pb, Vec4 *pc)
{
    V4 a = (V4){pa->f[1], 0.0f, pa->f[2], 0.0f};
    V4 b = (V4){pb->f[1], 0.0f, pb->f[2], 0.0f};
    V4 c = (V4){pc->f[1], 0.0f, pc->f[2], 0.0f};
    V4 t[3];
    register V4 *qa __asm__("$9") = &a;
    register V4 *qc __asm__("$8") = &c;
    __asm__("" : "+r"(qa), "+r"(qc));
    vu0_cross(&t[0], &b, qa);
    vu0_cross(&t[1], &b, qc);
    if (t[0].y * t[1].y > 0.0f) {
        V4 *qc2;
        __asm__("" : "+r"(qa));
        qc2 = qc;
        vu0_cross(&t[2], qa, qc2);
        if (t[1].y * t[2].y > 0.0f) return 1;
    }
    return 0;
}

int GAMEUTIL_is_yaw_dir_inside_of_region(Vec4 *left, Vec4 *right, Vec4 *dir, Vec4 *center, float range)
{
    Vec4 l;
    Vec4 r;
    float half = range * 0.5f;

    actYawRot(&l, center, half);
    actYawRot(&r, center, -half);
    if (left != 0)
        left->q = l.q;
    if (right != 0)
        right->q = r.q;
    {
    Vec4 c1;
    Vec4 c2;
    Vec4 c3;
    Vec4 *lp = &l;
    Vec4 *rp = &r;
    vu0_cross(&c1, lp, dir);
    vu0_cross(&c2, lp, rp);
    if (c1.f[1] * c2.f[1] > 0.0f) {
        vu0_cross(&c3, dir, rp);
        return c2.f[1] * c3.f[1] > 0.0f;
    }
    }
    return 0;
}

int GAMEUTIL_is_pitch_dir_inside_of_region(Vec4 *out0, Vec4 *out1, Vec4 *dir, Vec4 *base, float range)
{
    Vec4 lo, hi;
    float h = range * 0.5f;
    GAMEUTIL_act_pitch_rot(&lo, base, h, 1.48352986f, -1.48352986f, 0);
    GAMEUTIL_act_pitch_rot(&hi, base, -h, 1.48352986f, -1.48352986f, 0);
    if (out0 != 0) out0->q = lo.q;
    if (out1 != 0) out1->q = hi.q;
    {
        V4 a = (V4){dir->f[1], 0.0f, dir->f[2], 0.0f};
        V4 b = (V4){lo.f[1], 0.0f, lo.f[2], 0.0f};
        V4 c = (V4){hi.f[1], 0.0f, hi.f[2], 0.0f};
        V4 t[3];
        /* Pinned so the address setups land in the Original's registers. */
        register V4 *pa __asm__("$7") = &a;
        register V4 *pb __asm__("$4") = &b;
        register V4 *pc __asm__("$6") = &c;
        register V4 *pt __asm__("$5") = t;
        vu0_cross(pt, pb, pa);
        vu0_cross(&t[1], &b, &c);
        if (t[0].y * t[1].y > 0.0f) {
            vu0_cross(&t[2], &a, pc);
            if (t[1].y * t[2].y > 0.0f) return 1;
        }
    }
    return 0;
}

float GAMEUTIL_get_difference_radi_yaw_dir(Vec4 *a, Vec4 *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vaddw.x vf07, vf00, vf00w\n"
                         "vmul.xyz vf06, vf05, vf06\n"
                         "vaddax.x ACC, vf00, vf06x\n"
                         "vmadday.x ACC, vf07, vf06y\n"
                         "vmaddz.x vf06, vf07, vf06z\n"
                         "qmfc2 %0, vf06\n"
                         : "=r"(d) : "r"(a), "r"(b));
    return iosGetACosfExact(d);
}

float GAMEUTIL_get_difference_radi_pitch_dir(Vec4 *a, Vec4 *b)
{
    float d;
    float r;
    __asm__ __volatile__("lqc2 vf05, 0(%1)\n"
                         "lqc2 vf06, 0(%2)\n"
                         "vaddw.x vf07, vf00, vf00w\n"
                         "vmul.xyz vf06, vf05, vf06\n"
                         "vaddax.x ACC, vf00, vf06x\n"
                         "vmadday.x ACC, vf07, vf06y\n"
                         "vmaddz.x vf06, vf07, vf06z\n"
                         "qmfc2 %0, vf06\n"
                         : "=r"(d) : "r"(a), "r"(b));
    r = iosGetACosfExact(d);
    a = 0;
    return r;
}

float GAMEUTIL_get_move_radi_yaw_dir(Vec4 *dir, Vec4 *aim)
{
    float zero = 0.0f;
    float result;
    int rot = GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(0, dir, zero, aim);

    if (rot == 1) {
        result = iosGetACosfExact(vu0_dot3(dir, aim));
    } else if (rot == -1) {
        result = -iosGetACosfExact(vu0_dot3(dir, aim));
    } else {
        result = zero;
    }
    return result;
}

float GAMEUTIL_get_move_radi_pitch_dir(Vec4 *dir, Vec4 *aim)
{
    float zero = 0.0f;
    float result;
    int rot = GAMEUTIL_get_rot_dir_for_near_to_aim_pitch_dir(0, dir, zero, aim, 1.4835299f, -1.4835299f, 0);

    if (rot == 1) {
        result = iosGetACosfExact(vu0_dot3(dir, aim));
    } else if (rot == -1) {
        result = -iosGetACosfExact(vu0_dot3(dir, aim));
    } else {
        result = zero;
    }
    return result;
}

int GAMEUTIL_get_rot_dir_for_near_to_aim_pitch_dir(Vec4 *out, Vec4 *cur, float speed, Vec4 *aim,
    float a, float b, int axis)
{
    Vec4s c = {cur->f[1], 0, cur->f[2], 0};
    Vec4s t = {aim->f[1], 0, aim->f[2], 0};
    int r;

    r = GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(0, (Vec4 *)&c, 0.0f, (Vec4 *)&t);
    if (out != 0) {
        if (r == 0)
            out->q = cur->q;
        else if (r == 1)
            GAMEUTIL_act_pitch_rot(out, cur, speed, a, b, axis);
        else
            GAMEUTIL_act_pitch_rot(out, cur, -speed, a, b, axis);
    }
    return r;
}

int GAMEUTIL_is_reach_aim_yaw_dir(Vec4 *out, Vec4 *cur, Vec4 *next, Vec4 *aim)
{
    if (is_yaw_dir_sandwich(aim, cur, next) == 1) {
        if (out) out->q = aim->q;
        return 1;
    }
    if (out) out->q = next->q;
    return 0;
}

static inline int sandwich(Vec4 *pa, Vec4 *pb, Vec4 *pc)
{
    V4 a = (V4){pa->f[1], 0.0f, pa->f[2], 0.0f};
    V4 b = (V4){pb->f[1], 0.0f, pb->f[2], 0.0f};
    V4 c = (V4){pc->f[1], 0.0f, pc->f[2], 0.0f};
    V4 t[3];
    V4 *qa = &a;
    V4 *qb = &b;
    V4 *qc = &c;
    vu0_cross(&t[0], qb, qa);
    vu0_cross(&t[1], qb, qc);
    if (t[0].y * t[1].y > 0.0f) {
        V4 *qc2;
        qc2 = qc;
        vu0_cross(&t[2], qa, qc2);
        if (t[1].y * t[2].y > 0.0f) return 1;
    }
    return 0;
}

int GAMEUTIL_is_reach_aim_pitch_dir(Vec4 *out, Vec4 *cur, Vec4 *next, Vec4 *aim)
{
    if (sandwich(aim, cur, next) == 1) {
        if (out) out->q = aim->q;
        return 1;
    }
    if (out) out->q = next->q;
    return 0;
}

static inline int is_yaw_dir_sandwich_r3(Vec4 *a, Vec4 *b, Vec4 *c)
{
    Vec4 t1;
    Vec4 t2;
    Vec4 t3;
    register int r asm("$3");
    OUTER_PRODUCT(&t1, b, a);
    OUTER_PRODUCT(&t2, b, c);
    r = 0;
    if (t1.f[1] * t2.f[1] > 0.0f) {
        __asm__ __volatile__("");
        OUTER_PRODUCT(&t3, a, c);
        r = t2.f[1] * t3.f[1] > 0.0f;
    }
    return r;
}

int GAMEUTIL_near_to_aim_yaw_dir(Vec4 *out, int *rot, Vec4 *cur, float speed, Vec4 *aim)
{
    Vec4 v;
    int r;

    v.q = cur->q;
    r = GAMEUTIL_get_rot_dir_for_near_to_aim_yaw_dir(out, &v, speed, aim);
    if (rot != 0) {
        *rot = r;
    }
    {
        int s = is_yaw_dir_sandwich_r3(aim, &v, out);
        register int one asm("$2") = 1;
        if (s == one) {
            if (out == 0)
                return one;
            { register s128 t asm("$2") = aim->q; out->q = t; }
            return 1;
        }
        return 0;
    }
}

int GAMEUTIL_is_nearly_equal_yaw(float a, float b, float tolerance)
{
    float d;
    int result;

    d = b - a;
    if (d < 0.0f) {
        d = -d;
    }
    if (d > 3.141592502593994140625f) {
        d = 6.28318500518798828125f - d;
    }
    result = 1;
    if (!(d <= tolerance)) {
        result = 0;
    }
    return result;
}

int GAMEUTIL_is_nearly_equal_pitch(float a, float b, float tolerance)
{
    float d;
    int result;

    d = b - a;
    if (d < 0.0f) {
        d = -d;
    }
    result = 1;
    if (!(d <= tolerance)) {
        result = 0;
    }
    return result;
}

void GAMEUTIL_set_inside_check_method(InsideCheck *check, int method, Vec4 *axis)
{
    check->method = method;
    check->axis.q = axis->q;
}

static inline float distanceSquare(Vec4 *a, Vec4 *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf05, 0x0(%1)\n"
                         "lqc2 vf06, 0x0(%2)\n"
                         "vsub.xyzw vf07, vf05, vf06\n"
                         "vmul.xyz vf07, vf07, vf07\n"
                         "vaddy.x vf07, vf07, vf07y\n"
                         "vaddz.x vf07, vf07, vf07z\n"
                         "qmfc2 %0, vf07\n"
                         : "=r"(d) : "r"(a), "r"(b));
    return d;
}

int GAMEUTIL_is_inside(InsideCheck *check, Vec4 *a, Vec4 *b, float radiusA, float radiusB)
{
    Vec4 p;
    Vec4 q;
    float radius = radiusA + radiusB;
    float radiusSquare = radius * radius;
    if (check->method) {
        iosGetExceptAxisVector(&p, a, &check->axis);
        iosGetExceptAxisVector(&q, b, &check->axis);
    } else {
        p.q = a->q;
        q.q = b->q;
    }
    return distanceSquare(&p, &q) <= radiusSquare;
}

static void func_000078C8(void *obj, void *quat)
{
    void *cls = GetCharacterClass(obj);

    if (cls != 0) {
        SetCharacterClassRootQuaternionWithInterpolationGeometry(cls, quat);
    } else {
        cls = GetLayoutClass(obj);
        if (cls != 0) {
            SetLayoutClassRootQuaternion(cls, quat);
        }
    }
}

static float func_00007948(float a)
{
    float r;

    if (a <= 3.14159265f && -3.14159265f <= a) {
        r = a;
    } else {
        r = a - (int)(a / 6.2831853f) * 6.2831853f;
        if (3.14159265f < r)
            r -= 6.2831853f;
        else if (r < -3.14159265f)
            r += 6.2831853f;
    }
    return r;
}

static float func_000079E8(float x)
{
    if (isNearZeroAbs(x, 0.0001f))
        return 1.0f;
    return x;
}

static float func_00007A48(float a, float b, float x)
{
    if (isNearZeroAbs(x, 0.0001f))
        return b;
    return a;
}
