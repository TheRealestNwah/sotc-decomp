/* Parked: 19 differing words (first draft 112), same size (119 words). calcProgRotRatio is
   calc_move_angle.c's inline calcMoveAngle (no time output, target 0, the 0x7FFFFFFF read-only
   static as the goal) followed by a 0.9 * |sum| / (speed * scale) ratio clamped to 1 and signed
   by ang and sum; the sign tests are one || condition, which reuses one zero register as in the
   Original. Remaining: ang and the goal swap callee-saved registers ($f22/$f23 in the
   Original), and the Original computes speed * scale in the delay slot of the speed test and
   recomputes abs(sum) after the isSmallAngle branch instead of reusing the first one. */
#ifdef NONMATCHING
extern float getRatioFromInterp(float, float);
extern float fabsf(float);

static const union {
    int i;
    float f;
} RO_001815C0 = {0x7FFFFFFF};

static inline float calcMoveAngle(float *out, float target, float cur, float time, float goal)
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

static inline int isSmallAngle(float a)
{
    if (fabsf(a) <= 0.017453294f)
        return 1;
    return 0;
}

float calcProgRotRatio(float ang, float speed, float scale, float rate, float t)
{
    float sum = calcMoveAngle(0, 0.0f, rate, t, RO_001815C0.f);
    float res;

    if (speed > 0.0f) {
        sum += ang;
        if (isSmallAngle(sum))
            return 0.0f;
        res = fabsf(sum) / (speed * scale) * 0.9f;
        if (res > 1.0f)
            res = 1.0f;
        if ((ang > 0.0f && sum < 0.0f) || (ang < 0.0f && sum > 0.0f))
            res = -res;
        return res;
    }
    return 0.0f;
}
#endif
