/* Walks the 8-byte-node collision tree with a segment, like func_000AFA40
   does for the 16-byte-node tree. A node is a split plane and one packed
   word: axis in bits 0-1, low child in bits 2-15, low-child-is-leaf in bit
   16, high child in bits 17-30, high-child-is-leaf in bit 31. Leaves go to
   func_000AFFC0. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float split; unsigned int w; } Node;
typedef struct { char pad0[8]; Node *nodes; } Tree;
typedef struct { char pad0[0x14]; float scale; } Ctx;

extern int func_000AFFC0(void *, Vec4 *, Vec4 *, Tree *, int, Ctx *);

static inline void lerp3(Vec4 *out, Vec4 *a, Vec4 *b, float t)
{
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
}

static int func_000B0600(void *obj, Vec4 *p0, Vec4 *p1, Tree *tree, Node *n, Ctx *c);

static inline int visitHi(void *obj, Vec4 *p0, Vec4 *p1, Tree *tree, Node *n, Ctx *c)
{
    int r = 0;
    float s = n->split * c->scale;
    unsigned int w = n->w;
    float a = (&p0->f[0])[w & 3];
    float b = (&p1->f[0])[w & 3];
    int ia = s <= a;
    int ib = s <= b;
    if (ia || ib) {
        if ((int)w < 0) {
            r = func_000AFFC0(obj, p0, p1, tree, (w >> 17) & 0x3FFF, c);
        } else if (ia && ib) {
            r = func_000B0600(obj, p0, p1, tree, &tree->nodes[(w >> 17) & 0x3FFF], c);
        } else if (ia) {
            Vec4 q;
            lerp3(&q, p0, p1, (s - b) / (a - b) - 0.0f);
            r = func_000B0600(obj, p0, &q, tree, &tree->nodes[(w >> 17) & 0x3FFF], c);
        } else {
            Vec4 q;
            lerp3(&q, p1, p0, (s - a) / (b - a) - 0.0f);
            r = func_000B0600(obj, &q, p1, tree, &tree->nodes[(w >> 17) & 0x3FFF], c);
        }
    }
    return r;
}

static inline int visitLo(void *obj, Vec4 *p0, Vec4 *p1, Tree *tree, Node *n, Ctx *c)
{
    int r = 0;
    float s = n->split * c->scale;
    unsigned int w = n->w;
    float a = (&p0->f[0])[w & 3];
    float b = (&p1->f[0])[w & 3];
    int ia = a <= s;
    int ib = b <= s;
    if (ia || ib) {
        if ((w >> 16) & 1) {
            r = func_000AFFC0(obj, p0, p1, tree, (w >> 2) & 0x3FFF, c);
        } else if (ia && ib) {
            r = func_000B0600(obj, p0, p1, tree, &tree->nodes[(w >> 2) & 0x3FFF], c);
        } else if (ia) {
            Vec4 q;
            lerp3(&q, p1, p0, (s - a) / (b - a) + 0.0f);
            r = func_000B0600(obj, p0, &q, tree, &tree->nodes[(w >> 2) & 0x3FFF], c);
        } else {
            Vec4 q;
            lerp3(&q, p0, p1, (s - b) / (a - b) + 0.0f);
            r = func_000B0600(obj, &q, p1, tree, &tree->nodes[(w >> 2) & 0x3FFF], c);
        }
    }
    return r;
}

static int func_000B0600(void *obj, Vec4 *p0, Vec4 *p1, Tree *tree, Node *n, Ctx *c)
{
    int hit;
    if ((&p0->f[0])[n->w & 3] >= (&p1->f[0])[n->w & 3]) {
        hit = 0;
        if (visitHi(obj, p0, p1, tree, n, c) || visitLo(obj, p0, p1, tree, n, c))
            hit = 1;
    } else {
        hit = 0;
        if (visitLo(obj, p0, p1, tree, n, c) || visitHi(obj, p0, p1, tree, n, c))
            hit = 1;
    }
    return hit;
}
