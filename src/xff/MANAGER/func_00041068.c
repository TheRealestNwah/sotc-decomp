/* Parked: 2 diffs of 112 words (was 57). Blends each parentless option node's rotation and position
 * towards the class's option pose. Remaining: the Original stores pos.q after adding the positions
 * offset, ours before; both scheduler passes tie there and the store wins. The empty asm raises the
 * priority of the rotation pointer's copy. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
} Vec4;

typedef struct {
    char pad0[0x80];
    Vec4 rot80;
    char pad90[0x2E4 - 0x90];
    Vec4 *quats;
    char pad2E8[0x34C - 0x2E8];
    Vec4 *positions;
    char pad350[0x358 - 0x350];
    int *options;
    char pad35C[0x724 - 0x35C];
    float blend;
} Cls;

extern int GetMotionOptionNodeParentId(void *, int);
extern int GetCharacterClassOptionNodeLocalQuaternionPos(Vec4 *, Vec4 *, Cls *, int, int);

static inline void quatMul(Vec4 *out, Vec4 *a, Vec4 *b)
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

static inline float dot4(Vec4 *a, Vec4 *b)
{
    register float r __asm__("$f1");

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

static inline void lerpNorm(Vec4 *out, Vec4 *a, Vec4 *b, float t)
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
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         :
                         : "r"(out)
                         : "memory");
}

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

static inline void slerpTo(Vec4 *dst, Vec4 *q, float t)
{
    Vec4 c;
    union {
        float f;
        int i;
    } dv;

    c.q = dst->q;
    dv.f = dot4(q, &c);
    if (dv.i < 0)
        scale4(&c, &c, -1.0f);
    lerpNorm(dst, q, &c, t);
}

static inline void lerpXYZ(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b), "f"(t)
                         : "$8", "memory");
}

static void func_00041068(Cls *c)
{
    int *opt = c->options;
    int n = 0;
    int i;

    if (opt)
        n = opt[8];
    for (i = 0; i < n; i++) {
        Vec4 q;
        Vec4 p;
        Vec4 pos;
        Vec4 rot;
        Vec4 *r;
        Vec4 *qr;
        Vec4 *dq;
        Vec4 *dp;
        float t;

        if (GetMotionOptionNodeParentId(opt, i) >= 0)
            continue;
        GetCharacterClassOptionNodeLocalQuaternionPos(&q, &p, c, i, 1);
        r = &rot;
        quatMul(r, &c->rot80, &q);
        qr = r;
        __asm__("" : "+r"(qr));
        pos.q = p.q;
        t = c->blend;
        dq = c->quats + i;
        r = c->positions + i;
        dp = r;
        if (t < 1.0f) {
            slerpTo(dq, qr, t);
            lerpXYZ(dp, &pos, dp, t);
        } else {
            dq->q = rot.q;
            dp->q = pos.q;
        }
    }
}
#endif
