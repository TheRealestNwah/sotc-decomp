#ifdef NONMATCHING /* 0 diffs (func_0003D828: 11, which blocks the splice since this file emits it): GetInitialInverseMatrix is func_0003D828 inlined with idx 0 (Original source keeps both in one file; the out-of-line copy is emitted later). Clobber-free asm flushes CSE so idx*64 is recomputed. Listing q twice in an asm fixes node/q (s1/s0) and listing &tmp.r[3] twice fixes &tmp/&tmp.r[3] (v1/v0). Remaining, in func_0003D828 only: idx/All1Vector (s3/s2) swap registers. */
static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2 $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2 $8, vf24\n"
                         "qmtc2 $9, vf25\n"
                         "qmtc2 $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { Vec4 r[4]; } Matrix;

typedef struct {
    char pad0[0x10];
    Vec4 pos;
    Vec4 q;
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
extern float All1Vector[];
extern void MultiCurrentQuaternion(float *);
extern float IdentityQuaternion[4];
extern void SetCurrentQuaternion(float *);
extern void iosUnitCurrentMatrix(void);
static void func_0003D828(int idx, Matrix *out, Tree *tree);
static inline void func_0003D828(int idx, Matrix *out, Tree *tree)
{
    Matrix cur;
    Matrix tmp;
    Vec4 trans;
    TreeNode *node = &tree->nodes[idx];
    float *q = node->q.f;
    float *p = node->pos.f;
    int child;
    int sibling;
    float *ones = All1Vector;

    sibling = node->sibling;
    iosPushCurrentMatrix();
    child = node->child;
    MultiCurrentQuaternion(q);
    __asm__ __volatile__("lqc2 vf14, 0x0(%0)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(q), "r"(q));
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(q), "r"(&tmp));
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(&tmp.r[3]), "r"(&tmp.r[3]));
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%2)\n"
                         : : "r"(p), "r"(ones), "r"(&trans) : "memory");
    trans.f[3] = 1.0f;
    iosTransCurrentMatrix(trans.f);
    iosMulCurrentMatrixR(tmp.r[0].f);
    iosGetCurrentMatrix(cur.r[0].f);
    matInverse(out[idx].r[0].f, cur.r[0].f);
    if (child != -1)
        func_0003D828(child, out, tree);
    iosPopCurrentMatrix();
    if (sibling != -1)
        func_0003D828(sibling, out, tree);
}

void GetInitialInverseMatrix(Matrix *out, Tree *tree)
{
    SetCurrentQuaternion(IdentityQuaternion);
    iosUnitCurrentMatrix();
    func_0003D828(0, out, tree);
}
#endif
