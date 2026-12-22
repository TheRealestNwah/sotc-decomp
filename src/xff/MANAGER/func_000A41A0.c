/* Clips a segment against the vertical plane through a collision edge, testing the two triangles spanned by the edge and the parameters vector; on a hit, returns the clipped end and the plane normal. The edge helper is GetCollisionDBEdgeVertexPoint inlined. CompletePlaneD is called with one argument, as in the Original. */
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
typedef struct { void *object; unsigned int packed; int edge; } CollisionReference;
extern LayoutClass *GetLayoutClass(void *);
extern void func_000999E0(int *, void *, LayoutClass *, int, int);
extern void func_0009AE78(int *, void *, void *, void *, void *, CollisionNode *, void *, CollisionPlane *);
static inline void planeVertices(int *out, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex, int shapeIndex)
{
    CollisionModel *model = runtime->model;
    func_0009AE78(out, 0, model->geometry, model->nodes, runtime->matrices,
        resource->nodes, resource->vertices,
        &resource->planes[resource->nodes[nodeIndex].planeIndices[shapeIndex]]);
}
extern int RO_001407D8[];
static inline void edgePoints(int *out, CollisionReference *reference)
{
    int vertices[4];
    int edge = reference->edge;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    if (reference->packed & 0x80000000) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    out[0] = vertices[edge];
    out[1] = vertices[RO_001407D8[edge]];
}
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
extern float YUnitVector[];
extern void CompletePlaneD();
extern int clipVectorPlaneVolume(Vec4 *, Vec4 *, float *, Vec4 *, int, int, Vec4 *, Vec4 *);

static int func_000A41A0(Vec4 *out, float *start, Vec4 *finish, CollisionReference *reference, Vec4 *parameters)
{
    int pair[2];
    Vec4 end;
    Vec4 hit;
    int found = 0;
    edgePoints(pair, reference);
    end.q = finish->q;
    {
        Vec4 dir;
        Vec4 normal;
        Vec4 sum;
        int p = pair[0];
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nlqc2 vf6, 0x0(%1)\nvsub.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%2)\n"
                         : : "r"(pair[1]), "r"(p), "r"(&dir) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nlqc2 vf6, 0x0(%1)\nvopmula.xyz ACC, vf5, vf6\nvopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\nsqc2 vf7, 0x0(%2)\n"
                         : : "r"(&dir), "r"(YUnitVector), "r"(&normal) : "memory");
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nvmul.xyz vf7, vf5, vf5\nvmulax.w ACC, vf0, vf7x\nvmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\nvrsqrt Q, vf0w, vf7w\nvwaitq\nvmulq.xyz vf5, vf5, Q\nsqc2 vf5, 0x0(%0)\n"
                         : : "r"(&normal) : "memory");
    CompletePlaneD(&normal);
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nlqc2 vf6, 0x0(%1)\nvadd.xyz vf5, vf5, vf6\nsqc2 vf5, 0x0(%2)\n"
                         : : "r"(&dir), "r"(parameters), "r"(&sum) : "memory");
    if (clipVectorPlaneVolume(&end, &normal, start, &end, p, p, &sum, &dir) != 0
        || clipVectorPlaneVolume(&end, &normal, start, &end, p, p, parameters, &sum) != 0) {
        found = 1;
        hit.q = normal.q;
    }
    }
    if (found != 0) {
        out[0].q = end.q;
        out[1].q = hit.q;
    }
    return found;
}
