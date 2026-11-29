typedef float Vec4[4] __attribute__((aligned(16)));

static inline float sqrtf(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void scaleQ(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "qmtc2.ni %2, vf6
"
                         "vmulx.xyzw vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%1)
"
                         : "+r"(v) : "r"(o), "r"(k) : "memory");
}

static inline void scaleQ3(float *o, float *v, float k)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)
"
                         "qmtc2.ni %2, vf6
"
                         "vmulx.xyz vf5, vf5, vf6x
"
                         "sqc2 vf5, 0x0(%1)
"
                         : "+r"(v) : "r"(o), "r"(k) : "memory");
}

/* Parked: 7 words off. The helpers' "+r" pointer operands give the Original's pointer copies (daddu); the Original schedules those copies before the two sqrt.s, ours after them, and the final scale takes its factor in $v0 (ours: $v1). */
#ifdef NONMATCHING
void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up)
{
    struct { Vec4 t0; Vec4 t1; } L;
    float d;
    float *t1, *p0, *p1;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vaddw.x vf7, vf0, vf0w
"
                         "vmul.xyz vf6, vf5, vf6
"
                         "vaddax.x ACC, vf0, vf6x
"
                         "vmadday.x ACC, vf7, vf6y
"
                         "vmaddz.x vf6, vf7, vf6z
"
                         "qmfc2.ni $2, vf6
"
                         "mtc1 $2, %0
"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    if (d >= 1.0f) {
        __asm__ __volatile__("sqc2 vf0, 0x0(%0)
" : : "r"(out) : "memory");
        return;
    }
    t1 = L.t1;
    if (d <= -1.0f) {
        float w, s;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(L.t0), "r"(up) : "memory");
w = sqrtf(0.0f);
        s = sqrtf(1.0f);
        scaleQ(out, L.t0, s);

        out[3] = w;
        return;
    }
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vopmula.xyz ACC, vf5, vf6
"
                         "vopmsub.xyz vf7, vf6, vf5
"
                         "vsub.w vf7, vf7, vf7
"
                         "sqc2 vf7, 0x0(%0)
"
                         : : "r"(L.t0), "r"(a), "r"(b) : "memory");
    p1 = t1;
    p0 = L.t0;

    if (d < 0.0f) {
        float m;
        __asm__ __volatile__("lqc2 vf7, 0x0(%1)
"
                             "vmul.xyz vf7, vf7, vf7
"
                             "vaddy.x vf7, vf7, vf7y
"
                             "vaddz.x vf7, vf7, vf7z
"
                             "qmfc2.ni $2, vf7
"
                             "mtc1 $2, %0
"
                             : "=f"(m) : "r"(p0) : "$2");
        if (m == 0.0f) {
            float w, s;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "vmul.xyz vf7, vf5, vf5
"
                         "vmulax.w ACC, vf0, vf7x
"
                         "vmadday.w ACC, vf0, vf7y
"
                         "vmaddz.w vf7, vf0, vf7z
"
                         "vrsqrt Q, vf0w, vf7w
"
                         "vwaitq
"
                         "vmulq.xyz vf5, vf5, Q
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(p1), "r"(up) : "memory");
s = sqrtf(1.0f);
            w = sqrtf(0.0f);

scaleQ(out, p1, s);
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
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)
"
                         "vmul.xyzw vf15, vf14, vf14
"
                         "vaddy.x vf15, vf15, vf15y
"
                         "vaddz.x vf15, vf15, vf15z
"
                         "vaddw.x vf15, vf15, vf15w
"
                         "vrsqrt Q, vf0w, vf15x
"
                         "vwaitq
"
                         "vmulq.xyzw vf15, vf14, Q
"
                         "sqc2 vf15, 0x0(%0)
"
                         : : "r"(out) : "memory");
}
#else
extern void GetDifferencialQuaternionWithNoRegularize(float *out, float *a, float *b, float *up);
#endif
