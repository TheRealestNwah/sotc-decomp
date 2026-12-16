/* calcProgRotRatio is calc_move_angle.c's inline calcMoveAngle (no time output, target 0, the
   0x7FFFFFFF read-only static as the goal) followed by a 0.9 * |sum| / (speed * scale) ratio
   clamped to 1 and signed by ang and sum; the sign tests are one || condition, which reuses one
   zero register as in the Original. speed * scale is computed before the speed test (the
   Original fills that branch's delay slot with it). isSmallAngle's abs goes through inline asm,
   so the ratio's fabsf is recomputed after the branch instead of CSE'd; the empty asm after
   sum += ang keeps the add ahead of the threshold constant, and the pin puts ang in $f22 (the
   goal in $f23). */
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

static inline float asmAbs(float x)
{
    float r;
    __asm__("abs.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline int isSmallAngle(float a)
{
    if (asmAbs(a) <= 0.017453294f)
        return 1;
    return 0;
}

float calcProgRotRatio(float ang0, float speed, float scale, float rate, float t)
{
    register float ang asm("$f22") = ang0;
    float sum = calcMoveAngle(0, 0.0f, rate, t, RO_001815C0.f);
    float res;
    float prod = speed * scale;

    if (speed > 0.0f) {
        sum += ang;
        __asm__ volatile("");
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
