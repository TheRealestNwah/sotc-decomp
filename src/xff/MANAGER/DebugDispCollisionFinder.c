/* Debug overlay for a collision finder's results: draws each shape (a different colour when
   another entry's centre is at the same place), then every edge without a neighbour. The
   helpers follow DebugDispCollisionEdge. */
typedef struct { char pad0[0x30]; int attribute; } FullCollisionShape;
typedef struct { unsigned short attribute; char pad2[0x12]; } PackedCollisionShape;
typedef struct { char pad0[0x3C]; int attribute; } CollisionPlane;
typedef struct {
    char pad0[8];
    unsigned char packed;
    char pad9[0xB];
    void *shapes;
    char pad18[0x3C];
    int *planeIndices;
    char pad58[0x38];
} CollisionNode;
typedef struct {
    char pad0[8]; CollisionNode *nodes;
    char padC[8]; void *vertices; CollisionPlane *planes;
    char pad1C[0x18]; char *attributes;
} CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x24]; void *nodes; char geometry[16]; } CollisionModel;
typedef struct { char pad0[8]; void *matrices; char padC[0x14]; CollisionModel *model; char pad24[0xC]; } CollisionRuntime;
typedef struct { char pad0[0x154]; CollisionRuntime runtime; CollisionFile *collision; } LayoutClass;
typedef struct { void *object; unsigned int packed; } CollisionReference;
typedef struct { void *object; unsigned int packed; int edge; int valid; } CollisionEdge;
typedef struct { int max; int count; int pad8; CollisionReference *entries; } Finder;
extern LayoutClass *GetLayoutClass(void *);
extern void func_000999E0(int *, void *, LayoutClass *, int, int);
extern void func_0009AE78(int *, void *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
extern int *GetGlDebugSw(void);
extern void glBegin(int);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glEnable(int);
extern void glEnd(void);
extern void glLoadMatrixf(void *);
extern void glVertex3fv(int);
extern void glZOffset(float);
extern void iosDlPopLayer(void);
extern void iosDlPushLayer(int);
extern char UnitMatrix[];
extern int RO_001407D8[];

static inline void planeVertices(int *out, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex, int shapeIndex)
{
    CollisionModel *model = runtime->model;
    func_0009AE78(out, 0, model->geometry, model->nodes, runtime->matrices,
        resource->nodes, resource->vertices,
        &resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]]);
}

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
extern void triangleDispSetup(void);
extern void trianglePolyColor(int, float, float, float, float);
extern void func_000A6240(void *, int, float, float, float, float, float, float, int, float);
extern void GetCollisionDBEdgeInfo(CollisionEdge *, CollisionReference *);
extern int GetCollisionEdgePointerOtherSideDBData(void *, void *);

static inline void addTo(void *d, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(d), "r"(a), "r"(b) : "memory");
}

static inline float distance(void *a, void *b)
{
    float r;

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
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
    return r;
}

static inline void shapeCenter(Vec4 *out, CollisionReference *reference)
{
    struct { int pair[4] __attribute__((aligned(16))); int vertices[4]; } L;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(L.vertices, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(L.vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    out->q = *(s128 *)L.vertices[0];
    addTo(out, out, (void *)L.vertices[1]);
    addTo(out, out, (void *)L.vertices[2]);
    out->f[3] = 1.0f;
}

static inline void edgePoints(CollisionEdge *reference, int *pair, int *v)
{
    /* The index is read first: this order gives the Original's register use. */
    int edge = reference->edge;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(v, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(v, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    { int *q = v + edge; pair[0] = *q; }
    { int *q = v + RO_001407D8[edge]; pair[1] = *q; }
}

static inline void drawLine(int *pair)
{
    glBegin(1);
    glVertex3fv(pair[0]);
    glVertex3fv(pair[1]);
    glEnd();
}

void DebugDispCollisionFinder(Finder *finder, int mode, int flags)
{
    Vec4 center;
    Vec4 other;
    int i;
    int j;
    int n = finder->count < finder->max ? finder->count : finder->max;

    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    if (mode < 2) {
        for (i = 0; i < n; i++) {
            if (finder->entries[i].object != 0) {
                int found = 0;

                shapeCenter(&center, &finder->entries[i]);
                for (j = 0; j < n; j++) {
                    if (i != j && finder->entries[j].object != 0) {
                        if ((finder->entries[i].packed & 0xFFFFFF) != (finder->entries[j].packed & 0xFFFFFF)
                            || finder->entries[i].object != finder->entries[j].object) {
                            shapeCenter(&other, &finder->entries[j]);
                            if (distance(&center, &other) < 0.1f) {
                                found = 1;
                                func_000A6240(&finder->entries[i], flags, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.5f, mode ? n : -1, 0.1f);
                                break;
                            }
                        }
                    }
                }
                if (!found)
                    func_000A6240(&finder->entries[i], flags, 0.2f, 0.6f, 1.0f, 1.0f, 0.4f, 0.0f, mode == 1 ? n : -1, 0.1f);
            }
        }
    }
    if (mode < 3) {
        glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
        glLoadMatrixf(UnitMatrix);
        iosDlPushLayer(0x17);
        glBegin(2);
        glBlendFunc(5, 6);
        glZOffset(1.08f);
        glEnd();
        glBegin(8);
        glBlendFunc(5, 6);
        glEnd();
        glEnable(7);
        for (i = 0; i < n; i++) {
            CollisionReference *reference = finder->entries + i;

            if (reference->object != 0) {
                CollisionEdge info[3];
                int k;

                GetCollisionDBEdgeInfo(info, reference);
                for (k = 0; k < 3; k++) {
                    int pair[4];
                    int vertices[4];

                    if (info[k].valid) {
                        edgePoints(&info[k], pair, vertices);
                        drawLine(pair);
                    }
                    if (!GetCollisionEdgePointerOtherSideDBData(vertices, &info[k])) {
                        struct { int pair[4] __attribute__((aligned(16))); int vertices[4]; } L;

                        edgePoints(&info[k], L.pair, L.vertices);
                        if (info[k].valid)
                            glColor4f(1.0f, 1.0f, 0.0f, 1.0f);
                        else
                            glColor4f(1.0f, 0.0f, 0.0f, 1.0f);
                        drawLine(L.pair);
                        glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
                    }
                }
            }
        }
        glBegin(8);
        glZOffset(1.0f);
        glEnable(8);
        glBlendFunc(5, 6);
        glEnd();
        iosDlPopLayer();
    }
}
