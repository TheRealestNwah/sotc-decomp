typedef int s128 __attribute__((mode(TI)));

typedef union Vec4 {
    struct {
        float x, y, z, w;
    } v;
    s128 q;
} Vec4;

typedef struct {
    unsigned short ids[2];
    float y;
    float x0, z0;
    float x1, z1;
    float x2, z2;
} WaterTri;

typedef struct {
    int kind;
    char pad4[0x38 - 4];
    int count;
    WaterTri *tris;
    short *table;
} WaterJudge;

typedef struct {
    char pad0[0x20];
    WaterJudge *judge;
} LayoutWork;

typedef struct {
    char pad0[0x158];
    float *m158;
    char pad15C[0x164 - 0x15C];
    float *m164;
    char pad168[0x184 - 0x168];
    LayoutWork *work;
} LayoutClass;

extern LayoutClass *GetLayoutClass(void *);
extern long ClipCollisionDirectCallBackOneObj(void *, Vec4 *, Vec4 *, void *, int, int, void *, int);
extern void *GetGeometryPointerCollisionDB(void *);
extern int func_000AE060(void *);
extern int func_000AE020();

/* A plain struct, not Vec4: its literals decide the load order in the loop. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VecF;

#define LIT(a, b) ((VecF){ (a), 0.0f, (b), 0.0f })

/* Barycentric s,t of p in the triangle spanned by a and b (inlined GetSTPositionOfVectorPlane). */
static inline void stpos(float *s, float *t, VecF *a, VecF *b, VecF *p)
{
    float rs;
    float rt;
    __asm__ __volatile__("lqc2 vf05, 0x0(%0)\n"
                         "lqc2 vf06, 0x0(%1)\n"
                         "lqc2 vf07, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(p));
    __asm__ __volatile__("vopmula.xyz ACC, vf05, vf06\n"
                         "vopmsub.xyz vf08, vf06, vf05\n"
                         "vsub.w vf08, vf08, vf08\n"
                         "vopmula.xyz ACC, vf08, vf06\n"
                         "vopmsub.xyz vf09, vf06, vf08\n"
                         "vsub.w vf09, vf09, vf09\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf07\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf05\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %0, $f2, $f3\n"
                         : "=f"(rs) : : "$2", "$f2", "$f3");
    __asm__ __volatile__("vopmula.xyz ACC, vf08, vf05\n"
                         "vopmsub.xyz vf09, vf05, vf08\n"
                         "vsub.w vf09, vf09, vf09\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf07\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf00, vf00w\n"
                         "vmul.xyz vf11, vf09, vf06\n"
                         "vaddax.x ACC, vf00, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2 $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %0, $f2, $f3\n"
                         : "=f"(rt) : : "$2", "$f2", "$f3");
    *s = rs;
    *t = rt;
}

static inline void applyM(float *dst, float *m, float *src)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)" : : "r"(src), "r"(m), "r"(dst) : "memory");
}

/* Whether the collision under p belongs to this water triangle. */
static inline int hitwater(Vec4 *p, void *obj, WaterJudge *judge, WaterTri *tri)
{
    char res[0x50];
    Vec4 end;

    end.q = p->q;
    end.v.y += -1000.0f;
    if (ClipCollisionDirectCallBackOneObj(res, p, &end, obj, 0, 0, func_000AE020, 0)) {
        int id = func_000AE060(GetGeometryPointerCollisionDB(res));

        if (judge->kind < 4) {
            if (id == tri->ids[0])
                return 1;
        } else {
            if (judge->table[id] == tri->ids[1])
                return 1;
        }
    }
    return 0;
}

/* Finds the water triangle whose outline holds b (in x,z) with b, or else a, below its surface, and stores that
 * end raised to the surface in *out. The collision under a must carry the triangle's id. */
static int func_0009CC10(Vec4 *out, Vec4 *a, Vec4 *b, void *obj)
{
    Vec4 pa;
    Vec4 pb;
    float s;
    float t;
    LayoutClass *layout = GetLayoutClass(obj);
    WaterJudge *judge = layout->work->judge;
    WaterTri *tri = judge->tris;
    int i;

    applyM(&pa.v.x, layout->m164, &a->v.x);
    applyM(&pb.v.x, layout->m164, &b->v.x);
    for (i = 0; i < judge->count; i++, tri++) {
        VecF e1 = LIT(tri->x1 - tri->x0, tri->z1 - tri->z0);
        VecF e2 = LIT(tri->x2 - tri->x0, tri->z2 - tri->z0);
        VecF rel = LIT(pb.v.x - tri->x0, pb.v.z - tri->z0);

        stpos(&s, &t, &e1, &e2, &rel);
        if (s < -0.00002f || t < -0.00002f || s + t - 1.0f > 0.00002f)
            continue;
        if (pb.v.y < tri->y) {
            if (hitwater(a, obj, judge, tri)) {
                out->v.x = pb.v.x;
                out->v.y = tri->y;
                out->v.z = pb.v.z;
                out->v.w = 1.0f;
                applyM(&out->v.x, layout->m158, &out->v.x);
                return 1;
            }
        }
        if (pa.v.y < tri->y) {
            if (hitwater(a, obj, judge, tri)) {
                out->v.x = pa.v.x;
                out->v.y = tri->y;
                out->v.z = pa.v.z;
                out->v.w = 1.0f;
                applyM(&out->v.x, layout->m158, &out->v.x);
                return 1;
            }
        }
    }
    return 0;
}
