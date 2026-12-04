typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern Vec4 XUnitVector;
extern Vec4 IdentityQuaternion;
extern Vec4 ZeroPoint;
extern void SetQuaternionByAxisRotateVWithNoRegularize(Vec4 *, int, float *);
extern void SetGeometryPointerNodePosState(void *, int, int, Vec4 *, Vec4 *);
extern int kickParticle(int, int, int, int, void *);
extern int KickParticleGetResourceId(int);
extern void set_generate_particle_flag(int, int, int);

static inline void quatMul(void *out, void *a, void *b)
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
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

/* The empty asm on qp makes gcc recompute &q after the first call (the
   Original keeps &r, &IdentityQuaternion and &ZeroPoint in s0-s2 instead). */
static int func_00091190(int obj, char *def, int geo)
{
    char m[0x40] __attribute__((aligned(16)));
    Vec4 r;
    Vec4 q;
    Vec4 *qp;
    Vec4 *rp = &r;
    Vec4 *iq = &IdentityQuaternion;
    Vec4 *zp = &ZeroPoint;
    int flag;
    int p;

    qp = &q;
    SetQuaternionByAxisRotateVWithNoRegularize(qp, -0x8000, XUnitVector.f);
    __asm__("" : "+r"(qp));
    quatMul(rp, iq, &q);
    SetGeometryPointerNodePosState(m, obj, 0, rp, zp);
    p = kickParticle(geo, obj, 0, 0, m);
    flag = def[0x21];
    if (p != 0)
        set_generate_particle_flag(geo, KickParticleGetResourceId(p), flag);
    return p;
}
