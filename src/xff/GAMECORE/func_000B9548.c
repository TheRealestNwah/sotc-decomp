/* Parked attempt: 25 of 148 instructions differ when aligned. Left: each arm loads p[0] one slot
 * early, and gcc merges the last add of the first three arms, where the Original merges only the
 * call. Permuter: about 770 candidates, no improvement. Needs -fno-strict-aliasing. */
#ifdef NONMATCHING
extern void AI_UpdateVelocity(void *, float, float);

#define F(p, off) (*(float *)((char *)(p) + (off)))
#define T (*(char **)(o + 0x64))

static inline float turn(char *t, float x, float b)
{
    float k = F(t, 0x2C);

    if (b < 0.0f)
        return x + -b * k;
    return x + b * k;
}

static void func_000B9548(char *o, float a, float *p, float b)
{
    register char *t __asm__("$2");
    char *u;
    register float y __asm__("$f12");
    register float zero __asm__("$f2");
    float w;

    zero = 0.0f;
    if (zero < F(o, 0x230) - p[0]) {
        *(int *)(o + 0x268) = 0x26;
        u = T;
        t = u;
        a = turn(t, a + F(t, 0x38) * F(t, 0x24), b);
        __asm__("" : "+r"(t));
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        w = F(t, 0x38) * F(o, 0x300);
        AI_UpdateVelocity(o + 0x264, a + y, F(t, 0x20));
    } else if (F(o, 0x230) - p[0] < zero) {
        *(int *)(o + 0x268) = 0x27;
        u = T;
        t = u;
        a = turn(t, a - F(t, 0x38) * F(t, 0x28), b);
        __asm__("" : "+r"(t));
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        w = F(t, 0x38);
        AI_UpdateVelocity(o + 0x264, a + y, F(t, 0x20));
    } else if (F(o, 0x23C) != zero) {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        t = u;
        a = turn(t, a, b);
        __asm__("" : "+r"(t));
        y = p[0] * F(t, 0x30) + F(o, 0x2FC);
        F(o, 0x234) = 0.0f;
        w = F(o, 0x234);
        AI_UpdateVelocity(o + 0x264, a + y, F(t, 0x20));
    } else {
        *(int *)(o + 0x268) = 0x28;
        u = T;
        y = a + p[0] * F(u, 0x30);
        F(o, 0x234) = zero;
        w = zero;
        AI_UpdateVelocity(o + 0x264, y + F(o, 0x2FC), F(u, 0x20));
    }
    u = T;
    F(o, 0x230) = F(o, 0x260) * F(u, 0x14);
    __asm__("" : : : "memory");
    F(o, 0x230) = F(o, 0x230) * F(o, 0x2F8);
    AI_UpdateVelocity(o + 0x234, w, F(u, 0x34));
    AI_UpdateVelocity(p, F(o, 0x230), F(o, 0x234));
    u = T;
    AI_UpdateVelocity(o + 0x238, F(u, 0x40), F(u, 0x3C));
    AI_UpdateVelocity(p + 2, 0.0f, F(o, 0x238));
}
#endif
