extern int DldSysUndefSymbol;
extern int _BlendMotionDef;

static inline int *dldObj(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t : 0;
}

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern char XUnitVector[];
extern void GetMotionFloatFrame(void *, void *, void *, void *, float);
extern void GetMotionIntFrame(void *, void *, int, void *);
extern int GetMotionResourceRotAngle(int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, short, void *);
extern void MultiGlobalQuaternionToRootSkeleton(void *, void *, void *);

static inline void zero(Vec4 *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v) : "memory");
}

static inline void quatMul(Vec4 *dst, Vec4 *a, Vec4 *b)
{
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
                         : : "r"(a), "r"(b));
    __asm__ __volatile__("sqc2 vf13, 0x0(%0)\n" : : "r"(dst) : "memory");
}

static inline void rotateX(Vec4 *out, Vec4 *a, int rot)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, -(rot << 16) >> 16, XUnitVector);
    quatMul(out, a, &r);
}

static inline void fixRoot(void *root, void *sel, int rot)
{
    Vec4 q;

    zero(&q);
    rotateX(&q, &q, rot);
    MultiGlobalQuaternionToRootSkeleton(root, &q, sel);
}

static void func_00048D48(void *root, unsigned int *h1, char *c1, unsigned int *h2, char *c2, void *sel, void *t)
{
    if (h1 != 0) {
        void *res;
        int rot;

        if (dldObj(h1)[2] == (int)&_BlendMotionDef)
            GetMotionFloatFrame(root, h1, sel, t, 0.0f);
        else
            GetMotionIntFrame(root, h1, 0, t);
        res = *(void **)(c1 + 0x34);
        rot = GetMotionResourceRotAngle((int)res);
        if (res != 0)
            fixRoot(root, sel, rot);
    } else {
        void *res;
        int rot;

        if (dldObj(h2)[2] == (int)&_BlendMotionDef) {
            /* The Original passes h2 here, where the h1 branch passes t. */
            GetMotionFloatFrame(root, h2, sel, h2, 0.0f);
        } else {
            GetMotionIntFrame(root, h2, 0, t);
        }
        res = *(void **)(c2 + 0x34);
        rot = GetMotionResourceRotAngle((int)res);
        if (res != 0)
            fixRoot(root, sel, rot);
    }
}
