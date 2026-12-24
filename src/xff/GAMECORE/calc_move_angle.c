#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "port.h"

#ifdef TARGET_PC
#define PORT_calcMoveAngle_1(a0, a1, a2, a3, a4) \
    ((float (*)(int, float, float, float, float))calcMoveAngle)(a1, a0, a2, a3, a4)
#else
#define PORT_calcMoveAngle_1 ((MoveAngleFn)calcMoveAngle)
#endif

extern float getRatioFromInterp(float, float);
extern float fabsf(float);

inline float calcMoveAngle(float *out, float target, float cur, float time, float goal)
{
    float ratio;
    float sum;
    float cnt;

    ratio = getRatioFromInterp(time, 0.033333333f);
    sum = 0.0f;
    cnt = 0.0f;
    if (time >= 0.033333333f && fabsf(target - cur) > 0.017453294f) {
        cnt += 0.033333333f;
        sum += cur * 0.033333333f;
        if (!(fabsf(sum + goal) <= 0.017453294f)) {
            for (;;) {
                cur = target * ratio + cur * (1.0f - ratio);
                if (!(fabsf(target - cur) > 0.017453294f)) {
                    break;
                }
                cnt += 0.033333333f;
                sum += cur * 0.033333333f;
                if (fabsf(sum + goal) <= 0.017453294f) {
                    break;
                }
            }
        }
    }
    if (out != 0) {
        *out = cnt;
    }
    return sum;
}

/* calcAngleTime passes the floats in this order (speed in $f12, angle last), which gives the
 * Original's argument setup before each call. */
typedef float (*MoveAngleFn)(float, float *, float, float, float);

static inline int isAngleReached(float angle, float r)
{
    if (__builtin_fabsf(r + angle) <= 0.017453293f)
        return 1;
    if ((angle >= 0.0f && r >= 0.0f) || (angle <= 0.0f && r <= 0.0f))
        return __builtin_fabsf(r) >= __builtin_fabsf(angle);
    return 0;
}

float calcAngleTime(float angle, float x, float speed, float y)
{
    float t;
    float r;

    if (angle >= 0.0f)
        r = PORT_calcMoveAngle_1(speed, &t, x, y, angle);
    else
        r = PORT_calcMoveAngle_1(-speed, &t, x, y, angle);
    if (isAngleReached(angle, r))
        return t;
    t += __builtin_fabsf(r + angle) / speed;
    return t;
}

static const union {
    int i;
    float f;
} RO_001815C0 = {PS2_MAX_BITS};

static inline float asmAbs(float x)
{
    float r;
#ifdef TARGET_PC
    {
        EeReg o0 = {{0}};
        EeReg o1 = EE_REG((float)(x));
        o0.f[0] = __builtin_fabsf(o1.f[0]);
        EE_OUT(r, o0);
    }
#else
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
#endif
    return r;
}

static inline int isSmallAngle(float a)
{
    if (asmAbs(a) <= 0.017453294f)
        return 1;
    return 0;
}

/* Returns the signed program rotation ratio for the angle left after coasting. */
float calcProgRotRatio(float ang0, float speed, float scale, float rate, float t)
{
    register float ang REGPIN("$f22") = ang0;
    float sum = calcMoveAngle(0, 0.0f, rate, t, RO_001815C0.f);
    float res;
    float prod = speed * scale;

    if (speed > 0.0f) {
        sum += ang;
        ASM_BARRIER_VOLATILE("");
        if (isSmallAngle(sum))
            return 0.0f;
        res = fabsf(sum) / prod * 0.9f;
        if (res > 1.0f)
            res = 1.0f;
        if ((ang > 0.0f && sum < 0.0f) || (ang < 0.0f && sum > 0.0f))
            res = -res;
        return res;
    }
    return 0.0f;
}
