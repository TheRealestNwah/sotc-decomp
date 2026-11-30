typedef unsigned int qword __attribute__((mode(TI)));

typedef union {
    float v[4];
    qword q;
} Quat;

static inline float dot4(Quat *a, Quat *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15
" "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void scale4(Quat *out, Quat *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void lerp4(Quat *out, Quat *a, Quat *b, float t)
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

extern void func_0003CF68(Quat *, void *, int, int);
/* Both blends are inlined copies of the GetBlendedMotion loop sharing one q; the second buffer stays at $sp. */

void GetMotionFloatFrameNoCaribration(Quat *out, void *motion, int n, float frame)
{
    int fi = (int)frame;
    int fi1 = fi + 1;
    float t = frame - (float)fi;
    Quat a[n];
    Quat b[n];
    Quat q;

    if (t == 0.0f) {
        func_0003CF68(out, motion, fi, n);
    } else if (t < 0.5f) {
        func_0003CF68(a, motion, fi, n);
        func_0003CF68(b, motion, fi1, n);
        {
            Quat *o = out; Quat *x = a; Quat *y = b; int m = n; float w = 1.0f - t;
            int i;
            union { float f; int i; } d;
            for (i = 0; i < m; i++) {
                Quat *po = (Quat *)((i << 4) + (int)o);
                Quat *pa = (Quat *)((i << 4) + (int)x);
                q.q = y[i].q;
                d.f = dot4(pa, &q);
                if (d.i < 0)
                    scale4(&q, &q, -1.0f);
                { register Quat *qp __asm__("$30") = &q; /* operand addressed straight off $fp */
                  __asm__("" : "+r"(qp));
                  lerp4(po, pa, qp, w); }
            }
        }
    } else {
        func_0003CF68(a, motion, fi, n);
        func_0003CF68(b, motion, fi1, n);
        {
            Quat *o = out; Quat *x = b; Quat *y = a; int m = n;
            int i;
            union { float f; int i; } d;
            for (i = 0; i < m; i++) {
                Quat *po = (Quat *)((i << 4) + (int)o);
                Quat *pa = (Quat *)((i << 4) + (int)x);
                q.q = y[i].q;
                d.f = dot4(pa, &q);
                if (d.i < 0)
                    scale4(&q, &q, -1.0f);
                lerp4(po, pa, &q, t);
            }
        }
    }
}
