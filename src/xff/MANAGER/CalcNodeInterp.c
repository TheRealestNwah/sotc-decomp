typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;

typedef struct {
    char pad0[0xC];
    int size;
} DldType;
typedef struct {
    char pad0[8];
    DldType *type;
    int count;
    char *data;
} DldTable;

extern int DldSysUndefSymbol;
extern int MotRootDyn_XZ;
extern int MotRootDyn_XZFIT;
extern int MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB;
extern char XUnitVector[];
extern char ZUnitVector[];
extern void *memset(void *, int, unsigned int);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in)
                         : "memory");
}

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
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline float dot4(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

#define quatMul3(out, a, b, c)                              \
    __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"             \
                         "lqc2 vf30, 0x0(%2)\n"             \
                         "vmul.xyzw vf31, vf29, vf30\n"     \
                         "vaddy.x vf31, vf31, vf31y\n"      \
                         "vaddz.x vf31, vf31, vf31z\n"      \
                         "vsubx.w vf31, vf31, vf31x\n"      \
                         "vmulw.xyz vf5, vf30, vf29w\n"     \
                         "vmulw.xyz vf6, vf29, vf30w\n"     \
                         "vopmula.xyz ACC, vf30, vf29\n"    \
                         "vopmsub.xyz vf7, vf29, vf30\n"    \
                         "vadd.xyz vf31, vf5, vf6\n"        \
                         "vadd.xyz vf31, vf31, vf7\n"       \
                         "lqc2 vf30, 0x0(%3)\n"             \
                         "vmove.xyzw vf29, vf31\n"          \
                         "vmul.xyzw vf31, vf29, vf30\n"     \
                         "vaddy.x vf31, vf31, vf31y\n"      \
                         "vaddz.x vf31, vf31, vf31z\n"      \
                         "vsubx.w vf31, vf31, vf31x\n"      \
                         "vmulw.xyz vf5, vf30, vf29w\n"     \
                         "vmulw.xyz vf6, vf29, vf30w\n"     \
                         "vopmula.xyz ACC, vf30, vf29\n"    \
                         "vopmsub.xyz vf7, vf29, vf30\n"    \
                         "vadd.xyz vf31, vf5, vf6\n"        \
                         "vadd.xyz vf31, vf31, vf7\n"       \
                         "sqc2 vf31, 0x0(%0)\n"             \
                         :                                  \
                         : "r"(out), "r"(a), "r"(b), "r"(c) \
                         : "memory")

static inline void blendQuaternion(void *out, void *a, void *b, float t)
{
    Vec4 tmp;
    union {
        float f;
        int i;
    } dot;

    tmp.q = ((Vec4 *)b)->q;
    dot.f = dot4(a, &tmp);
    if (dot.i < 0)
        scale4(&tmp, &tmp, -1.0f);
    lerp4(out, a, &tmp, t);
}

typedef union {
    s128 q;
    int i[4];
} IV;
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) V4;

typedef struct {
    char pad0[0x40];
    float unk40, unk44, unk48, unk4C;
    char pad50[0x30];
    s128 unk80;
    char pad90[0xA4];
    s128 *unk134;
    int pad138;
    s128 *unk13C;
} Root;

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

static inline void quatRotF(void *out, void *quat, void *vec)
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
                         :
                         : "r"(out), "r"(vec), "r"(quat));
}

#define mulRotF(OUT, A, T, ANG, AX)                                 \
    {                                                               \
        void *o_ = (OUT);                                           \
        void *a_ = (A);                                             \
        SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); \
        __asm__ __volatile__("" : : "r"(a_));                       \
        quatMul(o_, a_, &T);                                        \
    }
#define mulRot(OUT, A, T, ANG, AX)                                  \
    {                                                               \
        void *o_ = (OUT);                                           \
        void *a_ = (A);                                             \
        SetQuaternionByAxisRotateVWithNoRegularize(&T, -(ANG), AX); \
        quatMul(o_, a_, &T);                                        \
    }

typedef struct {
    char pad0[0x38];
    int twist;
    char pad3C[4];
} Node;

typedef struct {
    int unk0;
    int count;
    Node *nodes;
} Skel;

static inline char *characterClass(unsigned char *object)
{
    switch (object[8]) {
    case 9:
        return (char *)object + 0x90;
    case 0x16:
        return (char *)object + 0x90;
    default:
        return 0;
    }
}

