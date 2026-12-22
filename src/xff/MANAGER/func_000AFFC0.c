/* Clips a segment against the shapes in one leaf of a layout's collision tree
   (func_000B0BC8 with 16-bit leaf counts): transforms the segment
   into the layout's space, rejects shapes outside the cylinder or refused by the two filters, and
   keeps the nearest hit. mode picks which way round the segment is clipped (0 forward, 1 both ways,
   2 backward). The empty asms on n keep the loop's own zero test and its delay slot, as in the
   Original. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { int a; int b; } Key;
typedef struct { unsigned short count; unsigned short start; } Leaf;
typedef struct { unsigned short *idx; Leaf *leaves; } Tree;
typedef struct {
    int id;
    void *layout;
    float height;
    Vec4 *mtx;
    Vec4 *mtx2;
    float scale;
    int mode;
    int (*filter)(Vec4 *, Vec4 *, int);
    int (*filter2)(Key *, int);
    int arg;
} Ctx;
typedef struct { Key key; char pad8[0x38]; Vec4 pos; } Hit;

extern Vec4 *getLayoutClassCollisionIndepSurfBoundary(void *, int, int);
extern int ClipCollisionDB(Hit *, Vec4 *, Vec4 *, Key *);

static inline void xform(Vec4 *out, Vec4 *m, Vec4 *v)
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

static inline void xform2(Vec4 *v, Vec4 *m, Vec4 *out)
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

static inline int inCylinder(Vec4 *v, float r, float h)
{
    int in = 0;
    if (v->f[0] * v->f[0] + v->f[1] * v->f[1] < r * r && -r < v->f[2] && v->f[2] < h + r)
        in = 1;
    return in;
}

static int func_000AFFC0(Hit *hit, Vec4 *p0, Vec4 *p1, Tree *tree, int leafNo, Ctx *c)
{
    Vec4 q0, q1, bnd, loc;
    Key key;
    Key t0, t1, t2;
    Leaf *leaf = &tree->leaves[leafNo];
    unsigned short *ip = &tree->idx[leaf->start];
    int found;
    int i;
    Vec4 *m;
    float h, r;
    int n;

    switch (c->mode) {
    case 0:
    default:
        n = leaf->count;
        found = 0;
        if (n == 0)
            break;
        xform(&q0, c->mtx, p0);
        xform(&q1, c->mtx, p1);
        __asm__("" : "+r"(n));
        if (n != 0) {
            __asm__("");
            i = n;
            do {
                Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(c->layout, 0, *ip);
                bnd.q = b->q;
                bnd.f[3] = 1.0f;
                m = c->mtx2;
                h = c->height;
                r = b->f[3];
                xform2(&bnd, m, &loc);
                if (!inCylinder(&loc, r, h))
                    continue;
                if (c->filter && !c->filter(&bnd, c->mtx2, c->arg))
                    continue;
                {
                    int word = c->id;
                    t0.a = word;
                    word = *ip | 0x80000000;
                    t0.b = word;
                }
                key = t0;
                if (c->filter2 && !c->filter2(&key, c->arg))
                    continue;
                if (ClipCollisionDB(hit, &q0, &q1, &key)) {
                    found = 1;
                    hit->key.a = key.a;
                    hit->key.b = key.b;
                    q1.q = hit->pos.q;
                }
            } while (ip++, --i);
        }
        break;
    case 1:
        n = leaf->count;
        found = 0;
        if (n == 0)
            break;
        xform(&q0, c->mtx, p0);
        xform(&q1, c->mtx, p1);
        __asm__("" : "+r"(n));
        if (n != 0) {
            __asm__("");
            i = n;
            do {
                Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(c->layout, 0, *ip);
                bnd.q = b->q;
                bnd.f[3] = 1.0f;
                m = c->mtx2;
                h = c->height;
                r = b->f[3];
                xform2(&bnd, m, &loc);
                if (!inCylinder(&loc, r, h))
                    continue;
                if (c->filter && !c->filter(&bnd, c->mtx2, c->arg))
                    continue;
                {
                    int word = c->id;
                    t1.a = word;
                    word = *ip | 0x80000000;
                    t1.b = word;
                }
                key = t1;
                if (c->filter2 && !c->filter2(&key, c->arg))
                    continue;
                if (ClipCollisionDB(hit, &q0, &q1, &key) || ClipCollisionDB(hit, &q1, &q0, &key)) {
                    found = 1;
                    hit->key.a = key.a;
                    hit->key.b = key.b;
                    q1.q = hit->pos.q;
                }
            } while (ip++, --i);
        }
        break;
    case 2:
        n = leaf->count;
        found = 0;
        if (n == 0)
            break;
        xform(&q0, c->mtx, p0);
        xform(&q1, c->mtx, p1);
        __asm__("" : "+r"(n));
        if (n != 0) {
            __asm__("");
            i = n;
            do {
                Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(c->layout, 0, *ip);
                bnd.q = b->q;
                bnd.f[3] = 1.0f;
                m = c->mtx2;
                h = c->height;
                r = b->f[3];
                xform2(&bnd, m, &loc);
                if (!inCylinder(&loc, r, h))
                    continue;
                if (c->filter && !c->filter(&bnd, c->mtx2, c->arg))
                    continue;
                {
                    int word = c->id;
                    t2.a = word;
                    word = *ip | 0x80000000;
                    t2.b = word;
                }
                key = t2;
                if (c->filter2 && !c->filter2(&key, c->arg))
                    continue;
                if (ClipCollisionDB(hit, &q1, &q0, &key)) {
                    found = 1;
                    hit->key.a = key.a;
                    hit->key.b = key.b;
                    q1.q = hit->pos.q;
                }
            } while (ip++, --i);
        }
        break;
    }
    return found;
}
