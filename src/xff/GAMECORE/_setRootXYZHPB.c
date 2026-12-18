typedef float Vec4[4] __attribute__((aligned(16)));
typedef int s128 __attribute__((mode(TI)));

extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);

static inline void qmul(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline void qnorm(float *q)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(q) : "memory");
}

static inline void quatRotateVector(float *out, float *quat, float *vec)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         : : "r"(vec), "r"(quat));
    __asm__ __volatile__("sqc2 vf10, 0x0(%0)\n" : : "r"(out) : "memory");
}

static inline void vmul3(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vmul.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(float *d, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)
"
                         "lqc2 vf6, 0x0(%2)
"
                         "vadd.xyz vf5, vf5, vf6
"
                         "sqc2 vf5, 0x0(%0)
"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

#ifdef NONMATCHING /* Parked: 16 diffs. Sets the root rotation (heading/pitch/bank) of every node in a chain relative to q, then offsets pos by the scaled XYZ rotated through q. r1..r3 are TImode scalars (s128), so each SetQuaternionByAxisRotateVWithNoRegularize call rebuilds addiu a0,sp,0x20/0x30/0x40 like the Original (was 25 with Vec4 arrays). Remaining: y/z/h FPU registers (f23/f24 swapped), the order of the p1..p3 addiu setup, and the s1/s2 numbering for r1 and c. */
void _setRootXYZHPB(char *obj, char *base, float *q, float *pos, float *scale, float x, float y, float z, float h, float p, float b)
{
    Vec4 neg, c;
    s128 *rv;
    s128 r1, r2, r3;
    float *p1, *p2, *p3;
    char *nodes = *(char **)(obj + 8);
    int idx = 0;

    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(q), "r"(neg) : "memory");
    p1 = (float *)&r1;
    p2 = (float *)&r2;
    p3 = (float *)&r3;
    rv = &r1;
    do {
        float *cur = (float *)(base + idx * 16);
        qmul(c, neg, cur);
        *(s128 *)cur = *(s128 *)q;
        {
            short a1 = (short)(h * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r1, -a1, YUnitVector);
            qmul(cur, cur, p1);
        }
        {
            short a2 = (short)(-p * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r2, -a2, XUnitVector);
            qmul(cur, cur, p2);
        }
        {
            short a3 = (short)(b * 182.04444f);
            SetQuaternionByAxisRotateVWithNoRegularize((float *)&r3, -a3, ZUnitVector);
            qmul(cur, cur, p3);
        }
        qmul(cur, cur, c);
        qnorm(cur);
    } while ((idx = *(int *)(nodes + idx * 64 + 0x34)) >= 0);
    /* y goes through &r1 directly and the rest through rv (permuter find, 20 -> 16). */
    ((float *)rv)[0] = -x;
    ((float *)&r1)[1] = y;
    ((float *)rv)[2] = -z;
    ((float *)rv)[3] = 0.0f;
    vmul3(p1, p1, scale);
    quatRotateVector((float *)&r2, q, p1);
    vadd3(pos, pos, (float *)&r2);
}
#endif
