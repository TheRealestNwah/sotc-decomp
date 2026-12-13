typedef float Vec4[4] __attribute__((aligned(16)));

static inline float sqrtf(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void scaleQ(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : "+r"(v) : "r"(o), "r"(k) : "memory");
}

static inline void scaleQ3(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(o), "r"(k) : "memory");
}

void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up)
{
    struct { Vec4 t0; Vec4 t1; } L;
    float d;
    float *t1, *p0, *p1;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    if (d >= 1.0f) {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(out) : "memory");
        return;
    }
    t1 = L.t1;
    if (d <= -1.0f) {
        float w, s;
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "vmul.xyz vf7, vf5, vf5\n"
                             "vmulax.w ACC, vf0, vf7x\n"
                             "vmadday.w ACC, vf0, vf7y\n"
                             "vmaddz.w vf7, vf0, vf7z\n"
                             "vrsqrt Q, vf0w, vf7w\n"
                             "vwaitq\n"
                             "vmulq.xyz vf5, vf5, Q\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(L.t0), "r"(up) : "memory");
        /* Keep the axis copy ahead of the half-angle square roots. */
        {
            register float *axis asm("$2") = L.t0;
            asm volatile("" : "+r"(axis) : "f"(0.0f));
            w = sqrtf(0.0f);
            s = sqrtf(1.0f);
            scaleQ(out, axis, s);
        }

        out[3] = w;
        return;
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(L.t0), "r"(a), "r"(b) : "memory");
    p1 = t1;
    p0 = L.t0;

    if (d < 0.0f) {
        float m;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                             "vmul.xyz vf7, vf7, vf7\n"
                             "vaddy.x vf7, vf7, vf7y\n"
                             "vaddz.x vf7, vf7, vf7z\n"
                             "qmfc2.ni $2, vf7\n"
                             "mtc1 $2, %0\n"
                             : "=f"(m) : "r"(p0) : "$2");
        if (m == 0.0f) {
            register float w asm("$f1");
            register float s asm("$f0");
            __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                 "vmul.xyz vf7, vf5, vf5\n"
                                 "vmulax.w ACC, vf0, vf7x\n"
                                 "vmadday.w ACC, vf0, vf7y\n"
                                 "vmaddz.w vf7, vf0, vf7z\n"
                                 "vrsqrt Q, vf0w, vf7w\n"
                                 "vwaitq\n"
                                 "vmulq.xyz vf5, vf5, Q\n"
                                 "sqc2 vf5, 0x0(%0)\n"
                                 : : "r"(p1), "r"(up) : "memory");
            {
                register float *axis asm("$2") = p1;
                asm volatile("" : "+r"(axis));
                w = sqrtf(0.0f);
                s = sqrtf(1.0f);
                /* This path keeps the scalar component in $f1. */
                asm("" : "+f"(w), "+f"(s));
                scaleQ(out, axis, s);
            }
            out[3] = w;
            return;
        }
    }
    {
        float p = d + 1.0f;
        float r, h;
        p = sqrtf(p);
        h = 0.70710677f;
        r = h / p;
        p1 = p0;
        scaleQ3(out, p1, r);
        out[3] = p * h;
    }
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}
