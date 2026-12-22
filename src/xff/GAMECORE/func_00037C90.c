typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad00[0x40];
    Vec4 pos;
} Geo;

extern void SetQuaternionByAxisRotateV(Vec4 *q, short angle, Vec4 *axis);
extern int character_ikcolattrfilter(void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, int, int, int, void *, int);
extern int ClipCollisionFinderCallBack(void *, void *, void *, void *, void *, int);

static inline void scaleXYZ(Vec4 *out, Vec4 *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void subXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void crossXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
__asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalXYZ(Vec4 *v)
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
                         :
                         : "r"(v)
                         : "memory");
}

static inline void rotateAdd(Vec4 *out, Vec4 *v, Vec4 *q, Vec4 *pos)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf18, 0x0(%0)\n"
                         "vmove.w vf18, vf0\n"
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
                         : : "r"(pos), "r"(q), "r"(v));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void place(Vec4 *out, Vec4 *quat, Vec4 *arm, Vec4 *axis, short angle, Vec4 *pos)
{
    SetQuaternionByAxisRotateV(quat, angle, axis);
    rotateAdd(out, arm, quat, pos);
}

static inline void rotateWhole(Vec4 *out, Vec4 *v, Vec4 *q, Vec4 *pos)
{
__asm__ __volatile__("lqc2 vf8, 0x0(%1)\n"
                         "lqc2 vf18, 0x0(%3)\n"
                         "vmove.w vf18, vf0\n"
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
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(v), "r"(q), "r"(pos)
                        );
}

static inline short findAngle(Vec4 *pos, Vec4 *diff, Vec4 *axis, int direct, void *finder, float s)
{
    Vec4 arm;
    Vec4 hinge;
    Vec4 quat;
    Vec4 tip;
    Geo hit;
    short ang;
    short step;
    int i;
    int r;

    ang = 0x2000;
    step = 0x2000;
    scaleXYZ(&arm, diff, s);
    scaleXYZ(&hinge, axis, -s);
    arm.f[3] = 1.0f;
    for (i = 4; i != -1; i--) {
        SetQuaternionByAxisRotateV(&quat, ang, &hinge);
        rotateWhole(&tip, &arm, &quat, pos);
        step >>= 1;
        if (direct != 0)
            r = ClipCollisionDirectCallBack(&hit, pos, &tip, finder, 0, 0, 0, character_ikcolattrfilter, 0);
        else
            r = ClipCollisionFinderCallBack(&hit, pos, &tip, finder, character_ikcolattrfilter, 0);
        if (r != 0)
            ang += step;
        else
            ang -= step;
    }
    return ang;
}

/* Finds how far the arms from a and from b can swing towards each other before hitting something: each side is
 * a five-step angle search, and the two results place outA and outB. */
static int func_00037C90(Vec4 *outA, Vec4 *outB, Vec4 *a, Vec4 *b, Vec4 *dir, int u1, int u2, int direct, void *finder, float step1, float step0)
{
    Vec4 from;
    Vec4 to;
    Vec4 ofs;
    Vec4 axis;
    Vec4 diff;
    short angA;
    short angB;

    scaleXYZ(&ofs, dir, step0);
    addXYZ(&from, a, &ofs);
    addXYZ(&to, b, &ofs);
    subXYZ(&diff, &to, &from);
    crossXYZ(&axis, &diff, dir);
    normalXYZ(&axis);
    angA = findAngle(&from, &diff, &axis, direct, finder, 1.0f);
    angB = findAngle(&to, &diff, &axis, direct, finder, -1.0f);
    {
    Vec4 arm;
    Vec4 hinge;

    diff.f[3] = 1.0f;
    SetQuaternionByAxisRotateV(&arm, -angA, &axis);
    {
        register Vec4 *turn __asm__("$2");

        __asm__("");
        turn = &arm;
        __asm__("" : "+r"(turn));
        rotateAdd(outA, &diff, turn, a);
    }
    scaleXYZ(&hinge, &diff, -1.0f);
    SetQuaternionByAxisRotateV(&arm, angB, &axis);
    rotateAdd(outB, &hinge, &arm, b);
    scaleXYZ(&diff, dir, step1);
    addXYZ(outA, outA, &diff);
    outB->q = outA->q;
    }
    return 1;
}
