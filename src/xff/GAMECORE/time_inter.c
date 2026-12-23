/* Values that move to a target: over a fixed time (float and vector) or at a speed. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    float total;
    float from;
    float to;
    float cur;
    float rest;
} TimeFloatInter;

typedef struct {
    s128 from;
    s128 to;
    s128 cur;
    float total;
    float rest;
} TimeFVectorInter;

typedef struct {
    float start;
    float target;
    float value;
    float speed;
} TimeFloatSpeed;

extern char gcGlobalVar[];

void Init_TimeFloatInter(TimeFloatInter *t, float to, float from, float total, float rest)
{
    t->total = total;
    t->from = from;
    t->to = to;
    t->cur = from;
    t->rest = rest;
}

void Update_TimeFloatInter(TimeFloatInter *t)
{
    float rest = t->rest;

    if (rest > 0.0f) {
        float total = t->total;
        float n = rest - *(float *)(gcGlobalVar + 0x180);
        float to = t->to;
        float r;

        t->rest = n;
        r = (total - n) / total;
        t->cur = to * r + t->from * (1.0f - r);
        if (n <= 0.0f)
            t->cur = to;
    }
}

void Init_TimeFVECTORInter(Vec4 *t, Vec4 *to, Vec4 *from, float total, float rest)
{
    t[0].q = from->q;
    t[1].q = to->q;
    t[2].q = from->q;
    t[3].f[0] = total;
    t[3].f[1] = rest;
}

void Update_TimeFVECTORInter(TimeFVectorInter *t)
{
    float r;

    if (0.0f < t->rest) {
        t->rest = t->rest - *(float *)(gcGlobalVar + 0x180);
        r = (t->total - t->rest) / t->total;
        __asm__ __volatile__("mfc1 $8, %3\n"
                             "qmtc2.ni $8, vf7\n"
                             "lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vsubx.w vf8, vf0, vf7x\n"
                             "vmulax.xyz ACC, vf5, vf7x\n"
                             "vmaddw.xyz vf5, vf6, vf8w\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&t->cur), "r"(&t->to), "r"(&t->from), "f"(r) : "$8", "memory");
        if (t->rest <= 0.0f)
            t->cur = t->to;
    }
}

void Init_TimeFloatSpeed(TimeFloatSpeed *t, float target, float start, float speed)
{
    t->target = target;
    t->start = start;
    t->value = start;
    t->speed = speed;
}

void Update_TimeFloatSpeed(TimeFloatSpeed *t)
{
    float target = t->target;
    float dir = 1.0f;

    if (target < t->start) {
        dir = -1.0f;
    }
    t->value += t->speed * dir * *(float *)(gcGlobalVar + 0x180);
    if (dir > 0.0f) {
        if (target < t->value) {
            t->value = target;
        }
    } else if (t->value < target) {
        t->value = target;
    }
}
