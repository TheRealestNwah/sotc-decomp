typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct { char pad[0x190]; float dt; } GcGlobal;

extern GcGlobal gcGlobalVar;
extern Vec4 ZeroVector;
extern Vec4 XUnitVector;
extern Vec4 YUnitVector;
extern void *memset(void *, int, unsigned int);
extern void AI_GetPosition3XYZ(void *, void *, void *, void *, void *, void *, float);
extern void AI_GetVelocity3XYZ(void *, void *, void *, void *, void *, float);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern float iosGetACosfExact(float);
extern float iosGetCosf(float);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, void *, float);

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define Q(p, o) (*(s128 *)((char *)(p) + (o)))
#define PTS(p, o) (*(Vec4 **)((char *)(p) + (o)))
#define FABS(x) ((x) < 0.0f ? -(x) : (x))

static inline void rotateTo(void *out, void *v, void *q)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         : : "r"(v));
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         : : "r"(q));
    __asm__ __volatile__("vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vadd4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%1)\n"
                         : : "r"(a), "r"(out), "r"(b) : "memory");
}

static inline void vcross(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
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
                         : "=f"(d) : "r"(v) : "$2", "memory");
    return d;
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
}

static inline void norm2(void *out, void *v)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v) : "memory");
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
                         : "=f"(d) : "r"(a), "r"(b) : "$2", "memory");
    return d;
}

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

static inline void quatInverse(void *d, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
                         : : "r"(d), "r"(q) : "memory");
}

/* Turns ofs into the frame of an object that moves along v, and adds it to base. */
static inline void place(Vec4 *out, char *o, void *base, void *v, void *ofs)
{
    Vec4 n;
    Vec4 rot;
    Vec4 up;
    Vec4 q;
    Vec4 inv;

    norm2(&n, v);
    if (FABS(F(o, 0xC0)) < 0.5f)
        up.q = XUnitVector.q;
    else
        up.q = YUnitVector.q;
    GetDifferencialQuaternionWithNoRegularize(&q, &n, o + 0xC0, &up);
    quatMul(&q, &q, o + 0xA0);
    quatInverse(&inv, &q);
    rotateTo(&rot, ofs, &q);
    vadd3(out, base, &rot);
    out->f[3] = 1.0f;
}

/* Moves the points of an AI trail: each follows the one before it at a fixed distance and turns towards it by a
 * limited angle. The count + 1 points come from the object's path or its point history. */
static void func_00049350(char *o, int count)
{
    Vec4 dir;
    Vec4 move;
    Vec4 turned;
    Vec4 old;
    Vec4 head;
    Vec4 prev;
    Vec4 cur;
    Vec4 vel;
    Vec4 axis;
    Vec4 rot;
    float turnBase;
    float minTurn;
    float turn;
    float capped;
    float turnCap;
    float k;
    float speedCap;
    float frame;
    float raw = gcGlobalVar.dt * F(o, 0x350);
    float step;
    Vec4 *pts = PTS(o, 0x70);
    int i;
    int zero = 0;
    int n;
    float d;
    float ang;
    float lim;
    float s;

    if (raw != 0.0f)
        step = raw;
    else
        step = F(o, 0x350) * 0.0333666988f;
    turnBase = 10000.0f;
    minTurn = 0.45f;
    turnCap = 900.0f;
    k = 0.1f;
    speedCap = 1.1f;
    frame = 0.0333666988f;
    for (i = 0; i < count; i++)
        PTS(o, 0x70)[i].q = Q(o, 0x160);
    if (count >= I(o, 0x84))
        return;
    if (count > 0)
        pts[count - 1].q = Q(o, 0x160);
    head.q = Q(o, 0x320);
    vsub4(&vel, &head, &pts[count]);
    vscale4(&vel, &vel, 1.0f / step);
    pts[count].q = head.q;
    n = F(o, 0x344) / F(o, 0x7C) - (float)zero;
    for (i = count + 1; i < I(o, 0x84); i++) {
        if (i >= n) {
            if (n > 0)
                pts[i].q = PTS(o, 0x74)[i - n].q;
        } else if (n > 0) {
            register int k __asm__("$2"); /* i + 1, kept apart from the loop's own i + 1 */
            float t;
            char *a = o + 0x100;
            char *off = o + 0x1B0;
            Vec4 pos;
            Vec4 ofs;
            Vec4 v;

            k = i;
            k++;
            t = step * (float)k / (float)(n + 1);
            memset(&pos, 0, 0x10);
            AI_GetPosition3XYZ(&pos, a, a + 0x10, a + 0x20, a + 0x50, a + 0x30, F(a, 0xA4) - t);
            AI_GetVelocity3XYZ(&v, a, a + 0x10, a + 0x20, a + 0x30, F(a, 0xA4) - t);
            if (F(off, 0xA0) > 0.0f)
                AI_GetPosition3XYZ(&ofs, off, off + 0x10, off + 0x20, off + 0x50, off + 0x30, F(off, 0xA4) - t);
            else
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&ofs) : "memory");
            place(&pts[i], o, &pos, &v, &ofs);
        }
        old.q = pts[i].q;
        vsub4(&move, &pts[i], &pts[i - 1]);
        norm2(&dir, &move);
        vscale4(&move, &dir, F(o, 0x7C));
        vadd4(&pts[i], &pts[i - 1], &move);
        if (i == count + 1) {
            if (I(o, 0x38) >= 8)
                place(&prev, o, &ZeroVector, o + 0x140, o + 0x2F0);
            else
                prev.q = Q(o, 0x330);
            normalize(&prev);
            prev.f[0] = -prev.f[0];
            prev.f[1] = -prev.f[1];
            prev.f[2] = -prev.f[2];
        } else {
            vsub4(&prev, &pts[i - 1], &pts[i - 2]);
            normalize(&prev);
        }
        cur.q = dir.q;
        d = vdot(&prev, &cur);
        ang = iosGetACosfExact(d);
        d = minTurn + (1.0f - minTurn) * d;
        turn = turnBase * (1.0f - (d + 1.0f) * 0.5f);
        s = (I(o, 0x38) >= 5 ? vlen(o + 0x190) * F(o, 0x350) : F(o, 0x358) * F(o, 0x350)) * k;
        if (s < 1.0f)
            s = 1.0f;
        turn *= s > speedCap ? 1.1f : s;
        do {
            capped = 900.0f;
        } while (0);
        if (!(turn > turnCap))
            capped = turn;
        lim = capped * 0.5f * frame * frame;
        if (d != 1.0f) {
            if (d == -1.0f) {
                __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&axis) : "memory");
                lim = 0.0f;
            } else {
                vcross(&axis, &prev, &cur);
                normalize(&axis);
            }
        }
        if (ang < lim)
            lim = ang;
        SetQuaternionByCosineAxisRotateVWithNoRegularize(&rot, &axis, iosGetCosf(lim));
        rotateTo(&turned, &move, &rot);
        vadd4(&pts[i], &pts[i - 1], &turned);
        vsub4(&vel, &pts[i], &old);
        vscale4(&vel, &vel, 1.0f / step);
    }
}
