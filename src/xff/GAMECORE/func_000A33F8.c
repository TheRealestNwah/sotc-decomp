typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad0[0x190];
    float delta;
} GlobalView;

extern GlobalView gcGlobalVar;
extern float AI_GetAreaDistScale(float, float);
extern float iosGetACosfExact(float);
extern float iosGetASinfExact(float);
extern float iosGetTableSin(short);
extern float iosGetTableCos(short);
extern int AI_GetSideSignalFromDirLev(void *, void *);
extern float AI_GetRotVelocity(float, float, float, float);
extern int AI_UpdateVelocity(void *, float, float);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(void **)((char *)(p) + (o)))
#define ANGLE(x) ((short)((x) * 32768.0f / 3.1415927f))

static inline void lerp(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void normalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float vdot(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

/* Direction of the path between two of its points, weighted by the distance to go. */
static inline void pathDir(Vec4 *out, char *from, char *to, float dist, float area)
{
    lerp(out, to + 0x30, from + 0x30, AI_GetAreaDistScale(dist, area));
    normalize(out);
}

static inline void pathSlope(Vec4 *out, char *from, char *to, float dist, float area)
{
    lerp(out, to + 0x20, from + 0x20, AI_GetAreaDistScale(dist, area));
    normalize(out);
}

/* Turns the pitch towards the slope of the flight direction. */
static inline void updatePitch(char *w, float y, float *angle, float offset, float *velocity, float scale)
{
    float a = iosGetASinfExact(y) + offset;

    if (a > 1.5707963f)
        a = 1.5707963f;
    else if (a < -1.5707963f)
        a = -1.5707963f;
    F(w, 0x300) = a;
    F(w, 0x2F8) = AI_GetRotVelocity(F(w, 0x2F8), a - *angle, 3.0f, 0.1f);
    *angle += F(w, 0x2F8) * gcGlobalVar.delta;
    AI_UpdateVelocity(velocity, *angle * scale, 0.1f);
}

/* Lift from the wings: the steady part follows the pitch, the other grows with the square of the speed. */
static inline float updateLift(char *w, char *spec, float *p, float speed, float amount, float wind, float rate)
{
    float base = p[8];
    float size;
    float *steady = (float *)(w + 0x314);
    float *extra = (float *)(w + 0x318);
    float t;

    AI_UpdateVelocity(steady, p[2] + F(w, 0x300) / 1.5707963f * p[4], p[3]);
    size = F(spec, 0x18);
    t = speed / (F(P(w, 0x20), 0x28) * size);
    AI_UpdateVelocity(extra, amount * (t * t) * wind, rate);
    return *steady + *extra + base;
}

/* One step of the bat's flight: heading, pitch, speed and lift. */
static void func_000A33F8(char *w, char *from, char *to, float *p, Vec4 *blow)
{
    Vec4 wind;
    Vec4 dir;
    Vec4 slope;
    char *spec = w + 0x7D0;
    char *near;
    float c;
    float ang;
    float drop;
    float speed;
    float drag;
    float s;
    float rate;
    float limit;
    float lift;

    wind.q = blow->q;
    wind.f[2] *= F(spec, 0x18);
    pathDir(&dir, from, to, F(P(w, 0x20), 0xC), F(to, 0x44));
    limit = F(P(w, 0x20), 0xA4);
    rate = F(P(w, 0x20), 0xA8);
    c = vdot(&dir, w + 0x240);
    ang = iosGetACosfExact(c);
    ang *= (float)AI_GetSideSignalFromDirLev(w + 0x240, &dir);
    drop = 1.0f - (c + 1.0f) * 0.5f;
    F(w, 0x2F0) = c;
    F(w, 0x2F4) = AI_GetRotVelocity(F(w, 0x2F4) * 90.0f * 3.1415927f / 180.0f, ang, limit, rate) * 180.0f / (90.0f * 3.1415927f);
    if (I(w, 0x40))
        pathSlope(&slope, from, to, F(P(w, 0x20), 0xFC), F(to, 0x48));
    else
        pathSlope(&slope, from, to, F(P(w, 0x20), 0x10), F(to, 0x48));
    near = from + 0x20;
    if (I(w, 0x26C) == 2 || I(w, 0x26C) == 16)
        updatePitch(w, F(near, 4), (float *)(w + 0x304), p[0], (float *)(w + 0x2FC), p[1]);
    else
        updatePitch(w, slope.f[1], (float *)(w + 0x304), p[0], (float *)(w + 0x2FC), p[1]);
    lift = p[7];
    speed = vlen(w + 0x2E0);
    drag = -speed * F(P(w, 0x20), 0x20);
    if (F(w, 0x2E8) < 0.0f)
        drag = -drag;
    s = iosGetTableSin(ANGLE(F(w, 0x300)));
    {
        float mass = F(P(w, 0x20), 0x1C);
        float force = wind.f[2] * lift * (F(w, 0x314) - F(w, 0x318));

        force += -F(P(w, 0x20), 0x24) * mass * s * wind.f[1];
        speed += (force + drag) / mass * gcGlobalVar.delta;
    }
    F(w, 0x2E4) = speed * iosGetTableSin(ANGLE(F(w, 0x304)));
    F(w, 0x2E8) = speed * iosGetTableCos(ANGLE(F(w, 0x304)));
    if (I(w, 0x274) == 0 || I(w, 0x274) == 10) {
        float turn = F(w, 0x760);
        float gust = wind.f[3] + wind.f[0];
        float amount;

        if (turn < 0.0f)
            amount = -turn / 3.1415927f + drop;
        else
            amount = turn / 3.1415927f + drop;
        F(w, 0x30C) = updateLift(w, spec, p, speed, amount, gust, 10.0f);
    } else
        F(w, 0x30C) = updateLift(w, spec, p, speed, drop, wind.f[0], 2.0f);
}