#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

/* Node rotations between the previous and the current motion of a character. Returns 0 when the
 * motion change is over and the current motion is used as it is. */
int CalcNodeInterp(unsigned char *object, char *motion, float swing)
{
    int result = 0;
    char *obj = characterClass(object);
    Root *r = (Root *)obj;
    V4 q;
    short rz;
    short rx;
    void *dyn;
    Vec4 *base;
    float ratio;
    Vec4 *in;
    int count;
    Vec4 *out;
    Vec4 *mid;
    Node *node;
    int i;

    rz = *(float *)(obj + 0x728) * 32768.0f / 3.14159265f;
    rx = *(float *)(obj + 0x440) * 32768.0f / 3.14159265f;
    memset(&q, 0, 16);
    q.w = 1.0f;
    ((IV *)&r->unk40)->q = ((IV *)r->unk134)->q;
    ((IV *)&r->unk80)->q = ((IV *)r->unk13C)->q;
    dyn = dldElement((int *)(motion + 8));
    {
        V4 t10;
        V4 t20;
        V4 t30;
        V4 t40;

        if (dyn == (void *)MotRootDyn_XZ) {
            memset(&t30, 0, 16);
            t30.y = *(float *)(obj + 0x6D4);
            t20 = t30;
            mulRot(&r->unk80, r->unk13C, t30, rz, ZUnitVector);
            quatRotF(&t10, &r->unk80, &t20);
            r->unk40 += t10.x;
            r->unk48 += t10.z;
            r->unk44 -= *(float *)(obj + 0x6D4) - t10.y;
            mulRotF(&q, &q, t40, rz, ZUnitVector);
        } else if (dyn == (void *)MotRootDyn_XZFIT) {
        } else if (dyn == (void *)MotRootDyn_NOROOTDYNAMICS_VEL_XZSTAB) {
            mulRotF(&q, &q, t10, rx, XUnitVector);
            mulRotF(&q, &q, t20, rz, ZUnitVector);
            quatMul(&r->unk80, r->unk13C, &q);
        } else {
            mulRotF(&q, &q, t10, rz, ZUnitVector);
        }
    }
    base = (Vec4 *)r->unk13C;
    ratio = FIELD(obj, float, 0x724);
    in = FIELD(obj, Vec4 *, 0x2D0);
    out = FIELD(obj, Vec4 *, 0x2DC);
    node = FIELD(obj, Skel *, 0x358)->nodes;
    count = FIELD(obj, Skel *, 0x358)->count;
    if (!(ratio >= 1.0f)) {
        FIELD(obj, char, 0x533) = 0;
        mid = FIELD(obj, Vec4 *, 0x340) = FIELD(obj, Vec4 *, 0x2E0);
        i = 0;
    } else {
        FIELD(obj, Vec4 *, 0x340) = out;
        for (i = 0; i < count; i++, in++, out++, node++) {
            if (node->twist < 0)
                quatMul3(out, base, &q, in);
            else
                out->q = in->q;
        }
        goto done;
    }
    for (; i < count; i++, mid++, in++, out++, node++) {
        if (node->twist < 0) {
            quatMul3(mid, base, &q, in);
            if (FIELD(obj, char, 0xA29) != 0) {
                Vec4 turn;
                void *axis = obj + 0xA50;
                float angle = FIELD(obj, float, 0xA60);
                float back;

                SetQuaternionByAxisRotateVWithNoRegularize(
                    &turn, angle * swing * 32768.0f / 3.14159265f, axis);
                quatMul(out, &turn, out);
                back = -(1.0f - ratio) * 49152.0f;
                if (angle < 0.0f)
                    back = -back;
                {
                    /* Shifted by hand, so both halves of the conversion to short stay together. */
                    register int unwind __asm__("$2") = back;

                    __asm__("" : "+r"(unwind));
                    unwind <<= 16;
                    __asm__("" : "+r"(unwind));
                    SetQuaternionByAxisRotateVWithNoRegularize(&turn, unwind >> 16, axis);
                }
                quatMul(mid, &turn, mid);
            }
            blendQuaternion(out, mid, out, ratio);
        } else {
            mid->q = in->q;
            blendQuaternion(out, mid, out, ratio);
        }
        normalize4(out, out);
        /* An extra use of out, which gives it the Original's register. */
        __asm__("" : : "r"(out));
    }
    result = 1;
done:
    return result;
}
