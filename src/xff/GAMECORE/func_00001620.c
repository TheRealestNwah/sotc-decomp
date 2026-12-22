typedef int s128 __attribute__((mode(TI)));
typedef struct { float f[4]; } __attribute__((aligned(16))) Vec4;

extern int D_001798B8;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern void glColor4f(float, float, float, float);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int glGetZTest(void);
extern void debugLineObjectSetup(void);
extern void debugLineObjectSetMatrix(void *);
extern void debugLineObjectDisp(int);
extern void debugLineObjectCreateAndSetAttributreIfChange(float, float, float, float, int, int, int);
extern void iosScaleMatrixV(void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetEulerYXZFromQuaternion(void *, void *);

#define P(p, o) (*(char **)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))

#define Q(p) (*(s128 *)(p))

static inline void quatMul(void *d, void *a, void *b)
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
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

/* q = q * b */
static inline void quatMulBy(void *q, void *b)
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
                         : : "r"(q), "r"(q), "r"(b) : "memory");
}

static inline void quatInverse(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

/* quatPosToMatrix with pos listed twice, which puts it in $2 for the first ring. */
static inline void quatPosToMatrixFirst(void *m, void *q, void *pos)
{
    __asm__("" : : "r"(m));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos), "r"(pos));
}

static inline void quatPosToMatrix(void *m, void *q, void *pos)
{
    __asm__("" : : "r"(m));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(q), "r"(pos));
}

/* Draws one rotation ring in the frame q, then turns q by its angle. */
static inline short angle16(float x)
{
    short a = x * 32768.0f / 3.1415927f;

    return -a;
}

#define ANGLE(x) angle16(x)

static inline void setAxis(void *rot, short angle, void *axis)
{
    SetQuaternionByAxisRotateVWithNoRegularize(rot, angle, axis);
}

/* quatMul with the source pointer in $2, as the first ring needs it. */
static inline void quatMulFirst(void *d, void *a, void *b)
{
    register void *p __asm__("$2") = a;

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
                         : : "r"(d), "r"(p), "r"(b) : "memory");
}

static inline void quatMulInto(void *d, void *a, void *b)
{
    quatMul(d, a, b);
}

#define RING(MUL, MAT, q, pos, scale, ztest, pre, preAxis, r, g, b, angle, axis) \
    { \
        float m_[4][4] __attribute__((aligned(16))); \
        Vec4 t_; \
        Vec4 rot_; \
\
        setAxis(&rot_, pre, preAxis); \
        MUL(&t_, q, &rot_); \
        MAT(m_, &t_, pos); \
        iosScaleMatrixV(m_, m_, scale); \
        debugLineObjectCreateAndSetAttributreIfChange(r, g, b, 1.0f, 1, ztest, 0); \
        debugLineObjectSetMatrix(m_); \
        debugLineObjectDisp(7); \
        setAxis(&rot_, angle, axis); \
        quatMulBy(q, &rot_); \
    }

/* Draws the rotation of every bone of a character, one ring per Euler axis. Nothing calls it. */
static void func_00001620(void *obj)
{
    char *c = GetCharacterClass(obj);
    char *lay;
    char *joint;
    char *quat;
    char *mtx;
    int i;
    int ztest;

    if (D_001798B8 == 0 || c == 0 || P(c, 0x358) == 0)
        return;
    joint = P(P(c, 0x358), 8);
    lay = GetLayoutClass(obj);
    i = *(short *)(lay + 0x1B4);
    mtx = P(lay, 0x158);
    quat = P(lay, 0x154);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    iosDlPushLayer(0x17);
    ztest = glGetZTest();
    {
        Vec4 scale;

        scale.f[0] = 0.05f;
        scale.f[1] = 0.05f;
        scale.f[2] = 0.05f;
        scale.f[3] = 1.0f;
        debugLineObjectSetup();
        for (i--; i != -1; i--) {
            Vec4 q;
            Vec4 inv;
            Vec4 local;
            Vec4 e;

            Q(&q) = Q(I(joint, 0x38) < 0 ? P(lay, 0x13C) : P(lay, 0x154) + I(joint, 0x38) * 16);
            quatInverse(&inv, &q);
            quatMul(&local, &inv, quat);
            GetEulerYXZFromQuaternion(&e, &local);
            RING(quatMulFirst, quatPosToMatrixFirst, &q, mtx + 0x30, &scale, ztest, -0x4000, &XUnitVector, 1.0f, 0.0f, 0.0f, ANGLE(e.f[1]), &YUnitVector)
            RING(quatMulInto, quatPosToMatrix, &q, mtx + 0x30, &scale, ztest, -0x4000, &YUnitVector, 0.0f, 1.0f, 0.0f, ANGLE(e.f[0]), &XUnitVector)
            RING(quatMulInto, quatPosToMatrix, &q, mtx + 0x30, &scale, ztest, 0, &XUnitVector, 0.0f, 0.0f, 1.0f, ANGLE(e.f[2]), &ZUnitVector);
            mtx += 0x40;
            joint += 0x40;
            quat += 0x10;
        }
    }
    iosDlPopLayer();
}
