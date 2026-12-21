typedef float Vec4[4] __attribute__((aligned(16)));
typedef int s128 __attribute__((mode(TI)));

extern Vec4 IdentityQuaternion;
extern void GetEulerYXZFromQuaternion(float *, float *);
extern void GetEulerYXZFromQuaternionZHalfPI(float *, float *);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);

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

/* Sets one node's rotation from heading/pitch/bank offsets applied to its
   rotation relative to q (identity when the node has a parent).
   rr is assigned in both arms of the parent test: that keeps cse from
   replacing it with $sp at the call, so it stays live in $t1 like the
   Original. The empty asm keeps the out copy ahead of the argument setup. */
void _setNodeHPB(int idx, char *obj, char *base, float *q, int halfPi, float h, float p, float b)
{
    struct { Vec4 r; Vec4 q10; Vec4 e; Vec4 neg; } L;
    float *qq = L.q10;
    float *cur = (float *)(base + idx * 16);
    float *rr;
    char *node = *(char **)(obj + 8) + idx * 64;
    float *out;

    if (*(int *)(node + 0x38) < 0) {
        rr = L.r;
    } else {
        rr = L.r;
        q = IdentityQuaternion;
    }
    *(s128 *)L.q10 = *(s128 *)q;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(qq), "r"(L.neg) : "memory");
    qmul(rr, L.neg, cur);
    out = cur;
    __asm__("");
    if (halfPi)
        GetEulerYXZFromQuaternionZHalfPI(L.e, rr);
    else
        GetEulerYXZFromQuaternion(L.e, rr);
    L.e[1] += h * 0.017453292519943295f;
    L.e[0] += 0.017453292519943295f * -p;
    L.e[2] += b * 0.017453292519943295f;
    GetQuaternionByEulerYXZ(L.r, L.e[0], L.e[1], L.e[2]);
    qmul(out, qq, L.r);
    qnorm(out);
}
