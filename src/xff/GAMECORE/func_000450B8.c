/* Parked: 6 diffs, same size. AI state machine on o+0x38 (states 1..10, jump table RO_0017D170): timer checks on 0x44/0x48, a distance check against the layout position in state 5 that faces the object and picks state 6 or 7 by the dot product with ZUnitVector rotated by the layout quaternion, a speed check in state 7 (same shape as func_00047D88's first test), the path end in state 8 and the group-done scan in state 9. Each case has its own locals; shared ones made them global pseudos (60 diffs). State 5 reads the layout position through a pointer pinned to $5 (was 2 more), and gives the dot product a fresh copy of &fwd pinned to $4 through an empty asm (was 25). Remaining, all in state 5: &ZUnitVector for rotate goes to a2 instead of a0, the quaternion to a0 instead of a1 (pins on rotate's arguments are lost in the inline's parameter copies, and reordering its asm operands changes nothing), and the dot product's a0 comes from s0 instead of a fresh addiu a0,sp,0x10 (the $4 copy alone gives the addiu, 8 diffs, but not together with the $5 pin). */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct { char pad[0x190]; float dt; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern Vec4 ZUnitVector;
extern char *GetLayoutClass(int);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))

static inline void rotate(void *v, void *in, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%2)\n"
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
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(v), "r"(in), "r"(q) : "memory");
}


static inline float vdist2(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline void normalize(void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(v) : "memory");
}

static inline float vdot(void *a, void *b)
{
    float d;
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
    return d;
}

static inline float vdist(void *a, void *b)
{
    float d;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
}

static inline float vlen(void *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         ".word 0x4BA703BD\n"
                         "vwaitq\n"
                         "cfc2.ni $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(v) : "$2");
    return d;
}

#ifdef NONMATCHING
static void func_000450B8(char *o)
{

    switch (I(o, 0x38)) {
    case 1:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 2;
        break;
    case 2:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 3;
        break;
    case 3:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 4;
        break;
    case 4:
        if (F(o, 0x44) <= F(o, 0x48) + gcGlobalVar.dt * F(o, 0x350))
            I(o, 0x38) = 5;
        break;
    case 5: {
        Vec4 pos;
        Vec4 fwd;
        Vec4 dir;
        char *lc;
        Vec4 *fp;
        lc = GetLayoutClass(I(o, 8));
        if (vdist2(*(void **)(lc + 0x134), o + 0x180) < 9.0f) {
            fp = &fwd;
            lc = GetLayoutClass(I(o, 8));
            {
                register s128 *pp asm("$5") = *(s128 **)(lc + 0x134);
                pos.q = *pp;
                rotate(fp, &ZUnitVector, *(void **)(lc + 0x13C));
            }
            dir.q = *(s128 *)(o + 0x190);
            normalize(&dir);
            {
                register Vec4 *f2 asm("$4") = &fwd;
                __asm__("" : "+r"(f2));
                fp = f2;
            }
            if (-0.98480770f < vdot(&dir, fp))
                I(o, 0x38) = 6;
            else if (dir.f[1] < -0.70710665f)
                I(o, 0x38) = 6;
            else
                I(o, 0x38) = 7;
        }
        break;
    }
    case 6:
        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x38) = 7;
        break;
    case 7: {
        char *w;
        char *p180;
        char *p190;
        char *p160;
        float pa, pb, qa, qb;
        int hit;

        w = o + 0x100;
        p180 = o + 0x180;
        p190 = o + 0x190;
        p160 = o + 0x160;
        pb = F(w, 0xA4);
        pa = F(w, 0xA0);
        qa = vdist(p180, p160);
        qb = vlen(p190);
        hit = 1;
        if (!(qa <= qb * (gcGlobalVar.dt * F(o, 0x350))) && !(pa < pb))
            hit = 0;
        if (hit)
            I(o, 0x38) = 8;
        break;
    }
    case 8:
        if (!(I(o, 0x340) < I(o, 0x84)))
            I(o, 0x38) = 9;
        break;
    case 9: {
        char *p;
        int all;

        if (F(o, 0x48) >= F(o, 0x44))
            I(o, 0x4C) = 1;
        all = 1;
        for (p = *(char **)(*(char **)(o + 4) + 0x54); p != 0; p = *(char **)(p + 0x380))
            if (I(p, 0x4C) == 0)
                all = 0;
        if (all)
            I(o, 0x38) = 10;
        break;
    }
    case 10:
        break;
    }
}
#endif
