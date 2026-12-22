typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    char pad0[0x30];
    s128 pos;
} NodeMatrix;
typedef struct {
    char pad0[0x30];
    int child;
    char pad34[4];
    int parent;
    char pad3C[4];
} NodeInfo;
typedef struct {
    char pad0[8];
    NodeInfo *nodes;
} NodeTree;
typedef struct {
    int object;
    Vec4 *local;
    NodeMatrix *matrices;
    Vec4 *global;
    NodeTree *tree;
    int node;
} LegCtrl;
typedef struct {
    int parent;
    int child;
    int contact;
    int padC;
    Vec4 root;
    Vec4 joint;
    Vec4 foot;
    Vec4 side;
    Vec4 up;
    Vec4 dir;
    Vec4 inverse;
    Vec4 quat;
} LegWork;

extern char *GetLayoutClass(int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void AI_GetNegaVector(void *, void *);
extern Vec4 XUnitVector;
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularizeRadian(void *, void *, float);
extern void AI_GetYRotQuaternion(void *, void *);
extern float AI_GetInterRatioOutCut(float, float, float, float, float);
extern float iosGetACosfExact(float);
extern float iosGetATan2fExact(float, float);
extern int func_000B2FC0(LegCtrl *, Vec4 *, Vec4 *, LegWork *);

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

static inline void vsub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatConj(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%0)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%1)\n"
                         : : "r"(q), "r"(out) : "memory");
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
                         : : "r"(v), "r"(v) : "memory");
}

static inline void vscale4(void *out, void *v, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(v), "r"(s) : "memory");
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
                         "vsqrt Q, vf7w\n"
                         "vwaitq\n"
                         "cfc2 $2, $vi22\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(a), "r"(b) : "$2");
    return d;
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

/* Solves a * x * x + b * x + c = 0; returns the discriminant. */
static inline float solveQuadratic(float a, float b, float c, float *x1, float *x2)
{
    float det = b * b - 4.0f * a * c;

    if (!(det < 0.0f)) {
        float root;

        __asm__ __volatile__("sqrt.s %0, %1" : "=f"(root) : "f"(det));
        *x1 = (root - b) / (2.0f * a);
        *x2 = (-b - root) / (2.0f * a);
    }
    return det;
}

/* Distance along a ray at which a point is `reach` away, or -1 when it never is. */
static inline float solveReach(float cs, float reach, float dist)
{
    float x1;
    float x2;
    float reach2 = reach * reach;
    float det = solveQuadratic(1.0f, dist * -2.0f * cs, dist * dist - reach2, &x1, &x2);
    float far;

    if (det < 0.001f)
        return -1.0f;
    far = x2 < x1 ? x1 : x2;
    if (far <= 0.0f)
        return -1.0f;
    return far;
}

/* 1 when the leg points along the slope or well away from it, `ratio` when it is level with it. */
static inline float reachRatio(float cs, float ratio)
{
    float lo = -0.7071067f;
    float hi = 0.0f;
    float from = 1.0f;
    register float r __asm__("$f21") = from;
    float to;

    if (!(cs < lo)) {
        to = ratio;
        if (!(cs < hi)) {
            if (!(cs < 0.7071067f))
                return r;
            lo = hi;
            hi = 0.7071067f;
            to = from;
            from = ratio;
        }
        r = AI_GetInterRatioOutCut(cs, lo, hi, from, to);
    }
    return r;
}

/* Angles of the two bones that bring the end of the leg to `goal`. */
static inline void solveLeg(Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *root, Vec4 *kneePos, Vec4 *foot, Vec4 *goal, Vec4 *inverse)
{
    Vec4 reach;
    Vec4 local;
    float upper;
    float lower;
    float len;
    float upper2;
    float lower2;
    float len2;
    float bend;
    float knee;
    float angle;

    vsub3(&reach, goal, root);
    normalize(&reach);
    rotateTo(&local, &reach, inverse);
    upper = vdist(root, kneePos);
    lower = vdist(foot, kneePos);
    len = vdist(root, goal);
    len2 = len * len;
    upper2 = upper * upper;
    lower2 = lower * lower;
    bend = iosGetACosfExact((len2 + upper2 - lower2) / (len * 2.0f * upper));
    if (local.f[1] < 0.0f)
        bend = -bend;
    knee = iosGetACosfExact((upper2 + lower2 - len2) / (upper * 2.0f * lower)) + -3.1415927f;
    if (local.f[1] < 0.0f)
        knee = -knee;
    angle = iosGetATan2fExact(-local.f[1], -local.f[2]) + bend;
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(upperQuat, &XUnitVector, angle);
    __asm__("" : "+r"(lowerQuat));
    SetQuaternionByAxisRotateVWithNoRegularizeRadian(lowerQuat, &XUnitVector, angle + knee);
}

/* Adds the bones' own twist, seen from the leg's frame. */
static inline void addTwist(Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *inverse, Vec4 *upperGlobal, Vec4 *lowerGlobal)
{
    Vec4 upperTwist;
    Vec4 lowerTwist;

    quatMul(&upperTwist, inverse, upperGlobal);
    quatMul(&lowerTwist, inverse, lowerGlobal);
    AI_GetYRotQuaternion(&upperTwist, &upperTwist);
    AI_GetYRotQuaternion(&lowerTwist, &lowerTwist);
    quatMul(upperQuat, upperQuat, &upperTwist);
    quatMul(lowerQuat, lowerQuat, &lowerTwist);
}

