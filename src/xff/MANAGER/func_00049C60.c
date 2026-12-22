#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct {
    Vec4 unk0;
    Vec4 offset;
    Vec4 unk20;
    int child;
    int sibling;
    int parent;
    int unk3C;
} Node;

typedef struct {
    int unk0;
    int count;
    Node *nodes;
} Skeleton;

extern Vec4 YUnitVector;
extern Vec4 ZUnitVectorInv;

extern float iosGetACosfExact(float);
extern void iosCopyMatrix(void *, void *);
extern void GetDifferencialQuaternionWithNoRegularize(void *, void *, void *, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern int func_0004B668(Matrix *mats, char *dirty, Skeleton *tree, int i, Matrix *from,
                         Matrix *to);

#define VU_INVERSE_MATRIX(dst, src)                        \
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"           \
                         "vsubw.x vf25, vf0, vf0w\n"       \
                         "vmulx.xyz vf28, vf24, vf25x\n"   \
                         "vsub.w vf28, vf28, vf28\n"       \
                         "lq $8, 0x0(%1)\n"                \
                         "lq $9, 0x10(%1)\n"               \
                         "lq $10, 0x20(%1)\n"              \
                         "qmfc2 $11, vf0\n"                \
                         "pextlw $12, $9, $8\n"            \
                         "pextuw $13, $9, $8\n"            \
                         "pextlw $14, $11, $10\n"          \
                         "pextuw $15, $11, $10\n"          \
                         "pcpyld $8, $14, $12\n"           \
                         "pcpyud $9, $12, $14\n"           \
                         "pcpyld $10, $15, $13\n"          \
                         "pcpyud $11, $13, $15\n"          \
                         "qmtc2 $8, vf24\n"                \
                         "qmtc2 $9, vf25\n"                \
                         "qmtc2 $10, vf26\n"               \
                         "vmulax.xyzw ACC, vf24, vf28x\n"  \
                         "vmadday.xyzw ACC, vf25, vf28y\n" \
                         "vmaddaz.xyzw ACC, vf26, vf28z\n" \
                         "vmaddw.xyzw vf29, vf0, vf28w\n"  \
                         "vsub.w vf29, vf29, vf29\n"       \
                         "vadd.w vf29, vf29, vf0\n"        \
                         "sqc2 vf24, 0x0(%0)\n"            \
                         "sqc2 vf25, 0x10(%0)\n"           \
                         "sqc2 vf26, 0x20(%0)\n"           \
                         "sqc2 vf29, 0x30(%0)\n"           \
                         :                                 \
                         : "r"(dst), "r"(src)              \
                         : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory")

#define MUL4(m, a, d)                                      \
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"            \
                         "lqc2 vf15, 0x10(%1)\n"           \
                         "lqc2 vf16, 0x20(%1)\n"           \
                         "lqc2 vf17, 0x30(%1)\n"           \
                         "lqc2 vf24, 0x0(%0)\n"            \
                         "lqc2 vf25, 0x10(%0)\n"           \
                         "lqc2 vf26, 0x20(%0)\n"           \
                         "lqc2 vf27, 0x30(%0)\n"           \
                         "vmulax.xyzw ACC, vf14, vf24x\n"  \
                         "vmadday.xyzw ACC, vf15, vf24y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf24z\n" \
                         "vmaddw.xyzw vf24, vf17, vf24w\n" \
                         "vmulax.xyzw ACC, vf14, vf25x\n"  \
                         "vmadday.xyzw ACC, vf15, vf25y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf25z\n" \
                         "vmaddw.xyzw vf25, vf17, vf25w\n" \
                         "vmulax.xyzw ACC, vf14, vf26x\n"  \
                         "vmadday.xyzw ACC, vf15, vf26y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf26z\n" \
                         "vmaddw.xyzw vf26, vf17, vf26w\n" \
                         "vmulax.xyzw ACC, vf14, vf27x\n"  \
                         "vmadday.xyzw ACC, vf15, vf27y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf27z\n" \
                         "vmaddw.xyzw vf27, vf17, vf27w\n" \
                         "sqc2 vf24, 0x0(%2)\n"            \
                         "sqc2 vf25, 0x10(%2)\n"           \
                         "sqc2 vf26, 0x20(%2)\n"           \
                         "sqc2 vf27, 0x30(%2)\n"           \
                         :                                 \
                         : "r"(m), "r"(a), "r"(d)          \
                         : "memory")

static inline void quatToMatrix(void *m, void *q)
{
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
                         :
                         : "r"(q), "r"(m));
}

static inline void placementMatrix(void *m, void *q, void *position)
{
    quatToMatrix(m, q);
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         :
                         : "r"(m), "r"(position)
                         : "memory");
}

static inline void transform(void *out, void *m, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0(%2)\n"
                         "lqc2 vf14, 0(%1)\n"
                         "lqc2 vf15, 16(%1)\n"
                         "lqc2 vf16, 32(%1)\n"
                         "lqc2 vf17, 48(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0(%0)\n"
                         :
                         : "r"(out), "r"(m), "r"(v)
                         : "memory");
}

static inline void conjugate(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "vsubw.x vf5, vf0, vf0w\n"
                         "vmulx.xyz vf11, vf11, vf5x\n"
                         "sqc2 vf11, 0x0(%0)\n"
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

static inline void normalize3(void *output, void *input)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         ".set reorder\n"
                         :
                         : "r"(output), "r"(input)
                         : "memory");
}

