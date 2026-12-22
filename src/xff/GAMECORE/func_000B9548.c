extern void AI_UpdateVelocity(void *, float, float);

#define F(p, off) (*(float *)((char *)(p) + (off)))
#define T (*(char **)(o + 0x64))

/* Every branch ends with this call and the same speed update; gcc merges the copies. */
#define RUN(target, accel) \
    AI_UpdateVelocity(o + 0x264, target, accel); \
    f = F(o, 0x260); \
    u = T; \
    F(o, 0x230) = F(u, 0x14) * f

static inline float turn(char *t, float x, float b)
{
    float k = F(t, 0x2C);

    if (b < 0.0f)
        return x + -b * k;
    return x + b * k;
}

/* Speeds up, slows down or holds the walk towards the wanted speed at o + 0x230, with extra acceleration for the
 * turn b, then updates the forward (p[0]) and sideways (p[2]) velocities. The two pins keep the copied parameter
 * pointer and the sum in the Original's registers. */
static void func_000B9548(char *o, float a, float *p, float b)
{
    register char *t __asm__("$2");
    register float y __asm__("$f12");
    char *u;
    float *v, *v2;
    float w, f;

    if (0.0f < F(o, 0x230) - p[0]) {
        *(int *)(o + 0x268) = 0x26;
        u = T;
        t = u;
        a = turn(t, a + F(u, 0x38) * F(u, 0x24), b);
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        w = F(t, 0x38) * F(o, 0x300);
        RUN(a + y, F(t, 0x20));
    } else if (F(o, 0x230) - p[0] < 0.0f) {
        *(int *)(o + 0x268) = 0x27;
        u = T;
        t = u;
        a = turn(t, a - F(u, 0x38) * F(u, 0x28), b);
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        w = F(t, 0x38);
        RUN(a + y, F(t, 0x20));
    } else if (F(o, 0x23C) != 0.0f) {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        t = u;
        a = turn(t, a, b);
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        F(o, 0x234) = 0.0f;
        w = F(o, 0x234);
        RUN(a + y, F(t, 0x20));
    } else {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        y = a + p[0] * F(u, 0x30);
        F(o, 0x234) = 0.0f;
        w = 0.0f;
        RUN(y + F(o, 0x2FC), F(u, 0x20));
    }
    v = (float *)(o + 0x234);
    v2 = (float *)(o + 0x238);
    F(o, 0x230) = F(o, 0x230) * F(o, 0x2F8);
    AI_UpdateVelocity(v, w, F(u, 0x34));
    AI_UpdateVelocity(p, F(o, 0x230), *v);
    u = T;
    AI_UpdateVelocity(v2, F(u, 0x40), F(u, 0x3C));
    AI_UpdateVelocity(p + 2, 0.0f, *v2);
}
