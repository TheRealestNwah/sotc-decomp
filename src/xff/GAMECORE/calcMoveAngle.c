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