static inline float dot3(void *a, void *b)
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
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void localDirZ(void *out, void *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vmr32.xyzw vf6, vf6\n"
                         "vmul.xyzw vf8, vf6, vf4\n"
                         "vsubx.z vf6, vf0, vf5x\n"
                         "vsuby.z vf6, vf6, vf5y\n"
                         "vaddw.y vf6, vf7, vf7w\n"
                         "vsuby.x vf6, vf8, vf8y\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.z vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
}

static inline void copyMatrix(Matrix *out, Matrix *in) { iosCopyMatrix(out, in); }

static inline void turnBetween(Vec4 *out, Vec4 *to, Vec4 *from)
{
    GetDifferencialQuaternionWithNoRegularize(out, to, from, &YUnitVector);
}

/* Moves a node and everything below it from one parent matrix to another. */
static inline void moveBranch(Matrix *mats, char *dirty, Skeleton *skeleton, int index,
                              Matrix *from, Matrix *to)
{
    int offset = index * sizeof(Matrix);
    Node *node = (Node *)(offset + (int)skeleton->nodes);
    Matrix *m = (Matrix *)(offset + (int)mats);
    int sibling = node->sibling;
    int child = node->child;
    Matrix local;

    MUL4(m, from, &local);
    MUL4(&local, to, m);
    dirty[index] = 0;
    if (sibling >= 0)
        func_0004B668(mats, dirty, skeleton, sibling, from, to);
    if (child >= 0)
        func_0004B668(mats, dirty, skeleton, child, from, to);
}

/* Turns each node that has to follow toward its main child or, at a branch's end, toward its
 * target, and rebuilds its matrix. */
static void func_00049C60(Skeleton *skeleton, int index, Matrix *mats, char *dirty, Vec4 *quats,
                          Vec4 *positions, Vec4 *fronts, Vec4 *bases, Vec4 *targets, Vec4 *rests,
                          int moveOthers)
{
    Vec4 to;
    Vec4 from;
    Vec4 turn;
    Matrix now;
    Matrix before;
    int best = -1;
    int child = skeleton->nodes[index].child;

    /* The main child is the one whose bone points most nearly along -Z. */
    if (child >= 0) {
        float least = 3.14159265f;
        int nearest = child;

        do {
            float angle;

            normalize3(&turn, &skeleton->nodes[child].offset);
            angle = iosGetACosfExact(dot3(&ZUnitVectorInv, &turn));
            if (angle < least) {
                least = angle;
                nearest = child;
            }
            child = skeleton->nodes[child].sibling;
        } while (child >= 0);
        best = nearest;
    }

    {
        Matrix *m = mats; /* two steps, for the Original's operand order */

        m += index;
        copyMatrix(&before, m);
        copyMatrix(&now, m);
    }
    if (dirty[index] != 0)
        transform(&now.row[3], &now, &positions[index]);
    if (best >= 0) {
        if (dirty[index] != 0) {
            Matrix inverse;
            Vec4 front;
            Matrix *toNode = &inverse;

            VU_INVERSE_MATRIX(toNode, &now);
            transform(&to, &mats[best], &positions[best]);
            transform(&to, toNode, &to);
            normalize3(&to, &to);
            normalize3(&from, &skeleton->nodes[best].offset);
            turnBetween(&turn, &to, &from);
            localDirZ(&front, &turn);
            GetQuaternionByAxisDirZY(&turn, &front, &fronts[index]);
            normalize4(&turn, &turn);
            quatMul(&quats[index], &quats[index], &turn);
            placementMatrix(&mats[index], &quats[index], &now.row[3]);
            if (moveOthers) {
                int child = skeleton->nodes[index].child;

                VU_INVERSE_MATRIX(toNode, &before);
                for (; child >= 0; child = skeleton->nodes[child].sibling) {
                    if (child != best) {
                        Matrix *to = (Matrix *)(index * sizeof(Matrix) + (int)mats);
                        int offset = child * sizeof(Matrix);
                        Matrix *m = (Matrix *)(offset + (int)mats);
                        int grandchild = ((Node *)(offset + (int)skeleton->nodes))->child;
                        Matrix local;

                        MUL4(m, toNode, &local);
                        MUL4(&local, to, m);
                        dirty[child] = 0;
                        if (grandchild >= 0)
                            moveBranch(mats, dirty, skeleton, grandchild, toNode, &mats[index]);
                    }
                }
            }
        }
    } else {
        if (dirty[index] != 0) {
            conjugate(&turn, &bases[index]);
            quatMul(&turn, &turn, &targets[index]);
            normalize4(&turn, &turn);
            quatMul(&turn, &rests[index], &turn);
            quatMul(&quats[index], &quats[skeleton->nodes[index].parent], &turn);
            placementMatrix(&mats[index], &quats[index], &now.row[3]);
        }
    }
    if (skeleton->nodes[index].child >= 0)
        func_00049C60(skeleton, skeleton->nodes[index].child, mats, dirty, quats, positions, fronts,
                      bases, targets, rests, moveOthers);
    if (skeleton->nodes[index].sibling >= 0)
        func_00049C60(skeleton, skeleton->nodes[index].sibling, mats, dirty, quats, positions,
                      fronts, bases, targets, rests, moveOthers);
}
