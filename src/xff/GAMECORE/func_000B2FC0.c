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
typedef struct {
    char pad0[0x40];
    s128 hit;
} Geometry;

extern char gcGlobalVar[];
extern Vec4 YUnitVector;
extern char *GetLayoutClass(int);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void AI_GetNegaVector(void *, void *);
extern void *GetGeometryPointerCollisionDB(void *);
extern Vec4 *GetCollisionDBPlane(void *);
extern int AI_JudgeNotCharaObjFunc();
extern int AI_JudgeColAttrFunc();
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, int, int, void *, int);

#define P(p, o) (*(void **)((char *)(p) + (o)))
#define CLIP(geo, from, to) ClipCollisionDirectCallBack(geo, from, to, gcGlobalVar + 0x230, AI_JudgeNotCharaObjFunc, 0, 0, AI_JudgeColAttrFunc, 0)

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

/* The pointer is passed twice: its use count decides which register the caller keeps it in. */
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

static inline float heightOn(void *v, void *q)
{
    Vec4 conj;
    Vec4 local;

    quatConj(&conj, q);
    rotateTo(&local, v, &conj);
    return local.f[1];
}

/* Builds the leg's axes from its three joints. */
static inline void legFrame(Vec4 *side, Vec4 *up, Vec4 *dir, Vec4 *root, Vec4 *joint, Vec4 *foot, void *q)
{
    Vec4 lower;
    Vec4 upper;
    Vec4 v;
    Vec4 conj;

    vsub3(&lower, joint, foot);
    vsub3(&upper, root, joint);
    normalize(&lower);
    normalize(&upper);
    vsub3(dir, root, foot);
    normalize(dir);
    quatConj(&conj, q);
    rotateTo(&v, dir, &conj);
    vcross(side, &YUnitVector, &v);
    normalize(side);
    rotateTo(side, side, q);
    vcross(up, dir, side);
}

/* Reads the three joints of a lizard's leg and looks for the ground or wall under its foot. Returns 0 for none, 1 when the
 * leg itself hits, 2 when a ray past the foot does. */
static int func_000B2FC0(LegCtrl *c, Vec4 *pos, Vec4 *normal, LegWork *w)
{
    Geometry geo;
    char *layout = GetLayoutClass(c->object);

    w->parent = c->tree->nodes[c->node].parent;
    w->child = c->tree->nodes[c->node].child;
    w->root.q = c->matrices[w->parent].pos;
    w->joint.q = c->matrices[c->node].pos;
    w->foot.q = c->matrices[w->child].pos;
    legFrame(&w->side, &w->up, &w->dir, &w->root, &w->joint, &w->foot, P(layout, 0x13C));
    GetQuaternionByAxisDirZY(&w->quat, &w->dir, &w->up);
    quatConj(&w->inverse, &w->quat);
    w->contact = 0;
    {
        Vec4 from;
        Vec4 to;
        Vec4 step;
        Vec4 dir;
        float margin = 0.05f;
        float len = vdist(&w->foot, &w->root);

        vsub3(&dir, &w->foot, &w->root);
        normalize(&dir);
        vscale4(&step, &dir, len + margin);
        from.q = (&w->root)->q;
        vadd3(&to, &w->root, &step);
        if (CLIP(&geo, &from, &to)) {
            pos->q = geo.hit;
            if (vdist(&w->root, pos) > margin) {
                vscale4(&step, &dir, -margin);
                vadd3(pos, pos, &step);
            }
            normal->q = GetCollisionDBPlane(GetGeometryPointerCollisionDB(&geo))->q;
            normal->f[3] = 0.0f;
            w->contact = 1;
            return 1;
        }
        {
            Vec4 from;
            Vec4 to;

            from.q = w->foot.q;
            AI_GetNegaVector(&to, &w->up);
            vscale4(&to, &to, 0.2f);
            vadd3(&to, &from, &to);
            if (CLIP(&geo, &from, &to)) {
                void *db = GetGeometryPointerCollisionDB(&geo);

                pos->q = geo.hit;
                normal->q = GetCollisionDBPlane(db)->q;
                normal->f[3] = 0.0f;
                if (heightOn(normal, P(layout, 0x13C)) > 0.9848077f)
                    return 0;
                w->contact = 2;
                return 2;
            }
            from.q = to.q;
            vscale4(&to, &w->dir, 0.3f);
            vadd3(&to, &from, &to);
            if (CLIP(&geo, &from, &to)) {
                void *db = GetGeometryPointerCollisionDB(&geo);

                pos->q = geo.hit;
                normal->q = GetCollisionDBPlane(db)->q;
                normal->f[3] = 0.0f;
                w->contact = 2;
                return 2;
            }
            w->contact = 0;
            return 0;
        }
    }
}
