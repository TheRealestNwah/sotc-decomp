typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

extern char *D_00136C00;
extern void globalLightCalcLightNum(void *, int);
extern void CalcColorParamDistantLight(void *);
extern void CalcColorParamAmbientLight(void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void ExchangeLWQuaternion(void *, void *);
extern void *memset(void *, int, unsigned int);

/* Parked: 5 diffs (with -fno-strict-aliasing). Cases 1 and 2 written out in full rather than sharing a goto tail let gcc cross-jump them like the Original (63 -> 34 by t.sh); storing the color quad before the 1.0f intensity and pinning the quad to $v0 bring it to 8, and the case 0 flag word through a $v1-pinned, asm-laundered temp to 5. Remaining: cases 1 and 2 still load and OR the flag in v0 (the Original uses v1); pinning or laundering it there breaks the cross-jump or the frame (76). */
#ifdef NONMATCHING
void InitStageLightColMan(s128 *q, float *col, int type)
{
    struct { Vec4 v0; Vec4 v10; } L;
    char *base = D_00136C00;
    char *s0 = base + 0xF0;
    char *other;
    float t0;
    float t1;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(L.v0), "r"(col), "r"(255.0f) : "memory");
    *(s128 *)L.v10 = *q;
    t0 = L.v10[1];
    t1 = L.v10[0];
    t0 = -t0;
    L.v10[1] = t1;
    L.v10[0] = t0;
    switch (type) {
    case 0:
        globalLightCalcLightNum(s0, 0x1A);
        {
            register int f __asm__("$3") = *(int *)(s0 + 0x110);

            f |= 0x40;
            __asm__("" : "+r"(f));
            *(int *)(s0 + 0x110) = f;
        }
        { register s128 qv __asm__("$2") = *(s128 *)L.v0; *(s128 *)(s0 + 0x10) = qv; }
        *(float *)(s0 + 0x24) = 1.0f;
        CalcColorParamDistantLight(s0);
        GetQuaternionByDegEulerYXZ(s0, L.v10[0], L.v10[1], L.v10[2]);
        ExchangeLWQuaternion(s0, s0);
        *(int *)(s0 + 0x2C) |= 0x40000;
        break;
    case 1:
        globalLightCalcLightNum(s0, 0x1A);
        other = base + 0x130;
        *(int *)(s0 + 0x110) |= 0x80;
        { register s128 qv __asm__("$2") = *(s128 *)L.v0; *(s128 *)(other + 0x10) = qv; }
        *(float *)(other + 0x24) = 1.0f;
        CalcColorParamDistantLight(other);
        GetQuaternionByDegEulerYXZ(other, L.v10[0], L.v10[1], L.v10[2]);
        ExchangeLWQuaternion(other, other);
        break;
    case 2:
        globalLightCalcLightNum(s0, 0x1A);
        other = base + 0x170;
        *(int *)(s0 + 0x110) |= 0x100;
        { register s128 qv __asm__("$2") = *(s128 *)L.v0; *(s128 *)(other + 0x10) = qv; }
        *(float *)(other + 0x24) = 1.0f;
        CalcColorParamDistantLight(other);
        GetQuaternionByDegEulerYXZ(other, L.v10[0], L.v10[1], L.v10[2]);
        ExchangeLWQuaternion(other, other);
        break;
    case 3:
        memset(s0, 0, 0x150);
        *(float *)(s0 + 0x11C) = 1.0f;
        *(int *)(s0 + 0x110) |= 0x40000;
        globalLightCalcLightNum(s0, 0x19);
        { register s128 qv __asm__("$2") = *(s128 *)L.v0; *(s128 *)(s0 + 0x100) = qv; }
        *(float *)(s0 + 0x12C) = 1.0f;
        CalcColorParamAmbientLight(s0);
        break;
    }
}
#else
extern void InitStageLightColMan(s128 *q, float *col, int type);
#endif
