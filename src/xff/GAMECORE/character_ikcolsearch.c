typedef float Vec4[4] __attribute__((aligned(16)));

extern Vec4 IdentityQuaternion;
extern Vec4 ZUnitVector;
extern void SetQuaternionByAxisRotateVWithNoRegularize(float *, short, float *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);
extern int character_ikcolattrfilter(void *);

static inline void matApply(float *out, float *m, float *v)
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

static inline void quatMul(float *out, float *a, float *b)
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
                         "sqc2 vf13, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(out) : "memory");
}

static inline void quatApply(float *out, float *v, float *q)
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
                         : "r"(out), "r"(v), "r"(q));
}

static inline void add3(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(float *out, float *a, float s)
{
    int si;

    __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(s));
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(si) : "memory");
}

static inline int clipLine(void *out, float *from, float *to, void *db, int direct)
{
    if (direct)
        return ClipCollisionDirectCallBack(out, from, to, db, 0, 0, 0, character_ikcolattrfilter, 0);
    return ClipCollisionFinderCallBack(out, from, to, db, character_ikcolattrfilter, 0);
}

/* Turns the rotation base around the z axis by angle (in degrees) */
static inline void quatRotateZ(float *q, float *base, float angle)
{
    Vec4 r;
    short a = angle * 32768.0f / 180.0f;

    SetQuaternionByAxisRotateVWithNoRegularize(r, -a, ZUnitVector);
    quatMul(q, base, r);
    __asm__ __volatile__(""); /* keeps the next address in its original register */
}

static inline int clipArc(void *out, float *v, float sign, float start, float end, float *mtx, void *db, int direct)
{
    Vec4 q;
    Vec4 from;
    Vec4 to;

    quatRotateZ(q, IdentityQuaternion, sign * start);
    quatApply(from, v, q);
    quatRotateZ(q, IdentityQuaternion, sign * end);
    quatApply(to, v, q);
    {
        Vec4 a;
        Vec4 b;

        matApply(a, mtx, from);
        matApply(b, mtx, to);
        return clipLine(out, a, b, db, direct);
    }
}

/* The last half of the last arc is a copy: its 180.0f needs a register pin the other arcs must not have. */
static inline void quatRotateZLast(float *q, float *base, float angle)
{
    Vec4 r;
    register float d __asm__("$f1") = 180.0f;
    short a = angle * 32768.0f / d;

    SetQuaternionByAxisRotateVWithNoRegularize(r, -a, ZUnitVector);
    quatMul(q, base, r);
    __asm__ __volatile__(""); /* keeps the next address in its original register */
}

static inline int clipArcLast(void *out, float *v, float sign, float start, float end, float *mtx, void *db, int direct)
{
    Vec4 q;
    Vec4 from;
    Vec4 to;

    quatRotateZ(q, IdentityQuaternion, sign * start);
    quatApply(from, v, q);
    quatRotateZLast(q, IdentityQuaternion, sign * end);
    quatApply(to, v, q);
    {
        Vec4 a;
        Vec4 b;

        matApply(a, mtx, from);
        matApply(b, mtx, to);
        return clipLine(out, a, b, db, direct);
    }
}

/* Searches the collision for a foot: along dir from base (mode 0), or along the arc base is turned through (mode 1). */
int character_ikcolsearch(void *out, int mode, float *base, float *dir, float *pos, float *mtx, float *inv, int direct,
                          void *db, float near, float far)
{
    switch (mode) {
    case 0: {
        Vec4 from;
        Vec4 to;

        scale3(from, dir, near);
        add3(from, base, from);
        scale3(to, dir, far);
        add3(to, base, to);
        return clipLine(out, from, to, db, direct);
    }
    case 1: {
        Vec4 center;
        Vec4 arm;
        float sign = 1.0f;

        matApply(center, inv, pos);
        matApply(arm, inv, base);
        if (arm[0] < 0.0f)
            sign = -1.0f;
        return clipArc(out, arm, sign, near, near * 0.5f, mtx, db, direct) ||
               clipArc(out, arm, sign, near * 0.5f, 0.0f, mtx, db, direct) ||
               clipArc(out, arm, sign, far * 0.0f, far * 0.5f, mtx, db, direct) ||
               clipArcLast(out, arm, sign, far * 0.5f, far, mtx, db, direct);
    }
    }
    return 0;
}
