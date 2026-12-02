/* Parked: 2 words differ. Logic matches; listing p twice in the dot asm puts p0/p1 in the Original's registers. Remaining: one sqc2 stores through t1 where the Original uses a0, and one bc1fl delay-slot copy reads a2 instead of a3. */
#ifdef NONMATCHING
typedef float Vec4[4] __attribute__((aligned(16)));

static inline float planeDist(float *plane, float *p)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(plane), "r"(p), "r"(p) : "$2");
    return d;
}

static inline void vecLerp(float *dst, float *a, float *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void vecAdd(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float absf(float x)
{
    if (x < 0.0f) {
        x = -x;
    }
    return x;
}

static inline void project(float *out, float *plane, float *p)
{
    Vec4 tmp;
    float *t = tmp;

    vecScale(t, plane, -planeDist(plane, p));
    t[3] = 0.0f;
    vecAdd(out, p, tmp);
}

int GetPlaneCrossPos(float *out_, float *plane, float *p0_, float *p1_)
{
    float *p0 = p0_;
    register float *p1 asm("$7") = p1_;
    register float *out asm("$9") = out_;
    register float *p asm("$3");
    float d0 = planeDist(plane, p0);
    float d1 = planeDist(plane, p1);

    if (d0 * d1 < 0.0f && d1 - d0 != 0.0f) {
        vecLerp(out, p0_, p1, d1 / (d1 - d0));
        return 1;
    }
    p = p0;
    if (!(absf(d0) < (d1 < 0.0f ? -d1 : d1))) {
        p = p1;
    }
    project(out, plane, p);
    return 0;
}
#endif
