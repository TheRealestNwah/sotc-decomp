typedef float Vec4[4] __attribute__((aligned(16)));
typedef int s128 __attribute__((mode(TI)));

extern Vec4 IdentityQuaternion;
extern void GetEulerYXZFromQuaternion(float *, float *, float *, float *);
extern void GetEulerYXZFromQuaternionZHalfPI(float *, float *, float *, float *);
extern void GetQuaternionByEulerYXZ(float *, float, float, float);

/* Parked: 9 words off (17 before). Structure and both VU blocks follow the asm. q is pinned to $a3 and the result buffer address to $t1, as in the Original. The Euler adds run e[1], e[0], e[2] in source order, which gives the Original's float scheduling. &L.q10 is an early local (qq), so it is set up in the prologue. cur stays in $a2 because everything after the first VU block uses a copy (out); the empty asm after the copy keeps it ahead of the hoisted argument loads, so the second arm's $a2 load disappears. Left: the identity fallback (Original lui $v0 / addiu $a3,$v0, which needs q as a pseudo in $a3; unpinned it lands in $t2, 88), the v0/v1 swap that follows from it, and $a1 loaded from $t1 rather than $sp. */
#ifdef NONMATCHING
void _setNodeHPB(int idx, char *obj, char *base, float *q_, int halfPi, float h, float p, float b)
{
    struct { Vec4 r; Vec4 q10; Vec4 e; Vec4 neg; } L;
    float *out;
    float *qq = L.q10;
    float *cur = (float *)(base + idx * 16);
    register float *q __asm__("$7") = q_;
    register float *rr __asm__("$9") = L.r;
    char *node = *(char **)(obj + 8) + idx * 64;

    if (*(int *)(node + 0x38) >= 0)
        q = IdentityQuaternion;
    *(s128 *)L.q10 = *(s128 *)q;
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%3)\n"
                         : : "r"(qq), "r"(L.neg), "r"(cur), "r"(rr) : "memory");
    out = cur;
    __asm__ __volatile__("");
    if (halfPi)
        GetEulerYXZFromQuaternionZHalfPI(L.e, rr, out, q);
    else
        GetEulerYXZFromQuaternion(L.e, rr, out, q);
    L.e[1] += h * 0.017453292519943295f;
    L.e[0] += 0.017453292519943295f * -p;
    L.e[2] += b * 0.017453292519943295f;
    GetQuaternionByEulerYXZ(L.r, L.e[0], L.e[1], L.e[2]);
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "lqc2 vf12, 0x0(%1)\n"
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
                         "sqc2 vf13, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%2)\n"
                         : : "r"(qq), "r"(L.r), "r"(out) : "memory");
}
#else
extern void _setNodeHPB(int idx, char *obj, char *base, float *q, int halfPi, float h, float p, float b);
#endif
