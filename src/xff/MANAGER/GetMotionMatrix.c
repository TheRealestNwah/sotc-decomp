#ifdef NONMATCHING /* Parked: GetMotionMatrix and the standalone func_0003D508 both match; the standalone func_0003D300 is 8 diffs off (the out and qout saved registers are swapped), and the splice would refuse it. GetMotionMatrix is the recursive static inline helpers func_0003D300 (qout != 0) and func_0003D508 inlined with index 0, and gcc emits their standalone copies, as in DebugDispMotion. Forms that match: no register pins, sibling and quats spill on their own; p = node->pos read after child; the quaternion math and the matrix stores are separate asm statements; and the first asm of each helper has no "memory" clobber, so CSE is flushed and idx<<4 and idx<<6 are recomputed late as in the Original. Once func_0003D300 matches, this file replaces func_0003D300.c and func_0003D508.c. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct {
    char pad0[0x10];
    float pos[4];
    char pad20[0x30 - 0x20];
    int child;
    int sibling;
    char pad38[0x40 - 0x38];
} TreeNode;

typedef struct {
    char pad0[8];
    TreeNode *nodes;
} Tree;

extern void iosPushCurrentMatrix(void);
extern void iosPopCurrentMatrix(void);
extern void iosTransCurrentMatrix(float *);
extern void iosMulCurrentMatrixR(float *);
extern void iosGetCurrentMatrix(float *);
extern void MultiCurrentQuaternion(float *);

static inline void func_0003D508(int idx, Vec4 *out, Tree *tree, Vec4 *quats, Vec4 *scale)
{
    Vec4 matrix[5];
    TreeNode *node = (TreeNode *)((char *)tree->nodes + idx * 64);
    int sibling = node->sibling;
    int child;
    float *q = (float *)((idx << 4) + (int)quats);
    float *p;
    float *m;

    iosPushCurrentMatrix();
    child = node->child;
    p = node->pos;
    MultiCurrentQuaternion(q);
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)\n"
        "vmul.xyzw vf15, vf14, vf14\n"
        "vaddy.x vf15, vf15, vf15y\n"
        "vaddz.x vf15, vf15, vf15z\n"
        "vaddw.x vf15, vf15, vf15w\n"
        "vrsqrt Q, vf0w, vf15x\n"
        "vwaitq\n"
        "vmulq.xyzw vf15, vf14, Q\n"
        "sqc2 vf15, 0x0(%0)\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
    __asm__ __volatile__(
        "sqc2 vf14, 0x0(%0)\n"
        "sqc2 vf15, 0x10(%0)\n"
        "sqc2 vf16, 0x20(%0)\n"
        : : "r"(matrix) : "memory");
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(matrix[3].f) : "memory");
    m = matrix[4].f;
    __asm__ __volatile__(
        "lqc2 vf5, 0x0(%0)\n"
        "lqc2 vf6, 0x0(%1)\n"
        "vmul.xyz vf5, vf5, vf6\n"
        "sqc2 vf5, 0x0(%2)\n"
        : : "r"(p), "r"(scale), "r"(m) : "memory");
    m[3] = 1.0f;
    iosTransCurrentMatrix(m);
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix((float *)((char *)out + idx * 64));
    if (child != -1)
        func_0003D508(child, out, tree, quats, scale);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003D508(sibling, out, tree, quats, scale);
}

extern void PushQuaternion(void);
extern void PopQuaternion(void);
extern float *GetCurrentQuaternion(void);
extern void SetCurrentQuaternion(float *);
extern void iosUnitCurrentMatrix(void);
extern float IdentityQuaternion[4];

static inline void func_0003D300(int idx, Vec4 *out, Vec4 *qout, Tree *tree, Vec4 *quats, Vec4 *scale)
{
    Vec4 matrix[5];
    TreeNode *node = (TreeNode *)((char *)tree->nodes + idx * 64);
    int sibling = node->sibling;
    int child;
    float *q = (float *)((idx << 4) + (int)quats);
    float *p;
    float *cq;
    float *oq;
    float *m;

    PushQuaternion();
    iosPushCurrentMatrix();
    child = node->child;
    p = node->pos;
    /* Give the standalone helper the Original child-load schedule. */
    if (!__builtin_constant_p(idx))
        __asm__ __volatile__("" : "+r"(q) : "r"(child), "r"(p));
    MultiCurrentQuaternion(q);
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)\n"
        "vmul.xyzw vf15, vf14, vf14\n"
        "vaddy.x vf15, vf15, vf15y\n"
        "vaddz.x vf15, vf15, vf15z\n"
        "vaddw.x vf15, vf15, vf15w\n"
        "vrsqrt Q, vf0w, vf15x\n"
        "vwaitq\n"
        "vmulq.xyzw vf15, vf14, Q\n"
        "sqc2 vf15, 0x0(%0)\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
    __asm__ __volatile__(
        "sqc2 vf14, 0x0(%0)\n"
        "sqc2 vf15, 0x10(%0)\n"
        "sqc2 vf16, 0x20(%0)\n"
        : : "r"(matrix));
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)\n" : : "r"(matrix[3].f) : "memory");
    m = matrix[4].f;
    __asm__ __volatile__(
        "lqc2 vf5, 0x0(%0)\n"
        "lqc2 vf6, 0x0(%1)\n"
        "vmul.xyz vf5, vf5, vf6\n"
        "sqc2 vf5, 0x0(%2)\n"
        : : "r"(p), "r"(scale), "r"(m) : "memory");
    m[3] = 1.0f;
    iosTransCurrentMatrix(m);
    iosMulCurrentMatrixR(matrix[0].f);
    iosGetCurrentMatrix(out[idx * 4].f);
    cq = GetCurrentQuaternion();
    oq = (float *)((idx << 4) + (int)qout);
    __asm__ __volatile__(
        "lqc2 vf14, 0x0(%0)
"
        "vmul.xyzw vf15, vf14, vf14
"
        "vaddy.x vf15, vf15, vf15y
"
        "vaddz.x vf15, vf15, vf15z
"
        "vaddw.x vf15, vf15, vf15w
"
        "vrsqrt Q, vf0w, vf15x
"
        "vwaitq
"
        "vmulq.xyzw vf15, vf14, Q
"
        "sqc2 vf15, 0x0(%1)
"
        : : "r"(cq), "r"(oq) : "memory");
    if (child != -1)
        func_0003D300(child, out, qout, tree, quats, scale);
    iosPopCurrentMatrix();
    PopQuaternion();
    if (sibling != -1)
        func_0003D300(sibling, out, qout, tree, quats, scale);
}

void GetMotionMatrix(Vec4 *out, Vec4 *qout, Tree *tree, Vec4 *quats, float *trans, Vec4 *scale)
{
    SetCurrentQuaternion(IdentityQuaternion);
    iosUnitCurrentMatrix();
    iosTransCurrentMatrix(trans);
    if (qout != 0)
        func_0003D300(0, out, qout, tree, quats, scale);
    else
        func_0003D508(0, out, tree, quats, scale);
}
#endif
