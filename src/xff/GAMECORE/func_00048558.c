/* Ribbon strip builder: transforms each path point by the camera matrix and writes two vertices per
 * point, offset sideways by half the point width (w), with the depth of the transformed point. */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    struct {
        float x, y, z, w;
    } f;
    s128 q;
} Vec;

extern Vec ZUnitVector;
extern char *iosgluGetCameraContext(void);
extern void iosCopyMatrix(void *, char *);

static inline void addXYZ(Vec *out, Vec *a, Vec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void subXYZ(Vec *out, Vec *a, Vec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void transform(Vec *out, Vec *m, Vec *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline void normalize(Vec *out, Vec *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%1)\n"
                         : : "r"(v), "r"(out) : "memory");
}

static inline void crossXYZ(Vec *out, Vec *a, Vec *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void scale(Vec *out, Vec *v, float f)
{
    int bits;

    __asm__("mfc1 %0, %1" : "=r"(bits) : "f"(f));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         : : "r"(v), "r"(bits));
    __asm__ __volatile__("sqc2 vf5, 0x0(%0)\n" : : "r"(out) : "memory");
}

static void func_00048558(char *o, Vec *out)
{
    Vec cur;
    Vec a;
    Vec b;
    Vec c;
    Vec dir;
    Vec side;
    Vec m[4];
    int count = *(int *)(o + 0x84);
    Vec *pts = *(Vec **)(o + 0x70);
    float depth;
    int i;

    iosCopyMatrix(m, iosgluGetCameraContext() + 0x1A0);
    cur.q = pts[0].q;
    cur.f.w = 1.0f;
    transform(&a, m, &cur);
    depth = a.f.z;
    a.f.z = 0.0f;
    for (i = 0; i < count; i++) {
        float next;
        int j;

        if (i == count - 1) {
            Vec d;

            subXYZ(&d, &pts[i], &pts[i - 1]);
            addXYZ(&cur, &pts[i], &d);
        } else {
            cur.q = pts[i + 1].q;
        }
        cur.f.w = 1.0f;
        transform(&c, m, &cur);
        next = c.f.z;
        c.f.z = 0.0f;
        subXYZ(&dir, &a, &c);
        normalize(&dir, &dir);
        crossXYZ(&side, &ZUnitVector, &dir);
        scale(&side, &side, pts[i].f.w * 0.5f);
        for (j = 0; j < 2; j++) {
            if (j == 0)
                addXYZ(&out[i * 3 + j], &a, &side);
            else
                subXYZ(&out[i * 3 + j], &a, &side);
            out[i * 3 + j].f.z = depth;
        }
        b.q = a.q;
        b.f.z = 0.0f;
        a.q = c.q;
        depth = next;
    }
}
