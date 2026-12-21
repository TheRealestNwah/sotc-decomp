/* Aim the base Z axis at the ray's intersection with the target sphere.
 * When both up and roll are supplied, correct the roll about that axis. */
typedef float Vec4[4] __attribute__((aligned(16)));
typedef int s128 __attribute__((mode(TI)));

extern Vec4 YUnitVector;
extern void GetDifferencialQuaternionWithNoRegularize(float *, float *, float *, float *);
extern void GetQuaternionByAxisDirZY(float *, float *, float *);
extern void SetQuaternionByAxisRotateV(float *, short, float *);
extern float iosGetATan2fExact(float, float);

static inline void subXYZW(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void addXYZ(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scaleXYZ(float *out, float *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "memory");
}

static inline float lengthSq(float *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float length(float *a)
{
    float r;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a) : "$2");
    return r;
}

static inline float dot(float *a, float *b)
{
    float r;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline float fsqrt(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void conj(float *out, float *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatMatrix(float *m, float *q)
{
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
                         : : "r"(m), "r"(q) : "memory");
}

/* No "memory" clobber: with one, gcc keeps the matrix addresses in saved
 * registers where the Original recomputes them. */
static inline void zeroRow(float *v)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(v));
}

static inline void applyM(float *out, Vec4 *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(m), "r"(v) : "memory");
}

static inline void normalizeXYZ(float *v)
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

static inline void quatMul(float *out, float *a, float *b)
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

void GetTargetLookAtQuaternionOnBase(float *out, float *target, float *base, float *pos, float *origin,
                                     float *dir, float *upGlobal, float *upLocal, float *rollLocal,
                                     float *rollGlobal)
{
    Vec4 d;
    Vec4 nd;
    Vec4 look;
    Vec4 from;
    Vec4 m[4];
    Vec4 hit;
    Vec4 off;
    Vec4 inv;
    Vec4 r;
    Vec4 up;
    Vec4 roll;
    Vec4 m2[4];
    Vec4 m3[4];
    Vec4 m4[4];
    Vec4 zq;
    Vec4 zinv;
    Vec4 dirv;
    Vec4 inv2;
    float dist;
    float rinv;
    float b;
    float s;

    subXYZW(d, target, pos);
    scaleXYZ(nd, dir, -1.0f);
    dist = lengthSq(d);
    rinv = 1.0f / fsqrt(dist);
    s = 1.0f / length(dir);
    b = dot(nd, origin) * s;
    b += fsqrt(b * b - lengthSq(origin) + dist);
    b *= s;
    /* Keep each VU operand in its register only until its last use. */
    {
        register float *offset asm("$3") = off;
        __asm__("" : "+r"(offset));
        scaleXYZ(offset, dir, b);
        addXYZ(hit, origin, offset);
    }
    {
        register float *direction asm("$4") = look;
        __asm__("" : "+r"(direction));
        scaleXYZ(direction, hit, rinv);
    }
    {
        register float *inverse asm("$3") = inv;
        __asm__("" : "+r"(inverse));
        conj(inverse, base);
        {
            register float *matrix asm("$4") = m[0];
            __asm__("" : "+r"(matrix));
            quatMatrix(matrix, inverse);
        }
        {
            register float *row asm("$2") = m[3];
            __asm__("" : "+r"(row));
            zeroRow(row);
        }
    }
    scaleXYZ(from, d, rinv);
    applyM(from, m, from);
    GetDifferencialQuaternionWithNoRegularize(out, from, look, YUnitVector);

    if ((upGlobal != 0 || upLocal != 0) && (rollLocal != 0 || rollGlobal != 0)) {
        if (upLocal != 0)
            applyM(up, m, upLocal);
        else
            *(s128 *)up = *(s128 *)upGlobal;
        quatMatrix(m2[0], out);
        zeroRow(m2[3]);
        applyM(up, m2, up);
        if (rollGlobal != 0) {
            conj(inv2, base);
            quatMatrix(m3[0], inv2);
            {
                register float *row asm("$2") = m3[3];
                __asm__("" : "+r"(row));
                zeroRow(row);
            }
            applyM(roll, m3, rollGlobal);
        } else {
            *(s128 *)roll = *(s128 *)rollLocal;
        }
        GetQuaternionByAxisDirZY(zq, from, roll);
        conj(zinv, zq);
        {
            register float *matrix asm("$4") = m4[0];
            __asm__("" : "+r"(matrix));
            quatMatrix(matrix, zinv);
        }
        {
            register float *row asm("$3") = m4[3];
            __asm__("" : "+r"(row));
            zeroRow(row);
        }
        {
            register float *direction asm("$2") = dirv;
            __asm__("" : "+r"(direction));
            applyM(direction, m4, up);
            dirv[2] = 0.0f;
            normalizeXYZ(direction);
        }
        SetQuaternionByAxisRotateV(r, -(int)(iosGetATan2fExact(dirv[0], dirv[1]) * 32768.0f / 3.1415926f), from);
        quatMul(out, r, out);
    }
}