static inline void writeLeg(Vec4 *upperLocal, Vec4 *lowerLocal, Vec4 *upperQuat, Vec4 *lowerQuat, Vec4 *frame)
{
    Vec4 lowerGlobal;
    Vec4 upperInverse;

    quatMul(upperLocal, frame, upperQuat);
    quatConj(&upperInverse, upperLocal);
    quatMul(&lowerGlobal, frame, lowerQuat);
    quatMul(lowerLocal, &upperInverse, &lowerGlobal);
}

static inline void rotateBy(Vec4 *out, Vec4 *q, Vec4 *v)
{
    rotateTo(out, v, q);
}

/* Places a lizard's leg on the ground or wall it touches: finds where the foot goes, then turns both leg bones to reach it.
 * `ratio` is how far the foot may be pulled in. Returns 1 when the leg was moved. */
static int func_000B3698(LegCtrl *c, float ratio)
{
    LegWork w;
    Vec4 pos;
    Vec4 off;
    Vec4 normal;
    Vec4 slide;
    Vec4 goal;
    Vec4 inverse;
    Vec4 frame;
    Vec4 axis;
    Vec4 up;
    Vec4 dir;
    Vec4 root;
    Vec4 joint;
    Vec4 foot;
    Vec4 nega;
    Vec4 step;
    Vec4 turn;
    Vec4 lean;
    Vec4 upperQuat;
    Vec4 lowerQuat;
    int parent;
    int child;
    NodeInfo *node;
    char *layout = GetLayoutClass(c->object);
    float t;

    {
        NodeInfo *nodes = c->tree->nodes;

        node = (NodeInfo *)(c->node * 0x40 + (int)nodes);
    }
    parent = node->parent;
    child = node->child;
    root.q = c->matrices[parent].pos;
    joint.q = c->matrices[c->node].pos;
    foot.q = c->matrices[child].pos;
    if (!func_000B2FC0(c, &pos, &normal, &w))
        return 0;
    vcross(&slide, &normal, &w.side);
    normalize(&slide);
    if (w.contact == 2) {
        AI_GetNegaVector(&nega, &slide);
        vsub3(&off, &pos, &root);
        rotateTo(&off, &off, &w.inverse);
        rotateBy(&step, &w.inverse, &nega);
        if (!(step.f[1] > 0.1736481f))
            return 0;
        t = off.f[1] / step.f[1];
        if (t < 0.0f)
            t = -t;
        vscale4(&step, &step, t);
        vadd3(&off, &off, &step);
        rotateTo(&pos, &off, &w.quat);
        vadd3(&pos, &root, &pos);
    }
    GetDifferencialQuaternionWithNoRegularize(&turn, &normal, &w.up, &w.side);
    rotateTo(&slide, &w.dir, &turn);
    AI_GetNegaVector(&slide, &slide);
    dir.q = w.dir.q;
    if (w.contact == 1)
        vcross(&axis, &slide, &w.dir);
    else
        vcross(&axis, &w.dir, &slide);
    normalize(&axis);
    vcross(&up, &dir, &axis);
    GetQuaternionByAxisDirZY(&frame, &dir, &up);
    quatConj(&inverse, &frame);
    if (w.contact == 1) {
        float cs = vdot(&slide, &dir);
        float len0 = vdist(&root, &foot);
        float d = vdist(&root, &pos);
        float s = solveReach(cs, len0, d);
        float r;

        if (s < 0.0f)
            return 0;
        r = reachRatio(cs, ratio);
        {
            /* Pinned: the Original keeps the scale and its product with the distance in two registers. */
            register float scale __asm__("$f15");
            float pull;
            register float length __asm__("$f0");

            pull = (1.0f - r) * AI_GetInterRatioOutCut(d, 0.0f, len0, 1.0f, ratio);
            scale = r + pull;
            length = s * scale;
            __asm__("" : "+f"(length));
            vscale4(&goal, &slide, length);
        }
        vadd3(&goal, &pos, &goal);
    } else if (w.contact == 2) {
        float cs = vdot(&slide, &dir);
        float len0;
        float d;
        float s;
        float r;

        if (off.f[2] > 0.0f)
            cs = -cs;
        len0 = vdist(&root, &foot);
        d = vdist(&root, &pos);
        s = solveReach(cs, len0, d);
        if (s < 0.0f)
            return 0;
        vscale4(&goal, &slide, s);
        vadd3(&goal, &pos, &goal);
        r = 1.0f;
        vsub3(&upperQuat, &goal, &root);
        norm2(&lowerQuat, &upperQuat);
        if (len0 * 0.7f < d)
            r = AI_GetInterRatioOutCut(d, len0 * 0.7f, len0, 0.9f, r);
        else
            r = AI_GetInterRatioOutCut(d, 0.0f, len0 * 0.7f, r, 0.9f);
        if (off.f[2] > 0.0f)
            r = 1.0f;
        t = iosGetACosfExact(-vdot(&lowerQuat, &dir));
        SetQuaternionByAxisRotateVWithNoRegularizeRadian(&lean, &axis, -AI_GetInterRatioOutCut(t, 0.0f, 1.5707963f, 0.0f, 0.78539813f));
        rotateTo(&upperQuat, &upperQuat, &lean);
        vscale4(&upperQuat, &upperQuat, r);
        vadd3(&goal, &root, &upperQuat);
    }
    vsub3(&lean, &joint, &root);
    rotateTo(&lean, &lean, &inverse);
    lean.f[0] = 0.0f;
    rotateTo(&lean, &lean, &frame);
    vadd3(&lean, &root, &lean);
    solveLeg(&upperQuat, &lowerQuat, &root, &lean, &foot, &goal, &inverse);
    addTwist(&upperQuat, &lowerQuat, &inverse, &c->global[parent], &c->global[c->node]);
    writeLeg(&c->local[parent], &c->local[c->node], &upperQuat, &lowerQuat, &frame);
    return 1;
}
