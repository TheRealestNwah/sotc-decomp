/* Spring step and speed limit as in GAMEUTIL_get_spring_interpolate_offset,
 * with the accumulator pinned to $f21 and a dead zone of +-half the width. */
extern int GAMEUTIL_is_nearly_equal_zero(float, float);

static inline float spring_step(float e, float k, float dt)
{
    register float step __asm__("$f12") = -e;
    register float ne __asm__("$f2") = step;
    float as;

    if (0.0f <= k) {
        step = step * (k * dt);
    }
    as = step;
    if (step < 0.0f) as = -step;
    if (e < 0.0f ? ne < as : e < as) {
        if (step != 0.0f) {
            float r = e / step;
            float t = step * (r < 0.0f ? -r : r);
            __asm__("" : "+f"(t));
            step = t;
        }
    }
    return step;
}

static inline float limit_speed(float v, float max, float dt)
{
    if (0.0f < max) {
        float lim = max * dt;
        if (0.0f <= v) {
            if (lim < v) {
                v = lim;
            }
        } else if (lim < -v) {
            v = -lim;
        }
    }
    return v;
}

float GAMEUTIL_get_spring_damp_offset(float a0, float a1, float a2, float a3, float a4, float a5, float a6, float a7, float dt)
{
    float d = a3 - a1;
    float half = a2 * 0.5f;
    register float res __asm__("$f21") = 0.0f;
    float low = -half;
    float e;

    if (half < d) e = d - half; else if (d < low) e = d - low; else e = 0.0f;

    if (!GAMEUTIL_is_nearly_equal_zero(e, a7)) {
        res += spring_step(e, a0, dt);
    }
    if (a4 != 0.0f) {
        res += a4 * a5 * dt;
    }
    return limit_speed(res, a6, dt);
}
