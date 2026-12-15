/* Parked: 2 diffs (was 5). g is pinned to $a0 for the slope call, which puts daddu a0 in the 0x124 branch delay slot as in the Original; an empty asm before zv = ZeroVector keeps zv from being set before the 0x124 test, and zv is pinned to $21. Remaining: with the pin gcc writes lui $s5 where the Original has lui $v0; addiu $s5,$v0 (unpinned, zv lands in $s3: 10 diffs). */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern float ZeroVector[4];
extern float GetGeometryPointerSurfaceSlopeDegree(void *, float *);
extern float *GetGeometryPointerSurfacePlane(void *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern float iosFastPowf(float, float);

static inline void zero(s128 *v)
{
    __asm__ __volatile__("sq $0, 0(%0)" : : "r"(v) : "memory");
}

static inline void scaleXYZ(float *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v), "r"(s) : "memory");
}

static inline void scaleTo(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "qmtc2.ni %2, vf6
"
                         "vmulx.xyz vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline void addXYZ(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

int charrootdyn_addSlideElement(float *vel, float *out, float *src, float *pos, char *obj,
                                float a, float b, float pad, float dt)
{
    Vec4 buf[4];
    float slope = 0.0f;
    float f1;
    float t;
    float len2;
    float *plane;
    char *g = obj + 0xC0;
    register float *zv __asm__("$21");

    *(s128 *)vel = *(s128 *)src;
    obj[0x10A1] = 0;
    __asm__ __volatile__("" ::: "memory");
    if (*(int *)(obj + 0x124) != 0) {
        { register char *ga __asm__("$4") = g;
        __asm__ __volatile__("" ::: "memory");
        zv = ZeroVector;
        slope = GetGeometryPointerSurfaceSlopeDegree(ga, zv); }
        plane = GetGeometryPointerSurfacePlane(g);
        zero(&buf[2].q);
        zero(&buf[1].q);
        zero(&buf[0].q);
        if (obj[0xC96] != 0) {
            buf[2].q = *(s128 *)zv;
            buf[2].f[1] = -14.699999f;
            GetPlaneFittingVector(buf[1].f, plane, buf[2].f);
            scaleXYZ(buf[1].f, dt);
            addXYZ(buf[0].f, buf[0].f, buf[1].f);
            obj[0xC96] = 0;
            obj[0x10A1] = 1;
        }
        scaleTo(buf[3].f, vel, dt);
        addXYZ(out, pos, buf[3].f);
        addXYZ(vel, vel, buf[0].f);
    }
    f1 = slope > 90.0f ? 90.0f : slope;
    t = f1 * 0.011111111f;
    t = t * t;
    scaleXYZ(vel, iosFastPowf((b - a) * t + a, dt * 30.0f));
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(len2) : "r"(vel) : "$2", "memory");
    if (len2 > 9.9999995e-05f)
        return 1;
    *(s128 *)vel = *(s128 *)ZeroVector;
    return 0;
}
#endif
