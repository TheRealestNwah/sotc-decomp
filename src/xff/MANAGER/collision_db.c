/* The collision database (func_000999E0 .. objfilter): the surfaces of layout objects, their planes, bounds and
 * vertices moved with the object and cached per frame, and the clipping, water and camera queries on them.
 * Built with -fno-strict-aliasing: the frames of the inline helpers then share stack slots, as in the Original. Small
 * differences between helpers of one purpose (early return or single exit, one asm or several, an unused asm input)
 * decide registers and order, so some stay in two forms. */
#include "port.h"
#include "common.h"
#include "manager/collision_db.h"
#include "vu0.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* The byte of a reference with the node and bit 31. */
#define NODE_BYTE(reference) (((unsigned char *)(reference))[7])

/* What a tree walk passes to func_0009A258 and its siblings. */
typedef struct {
    CollisionFinder *finder;
    void *object;
    LayoutClass *layout;
    Vec4 *matrix;
    float scale;
    CollisionNode *node;
    float radius;
    Vec4 *localCenter;
    Vec4 *center;
    int nodeIndex;
    CollisionBoundsFilter boundsFilter;
    CollisionSurfaceFilter surfaceFilter;
    void *user;
    int firstNew; /* The finder's count before the walk. */
} CollisionQuery;
typedef void (*TreeCallback)(CollisionQuery *query, CollisionTree *tree, int leaf);
/* A plain struct, not Vec4: its literals decide the load order in the loop. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) VecLiteral;
/* A KeepResult copied by doublewords. */
typedef struct { s64 words[6]; } KeepResultWords;

extern WaterCorners D_00136F10;
extern Vec4 D_00136F50;
extern Vec4 YUnitVector;
extern s128 ZeroVector;
extern Vec4 UnitMatrix;
extern int D_00136EF0;
extern unsigned char D_00136EF4[];
extern unsigned char D_00136EF8[];
extern unsigned char D_00136EFC[];
extern int D_00136F00;
static void func_000999E0(Vec4 **out, int *idx, LayoutClass *layout, int node, int shape);
static Vec4 *func_00099EC8(LayoutClass *layout, int node, int shape);
static void func_0009A258(CollisionQuery *query, CollisionTree *tree, int leaf);
static void func_0009A508(CollisionQuery *query, CollisionTree *tree, int leaf);
static void func_0009A7C0(CollisionQuery *query, CollisionTree *tree, int leaf);
static void func_0009AA70(CollisionFinder *finder, CollisionCaches *caches, CollisionResource *resource,
    CollisionNode *node, Vec4 *matrix, Vec4 *localCenter, Vec4 *center, LayoutClass *layout, float radius, float scale,
    void *object, int nodeIndex, CollisionBoundsFilter boundsFilter, CollisionSurfaceFilter surfaceFilter, void *user);
static void func_0009AE78(Vec4 **out, VertexRef *ids, CollisionCaches *geometry, CollisionCaches *nodes,
    Vec4 (*mats)[4], CollisionNode *cnodes, int **deps, CollisionPlane *plane);
static Vec4 *func_0009B408(LayoutClass *layout, int plane);
static int func_0009B6C8(CollisionFinder *set, void *obj, float extra, float margin, Vec4 *p0, Vec4 *p1, Vec4 *center,
    CollisionNodeFilter cbNode, CollisionBoundsFilter cbBound, CollisionSurfaceFilter cbKey, void *user);
static int func_0009C0B0(Vec4 *out, Vec4 *a, Vec4 *b, void *obj, int strict, WaterFilter filter, WaterHitCallback post,
    void *user);
static int func_0009C508(Vec4 *out, Vec4 *a, Vec4 *b, void *obj);
static int func_0009C8C8(Vec4 *out, Vec4 *a, Vec4 *b, void *obj);
static int func_0009CC10(Vec4 *out, Vec4 *a, Vec4 *b, void *obj);
static int func_0009D0B0(void *obj, WaterCorners *tri, WaterSearch *res);
static int func_0009D8F8(Vec4 *out, CollisionReference *entry, Vec4 *pos, int last);
static Vec4 *func_0009E2D8(Vec4 *out, LayoutClass *layout, int plane);
static int func_000A0DE8(CollisionPoint *out, Vec4 *nrm, Vec4 *a, Vec4 *b, float radius, CollisionReference *reference);
static int func_000A1580(CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, float radius,
    CollisionReference *reference);
static int func_000A2B30(CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, float radius,
    WallEntry *entry, WallFinder *finder);
static int func_000A3F00(CollisionPoint *out, Vec4 *plane, Vec4 *a, Vec4 *b, CollisionReference *reference);
static int func_000A41A0(Vec4 *out, Vec4 *start, Vec4 *finish, CollisionEdgeReference *reference, Vec4 *parameters);
static int func_000A43F8(SlideResult *out, KeepResult *first, Vec4 *target, float slope, float push,
    CollisionFinder *finder, WallFinder *walls, CollisionSurfaceFilter filter, void *user);
static int func_000A5028(CollisionResource *m);
static void func_000A6240(CollisionReference *reference, int highlight, float r1, float g1, float b1, float r2,
    float g2, float b2, int number, float a);
static int func_000A80F0(CollisionReference *reference, void *user);
static void func_000ADA50(float *bounds, CollisionTree *tree, int index, TreeCallback callback, CollisionQuery *query);
static void func_000ADB78(float *bounds, CollisionTree *tree, int index, TreeCallback callback, CollisionQuery *query);
static void func_000ADCA8(float *box, CollisionTree *tree, int idx, TreeCallback cb, CollisionQuery *ctx);
static void func_000ADFC8(Vec4 *center, float *radius, Vec4 *a, Vec4 *b);
static int func_000AE020(CollisionReference *surface);
static int func_000AE060(CollisionReference *reference);
static int func_000AE150(Vec4 *point, void *object, Vec4 *triangle, void *limit, float distance);
static int func_000AE170(void *a, void *b);
static int func_000AE618(CollisionPoint *out, Vec4 *plane, Vec4 *start, Vec4 *finish, CollisionReference *reference,
    float keep);
static int func_000AE6F8(CollisionPoint *out, Vec4 *plane, Vec4 *start, Vec4 *finish, float keep,
    CollisionReference *reference);
static void func_000AE838(LayoutClass *layout, void *work);
static void func_000AE858(CollisionReference *entry);
extern void EntryModifiedManager(void *, int);
extern int CheckCollisionFinderExistData(CollisionFinder *, int, int);
extern void EntryCollisionFinder(CollisionFinder *, void *, int);
extern LayoutClass *GetLayoutClass(void *);
#ifdef TARGET_PC
extern int ClipCollisionDirectCallBackOneObj(CollisionPoint *, Vec4 *, Vec4 *, void *, void *, void *, void *, void *);
#else
extern s64 ClipCollisionDirectCallBackOneObj(CollisionPoint *, Vec4 *, Vec4 *, void *, void *, void *, void *, void *);
#endif
extern CollisionReference *GetGeometryPointerCollisionDB(CollisionPoint *);
extern void *memset(void *, int, unsigned int);
extern void DeleteCollisionFinder(CollisionFinder *, int);
extern int GetScriptCharacterClass(void *);
extern void isysGroupForExit(void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void FlushCollisionFinder(CollisionFinder *);
extern void GetQuaternionByAxisDirZY(Vec4 *, Vec4 *, Vec4 *);
extern void GetPlaneFittingVector(void *, void *, void *);
extern void GetYRotQuaternionFromDir(void *, void *, void *);
extern void iosGetStabXZVector(Vec4 *, Vec4 *);
extern void CompletePlaneD(void *, void *);
extern void GetPlaneFittingPoint(void *, void *, void *);
extern void GetPlaneFittingPointForUnnormalizedPlane(void *, void *, void *);
extern int clipVectorPlaneVolume(Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *, Vec4 *);
extern int GetVirtualVerticalPlane(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int);
extern int GetSizeOfModifiedManagerWork(int);
extern void SetLayoutClassCollisionWorkAdr(void *, void *);
extern void RelocateTwoWayLinkHeader(void *);
extern void *RelocateModifiedManager(void *, int, char *);
extern void *iosMallocAlign(int, int, int);
extern void *iosMallocInGarbagePtn(int, int);
extern void vschedSetNextFrameForceGarbage(void);
extern void InitTwoWayLink(void *, int);
extern void InitModifiedManager(CollisionCache *, int);
extern void FlushModifiedManager(CollisionCache *);
extern void iosMallocSetExecGarbageCallback(void *, void *, void *);
extern int CheckLegalCollisionGP(CollisionPoint *);
extern void DebugDispTriangleVectorPointerArray(Vec4 **, float, float, float, float, int);
extern int iosInitKPrintfContext3D(void *, void *, float, float, float, float, int, int);
#ifdef TARGET_PC
#define iosInitKPrintfContext3D(a0, a1, a2, a3, a4, a5, a6, a7) \
    ((int (*)(int, int, int, int, float, float, float, float))iosInitKPrintfContext3D)(a0, a1, a6, a7, a2, a3, a4, a5)
#endif
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void kprintfContextCentering(void *, const char *, ...);
extern int *GetGlDebugSw(void);
extern void glBegin(int);
extern void glBlendFunc(int, int);
extern void glColor4f(float, float, float, float);
extern void glEnable(int);
extern void glEnd(void);
extern void glLoadMatrixf(void *);
extern void glVertex4fv(Vec4 *);
extern void glZOffset(float);
extern void triangleDispSetup(void);
extern void trianglePolyColor(int, float, float, float, float);
extern void glVertex3fv(Vec4 *);
extern void glDrawLineStrip(Vec4 *, int, void *, void *, void *);
extern int ClipCollisionDirectCallBack(void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void iosGetArbitraryUpVectorElement(void *, void *);
extern float iosGetACosfExact(float);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void CopyGeometryPointer(CollisionPoint *, CollisionPoint *);
extern Vec4 *GetGeometryPointerSurfacePlane(CollisionPoint *);
extern void iosFree(void *);
extern void DeleteAllTwoWayLink(void *, void *);
extern void *GetLayoutParentObj(LayoutClass *);

/* VU0 steps: the working value is in vf29 or vf31, the operand in vf30. They are separate, as the instruction count
 * of the loops decides whether 1.0f is kept in a register. */
static inline void vuLoad(const void *src)
{
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(src));
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(src) : "memory");
#endif
}

static inline void vuItof15(void)
{
#ifdef TARGET_PC
    {
        vu0_itof(&VF(29), VU0_XYZW, VF(30), 15);
    }
#else
    __asm__ __volatile__("vitof15.xyzw vf29, vf30");
#endif
}

static inline void vuMul(void)
{
#ifdef TARGET_PC
    {
        vu0_mul(&VF(31), VU0_XYZW, VF(29), VF(30));
    }
#else
    __asm__ __volatile__("vmul.xyzw vf31, vf29, vf30");
#endif
}

static inline void vuAdd3(void)
{
#ifdef TARGET_PC
    {
        vu0_move(&VF(29), VU0_XYZW, VF(31));
        vu0_move(&VF(31), VU0_XYZW, VF(29));
        vu0_add(&VF(31), VU0_XYZ, VF(29), VF(30));
    }
#else
    __asm__ __volatile__("vmove.xyzw vf29, vf31\n"
                         "vmove.xyzw vf31, vf29\n"
                         "vadd.xyz vf31, vf29, vf30");
#endif
}

static inline void vuStore(void *dst)
{
#ifdef TARGET_PC
    {
        vu0_store((char *)(dst), 31);
    }
#else
    __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(dst) : "memory");
#endif
}

static inline void decode(Vec4 *dst, short *sh, Dequant *dq)
{
    Vec4 tmp;

    tmp.iv = (IVec){sh[0], sh[1], sh[2], 0};
    tmp.iv.w >>= 1;
    vuLoad(&tmp);
    vuItof15();
    vuLoad(&dq->scale);
    vuMul();
    vuLoad(&dq->offset);
    vuAdd3();
    vuStore(dst);
}

static inline Vec4 *vertexPacked(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;
    Dequant *dq = cn->dequant;

    if (cache->vertices.flags[id] != 0)
        return v;
    {
        Vec4 dec;
        short *sh = (short *)verts + id * 3;

        decode(&dec, sh, dq);
        dec.f[3] = 1.0f;
        vu0_apply(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *vertexFloat3(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;

    if (cache->vertices.flags[id] != 0)
        return v;
    {
        Vec4 dec;
        float *fv = (float *)verts + id * 3;

        dec.v = (FVec){fv[0], fv[1], fv[2], 1.0f};
        vu0_apply(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *vertexVec4(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;

    if (cache->vertices.flags[id] != 0)
        return v;
    vu0_apply(v, m, (Vec4 *)(id * 16 + (int)verts));
    EntryModifiedManager(cache, id);
    return v;
}

/* The three moved vertices of a collision node's shape, and their indices if idx is given. Each vertex is decoded
 * from the node's vertices (packed shorts with an offset and scale, three floats, or whole vectors), moved by the
 * node's matrix and cached (see func_00099EC8 for a shape's first point only). */
static void func_000999E0(Vec4 **out, int *idx, LayoutClass *layout, int node, int shape)
{
    int buf[3];
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    CollisionCaches *cache = &layout->runtime.work->nodes[node];
    Vec4 *m = layout->runtime.matrices[node];
    int i;

    if (idx == 0) {
        idx = buf;
    }
    if (cn->packedVertices) {
        if (cn->packedShapes) {
            PackedShape *sp = &((PackedShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = vertexPacked(cache, cn, m, idx[i]);
            }
        } else {
            FullShape *sp = &((FullShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = vertexPacked(cache, cn, m, idx[i]);
            }
        }
    } else {
        if (cn->packedShapes) {
            PackedShape *sp = &((PackedShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = vertexFloat3(cache, cn, m, idx[i]);
            }
        } else {
            FullShape *sp = &((FullShape *)cn->shapes)[shape];

            for (i = 0; i < 3; i++) {
                idx[i] = sp->index[i];
                out[i] = vertexVec4(cache, cn, m, idx[i]);
            }
        }
    }
}

static inline void loadShorts(void *src)
{
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(src));
        vu0_itof(&VF(29), VU0_XYZW, VF(30), 15);
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vitof15.xyzw vf29, vf30\n"
                         : : "r"(src) : "memory");
#endif
}

static inline void dequant(Vec4 *dst, Dequant *dq)
{
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(&dq->scale));
        vu0_mul(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_load(30, (char *)(dq));
        vu0_move(&VF(29), VU0_XYZW, VF(31));
        vu0_move(&VF(31), VU0_XYZW, VF(29));
        vu0_add(&VF(31), VU0_XYZ, VF(29), VF(30));
        vu0_store((char *)(dst), 31);
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%2)\n"
                         "vmul.xyzw vf31, vf29, vf30\n"
                         "lqc2 vf30, 0x0(%1)\n"
                         "vmove.xyzw vf29, vf31\n"
                         "vmove.xyzw vf31, vf29\n"
                         "vadd.xyz vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n"
                         : : "r"(dst), "r"(dq), "r"(&dq->scale)
                         : "memory");
#endif
}

static inline Vec4 *firstPacked(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;
    Dequant *dq = cn->dequant;

    if (cache->vertices.flags[id] == 0) {
        Vec4 dec;
        Vec4 tmp;
        Vec4 dv;
        short *sh = (short *)verts + id * 3;

        dv.iv.x = sh[0];
        dv.iv.y = sh[1];
        dv.iv.z = sh[2];
        dv.iv.w = 0;
        tmp.iv = dv.iv;
        tmp.iv.w >>= 1;
        loadShorts(&tmp);
        dequant(&dec, dq);
        dec.f[3] = 1.0f;
        vu0_apply(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *firstFloat3(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;

    if (cache->vertices.flags[id] == 0) {
        Vec4 dec;
        Vec4 tmp;
        float *fv = (float *)verts + id * 3;

        tmp.f[0] = fv[0];
        tmp.f[1] = fv[1];
        tmp.f[2] = fv[2];
        tmp.f[3] = 1.0f;
        dec = tmp;
        vu0_apply(v, m, &dec);
        EntryModifiedManager(cache, id);
    }
    return v;
}

static inline Vec4 *firstVec4(CollisionCaches *cache, CollisionNode *cn, Vec4 *m, int id)
{
    Vec4 *v = &cache->vertices.values[id];
    void *verts = cn->vertices;

    if (cache->vertices.flags[id] == 0) {
        vu0_apply(v, m, (Vec4 *)(id * 16 + (int)verts));
        EntryModifiedManager(cache, id);
    }
    return v;
}

/* The moved position of a collision node's shape's first point. The point is decoded from the node's vertices
 * (packed shorts with an offset and scale, three floats, or whole vectors), moved by the node's matrix and cached. */
static Vec4 *func_00099EC8(LayoutClass *layout, int node, int shape)
{
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    CollisionCaches *cache = &layout->runtime.work->nodes[node];
    Vec4 *m = layout->runtime.matrices[node];
    Vec4 *out;

    if (cn->packedVertices) {
        if (cn->packedShapes) {
            unsigned short *ix = ((PackedShape *)cn->shapes)[shape].index;

            out = firstPacked(cache, cn, m, ix[0]);
        } else {
            int *ix = ((FullShape *)cn->shapes)[shape].index;

            out = firstPacked(cache, cn, m, ix[0]);
        }
    } else {
        if (cn->packedShapes) {
            unsigned short *ix = ((PackedShape *)cn->shapes)[shape].index;

            out = firstFloat3(cache, cn, m, ix[0]);
        } else {
            int *ix = ((FullShape *)cn->shapes)[shape].index;

            out = firstVec4(cache, cn, m, ix[0]);
        }
    }
    return out;
}

static inline void computePlane(Vec4 *out, Vec4 **v)
{
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[0]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[0]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(v[1]));
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_move(&VF(18), VU0_XYZW, VF(31));
        vu0_move(&VF(29), VU0_XYZW, VF(30));
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "vmove.xyzw vf18, vf31\n"
                         "vmove.xyzw vf29, vf30\n"
        :
        : "r"(v[1])
        : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(v[2]));
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(v[2]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30");
#endif
#ifdef TARGET_PC
    {
        vu0_move(&VF(29), VU0_XYZW, VF(18));
    }
#else
    __asm__ __volatile__("vmove.xyzw vf29, vf18");
#endif
#ifdef TARGET_PC
    {
        vu0_move(&VF(30), VU0_XYZW, VF(31));
    }
#else
    __asm__ __volatile__("vmove.xyzw vf30, vf31");
#endif
#ifdef TARGET_PC
    {
        vu0_opmula(VF(29), VF(30));
    }
#else
    __asm__ __volatile__("vopmula.xyz ACC, vf29, vf30");
#endif
#ifdef TARGET_PC
    {
        vu0_opmsub(&VF(31), VF(30), VF(29));
    }
#else
    __asm__ __volatile__("vopmsub.xyz vf31, vf30, vf29");
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_W, VF(31), VF(31));
    }
#else
    __asm__ __volatile__("vsub.w vf31, vf31, vf31");
#endif
#ifdef TARGET_PC
    {
        vu0_move(&VF(29), VU0_XYZW, VF(31));
    }
#else
    __asm__ __volatile__("vmove.xyzw vf29, vf31");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&VF(7), VU0_XYZ, VF(29), VF(29));
    }
#else
    __asm__ __volatile__("vmul.xyz vf7, vf29, vf29");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
    }
#else
    __asm__ __volatile__("vmulax.w ACC, vf0, vf7x");
#endif
#ifdef TARGET_PC
    {
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
    }
#else
    __asm__ __volatile__("vmadday.w ACC, vf0, vf7y");
#endif
#ifdef TARGET_PC
    {
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
    }
#else
    __asm__ __volatile__("vmaddz.w vf7, vf0, vf7z");
#endif
#ifdef TARGET_PC
    {
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
    }
#else
    __asm__ __volatile__("vrsqrt Q, vf0w, vf7w");
#endif
#ifdef TARGET_PC
    {
    }
#else
    __asm__ __volatile__("vwaitq");
#endif
#ifdef TARGET_PC
    {
        vu0_mul(&VF(29), VU0_XYZ, VF(29), vu0_qreg());
    }
#else
    __asm__ __volatile__("vmulq.xyz vf29, vf29, Q");
#endif
#ifdef TARGET_PC
    {
        vu0_move(&VF(31), VU0_XYZW, VF(29));
    }
#else
    __asm__ __volatile__("vmove.xyzw vf31, vf29");
#endif
#ifdef TARGET_PC
    {
        vu0_store((char *)(out), 31);
    }
#else
    __asm__ __volatile__("sqc2 vf31, 0x0(%0)" : : "r"(out) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(out));
        vu0_load(5, (char *)(v[0]));
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_sub(&VF(6), VU0_XYZW, VF(0), vu0_bc(VF(0), 3));
        vu0_sub(&VF(4), VU0_W, VF(6), vu0_bc(VF(5), 0));
        vu0_store((char *)(out), 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf5, vf4, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vsubw.xyzw vf6, vf0, vf0w\n"
                         "vsubx.w vf4, vf6, vf5x\n"
                         "sqc2 vf4, 0x0(%0)\n"
        :
        : "r"(out), "r"(v[0])
        : "memory");
#endif
}

static inline float planeDistance(void *plane, void *p)
{
    float d;

#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(plane));
        vu0_load(6, (char *)(p));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 3));
        __builtin_memcpy(g2, &VF(6), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : "r"(plane), "r"(p) : "memory");
#endif
    return d;
}

static inline Vec4 *firstNodePlane(LayoutClass *layout, int shape)
{
    CollisionCache *cache = &layout->runtime.work->nodes->planes;
    Vec4 *entry = &cache->values[shape];
    Vec4 *v[4];
    int indices[4];

    if (cache->flags[shape] != 0)
        return entry;
    func_000999E0(v, indices, layout, 0, shape);
    computePlane(entry, v);
    EntryModifiedManager(cache, shape);
    return entry;
}

/* Adds the shape to the query's finder if it is in reach, passes the filters and isn't in there yet. */
static inline void testShape(CollisionQuery *query, LayoutClass *layout, Vec4 *center, float radius, int shape)
{
    Vec4 *bounds = getLayoutClassCollisionIndepSurfBoundary(layout, 0, shape);
    float reach = bounds->f[3] + radius;

    reach *= reach;
    if (vu0_distSq(bounds, center) < reach
        && (query->boundsFilter == 0 || query->boundsFilter(bounds, query->matrix, query->user) != 0)) {
        float d = planeDistance(firstNodePlane(layout, shape), center);

        if ((d < 0.0f ? -d : d) < radius) {
            int packed = shape | 0x80000000;

            if (query->surfaceFilter != 0) {
                CollisionReference reference;
                void *user = query->user;

                reference.object = query->object;
                reference.packed = packed;
                if (query->surfaceFilter(&reference, user) == 0)
                    return;
            }
            if (CheckCollisionFinderExistData(query->finder, query->firstNew, shape) == 0)
                EntryCollisionFinder(query->finder, query->object, packed);
        }
    }
}

/* Tests the shapes of one leaf: WideLeaf with int indices (see func_0009A508 and func_0009A7C0 for the others). */
static void func_0009A258(CollisionQuery *query, CollisionTree *tree, int leaf)
{
    LayoutClass *layout = query->layout;
    Vec4 *center = query->center;
    float radius = query->radius;
    WideLeaf *run = &((WideLeaf *)tree->leaves)[leaf];
    int *shape = &((int *)tree->indices)[run->start];
    int n = run->count;

    while (n-- != 0) {
        testShape(query, layout, center, radius, *shape);
        shape++;
    }
}

/* Tests the shapes of one leaf: ByteLeaf with short indices. */
static void func_0009A508(CollisionQuery *query, CollisionTree *tree, int leaf)
{
    LayoutClass *layout = query->layout;
    Vec4 *center = query->center;
    float radius = query->radius;
    ByteLeaf *run = &((ByteLeaf *)tree->leaves)[leaf];
    unsigned short *shape = &((unsigned short *)tree->indices)[run->start];
    int n = run->count;

    while (n-- != 0) {
        testShape(query, layout, center, radius, *shape);
        shape++;
    }
}

/* Tests the shapes of one leaf: ShortLeaf with short indices. */
static void func_0009A7C0(CollisionQuery *query, CollisionTree *tree, int leaf)
{
    LayoutClass *layout = query->layout;
    Vec4 *center = query->center;
    float radius = query->radius;
    ShortLeaf *run = &((ShortLeaf *)tree->leaves)[leaf];
    unsigned short *shape = &((unsigned short *)tree->indices)[run->start];
    int n = run->count;

    while (n-- != 0) {
        testShape(query, layout, center, radius, *shape);
        shape++;
    }
}

static inline void searchWide(
    float *bounds, CollisionTree *tree, int index, TreeCallback callback, CollisionQuery *query)
{
    WideNode *node = &((WideNode *)tree->nodes)[index];
    TreeCallback cb2 = callback;
    CollisionQuery *q2 = query;
    float extent = bounds[3];
    float value = bounds[node->axis];
    if (value <= node->split * query->scale + extent) {
        if (node->left < 0)
            callback(query, tree, (node->left << 1) >> 1);
        else {
            ASM_BARRIER("");
            func_000ADA50(bounds, tree, (node->left << 1) >> 1, callback, query);
        }
    }
    if (!(node->split * query->scale - extent <= value))
        return;
    if (node->right < 0) {
        cb2(q2, tree, (node->right << 1) >> 1);
        return;
    }
    func_000ADA50(bounds, tree, (node->right << 1) >> 1, callback, q2);
}

static inline void searchByteLeaves(float *box, CollisionTree *tree, int idx, TreeCallback cb, CollisionQuery *ctx)
{
    PackedNode *node = &((PackedNode *)tree->nodes)[idx];
    TreeCallback cb2 = cb;
    CollisionQuery *q2 = ctx;
    float r = box[3];
    float pos = box[node->axis];
    if (pos <= node->split * ctx->scale + r) {
        if (node->leftLeaf)
            cb(ctx, tree, node->left);
        else
            func_000ADCA8(box, tree, node->left, cb, ctx);
    }
    if (node->split * ctx->scale - r <= pos) {
        if (node->rightLeaf)
            cb2(q2, tree, node->right);
        else
            func_000ADCA8(box, tree, node->right, cb, q2);
    }
}

static inline void searchShortLeaves(float *box, CollisionTree *tree, int idx, TreeCallback cb, CollisionQuery *ctx)
{
    PackedNode *node = &((PackedNode *)tree->nodes)[idx];
    TreeCallback cb2 = cb;
    CollisionQuery *q2 = ctx;
    float r = box[3];
    float pos = box[node->axis];
    if (pos <= node->split * ctx->scale + r) {
        if (node->leftLeaf)
            cb(ctx, tree, node->left);
        else
            func_000ADB78(box, tree, node->left, cb, ctx);
    }
    if (node->split * ctx->scale - r <= pos) {
        if (node->rightLeaf)
            cb2(q2, tree, node->right);
        else
            func_000ADB78(box, tree, node->right, cb, q2);
    }
}

/* Collects the shapes of an object's collision tree near a sphere: fills in the query and walks whichever of the
 * three tree layouts the object has. */
static void func_0009AA70(CollisionFinder *finder, CollisionCaches *caches, CollisionResource *resource,
    CollisionNode *node, Vec4 *matrix, Vec4 *localCenter, Vec4 *center, LayoutClass *layout, float radius, float scale,
    void *object, int nodeIndex, CollisionBoundsFilter boundsFilter, CollisionSurfaceFilter surfaceFilter, void *user)
{
    CollisionQuery query = (CollisionQuery){finder, object, layout, matrix, scale, node, radius, localCenter, center,
        nodeIndex, boundsFilter, surfaceFilter, user, finder->count};
    Vec4 bounds;
    Vec4 *b = &bounds;
    CollisionTree *tree;
    TreeCallback callback;

    tree = resource->tree;
    bounds.q = localCenter->q;
    bounds.f[3] = radius;
    if (tree->wide != 0) {
        callback = func_0009A258;
        searchWide(b->f, tree, tree->root, callback, &query);
    } else if (query.layout->collision->resource->version >= 3) {
        callback = func_0009A508;
        searchByteLeaves(b->f, tree, tree->root, callback, &query);
    } else {
        callback = func_0009A7C0;
        searchShortLeaves(b->f, tree, tree->root, callback, &query);
    }
}

/* Point index of node, moved to where the node is now and cached for this frame. */
static inline Vec4 *nodeVertex(CollisionCaches *nodes, CollisionNode *cnodes, Vec4 (*mats)[4], int node, int index)
{
    CollisionCaches *cache = (CollisionCaches *)(node * 0x60 + (int)nodes);
    Vec4 *v = &cache->vertices.values[index];
    CollisionNode *cn = (CollisionNode *)(node * 0x90 + (int)cnodes);
    Vec4 *m = (Vec4 *)(node * 0x40 + (int)mats);
    Vec4 *src = cn->vertices;

    if (cache->vertices.flags[index] != 0)
        return v;
    vu0_apply(v, m, (Vec4 *)(index * 16 + (int)src));
    EntryModifiedManager(cache, index);
    return v;
}

/* A macro, not a function: the Original reuses the caller's node variable for the parts. */
#ifdef TARGET_PC
#define FIND_POINT(ref)                                                                             \
    node = (ref)->node;                                                                             \
    index = (ref)->index;                                                                           \
    if (node != -1) {                                                                               \
        *out = nodeVertex(nodes, cnodes, mats, node, index);                                               \
    } else {                                                                                        \
        *out = &geometry->vertices.values[index];                                                            \
        if (geometry->vertices.flags[index] == 0) {                                                          \
            int *list = deps[index];                                                                \
            VertexRef *r = (VertexRef *)(list + 1);                                                 \
            int j;                                                                                  \
                                                                                                    \
            node = r->node;                                                                         \
            do { \
                vu0_load(31, (char *)(nodeVertex(nodes, cnodes, mats, node, r->index))); \
            } while (0);                \
            r++;                                                                                    \
            for (j = list[0] - 1; j-- != 0; r++) {                                                  \
                node = r->node;                                                                     \
                do { \
                    vu0_move(&VF(29), VU0_XYZW, VF(31)); \
                } while (0);                                      \
                do { \
                    vu0_load(30, (char *)(nodeVertex(nodes, cnodes, mats, node, r->index))); \
                } while (0);            \
                do { \
                    vu0_add(&VF(31), VU0_XYZW, VF(29), VF(30)); \
                } while (0);                                 \
            }                                                                                       \
            vuStore(*out);                    \
            EntryModifiedManager(geometry, index);                                                  \
        }                                                                                           \
    }
#else
#define FIND_POINT(ref)                                                                             \
    node = (ref)->node;                                                                             \
    index = (ref)->index;                                                                           \
    if (node != -1) {                                                                               \
        *out = nodeVertex(nodes, cnodes, mats, node, index);                                               \
    } else {                                                                                        \
        *out = &geometry->vertices.values[index];                                                            \
        if (geometry->vertices.flags[index] == 0) {                                                          \
            int *list = deps[index];                                                                \
            VertexRef *r = (VertexRef *)(list + 1);                                                 \
            int j;                                                                                  \
                                                                                                    \
            node = r->node;                                                                         \
            __asm__ __volatile__("lqc2 vf31, 0x0(%0)"                                               \
                                 : : "r"(nodeVertex(nodes, cnodes, mats, node, r->index)));                \
            r++;                                                                                    \
            for (j = list[0] - 1; j-- != 0; r++) {                                                  \
                node = r->node;                                                                     \
                __asm__ __volatile__("vmove.xyzw vf29, vf31");                                      \
                __asm__ __volatile__("lqc2 vf30, 0x0(%0)"                                           \
                                     : : "r"(nodeVertex(nodes, cnodes, mats, node, r->index)));            \
                __asm__ __volatile__("vadd.xyzw vf31, vf29, vf30");                                 \
            }                                                                                       \
            vuStore(*out);                    \
            EntryModifiedManager(geometry, index);                                                  \
        }                                                                                           \
    }
#endif

/* Finds the three moved points of a collision plane. A point that belongs to one node is that node's vertex, moved
 * by its matrix and cached; a point shared by several nodes (node -1) is the sum of its parts, listed at
 * deps[index] as a count and node/index pairs, and is cached in geometry. With ids, each point's node/index pair is
 * copied out too. */
static void func_0009AE78(Vec4 **out, VertexRef *ids, CollisionCaches *geometry, CollisionCaches *nodes,
    Vec4 (*mats)[4], CollisionNode *cnodes, int **deps, CollisionPlane *plane)
{
    VertexRef *ref = plane->v;
    int i;
    int node;
    int index;

    if (ids != 0) {
        for (i = 3; i-- != 0; ref++, ids++, out++) {
            *ids = *ref;
            FIND_POINT(ref)
        }
    } else {
        for (i = 3; i-- != 0; ref++, out++) {
            FIND_POINT(ref)
        }
    }
}

/* The moved position of a collision plane's first point: a point that belongs to one node is that node's vertex, a
 * point shared by several nodes (node -1) is the sum of its parts, cached in the model's geometry (see
 * func_0009AE78). */
static Vec4 *func_0009B408(LayoutClass *layout, int plane)
{
    CollisionRuntime *rt = &layout->runtime;
    CollisionResource *resource = layout->collision->resource;
    CollisionCaches *geometry = &rt->work->shared;
    Vec4 (*mats)[4] = rt->matrices;
    CollisionCaches *nodes = rt->work->nodes;
    CollisionNode *cnodes = resource->nodes;
    VertexRef *ref = resource->planes[plane].v;
    int **deps = resource->sharedVertices;
    int node = ref->node;
    int index = ref->index;
    Vec4 *out;

    if (node != -1) {
        out = nodeVertex(nodes, cnodes, mats, node, index);
    } else {
        out = &geometry->vertices.values[index];
        if (geometry->vertices.flags[index] == 0) {
            int *list = deps[index];
            VertexRef *r = (VertexRef *)(list + 1);
            int j;

            node = r->node;
#ifdef TARGET_PC
            {
                vu0_load(31, (char *)(nodeVertex(nodes, cnodes, mats, node, r->index)));
            }
#else
            __asm__ __volatile__("lqc2 vf31, 0x0(%0)" : : "r"(nodeVertex(nodes, cnodes, mats, node, r->index)));
#endif
            r++;
            for (j = list[0] - 1; j-- != 0; r++) {
                node = r->node;
#ifdef TARGET_PC
                {
                    vu0_move(&VF(29), VU0_XYZW, VF(31));
                }
#else
                __asm__ __volatile__("vmove.xyzw vf29, vf31");
#endif
#ifdef TARGET_PC
                {
                    vu0_load(30, (char *)(nodeVertex(nodes, cnodes, mats, node, r->index)));
                }
#else
                __asm__ __volatile__("lqc2 vf30, 0x0(%0)" : : "r"(nodeVertex(nodes, cnodes, mats, node, r->index)));
#endif
#ifdef TARGET_PC
                {
                    vu0_add(&VF(31), VU0_XYZW, VF(29), VF(30));
                }
#else
                __asm__ __volatile__("vadd.xyzw vf31, vf29, vf30");
#endif
            }
            vuStore(out);
            EntryModifiedManager(geometry, index);
        }
    }
    return out;
}

static inline void lerp4(void *out, void *a, void *b, float t)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (t);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(9), VU0_XYZW, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 9);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b), "f"(t) : "$8", "memory");
#endif
}

static inline void scale4At(void *out, void *a, float s)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        { __typeof__((s) + 0) t_ = (s); VF(6) = vu0_bits(&t_, sizeof(t_)); }
        vu0_mul(&VF(5), VU0_XYZW, VF(5), vu0_bc(VF(6), 0));
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(s) : "$1", "memory");
#endif
}

/* The plane of a shape, returning early when it is cached. The empty asm weighs entry for its register. */
static inline Vec4 *shapePlaneEarly(LayoutClass *layout, int node, int shape)
{
    CollisionCache *cache = &layout->runtime.work->nodes[node].planes;
    Vec4 *entry = &cache->values[shape];

    if (cache->flags[shape] != 0)
        return entry;
    {
        Vec4 *v[4];
        int aux[4];

        func_000999E0(v, aux, layout, node, shape);
        computePlane(entry, v);
        ASM_BARRIER("" : : "r"(entry), "r"(entry));
        EntryModifiedManager(cache, shape);
    }
    return entry;
}

static inline void modelSphere(void *model, void *a, void *b)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(9), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(9), VU0_XYZ, VF(9), VF(9));
        vu0_add(&VF(9), VU0_X, VF(9), vu0_bc(VF(9), 1));
        vu0_add(&VF(9), VU0_X, VF(9), vu0_bc(VF(9), 2));
        vu0_sqrtq(VF(9).f[0]);
        { float t_ = (0.5f);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_add(&VF(8), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(8), VU0_XYZW, VF(8), vu0_bc(VF(7), 0));
        vu0_mul(&VF(10), VU0_W, VF(0), vu0_qreg());
        vu0_mul(&VF(8), VU0_W, VF(10), vu0_bc(VF(7), 0));
        vu0_store((char *)(model), 8);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf9, vf5, vf6\n"
                         "vmul.xyz vf9, vf9, vf9\n"
                         "vaddy.x vf9, vf9, vf9y\n"
                         "vaddz.x vf9, vf9, vf9z\n"
                         "vsqrt Q, vf9x\n"
                         "mfc1 $8, %2\n"
                         "qmtc2.ni $8, vf7\n"
                         "vadd.xyzw vf8, vf5, vf6\n"
                         "vmulx.xyzw vf8, vf8, vf7x\n"
                         "vwaitq\n"
                         "vmulq.w vf10, vf0, Q\n"
                         "vmulx.w vf8, vf10, vf7x\n"
                         "sqc2 vf8, 0x0(%3)\n"
                         : : "r"(a), "r"(b), "f"(0.5f), "r"(model) : "$8", "memory");
#endif
}

static inline void triangleSphere(Vec4 *entry, Vec4 **v, float third)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(4, (char *)(v[0]));
        vu0_load(5, (char *)(v[1]));
        vu0_load(6, (char *)(v[2]));
        { float t_ = (third);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(8) = vu0_bits(g8, 16);
        vu0_add(&VF(7), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), vu0_bc(VF(8), 0));
        vu0_sub(&VF(4), VU0_XYZ, VF(4), VF(7));
        vu0_mul(&VF(4), VU0_XYZ, VF(4), VF(4));
        vu0_add(&VF(4), VU0_X, VF(4), vu0_bc(VF(4), 1));
        vu0_add(&VF(4), VU0_X, VF(4), vu0_bc(VF(4), 2));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(7));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_max(&VF(8), VU0_X, VF(4), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_XYZ, VF(6), VF(7));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), VF(6));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 1));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 2));
        vu0_max(&VF(8), VU0_X, VF(8), vu0_bc(VF(6), 0));
        vu0_mul(&VF(7), VU0_W, VF(0), vu0_bc(VF(8), 0));
        vu0_store((char *)(entry), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf8\n"
                         "vadd.xyz vf7, vf4, vf5\n"
                         "vadd.xyz vf7, vf7, vf6\n"
                         "vmulx.xyz vf7, vf7, vf8x\n"
                         "vsub.xyz vf4, vf4, vf7\n"
                         "vmul.xyz vf4, vf4, vf4\n"
                         "vaddy.x vf4, vf4, vf4y\n"
                         "vaddz.x vf4, vf4, vf4z\n"
                         "vsub.xyz vf5, vf5, vf7\n"
                         "vmul.xyz vf5, vf5, vf5\n"
                         "vaddy.x vf5, vf5, vf5y\n"
                         "vaddz.x vf5, vf5, vf5z\n"
                         "vmaxx.x vf8, vf4, vf5x\n"
                         "vsub.xyz vf6, vf6, vf7\n"
                         "vmul.xyz vf6, vf6, vf6\n"
                         "vaddy.x vf6, vf6, vf6y\n"
                         "vaddz.x vf6, vf6, vf6z\n"
                         "vmaxx.x vf8, vf8, vf6x\n"
                         "vmulx.w vf7, vf0, vf8x\n"
                         "sqc2 vf7, 0x0(%4)\n"
                         : : "r"(v[0]), "r"(v[1]), "r"(v[2]), "f"(third), "r"(entry) : "$8", "memory");
#endif
}

/* The bounding sphere of a plane's three vertices. */
static inline void planeBounds(Vec4 *out, CollisionCaches *shared, CollisionCaches *nodes, Vec4 (*matrices)[4],
    CollisionNode *collisionNodes, int **sharedVertices, CollisionPlane *plane)
{
    Vec4 *v[4];

    func_0009AE78(v, 0, shared, nodes, matrices, collisionNodes, sharedVertices, plane);
    triangleSphere(out, v, 1.0f / 3.0f);
}

static inline float squareRoot(float x)
{
    register float r REGPIN("$f0");
#ifdef TARGET_PC
    {
        r = __builtin_sqrtf(__builtin_fabsf(x));
    }
#else
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
#endif
    return r;
}

#define MAX(a, b) ((a) >= (b) ? (a) : (b))

static int func_0009B6C8(CollisionFinder *set, void *obj, float extra, float margin, Vec4 *p0, Vec4 *p1, Vec4 *center,
    CollisionNodeFilter cbNode, CollisionBoundsFilter cbBound, CollisionSurfaceFilter cbKey, void *user)
{
    Vec4 mid;
    Vec4 midW;
    Vec4 q0;
    Vec4 q1;
    LayoutClass *layout = GetLayoutClass(obj);
    int before;
    CollisionResource *res;
    Vec4 *m15C;
    Vec4 *m15C0;
    Vec4 *m158;
    Vec4 *m164;
    Vec4 *m168;
    CollisionCaches *nodes0;
    CollisionCaches *nodes;
    CollisionCaches *geometry;
    int i;
    int n;
    float scale;
    CollisionWork *model;
    float r;
    CollisionNode *cn;
    float *sc;
    CollisionRuntime *rt;

    if (!layout->enabled || !layout->active)
        return 0;
    sc = layout->scale.f;
    if (sc[0] == 0.0f)
        return 0;
    before = set->count;
    scale = MAX(sc[0], MAX(sc[1], sc[2]));
scaled:
    res = layout->collision->resource;
    model = layout->runtime.work;
    if (model->sphereValid == 0) {
        modelSphere(model, layout->x138, layout->center);
        model->sphereValid = 1;
    }
    r = res->radius * scale + model->sphere.f[3] + margin + extra;
    if (res->radius != 0.0f) {
        if (!(vu0_distSq(&layout->runtime.work->sphere, center) < r * r))
            goto done;
    }
    n = res->nodeCount;
    i = 0;
    rt = &layout->runtime;
    m15C = rt->matrices[0];
    m15C0 = m15C;
    m158 = layout->runtime.localToWorld[0];
    m164 = rt->inverses[0];
    m168 = rt->x14[0];
    nodes = rt->work->nodes;
    geometry = &rt->work->shared;
    nodes0 = nodes;
    cn = res->nodes;
    for (; i < n; i++, cn++, nodes++, m15C += 4, m158 += 4, m164 += 4, m168 += 4) {
        float rad;
        float d0;

        if (cn->vertices == 0)
            continue;
        vu0_apply(&q0, m164, p0);
        vu0_apply(&q1, m168, p1);
        lerp4(&mid, &q0, &q1, 0.5f);
        d0 = vu0_dist3(&mid, &q0);
        vu0_apply(&midW, m158, &mid);
        rad = d0 + extra;
        if (cn->shapeCount != 0) {
            float rr = rad + cn->shapeRadius * scale;
            Vec4 c;

            vu0_scale3(&c, &cn->shapeCenter, scale);
            if (vu0_distSq(&mid, &c) < rr * rr && (cbNode == 0 || PS2_CALL(cbNode, &mid, rr, m15C, m164, user))) {
                if (res->tree != 0) {
                    func_0009AA70(set, nodes, res, cn, m15C, &mid, &midW, layout, rad, scale, obj, i, cbBound,
                        cbKey, user);
                } else {
                    int k = cn->shapeCount;
                    Vec4 *w = &midW;
                    int j = 0;

                    while (k-- != 0) {
                        Vec4 *b = getLayoutClassCollisionIndepSurfBoundary(layout, i, j);
                        int t = (int)(b->f[3] + rad);

                        t = t * t;
                        if (vu0_distSq(b, w) < (float)t) {
                            if (cbBound == 0 || cbBound(b, m15C, user)) {
                                Vec4 *entry = shapePlaneEarly(layout, i, j);
                                float d = planeDistance(entry, w);

                                if (d < 0.0f)
                                    d = -d;
                                if (d < rad) {
                                    int packed = (i << 24) | j | 0x80000000;

                                    if (cbKey != 0) {
                                        register void *u REGPIN("$5") = user;
                                        CollisionReference reference;

                                        reference.object = obj;
                                        reference.packed = packed;
                                        if (!cbKey(&reference, u))
                                            goto nextIndep;
                                    }
                                    EntryCollisionFinder(set, obj, packed);
                                }
                            }
                        }
nextIndep:
                        j++;
                    }
                }
            }
        }
        if (cn->planes.count != 0) {
            float rr = rad + cn->planes.radius * scale;
            Vec4 c;

            vu0_scale3(&c, &cn->planes.center, scale);
            if (vu0_distSq(&mid, &c) < rr * rr && (cbNode == 0 || PS2_CALL(cbNode, &mid, rr, m15C, m164, user))) {
                int unused[4];
                CollisionPlaneList *dl = &cn->planes;
                CollisionNode *cnodes;
                int **vertices;
                int *idx;
                int n2 = dl->count;
                Vec4 *w = &midW;
                CollisionCache *cache = &geometry->bounds;
                int k = 0;
                Vec4 *bp;

                idx = dl->indices;
                cnodes = res->nodes;
                bp = dl->bounds;
                vertices = res->sharedVertices;

                for (; k < n2; k++, bp++, idx++) {
                    int pl = *idx;
                    CollisionPlane *rec = &res->planes[pl];
                    Vec4 *entry = &cache->values[pl];
                    float f;
                    float e;
                    float d;

                    if (cache->flags[pl] == 0) {
                        int t = (int)(bp->f[3] * scale + rad);
                        float dd;
                        Vec4 sb;

                        t = t * t;
                        scale4At(&sb, bp, scale);
                        dd = vu0_distSq(&sb, &mid);
                        if ((float)t < dd)
                            continue;
                        planeBounds(entry, geometry, nodes0, (Vec4 (*)[4])m15C0, cnodes, vertices, rec);
                        EntryModifiedManager(cache, pl);
                    }
                    e = entry->f[3];
                    d = vu0_distSq(entry, w);
                    f = squareRoot(e) + rad;
                    if (d <= f * f) {
                        int packed;

                        if (cbBound != 0 && !cbBound(entry, 0, user))
                            continue;
                        packed = (i << 24) | k;
                        if (cbKey != 0) {
                            register void *u REGPIN("$5") = user;
                            CollisionReference reference;

                            reference.object = obj;
                            reference.packed = packed;
                            if (!cbKey(&reference, u))
                                continue;
                        }
                        EntryCollisionFinder(set, obj, packed);
                    }
                }
            }
        }
    }
done:
    return set->count - before;
}

/* Barycentric s,t of p in the triangle spanned by a and b (inlined GetSTPositionOfVectorPlane). */
static inline void barycentric(float *s, float *t, Vec4 *a, Vec4 *b, Vec4 *p)
{
    float rs;
    float rt;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        float gf2;
        float gf3;
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_load(7, (char *)(p));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(8), VF(6), VF(5));
        vu0_sub(&VF(8), VU0_W, VF(8), VF(8));
        vu0_opmula(VF(8), VF(6));
        vu0_opmsub(&VF(9), VF(6), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rs = (gf2) / (gf3);
        vu0_opmula(VF(8), VF(5));
        vu0_opmsub(&VF(9), VF(5), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rt = (gf2) / (gf3);
    }
#else
    __asm__ __volatile__("lqc2 vf05, 0x0(%2)\n"
                         "lqc2 vf06, 0x0(%3)\n"
                         "lqc2 vf07, 0x0(%4)\n"
                         "vopmula.xyz ACC, vf05, vf06\n"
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
                         "vopmula.xyz ACC, vf08, vf05\n"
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
                         "div.s %1, $f2, $f3\n"
                         : "=f"(rs), "=f"(rt) : "r"(a), "r"(b), "r"(p) : "$2", "$f2", "$f3");
#endif
    *s = rs;
    *t = rt;
}

static inline void lerp3(void *dst, void *a, void *b, float r)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        { float t_ = (r);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(7) = vu0_bits(g8, 16);
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0));
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3));
        vu0_store((char *)(dst), 5);
    }
#else
    __asm__ __volatile__("mfc1 $8, %3\n"
                         "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyz ACC, vf5, vf7x\n"
                         "vmaddw.xyz vf5, vf6, vf8w\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b), "f"(r) : "$8", "memory");
#endif
}

static inline s64 probeSurface(CollisionPoint *res, Vec4 *p, Vec4 *end, void *obj, float *dist)
{
    *dist = 3.40282347e+38f;
    return ClipCollisionDirectCallBackOneObj(res, p, end, obj, 0, 0, func_000AE020, 0);
}

/* func_0009C8C8 with an optional triangle filter, surface check and result callback. s and t are volatile because
 * the Original stores both and tests the registers. The empty asm before the loop gives corners and object their
 * registers. */
static int func_0009C0B0(Vec4 *out, Vec4 *a, Vec4 *b, void *obj, int strict, WaterFilter filter,
    WaterHitCallback post, void *user)
{
    Vec4 pa;
    Vec4 pb;
    Vec4 p;
    CollisionPoint res;
    Vec4 end;
    volatile float bs;
    volatile float bt;
    LayoutClass *layout = GetLayoutClass(obj);
    CollisionResource *judge = layout->collision->resource;
    WaterTriangle *tri = judge->water;
    int i;
    Vec4 *rel = &D_00136F50;
    Vec4 *org = &D_00136F10.origin;
    Vec4 *e1 = &D_00136F10.side1;
    Vec4 *e2 = &D_00136F10.side2;

    vu0_apply(&pa, layout->runtime.inverses, a);
    vu0_apply(&pb, layout->runtime.inverses, b);
    ASM_BARRIER("" : : "r"(org), "r"(obj));
    for (i = 0; i < judge->waterCount; i++, tri++) {
        float x0 = tri->x0;
        float z0 = tri->z0;
        float y;
        e1->v.x = tri->x1 - x0;
        e1->v.z = tri->z1 - z0;
        e2->v.x = tri->x2 - x0;
        e2->v.z = tri->z2 - z0;
        org->v.x = x0;
        org->v.z = z0;
        org[3].v.x = tri->y;
        if (filter != 0 && filter(obj, org, user) == 0)
            continue;
        {
        float lo = pb.v.y;

        y = tri->y;
        if (lo < y && y < pa.v.y) {
            float dist;
            int ok;
            char *r;
            lerp3(&p, &pb, &pa, (y - pa.v.y) / (pb.v.y - pa.v.y));
            rel->v.x = p.v.x - x0;
            rel->v.z = p.v.z - z0;
            barycentric((float *)&bs, (float *)&bt, e1, e2, rel);
            if (bs < -0.00002f || bt < -0.00002f || bs + bt - 1.0f > 0.00002f)
                continue;
            p.v.w = 1.0f;
            vu0_apply(&p, layout->runtime.localToWorld, &p);
            end.q = p.q;
            end.v.y += -1000.0f;
            {
                int id;

                if (probeSurface(&res, &p, &end, obj, &dist) == 0)
                    goto miss;
                id = func_000AE060(GetGeometryPointerCollisionDB(&res));
                if (judge->version < 4) {
                    if (id != tri->ids[0])
                        goto miss;
                    ASM_BARRIER("");
                } else if (judge->waterIds[id] != tri->ids[1]) {
                    goto miss;
                }
                ok = 1;
                dist = p.v.y - res.position.v.y;
                goto check;
            }
        miss:
            ok = 0;
        check:
            if (ok == 0 && strict != 0)
                continue;
            if (post != 0 && PS2_CALL(post, &p, obj, org, user, dist) == 0)
                continue;
            out->q = p.q;
            return 1;
        }
        }
    }
    return 0;
}

/* Finds the water surface triangle the segment a..b crosses and stores the crossing point in *out. */
static inline int isTriangleWater(
    CollisionPoint *res, Vec4 *pend, Vec4 *p, void *obj, CollisionResource *judge, WaterTriangle *tri)
{
    pend->q = p->q;
    pend->v.y += -1000.0f;
    if (ClipCollisionDirectCallBackOneObj(res, p, pend, obj, 0, 0, func_000AE020, 0)) {
        int id = func_000AE060(GetGeometryPointerCollisionDB(res));
        if (judge->version < 4) {
            if (id == tri->ids[0])
                return 1;
        } else {
            if (judge->waterIds[id] == tri->ids[1])
                return 1;
        }
    }
    return 0;
}

/* Finds the water triangle the segment a-b crosses from above and stores the crossing point in *out. The
 * collision under it must carry the triangle's id. */
static int func_0009C508(Vec4 *out, Vec4 *a, Vec4 *b, void *obj)
{
    Vec4 pa;
    Vec4 pb;
    Vec4 p;
    CollisionPoint res;
    Vec4 end;
    struct { float s, t; } __attribute__((aligned(8))) bary;
    LayoutClass *layout = GetLayoutClass(obj);
    CollisionResource *judge = layout->collision->resource;
    WaterTriangle *tri = judge->water;
    int i;
    Vec4 *e0 = &D_00136F10.origin;
    Vec4 *e1 = &D_00136F10.side1;
    Vec4 *e2 = &D_00136F10.side2;
    Vec4 *pt = &D_00136F50;

    vu0_apply(&pa, layout->runtime.inverses, a);
    vu0_apply(&pb, layout->runtime.inverses, b);
    for (i = 0; i < judge->waterCount; i++, tri++) {
        float x0 = tri->x0;
        float z0 = tri->z0;
        float y;
        e1->v.x = tri->x1 - x0;
        e1->v.z = tri->z1 - z0;
        e2->v.x = tri->x2 - x0;
        e2->v.z = tri->z2 - z0;
        e0->v.x = x0;
        e0->v.z = z0;
        e0[3].v.x = tri->y;
        y = tri->y;
        if (pb.v.y < y && y < pa.v.y) {
            int ok;
            lerp3(&p, &pb, &pa, (y - pa.v.y) / (pb.v.y - pa.v.y));
            /* dz is pinned to $f0, so each subtraction overwrites its loaded value as in the Original. */
            { float dx = p.v.x; register float dz REGPIN("$f0") = p.v.z; dx -= x0; dz -= z0; pt->v.x = dx; pt->v.z = dz; }
            barycentric(&bary.s, &bary.t, e1, e2, pt);
            if (bary.s < -0.00002f || bary.t < -0.00002f || bary.s + bary.t - 1.0f > 0.00002f)
                continue;
            p.v.w = 1.0f;
            vu0_apply(&p, layout->runtime.localToWorld, &p);
            ok = isTriangleWater(&res, &end, &p, obj, judge, tri);
            if (ok) {
                out->q = p.q;
                return 1;
            }
        }
    }
    return 0;
}

static inline void probeWater(CollisionPoint *res, Vec4 *pend, Vec4 *p, void *obj)
{
    pend->q = p->q;
    pend->v.y += -1000.0f;
    if (ClipCollisionDirectCallBackOneObj(res, p, pend, obj, 0, 0, func_000AE020, 0))
        func_000AE060(GetGeometryPointerCollisionDB(res));
}

/* Finds the water surface triangle the segment a..b crosses and stores the crossing point in *out. */
static int func_0009C8C8(Vec4 *out, Vec4 *a, Vec4 *b, void *obj)
{
    Vec4 pa;
    Vec4 pb;
    Vec4 p;
    CollisionPoint res;
    Vec4 end;
    float bary[2];
    LayoutClass *layout = GetLayoutClass(obj);
    register CollisionResource *judge REGPIN("$18") = layout->collision->resource;
    WaterTriangle *tri = judge->water;
    int i;
    Vec4 *org = &D_00136F10.origin;
    Vec4 *e1 = &D_00136F10.side1;
    Vec4 *e2 = &D_00136F10.side2;
    Vec4 *rel = &D_00136F50;

    vu0_apply(&pa, layout->runtime.inverses, a);
    vu0_apply(&pb, layout->runtime.inverses, b);
    for (i = 0; i < judge->waterCount; i++, tri++) {
        float x0 = tri->x0;
        float z0 = tri->z0;
        float y;
        e1->v.x = tri->x1 - x0;
        e1->v.z = tri->z1 - z0;
        e2->v.x = tri->x2 - x0;
        e2->v.z = tri->z2 - z0;
        org->v.x = x0;
        org->v.z = z0;
        org[3].v.x = tri->y;
        y = tri->y;
        if (pb.v.y < y && y < pa.v.y) {
            lerp3(&p, &pb, &pa, (y - pa.v.y) / (pb.v.y - pa.v.y));
            rel->v.x = p.v.x - x0;
            rel->v.z = p.v.z - z0;
            barycentric(&bary[0], &bary[1], e1, e2, rel);
            if (bary[0] < -0.00002f || bary[1] < -0.00002f || bary[0] + bary[1] - 1.0f > 0.00002f)
                continue;
            p.v.w = 1.0f;
            vu0_apply(&p, layout->runtime.localToWorld, &p);
            probeWater(&res, &end, &p, obj);
            out->q = p.q;
            return 1;
        }
    }
    return 0;
}

#define LIT(a, b) ((VecLiteral){ (a), 0.0f, (b), 0.0f })

/* barycentric in two asm, for callers that load the vectors apart. */
static inline void barycentricSplit(float *s, float *t, void *a, void *b, void *p)
{
    float rs;
    float rt;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_load(7, (char *)(p));
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "lqc2 vf7, 0x0(%2)\n"
                         : : "r"(a), "r"(b), "r"(p));
#endif
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        float gf2;
        float gf3;
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(8), VF(6), VF(5));
        vu0_sub(&VF(8), VU0_W, VF(8), VF(8));
        vu0_opmula(VF(8), VF(6));
        vu0_opmsub(&VF(9), VF(6), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(5));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rs = (gf2) / (gf3);
        vu0_opmula(VF(8), VF(5));
        vu0_opmsub(&VF(9), VF(5), VF(8));
        vu0_sub(&VF(9), VU0_W, VF(9), VF(9));
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(7));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf2, &t_, 4);
        }
        vu0_add(&VF(10), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(11), VU0_XYZ, VF(9), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(11), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(10), vu0_bc(VF(11), 1));
        vu0_madd(&VF(10), VU0_X, VF(10), vu0_bc(VF(11), 2));
        __builtin_memcpy(g2, &VF(10), 16);
        { int t_ = (int)(g2[0]);
        __builtin_memcpy(&gf3, &t_, 4);
        }
        rt = (gf2) / (gf3);
    }
#else
    __asm__ __volatile__("vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf8, vf6, vf5\n"
                         "vsub.w vf8, vf8, vf8\n"
                         "vopmula.xyz ACC, vf8, vf6\n"
                         "vopmsub.xyz vf9, vf6, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf5\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %0, $f2, $f3\n"
                         "vopmula.xyz ACC, vf8, vf5\n"
                         "vopmsub.xyz vf9, vf5, vf8\n"
                         "vsub.w vf9, vf9, vf9\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf7\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f2\n"
                         "vaddw.x vf10, vf0, vf0w\n"
                         "vmul.xyz vf11, vf9, vf6\n"
                         "vaddax.x ACC, vf0, vf11x\n"
                         "vmadday.x ACC, vf10, vf11y\n"
                         "vmaddz.x vf10, vf10, vf11z\n"
                         "qmfc2.ni $2, vf10\n"
                         "mtc1 $2, $f3\n"
                         "div.s %1, $f2, $f3\n"
                         : "=f"(rs), "=f"(rt) : : "$2", "$f2", "$f3");
#endif
    *s = rs;
    *t = rt;
}

/* Whether the collision under p belongs to this water triangle. */
static inline int isTriangleWaterBelow(Vec4 *p, void *obj, CollisionResource *judge, WaterTriangle *tri)
{
    CollisionPoint res;
    Vec4 end;

    end.q = p->q;
    end.v.y += -1000.0f;
    if (ClipCollisionDirectCallBackOneObj(&res, p, &end, obj, 0, 0, func_000AE020, 0)) {
        int id = func_000AE060(GetGeometryPointerCollisionDB(&res));

        if (judge->version < 4) {
            if (id == tri->ids[0])
                return 1;
        } else {
            if (judge->waterIds[id] == tri->ids[1])
                return 1;
        }
    }
    return 0;
}

/* Finds the water triangle whose outline holds b (in x,z) with b, or else a, below its surface, and stores that end
 * raised to the surface in *out. The collision under a must carry the triangle's id. */
static int func_0009CC10(Vec4 *out, Vec4 *a, Vec4 *b, void *obj)
{
    Vec4 pa;
    Vec4 pb;
    float s;
    float t;
    LayoutClass *layout = GetLayoutClass(obj);
    CollisionResource *judge = layout->collision->resource;
    WaterTriangle *tri = judge->water;
    int i;

    vu0_apply(&pa, layout->runtime.inverses, a);
    vu0_apply(&pb, layout->runtime.inverses, b);
    for (i = 0; i < judge->waterCount; i++, tri++) {
        VecLiteral e1 = { tri->x1 - tri->x0, 0.0f, tri->z1 - tri->z0, 0.0f };
        VecLiteral e2 = { tri->x2 - tri->x0, 0.0f, tri->z2 - tri->z0, 0.0f };
        VecLiteral rel = { pb.v.x - tri->x0, 0.0f, pb.v.z - tri->z0, 0.0f };

        barycentricSplit(&s, &t, &e1, &e2, &rel);
        if (s < -0.00002f || t < -0.00002f || s + t - 1.0f > 0.00002f)
            continue;
        if (pb.v.y < tri->y) {
            if (isTriangleWaterBelow(a, obj, judge, tri)) {
                out->v.x = pb.v.x;
                out->v.y = tri->y;
                out->v.z = pb.v.z;
                out->v.w = 1.0f;
                vu0_apply(out, layout->runtime.localToWorld, out);
                return 1;
            }
        }
        if (pa.v.y < tri->y) {
            if (isTriangleWaterBelow(a, obj, judge, tri)) {
                out->v.x = pa.v.x;
                out->v.y = tri->y;
                out->v.z = pa.v.z;
                out->v.w = 1.0f;
                vu0_apply(out, layout->runtime.localToWorld, out);
                return 1;
            }
        }
    }
    return 0;
}

static inline float distSqXZ(void *a, void *b)
{
    float r;
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        vu0_load(5, (char *)(a));
        vu0_load(6, (char *)(b));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_mul(&VF(7), 5, VF(7), VF(7));
        vu0_add(&VF(7), VU0_X, VF(7), vu0_bc(VF(7), 2));
        __builtin_memcpy(g2, &VF(7), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((r) + 0) d_; __builtin_memcpy(&d_, &t_, 4); r = d_; }
        }
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r) : "r"(a), "r"(b) : "$2");
#endif
    return r;
}

/* Drops a ray from top onto obj's surfaces. Unless it meets this water within res->hi, the water at height y is
 * recorded. */
static inline void recordWater(void *obj, Vec4 *top, float y, WaterSearch *res)
{
    CollisionPoint hit;
    Vec4 end;
    CollisionResource *judge = GetLayoutClass(obj)->collision->resource;
    unsigned short *ids = judge->water->ids;
    float h;
    int ok;

    end.q = top->q;
    end.v.y += -1000.0f;
    h = 3.40282347e+38f;
    if (ClipCollisionDirectCallBackOneObj(&hit, top, &end, obj, 0, 0, func_000AE020, 0)) {
        int id = func_000AE060(GetGeometryPointerCollisionDB(&hit));

        if (!(judge->version < 4 ? id == ids[0] : judge->waterIds[id] == ids[1]))
            goto miss;
        ok = 1;
        h = top->v.y - hit.position.v.y;
    } else {
    miss:
        ok = 0;
    }
    if (ok == 0 || res->depth <= h) {
        res->height = y;
        res->found = 1;
    }
}

/* Clip callback for IsWaterSurfaceExistAround: for one water surface triangle near the probe, drops a ray from the
 * triangle's centre and records the triangle's height when it is the closest one found so far. The squared-distance
 * asms hardcode $2 and their own mtc1 like the Original. */
static int func_0009D0B0(void *obj, WaterCorners *tri, WaterSearch *res)
{
    LayoutClass *layout = GetLayoutClass(obj);
    Vec4 p;
    Vec4 c;
    Vec4 e[3];
    Vec4 q;
    Vec4 top;
    float y;
    float r;
    float d;
    int i;

    c.v.x = 0.0f;
    c.v.y = tri->y;
    c.v.z = 0.0f;
    c.v.w = 1.0f;
    p = c;
    vu0_apply(&p, layout->runtime.localToWorld, &p);
    y = p.v.y;
    if (y < res->height) {
        memset(&c, 0, sizeof(c));
        r = 0.0f;
        c.v.w = 1.0f;
        e[0].q = tri->origin.q;
        vu0_add3(&e[1], &tri->origin, &tri->side1);
        vu0_add3(&e[2], &tri->origin, &tri->side2);
        for (i = 0; i < 3; i++)
            vu0_add3(&c, &c, &e[i]);
        vu0_mulBy3(&c, 0.33333332f);
        for (i = 0; i < 3; i++) {
            d = vu0_distSq(&c, &e[i]);
            if (r < d)
                r = d;
        }
        r = res->radius + squareRoot(r);
        r *= r;
        vu0_apply(&q, layout->runtime.inverses, &res->position);
        if (distSqXZ(&q, &c) <= r) {
            top.q = c.q;
            top.v.y = tri->y;
            vu0_apply(&top, layout->runtime.localToWorld, &top);
            recordWater(obj, &top, y, res);
        }
    }
    return 0;
}

/* Corners after and before each one. How gcc loads from these tables depends on where it stores their names in memory,
   so an unrelated edit above or in the header can break func_000A2B30, GetCollisionEdgePointerVertexPoint3 and
   GetCollisionDBEdgeVertexPoint3. If it does, give nextVertex a name of another length. */
static const int nextVertex[3] = {1, 2, 0};
static const int previousVertex[3] = {2, 0, 1};

/* Adds the surfaces of every member of the group near the segment a-b to the finder, until it is full. If the
 * finder has a limit, a script character that adds more surfaces than that gets all of them taken out again. */
static inline void addGroup(CollisionFinder *finder, void *group, Vec4 *a, Vec4 *b, float margin,
    CollisionObjectFilter filter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user)
{
    Vec4 center;
    float radius;
    int limit;

    limit = finder->limit;
    radius = 0;
    func_000ADFC8(&center, &radius, a, b);
    if (limit < 0) {
        void **it;
        void *member = 0;

        for (it = isysGroupForFirst(group, 0); it != 0; it = isysGroupForNext(it, 0)) {
            member = *it;
            if (finder->count >= finder->capacity)
                break;
            if (filter == 0 || filter(member, user) != 0)
                func_0009B6C8(finder, member, margin, radius, a, b, &center, nodeFilter, boundsFilter, surfaceFilter,
                    user);
        }
        if (member != 0)
            isysGroupForExit(member, 0);
    } else {
        void **it = isysGroupForFirst(group, 0);
        void *member = 0;

        if (it != 0) {
            do {
                member = *it;
                if (filter == 0 || filter(member, user) != 0) {
                    int before = finder->count < finder->capacity ? finder->count : -1;
                    int added = func_0009B6C8(finder, member, margin, radius, a, b, &center, nodeFilter, boundsFilter,
                        surfaceFilter, user);

                    if (limit < added && GetScriptCharacterClass(member) != 0) {
                        int count = finder->count;
                        int i = before;
                        int n = 0;
                        int end = finder->capacity < count ? finder->capacity : count;

                        if (added > 0 && before < end) {
                            do {
                                DeleteCollisionFinder(finder, i);
                                i++;
                                n++;
                            } while (n < added && i < end);
                        }
                        finder->count = before;
                    }
                }
                it = isysGroupForNext(it, 0);
            } while (it != 0);
        }
        if (member != 0)
            isysGroupForExit(member, 0);
    }
}

/* GetCollisionDB without the flush, passing user to the filters. */
void AddCollisionDB(CollisionFinder *finder, void *group, void *user, Vec4 *a, Vec4 *b, float margin)
{
    addGroup(finder, group, a, b, margin, func_000AE170, 0, 0, 0, user);
}

/* Fills the finder with the surfaces of a group near the segment a-b. */
void GetCollisionDB(CollisionFinder *finder, void *group, float margin, int unused, Vec4 *a, Vec4 *b)
{
    FlushCollisionFinder(finder);
    addGroup(finder, group, a, b, margin, func_000AE170, 0, 0, 0, 0);
}

/* Moves pos with the collision plane entry names: straight by the node's matrix for a direct entry, else by how far
 * the plane's vertex nearest to pos moved (a vertex shared by several nodes is the sum of its parts). last picks
 * the runtime's first matrix set instead of the second. Returns the nearest vertex's number, or -1 for a direct
 * entry. */
static int func_0009D8F8(Vec4 *out, CollisionReference *entry, Vec4 *pos, int last)
{
    unsigned int id = ((CollisionReference *)entry)->packed;
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    LayoutClass *lc = GetLayoutClass(entry->object);
    int best = -1;
    Vec4 (*mats)[4];

    if (last)
        mats = lc->runtime.x18;
    else
        mats = lc->runtime.x1C;
    if (((CollisionReference *)entry)->packed & 0x80000000) {
        vu0_apply(out, mats[node], pos);
    } else {
        int vn;
        Vec4 **e;
        struct { Vec4 from; Vec4 to; Vec4 *v[3]; } w;
        Vec4 t;
        Vec4 move;
        CollisionRuntime *rt = &lc->runtime;
        CollisionResource *resource = lc->collision->resource;
        CollisionPlane *p = &resource->planes[resource->nodes[node].planes.indices[plane]];
        float min;
        float d;

        best = 0;
        func_0009AE78(
            w.v, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes, resource->sharedVertices, p);
        min = vu0_distSq(pos, w.v[0]);
        d = vu0_distSq(pos, w.v[1]);
        if (d < min) {
            best = 1;
            min = d;
        }
        d = vu0_distSq(pos, w.v[2]);
        if (d < min)
            best = 2;
        vn = p->v[best].node;
        e = (Vec4 **)&w + best;
        w.from.q = e[8]->q; /* w.v[best] */
        if (vn != -1) {
            vu0_apply(&w.to, mats[vn], &w.from);
        } else {
            CollisionNode *cnodes = resource->nodes;
            CollisionCaches *nodes = rt->work->nodes;
            Vec4 (*cur)[4] = rt->matrices;
            int *list = resource->sharedVertices[p->v[best].index];
            VertexRef *r = (VertexRef *)(list + 1);
            int n = list[0];

            vu0_clear(&w.to);
            while (n--) {
                vn = r->node;
                vu0_apply(&t, mats[vn], nodeVertex(nodes, cnodes, cur, vn, r->index));
                vu0_add3(&w.to, &w.to, &t);
                r++;
            }
        }
        vu0_sub3(&move, &w.to, &w.from);
        vu0_add3(out, pos, &move);
    }
    return best;
}

static inline int attributeIndex(CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
    if (reference->packed & 0x80000000) {
        CollisionNode *node = &resource->nodes[nodeIndex];
        if (node->packedShapes != 0)
            return ((PackedShape *)node->shapes)[shapeIndex].attribute;
        return ((FullShape *)node->shapes)[shapeIndex].attribute;
    }
    return resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].attribute;
}

/* A surface's attribute. */
static inline CollisionAttribute *surfaceAttribute(CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
    int index = attributeIndex(reference);
    return &resource->attributes[index];
}

/* Walks every shape and plane of a layout object's collision resource and returns 1 when judge accepts one's
 * attribute. */
int GetLayoutObjCollisionDBWithTargetAttributeJudgeFunc(CollisionReference *ref, void *obj0, int (*judge)(void *))
{
    /* Pinned: gcc otherwise gives obj $s6 and the attribute resource $s5, the reverse of the Original. */
    register void *obj REGPIN("$21") = obj0;
    LayoutClass *lc;
    CollisionResource *res;
    CollisionNode *node;
    int count, n, i, m;

    lc = GetLayoutClass(obj);
    if (lc != 0) {
    res = lc->collision->resource;
    if (res != 0) {
    count = res->nodeCount;
    node = res->nodes;
    for (n = 0; n < count; n++, node++) {
        m = node->shapeCount;
        for (i = 0; i < m; i++) {
            ref->object = obj;
            ref->packed = (n << 24) | i | 0x80000000;
            if (judge(surfaceAttribute(ref)))
                return 1;
        }
        m = node->planes.count;
        for (i = 0; i < m; i++) {
            ref->packed = (n << 24) | i;
            ref->object = obj;
            if (judge(surfaceAttribute(ref)))
                return 1;
        }
    }
    }}
    return 0;
}

/* The moved bounding sphere of a shape, cached: decoded from four shorts by the node's dequant or read as a vector,
 * moved by the node's matrix, with the radius scaled. The unpacked shorts go through a function-level vector, which
 * keeps the Original's store and copy order. The empty asm and the pins of src ($a3) and the bounds pointer ($v0)
 * give the Original's registers. */
Vec4 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *layout, int node, int idx)
{
    CollisionCache *cache;
    Vec4 *out;
    CollisionNode *cn;
    register Vec4 *src REGPIN("$7");
    Vec4 dec;
    Vec4 tmp;
    float w;
    Dequant *dq;
    Vec4 dv;

    cache = &layout->runtime.work->nodes[node].bounds;
    out = &cache->values[idx];
    if (cache->flags[idx] != 0) {
        return out;
    }
    {
        cn = &layout->collision->resource->nodes[node];
        if (cn->packedVertices) {
            short *sh = ((short (*)[4])cn->shapeBounds)[idx];
            ASM_BARRIER("" : "+r"(idx));

            dv.iv.x = sh[0];
            dv.iv.y = sh[1];
            dv.iv.z = sh[2];
            dv.iv.w = (unsigned short)sh[3];
            tmp.iv = dv.iv;
            dq = cn->dequant;
            tmp.iv.w >>= 1;
            loadShorts(&tmp);
            dequant(&dec, dq);
            src = &dec;
        } else {
            { register Vec4 *sh REGPIN("$2") = (Vec4 *)cn->shapeBounds; src = sh + idx; }
        }
        w = src->f[3] * layout->scale.v.w;
        { Vec4 (*mb)[4] = layout->runtime.matrices; int mo = node << 6;
        tmp.q = src->q;
        tmp.f[3] = 1.0f;
#ifdef TARGET_PC
        {
            vu0_load(8, (char *)(&tmp));
            vu0_load(14, (char *)((Vec4 *)(mo + (int)mb)));
            vu0_load(15, (char *)((Vec4 *)(mo + (int)mb)) + 0x10);
            vu0_load(16, (char *)((Vec4 *)(mo + (int)mb)) + 0x20);
            vu0_load(17, (char *)((Vec4 *)(mo + (int)mb)) + 0x30);
            vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
            vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
            vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
            vu0_store((char *)(out), 10);
        }
#else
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
                             : : "r"(out), "r"((Vec4 *)(mo + (int)mb)), "r"(&tmp) : "memory");
#endif
        }
        out->f[3] = w;
        EntryModifiedManager(cache, idx);
    }
    return out;
}

void GetCollisionDBSurfBoundary(Vec4 *out, CollisionReference *reference)
{
    unsigned int packed = reference->packed;
    int nodeIndex = (packed >> 24) & 0x7F;
    int shapeIndex = packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        out->q = getLayoutClassCollisionIndepSurfBoundary(layout, nodeIndex, shapeIndex)->q;
        out->f[3] = out->f[3] * out->f[3];
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionCache *cache = &layout->runtime.work->shared.bounds;
        int plane = resource->nodes[nodeIndex].planes.indices[shapeIndex];
        Vec4 *entry = &cache->values[plane];

        if (cache->flags[plane] == 0) {
            Vec4 *v[4];
            float third;
            CollisionRuntime *rt = &layout->runtime;

            func_0009AE78(v, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                          resource->sharedVertices, &resource->planes[plane]);
            triangleSphere(entry, v, 1.0f / 3.0f);
            EntryModifiedManager(cache, plane);
        }
        out->q = entry->q;
    }
}

static Vec4 *func_0009E2D8(Vec4 *out, LayoutClass *layout, int plane)
{
    Vec4 dir;
    Vec4 *v2[4];
    VertexRef aux2[4];
    CollisionCache *cache;
    CollisionCache *cache2;
    Vec4 *surf;
    Vec4 *entry;
    Vec4 *pos;

    cache = &layout->runtime.work->shared.bounds;
    entry = &cache->values[plane];
    if (cache->flags[plane] != 0) {
        surf = entry;
    } else {
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;
        Vec4 **v = (Vec4 **)&dir;
        float third;

        func_0009AE78(v, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
        triangleSphere(entry, v, 1.0f / 3.0f);
        EntryModifiedManager(cache, plane);
        surf = entry;
    }
    pos = func_0009B408(layout, plane);
    cache2 = &layout->runtime.work->shared.planes;
    entry = &cache2->values[plane];
    if (cache2->flags[plane] == 0) {
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v2, aux2, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
        computePlane(entry, v2);
        EntryModifiedManager(cache2, plane);
    }
    vu0_sub3(&dir, surf, pos);
    vu0_normalize3(&dir, &dir);
    GetQuaternionByAxisDirZY(out, &dir, entry);
    return pos;
}

static inline void triangleSphereAsm(void *a0, void *a1, void *a2, void *a3, float f0)
{
#ifdef TARGET_PC
    {
        int g8[4] = {0};
        vu0_load(4, (char *)(a1));
        vu0_load(5, (char *)(a2));
        vu0_load(6, (char *)(a3));
        { float t_ = (f0);
        __builtin_memcpy(g8, &t_, 4);
        }
        VF(8) = vu0_bits(g8, 16);
        vu0_add(&VF(7), VU0_XYZ, VF(4), VF(5));
        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(6));
        vu0_mul(&VF(7), VU0_XYZ, VF(7), vu0_bc(VF(8), 0));
        vu0_sub(&VF(4), VU0_XYZ, VF(4), VF(7));
        vu0_mul(&VF(4), VU0_XYZ, VF(4), VF(4));
        vu0_add(&VF(4), VU0_X, VF(4), vu0_bc(VF(4), 1));
        vu0_add(&VF(4), VU0_X, VF(4), vu0_bc(VF(4), 2));
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(7));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(5));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1));
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2));
        vu0_max(&VF(8), VU0_X, VF(4), vu0_bc(VF(5), 0));
        vu0_sub(&VF(6), VU0_XYZ, VF(6), VF(7));
        vu0_mul(&VF(6), VU0_XYZ, VF(6), VF(6));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 1));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(6), 2));
        vu0_max(&VF(8), VU0_X, VF(8), vu0_bc(VF(6), 0));
        vu0_mul(&VF(7), VU0_W, VF(0), vu0_bc(VF(8), 0));
        vu0_store((char *)(a0), 7);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf4, 0x0(%0)\n"
        "lqc2 vf5, 0x0(%1)\n"
        "lqc2 vf6, 0x0(%2)\n"
        "mfc1 $8, %3\n"
        "qmtc2.ni $8, vf8\n"
        "vadd.xyz vf7, vf4, vf5\n"
        "vadd.xyz vf7, vf7, vf6\n"
        "vmulx.xyz vf7, vf7, vf8x\n"
        "vsub.xyz vf4, vf4, vf7\n"
        "vmul.xyz vf4, vf4, vf4\n"
        "vaddy.x vf4, vf4, vf4y\n"
        "vaddz.x vf4, vf4, vf4z\n"
        "vsub.xyz vf5, vf5, vf7\n"
        "vmul.xyz vf5, vf5, vf5\n"
        "vaddy.x vf5, vf5, vf5y\n"
        "vaddz.x vf5, vf5, vf5z\n"
        "vmaxx.x vf8, vf4, vf5x\n"
        "vsub.xyz vf6, vf6, vf7\n"
        "vmul.xyz vf6, vf6, vf6\n"
        "vaddy.x vf6, vf6, vf6y\n"
        "vaddz.x vf6, vf6, vf6z\n"
        "vmaxx.x vf8, vf8, vf6x\n"
        "vmulx.w vf7, vf0, vf8x\n"
        "sqc2 vf7, 0x0(%4)\n"
        ".set reorder\n"
        : : "r"(a1), "r"(a2), "r"(a3), "f"(f0), "r"(a0) : "memory", "$8");
#endif
}

static inline Vec4 *planeSphere(LayoutClass *layout, int plane)
{
    CollisionCache *cache = &layout->runtime.work->shared.bounds;
    Vec4 *entry = &cache->values[plane];

    if (cache->flags[plane] != 0)
        return entry;
    {
        Vec4 *v[4];
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
        triangleSphere(entry, v, 1.0f / 3.0f);
        EntryModifiedManager(cache, plane);
    }
    return entry;
}

/* The plane of a plane, returning early when it is cached. */
static inline Vec4 *planePlaneEarly(LayoutClass *layout, int plane)
{
    CollisionCache *cache = &layout->runtime.work->shared.planes;
    Vec4 *entry = &cache->values[plane];

    if (cache->flags[plane] != 0)
        return entry;
    {
        Vec4 *v[4];
        VertexRef aux[4];
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v, aux, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
        computePlane(entry, v);
        EntryModifiedManager(cache, plane);
    }
    return entry;
}

/* The orientation of a surface: z along its normal, y towards its first corner from its centre. */
void GetCollisionDBPlaneNormalZQuaternion(Vec4 *out, CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 dir;
    Vec4 *surf;
    Vec4 *pos;
    Vec4 *normal;

    if (reference->packed & 0x80000000) {
        surf = getLayoutClassCollisionIndepSurfBoundary(layout, nodeIndex, shapeIndex);
        pos = func_00099EC8(layout, nodeIndex, shapeIndex);
        normal = shapePlaneEarly(layout, nodeIndex, shapeIndex);
    } else {
        nodeIndex = layout->collision->resource->nodes[nodeIndex].planes.indices[shapeIndex];

        surf = planeSphere(layout, nodeIndex);
        pos = func_0009B408(layout, nodeIndex);
        normal = planePlaneEarly(layout, nodeIndex);
    }
    vu0_sub3(&dir, surf, pos);
    GetPlaneFittingVector(&dir, normal, &dir);
    vu0_normalize3(&dir, &dir);
    GetQuaternionByAxisDirZY(out, normal, &dir);
}

static inline void planeVertices(Vec4 **out, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex,
                                 int shapeIndex)
{
    CollisionWork *model = runtime->work;
    func_0009AE78(out, 0, &model->shared, model->nodes, runtime->matrices,
        resource->nodes, resource->sharedVertices,
        &resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]]);
}

static inline void edgePoints(Vec4 **out, CollisionEdgeReference *reference)
{
    Vec4 *vertices[4];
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
    out[1] = vertices[nextVertex[edge]];
}

void GetCollisionEdgeHangQuaternion(void *out, CollisionEdgeReference *reference, int flip)
{
    Vec4 *pair[2];
    float dir[4] __attribute__((aligned(16)));
    float cross[4] __attribute__((aligned(16)));
    edgePoints(pair, reference);
    vu0_sub3(dir, pair[1], pair[0]);
    dir[1] = 0;
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(dir));
        vu0_load(6, (char *)(&YUnitVector));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(7), VF(6), VF(5));
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7));
        vu0_store((char *)(cross), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vopmula.xyz ACC, vf5, vf6\n"
                         "vopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(dir), "r"(&YUnitVector), "r"(cross) : "memory");
#endif
    if (flip != 0) {
        vu0_mulBy3(cross, -1.0f);
    }
    vu0_normalize3(cross, cross);
    GetYRotQuaternionFromDir(out, cross, dir);
}

static inline Vec4 *planePlane(LayoutClass *layout, int plane)
{
    CollisionCache *cache = &layout->runtime.work->shared.planes;
    Vec4 *entry = &cache->values[plane];

    if (cache->flags[plane] == 0) {
        Vec4 *v[4];
        VertexRef aux[4];
        CollisionRuntime *rt = &layout->runtime;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(v, aux, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
        computePlane(entry, v);
        /* Stand-in: one more use of entry gives it $s0 and the node index $s1, as in the Original. */
        ASM_BARRIER("" : : "r"(entry));
        EntryModifiedManager(cache, plane);
    }
    return entry;
}

/* The plane of a shape, with one return. The empty asm weighs entry for its register. */
static inline Vec4 *shapePlane(LayoutClass *layout, int node, int shape)
{
    CollisionCache *cache = &layout->runtime.work->nodes[node].planes;
    Vec4 *entry = &cache->values[shape];

    if (cache->flags[shape] == 0) {
        Vec4 *v[4];
        int aux[4];

        func_000999E0(v, aux, layout, node, shape);
        computePlane(entry, v);
        ASM_BARRIER("" : : "r"(entry), "r"(entry));
        EntryModifiedManager(cache, shape);
    }
    return entry;
}

#ifdef TARGET_PC
#define CROSS(dst, a, b)                                                                                               \
    do { \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_opmula(VF(5), VF(6)); \
        vu0_opmsub(&VF(7), VF(6), VF(5)); \
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7)); \
        vu0_store((char *)(dst), 7); \
    } while (0)
#else
#define CROSS(dst, a, b)                                                                                               \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                                                         \
                         "lqc2 vf6, 0x0(%2)\n"                                                                         \
                         "vopmula.xyz ACC, vf5, vf6\n"                                                                 \
                         "vopmsub.xyz vf7, vf6, vf5\n"                                                                 \
                         "vsub.w vf7, vf7, vf7\n"                                                                      \
                         "sqc2 vf7, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(dst), "r"(a), "r"(b), "r"(dst)                                                                           \
        : "memory")
#endif

#ifdef TARGET_PC
#define NORMALIZE(v)                                                                                                   \
    do { \
        vu0_load(5, (char *)(v)); \
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5)); \
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0)); \
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1)); \
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2)); \
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]); \
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg()); \
        vu0_store((char *)(v), 5); \
    } while (0)
#else
#define NORMALIZE(v)                                                                                                   \
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"                                                                         \
                         "vmul.xyz vf7, vf5, vf5\n"                                                                    \
                         "vmulax.w ACC, vf0, vf7x\n"                                                                   \
                         "vmadday.w ACC, vf0, vf7y\n"                                                                  \
                         "vmaddz.w vf7, vf0, vf7z\n"                                                                   \
                         "vrsqrt Q, vf0w, vf7w\n"                                                                      \
                         "vwaitq\n"                                                                                    \
                         "vmulq.xyz vf5, vf5, Q\n"                                                                     \
                         "sqc2 vf5, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(v)                                                                                                       \
        : "memory")
#endif

#ifdef TARGET_PC
#define PLANE_D(n, p)                                                                                                  \
    do { \
        vu0_load(4, (char *)(n)); \
        vu0_load(5, (char *)(p)); \
        vu0_mul(&VF(5), VU0_XYZ, VF(4), VF(5)); \
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 1)); \
        vu0_add(&VF(5), VU0_X, VF(5), vu0_bc(VF(5), 2)); \
        vu0_sub(&VF(6), VU0_XYZW, VF(0), vu0_bc(VF(0), 3)); \
        vu0_sub(&VF(4), VU0_W, VF(6), vu0_bc(VF(5), 0)); \
        vu0_store((char *)(n), 4); \
    } while (0)
#else
#define PLANE_D(n, p)                                                                                                  \
    __asm__ __volatile__("lqc2 vf4, 0x0(%0)\n"                                                                         \
                         "lqc2 vf5, 0x0(%1)\n"                                                                         \
                         "vmul.xyz vf5, vf4, vf5\n"                                                                    \
                         "vaddy.x vf5, vf5, vf5y\n"                                                                    \
                         "vaddz.x vf5, vf5, vf5z\n"                                                                    \
                         "vsubw.xyzw vf6, vf0, vf0w\n"                                                                 \
                         "vsubx.w vf4, vf6, vf5x\n"                                                                    \
                         "sqc2 vf4, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(n), "r"(p), "r"(n)                                                                                       \
        : "memory")
#endif

#ifdef TARGET_PC
#define SUB(dst, a, b)                                                                                                 \
    do { \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_sub(&VF(5), VU0_XYZ, VF(5), VF(6)); \
        vu0_store((char *)(dst), 5); \
    } while (0)
#else
#define SUB(dst, a, b)                                                                                                 \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                                                         \
                         "lqc2 vf6, 0x0(%2)\n"                                                                         \
                         "vsub.xyz vf5, vf5, vf6\n"                                                                    \
                         "sqc2 vf5, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(dst), "r"(a), "r"(b)                                                                                     \
        : "memory")
#endif

static inline Vec4 *surfacePlane(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        return shapePlaneEarly(layout, nodeIndex, shapeIndex);
    } else {
        /* The plane index reuses nodeIndex, as in the Original's registers. */
        nodeIndex = layout->collision->resource->nodes[nodeIndex].planes.indices[shapeIndex];
        return planePlane(layout, nodeIndex);
    }
}

/* Builds the vertical plane through an edge: takes the edge's two points and the surface's third, rejects edges
 * steeper than the limit against the stabilised surface normal, then crosses the edge direction with the Y axis and
 * refits the plane through the third point. The cross product names its output twice. */
int GetCollisionEdgePointerGlobalVerticalPlane(
    Vec4 **pts, Vec4 *outDir, Vec4 *outPlane, CollisionEdgeReference *reference)
{
    Vec4 *vertices[4];
    Vec4 b;
    Vec4 a;
    Vec4 *third;
    Vec4 *n;
    {
        int shapeIndex = reference->packed & 0xFFFFFF;
        int nodeIndex = (reference->packed >> 24) & 0x7F;
        int edge;
        LayoutClass *layout = GetLayoutClass(reference->object);
        if (reference->packed & 0x80000000) {
            func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
        } else {
            planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
        }
        edge = reference->edge;
        {
            int e2 = nextVertex[edge];
            int e3 = nextVertex[e2];
            pts[0] = vertices[edge];
            pts[1] = vertices[e2];
            third = vertices[e3];
        }
    }
    n = surfacePlane((CollisionReference *)reference);

    iosGetStabXZVector(&a, n);
    CompletePlaneD(&a, pts[0]);
    GetPlaneFittingPoint(&b, &a, pts[1]);
    {
        Vec4 c;
        float xz;
        vu0_sub3(&c, pts[0], &b);
        xz = c.f[0] * c.f[0] + c.f[2] * c.f[2];
        if (xz < 0.009999998f)
            return 0;
        if (31.36f < c.f[1] * c.f[1] / xz) {
            ASM_BARRIER("");
            return 0;
        }
    }
    {
        Vec4 *p0 = pts[0];
        Vec4 *p1 = pts[1];
        vu0_sub3(outDir, p1, p0);
        CROSS(outPlane, outDir, &YUnitVector);
        PLANE_D(outPlane, p0);
        GetPlaneFittingPointForUnnormalizedPlane(&b, outPlane, third);
        vu0_sub3(&a, &b, p0);
        CROSS(outPlane, outDir, &a);
        vu0_normalize3(outPlane, outPlane);
        PLANE_D(outPlane, p0);
    }
    return 1;
}

#ifdef TARGET_PC
#define CROSS(dst, a, b)                                                                                               \
    do { \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_opmula(VF(5), VF(6)); \
        vu0_opmsub(&VF(7), VF(6), VF(5)); \
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7)); \
        vu0_store((char *)(dst), 7); \
    } while (0)
#else
#define CROSS(dst, a, b)                                                                                               \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                                                         \
                         "lqc2 vf6, 0x0(%2)\n"                                                                         \
                         "vopmula.xyz ACC, vf5, vf6\n"                                                                 \
                         "vopmsub.xyz vf7, vf6, vf5\n"                                                                 \
                         "vsub.w vf7, vf7, vf7\n"                                                                      \
                         "sqc2 vf7, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(dst), "r"(a), "r"(b)                                                                                     \
        : "memory")
#endif

#ifdef TARGET_PC
#define SCALE(dst, src, k)                                                                                             \
    do { \
        vu0_load(5, (char *)(src)); \
        { __typeof__((k) + 0) t_ = (k); VF(6) = vu0_bits(&t_, sizeof(t_)); } \
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0)); \
        vu0_store((char *)(dst), 5); \
    } while (0)
#else
#define SCALE(dst, src, k)                                                                                             \
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"                                                                         \
                         "qmtc2.ni %2, vf6\n"                                                                          \
                         "vmulx.xyz vf5, vf5, vf6x\n"                                                                  \
                         "sqc2 vf5, 0x0(%0)\n"                                                                         \
        :                                                                                                              \
        : "r"(dst), "r"(src), "r"(k)                                                                                   \
        : "memory")
#endif

/* Builds the horizontal and vertical planes through an edge: rejects near-horizontal surfaces, then crosses the
 * edge direction with the surface normal and with the Y axis. The plane-distance macro names its output twice. */
int GetCollisionEdgePointerHVPlane(
    Vec4 *outH, Vec4 *outDir, Vec4 *outBack, Vec4 *outV, CollisionEdgeReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 *plane;
    if (reference->packed & 0x80000000) {
        plane = shapePlane(layout, nodeIndex, shapeIndex);
    } else {
        nodeIndex = layout->collision->resource->nodes[nodeIndex].planes.indices[shapeIndex];
        plane = planePlane(layout, nodeIndex);
    }
    {
    Vec4 *pts[4];
    Vec4 normal;
    Vec4 dir;
    Vec4 h;
    Vec4 v;
    int sign;
    Vec4 *p0, *p1;

    {
        Vec4 *n = plane;
        float y = n->f[1];
        if (y < 0.0f ? y < -0.95f : 0.95f < y)
            return 0;
    }
    sign = 1;
    if (GetCollisionEdgePointerGlobalVerticalPlane(pts, &normal, &dir, reference) == 0)
        return 0;
    p0 = pts[0];
    p1 = pts[1];
    if (outDir != 0)
        outDir->q = dir.q;
    CROSS(&h, &normal, &dir);
    vu0_normalize3(&h, &h);
    if (h.f[1] < 0.0f)
        sign = -1;
    if (outH != 0) {
        outH->q = h.q;
        PLANE_D(outH, p0);
    }
    CROSS(&v, &YUnitVector, &dir);
    vu0_normalize3(&v, &v);
    if (outV != 0) {
        outV->q = v.q;
        PLANE_D(outV, p1);
    }
    if (outBack != 0) {
        vu0_scale3(outBack, &v, -1.0f);
        PLANE_D(outBack, p0);
    }
    return sign;
    }
}

static inline PackedEdge *shapeEdges(CollisionReference *entry)
{
    unsigned int id = entry->packed;
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(entry->object)->collision->resource;
    CollisionNode *cn = &resource->nodes[node];

    return ((PackedShape *)cn->shapes)[plane].edges;
}

static inline FullEdge *surfaceEdges(CollisionReference *entry)
{
    unsigned int id = entry->packed;
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(entry->object)->collision->resource;

    if ((int)entry->packed < 0) {
        CollisionNode *cn = &resource->nodes[node];

        return ((FullShape *)cn->shapes)[plane].edges;
    }
    return resource->planes[resource->nodes[node].planes.indices[plane]].edges;
}

static inline int nextPacked(CollisionReference *out, void *object, PackedEdge *edge)
{
    if (edge->attribute & 0x8000)
        return 0;
    out->object = object;
    out->packed = edge->shape | 0x80000000;
    return 1;
}

static inline int nextFull(CollisionReference *out, void *object, FullEdge *edge)
{
    int shape = edge->shape;
    int node;

    if (shape == -1)
        return 0;
    out->object = object;
    node = edge->node;
    if (node & 0x80000000)
        out->packed = (node << 24) | (shape | 0x80000000);
    else
        out->packed = (node << 24) | shape;
    return 1;
}

/* The surface on the other side of an edge: writes the neighbour across the edge's side of its triangle to next and
 * returns whether there is one. The structs are those of GetCollisionDBEdgeInfoNext3. */
int GetCollisionEdgePointerOtherSideDBData(CollisionReference *next, CollisionEdgeReference *edge)
{
    int node = NODE_BYTE(edge) & 0x7F;
    LayoutClass *layout = GetLayoutClass(edge->object);
    CollisionNode *cn = &layout->collision->resource->nodes[node];

    if (cn->packedShapes) {
        if (!nextPacked(next, edge->object, &shapeEdges((CollisionReference *)edge)[edge->edge]))
            return 0;
    } else {
        if (!nextFull(next, edge->object, &surfaceEdges((CollisionReference *)edge)[edge->edge]))
            return 0;
    }
    return 1;
}

/* Lists the edges leading out of a collision entry's triangle: for each of its three sides, either the side itself
 * when it has an attribute, or, when it is shared with a neighbour, the neighbour's sides that have one. Returns
 * how many were written to info. A node keeps its triangles as 20-byte shapes with short indices, or as planes and
 * 52-byte shapes. */
int GetCollisionDBEdgeInfoNext3(CollisionEdge *info, CollisionReference *entry)
{
    int node = NODE_BYTE(entry) & 0x7F;
    LayoutClass *layout = GetLayoutClass(entry->object);
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    int count;
    int i;
    CollisionReference next;

    if (cn->packedShapes) {
        PackedEdge *e = shapeEdges(entry);

        count = 0;
        for (i = 0; i < 3; i++, e++) {
            if ((e->attribute & 0x7FFF) || !nextPacked(&next, entry->object, e)) {
                if (e->attribute & 0x7FFF) {
                    info->object = entry->object;
                    info->packed = entry->packed;
                    info->edge = i;
                    info->attribute = e->attribute & 0x7FFF;
                    info++;
                    count++;
                }
            } else {
                PackedEdge *e2 = shapeEdges(&next);
                int j;

                for (j = 0; j < 3; j++, e2++) {
                    if (e2->attribute & 0x7FFF) {
                        info->object = next.object;
                        info->packed = next.packed;
                        info->edge = j;
                        info->attribute = e2->attribute & 0x7FFF;
                        info++;
                        count++;
                    }
                }
            }
        }
        return count;
    } else {
        FullEdge *e = surfaceEdges(entry);

        count = 0;
        for (i = 0; i < 3; i++, e++) {
            if (e->attribute || !nextFull(&next, entry->object, e)) {
                if (e->attribute) {
                    info->object = entry->object;
                    info->packed = entry->packed;
                    info->edge = i;
                    info->attribute = e->attribute;
                    info++;
                    count++;
                }
            } else {
                FullEdge *e2 = surfaceEdges(&next);
                int j;

                for (j = 0; j < 3; j++, e2++) {
                    if (e2->attribute) {
                        info->object = next.object;
                        info->packed = next.packed;
                        info->edge = j;
                        info->attribute = e2->attribute;
                        info++;
                        count++;
                    }
                }
            }
        }
        return count;
    }
}

static inline CollisionResource *objectResource(void *object)
{
    return GetLayoutClass(object)->collision->resource;
}

static inline CollisionNode *objectNode(void *object, int nodeIndex)
{
    return &objectResource(object)->nodes[nodeIndex];
}

/* nextFull for GetCollisionDBNext3: the 0x80000000 constant goes through an asm copy pinned to $8, so the loop
 * rebuilds it each time as the Original does. */
static inline int nextFullDirect(CollisionReference *next, void *object, FullEdge *edge)
{
    int shape = edge->shape;
    int node;
    unsigned int direct;

    if (shape == -1)
        return 0;
    next->object = object;
    { register unsigned int t REGPIN("$8") = 0x80000000; ASM_BARRIER("" : "+r"(t)); direct = t; }
    node = edge->node;
    if (node < 0)
        next->packed = ((node & 0x7FFFFFFF) << 24) | shape | direct;
    else
        next->packed = (node << 24) | shape;
    return 1;
}

static inline CollisionNode *resourceNode(CollisionResource *r, int i)
{
    return &r->nodes[i];
}

/* The surfaces across the edges without an attribute. Returns how many. */
int GetCollisionDBNext3(CollisionReference *out, CollisionReference *reference)
{
    if (objectNode(reference->object, NODE_BYTE(reference) & 0x7F)->packedShapes != 0) {
        PackedEdge *edge;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        CollisionReference *next;
        void *object;
        int n, i;

        packed &= 0xFFFFFF;
        edge = ((PackedShape *)objectNode(reference->object, nodeIndex)->shapes)[packed].edges;
        n = 0;
        next = out;
        object = reference->object;
        for (i = 2; i != -1; i--) {
            if ((edge->attribute & 0x7FFF) == 0) {
                if (nextPacked(next, object, edge)) {
                    next++;
                    n++;
                }
            }
            edge++;
        }
        return n;
    } else {
        FullEdge *edge;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        int shapeIndex = packed & 0xFFFFFF;
        CollisionResource *resource = objectResource(reference->object);
        CollisionReference *next;
        void *object;
        int n, i;

        if ((int)reference->packed < 0) {
            edge = ((FullShape *)resourceNode(resource, nodeIndex)->shapes)[shapeIndex].edges;
        } else {
            edge = resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].edges;
        }
        n = 0;
        next = out;
        object = reference->object;
        for (i = 2; i != -1; i--) {
            if (edge->attribute == 0) {
                if (nextFullDirect(next, object, edge)) {
                    next++;
                    n++;
                }
            }
            edge++;
        }
        return n;
    }
}

/* The surface across each edge, with a null object for none. Returns whether there is any. The 0x80000000 constant
 * goes through an asm copy pinned to $8, so the loop rebuilds it each time as the Original does. */
int GetCollisionDBNext3Direct(CollisionReference *out, CollisionReference *reference)
{
    unsigned char b = NODE_BYTE(reference);
    register CollisionFile *file REGPIN("$5") = GetLayoutClass(reference->object)->collision;
    CollisionNode *node = &file->resource->nodes[b & 0x7F];

    if (node->packedShapes != 0) {
        int i;
        PackedEdge *edge;
        CollisionReference *next;
        unsigned int nodeIndex, shapeIndex;
        CollisionResource *resource;
        unsigned int packed = reference->packed;
        int any;
        void *object;

        shapeIndex = packed & 0xFFFFFF;
        nodeIndex = (packed >> 24) & 0x7F;
        resource = GetLayoutClass(reference->object)->collision->resource;
        {
            CollisionNode *shapeNode = resource->nodes;

            shapeNode += nodeIndex;
            edge = ((PackedShape *)shapeNode->shapes)[shapeIndex].edges;
        }
        any = 0;
        next = out;
        object = reference->object;
        for (i = 2; i != -1; i--) {
            int ok = 0;

            if (!(edge->attribute & 0x8000)) {
                next->object = object;
                ok = 1;
                next->packed = edge->shape | 0x80000000;
            }
            if (ok != 0)
                any = 1;
            else
                next->object = 0;
            edge++;
            next++;
        }
        return any;
    }
    {
        unsigned int packed = reference->packed;
        int shapeIndex = packed & 0xFFFFFF;
        int nodeIndex = (packed >> 24) & 0x7F;
        CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
        FullEdge *edge;
        CollisionReference *next;
        int i;
        int any;
        void *object;

        if ((int)reference->packed < 0) {
            CollisionNode *shapeNode = resource->nodes;

            shapeNode += nodeIndex;
            edge = ((FullShape *)shapeNode->shapes)[shapeIndex].edges;
        } else {
            edge = resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].edges;
        }
        any = 0;
        next = out;
        object = reference->object;
        for (i = 2; i != -1; i--) {
            int shape = edge->shape;
            int ok = 0;

            if (shape != -1) {
                int neighbour;
                unsigned int direct;

                next->object = object;
                { register unsigned int t REGPIN("$8") = 0x80000000; ASM_BARRIER("" : "+r"(t)); direct = t; }
                neighbour = edge->node;
                if (neighbour < 0)
                    next->packed = ((neighbour & 0x7FFFFFFF) << 24) | shape | direct;
                else
                    next->packed = (neighbour << 24) | shape;
                ok = 1;
            }
            if (ok != 0)
                any = 1;
            else
                next->object = 0;
            edge++;
            next++;
        }
        return any;
    }
}

/* Copies the three edges of a surface with their attributes. */
void GetCollisionDBEdgeInfo(CollisionEdge *out, CollisionReference *reference)
{
    unsigned char b = NODE_BYTE(reference);
    register CollisionFile *file REGPIN("$5") = GetLayoutClass(reference->object)->collision;
    CollisionNode *node = &file->resource->nodes[b & 0x7F];

    if (node->packedShapes != 0) {
        int i;
        CollisionEdge *o;
        PackedEdge *edge;
        unsigned int packed = reference->packed;
        unsigned int shapeIndex = packed & 0xFFFFFF;
        unsigned int nodeIndex = (packed >> 24) & 0x7F;
        CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;

        {
            CollisionNode *shapeNode = resource->nodes;

            shapeNode += nodeIndex;
            edge = ((PackedShape *)shapeNode->shapes)[shapeIndex].edges;
        }
        o = out;
        for (i = 0; i < 3; i++) {
            o->object = reference->object;
            o->packed = reference->packed;
            o->edge = i;
            o->attribute = edge->attribute & 0x7FFF;
            edge++;
            o++;
        }
        return;
    }
    {
        unsigned int packed = reference->packed;
        int shapeIndex = packed & 0xFFFFFF;
        int nodeIndex = (packed >> 24) & 0x7F;
        CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
        FullEdge *edge;
        int i;
        CollisionEdge *o;

        if ((int)reference->packed < 0) {
            CollisionNode *shapeNode = resource->nodes;

            shapeNode += nodeIndex;
            edge = ((FullShape *)shapeNode->shapes)[shapeIndex].edges;
        } else {
            edge = resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].edges;
        }
        o = out;
        for (i = 0; i < 3; i++) {
            o->object = reference->object;
            o->packed = reference->packed;
            o->edge = i;
            o->attribute = edge->attribute;
            edge++;
            o++;
        }
    }
}

static inline void applyMatrix(void *o, void *m, void *v)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(14, (char *)(m));
        vu0_load(15, (char *)(m) + 0x10);
        vu0_load(16, (char *)(m) + 0x20);
        vu0_load(17, (char *)(m) + 0x30);
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(17), vu0_bc(VF(8), 3));
        vu0_store((char *)(o), 10);
    }
#else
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
                         : : "r"(o), "r"(m), "r"(v), "r"(v) : "memory");
#endif
}

static inline int surfaceSTSplit(float *s, float *t, CollisionReference *reference, Vec4 *point)
{
    Vec4 e1;
    Vec4 e2;
    Vec4 d;
    Vec4 *v[4];
    Vec4 **vp = v;
    Vec4 *pe2 = &e2;
    Vec4 *pe1 = &e1;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(vp, 0, layout, nodeIndex, shapeIndex);
    } else {
        CollisionRuntime *runtime = &layout->runtime;
        CollisionWork *work = runtime->work;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(vp, 0, &work->shared, work->nodes, runtime->matrices, resource->nodes, resource->sharedVertices,
            &resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]]);
    }
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[1]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[1]) : "memory");
#endif
    vuLoad(v[0]);
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe1), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n" : : "r"(pe1) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[2]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[2]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe2), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n" : : "r"(pe2) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(point));
        vu0_load(6, (char *)(v[0]));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store((char *)(&d), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(point), "r"(v[0]), "r"(&d) : "memory");
#endif
    ASM_BARRIER_VOLATILE("");
    barycentric(s, t, &e1, pe2, &d);
    if (*s < -0.00002f)
        return 0;
    if (*t < -0.00002f)
        return 0;
    if (*s + *t - 1.0f > 0.00002f)
        return 0;
    return 1;
}

/* Makes a point on a surface from a world position. The result of the inside test isn't used. An empty volatile asm
 * in surfaceSTSplit orders the stack pointer setup. */
void GetGeometryPointerWithCollisionDBDataGlobalPoint(CollisionPoint *out, CollisionReference *edge, Vec4 *point)
{
    float s;
    float t;

    surfaceSTSplit(&s, &t, edge, point);
    out->s = s;
    out->t = t;
    out->object = edge->object;
    out->packed = edge->packed;
    if ((int)edge->packed < 0) {
        LayoutClass *l = GetLayoutClass(edge->object);
        out->kind = 2;
        applyMatrix(&out->local, &l->runtime.inverses[0][((edge->packed >> 24) & 0x7F) * 4], point);
        vu0_mul3(&out->local, &out->local, &l->inverseScale);
    } else {
        out->kind = 3;
    }
}

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

/* Makes a point on an edge from a world position: t is measured along the edge's longest axis. The numerators read
 * ends[1] again. */
void GetGeometryPointerWithCollisionEdgeGlobalPoint(CollisionEdgePoint *out, CollisionEdgeReference *reference,
    Vec4 *point, int geometry)
{
    Vec4 *ends[2];
    Vec4 *vertices[4];
    Vec4 **pe = ends;
    Vec4 **pv = vertices;
    unsigned int packed;
    int nodeIndex;
    int shapeIndex;
    int edge;
    LayoutClass *layout;
    Vec4 *a;
    Vec4 *b;
    float dx, dy, dz;
    float t;

    packed = reference->packed;
    shapeIndex = packed & 0xFFFFFF;
    nodeIndex = (packed >> 24) & 0x7F;
    edge = reference->edge;
    layout = GetLayoutClass(reference->object);
    if (reference->packed & 0x80000000) {
        func_000999E0(pv, 0, layout, nodeIndex, shapeIndex);
    } else {
        CollisionRuntime *runtime = &layout->runtime;
        CollisionWork *work = runtime->work;
        CollisionResource *resource = layout->collision->resource;

        func_0009AE78(pv, 0, &work->shared, work->nodes, runtime->matrices, resource->nodes, resource->sharedVertices,
            &resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]]);
    }
    pe[0] = vertices[edge];
    pe[1] = vertices[nextVertex[edge]];
    a = ends[0];
    b = ends[1];
    dx = a->f[0] - b->f[0];
    dy = a->f[1] - b->f[1];
    dz = a->f[2] - b->f[2];
    if (ABS(dx) > ABS(dy) && ABS(dx) > ABS(dz))
        t = (point->f[0] - ends[1]->f[0]) / dx;
    else if (ABS(dy) > ABS(dx) && ABS(dy) > ABS(dz))
        t = (point->f[1] - ends[1]->f[1]) / dy;
    else
        t = (point->f[2] - ends[1]->f[2]) / dz;
    out->object = reference->object;
    out->packed = reference->packed;
    out->edge = reference->edge;
    out->t = t;
    out->x10 = geometry;
    out->kind = 4;
}

/* Whether point is inside the reference's triangle, and its s,t there (GetSTPositionOfCollisionDB's body). */
static inline int surfaceST(float *s, float *t, CollisionReference *reference, Vec4 *point)
{
    Vec4 e1;
    Vec4 e2;
    Vec4 d;
    Vec4 *v[4];
    Vec4 *pe1 = &e1;
    Vec4 *pe2 = &e2;
    Vec4 **vp = v;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        func_000999E0(vp, 0, layout, nodeIndex, shapeIndex);
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt = &layout->runtime;
        int plane = resource->nodes[nodeIndex].planes.indices[shapeIndex];

        func_0009AE78(vp, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
    }
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[1]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(v[1]) : "memory");
#endif
    vuLoad(v[0]);
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe1), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)" : : "r"(pe1) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[2]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(v[2]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe2), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)" : : "r"(pe2) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(point));
        vu0_load(6, (char *)(v[0]));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store((char *)(&d), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(point), "r"(v[0]), "r"(&d) : "memory");
#endif
    barycentricSplit(s, t, &e1, &e2, &d);
    if (*s < -0.00002f || *t < -0.00002f || *s + *t - 1.0f > 0.00002f)
        return 0;
    return 1;
}

/* Two asm, the first without a clobber: gcc then loads 0.0 again for the second distance test, as the Original does. */
static inline float planeDistanceSplit(void *plane, void *p)
{
    float d;

#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(plane));
        vu0_load(6, (char *)(p));
        vu0_add(&VF(7), VU0_X, VF(0), vu0_bc(VF(0), 3));
        vu0_mul(&VF(6), VU0_XYZ, VF(5), VF(6));
        vu0_add(&vu0_acc, VU0_X, VF(0), vu0_bc(VF(6), 0));
        vu0_madd(&vu0_acc, VU0_X, VF(7), vu0_bc(VF(6), 1));
        vu0_madd(&VF(6), VU0_X, VF(7), vu0_bc(VF(6), 2));
        vu0_add(&VF(6), VU0_X, VF(6), vu0_bc(VF(5), 3));
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "vaddw.x vf6, vf6, vf5w\n"
                         : : "r"(plane), "r"(p));
#endif
#ifdef TARGET_PC
    {
        int g2[4] = {0};
        __builtin_memcpy(g2, &VF(6), 16);
        { int t_ = (int)(g2[0]);
        { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
        }
    }
#else
    __asm__ __volatile__("qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d) : : "$2");
#endif
    return d;
}

/* 0.0005 as the Original has it (0x3A03126D, 2 ulp below 0.0005f). */
#define EPS 0.00049999992f

/* Clips the segment a-b against one collision triangle: the plane from the plane cache (GetCollisionDBPlane's
 * body), the signed distances of both ends, the crossing point, the triangle's bounding sphere, then the S/T test
 * (GetSTPositionOfCollisionDB's body). Fills the hit record and returns 1 for a hit. */
int ClipCollisionDB(CollisionPoint *out, Vec4 *a, Vec4 *b, CollisionReference *reference)
{
    Vec4 *plane = surfacePlane(reference);
    float d0;
    float d1;
    float d;
    Vec4 hit;
    Vec4 bnd;
    float s;
    Vec4 *pos;
    float t;

    d0 = planeDistanceSplit(plane, a);
    if (d0 < 0.0f)
        return 0;
    d1 = planeDistanceSplit(plane, b);
    if (0.0f < d1)
        return 0;
    d = d1 - d0;
    if (d < 0.0f ? -EPS < d : d < EPS)
        hit.q = a->q;
    else
        lerp3(&hit, a, b, d1 / d);
    GetCollisionDBSurfBoundary(&bnd, reference);
    if (bnd.f[3] < vu0_distSq(&bnd, &hit))
        return 0;
    if (!surfaceST(&s, &t, reference, &hit))
        return 0;
    out->position.q = hit.q;
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    pos = &out->position;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local, layout->runtime.inverses[NODE_BYTE(reference) & 0x7F], pos);
        vu0_mul3(&out->local, &out->local, &layout->inverseScale);
    } else {
        out->kind = 3;
    }
    return 1;
}

#ifdef TARGET_PC
#define vecLerp(dst, a, b, t) \
    do { \
        int g8[4] = {0}; \
        { float t_ = (t); \
        __builtin_memcpy(g8, &t_, 4); \
        } \
        VF(7) = vu0_bits(g8, 16); \
        vu0_load(5, (char *)(a)); \
        vu0_load(6, (char *)(b)); \
        vu0_sub(&VF(8), VU0_W, VF(0), vu0_bc(VF(7), 0)); \
        vu0_mul(&vu0_acc, VU0_XYZ, VF(5), vu0_bc(VF(7), 0)); \
        vu0_madd(&VF(5), VU0_XYZ, VF(6), vu0_bc(VF(8), 3)); \
        vu0_store((char *)(dst), 5); \
    } while (0)
#else
#define vecLerp(dst, a, b, t) \
    __asm__ __volatile__("mfc1 $8, %3\n" \
                         "qmtc2.ni $8, vf7\n" \
                         "lqc2 vf5, 0x0(%1)\n" \
                         "lqc2 vf6, 0x0(%2)\n" \
                         "vsubx.w vf8, vf0, vf7x\n" \
                         "vmulax.xyz ACC, vf5, vf7x\n" \
                         "vmaddw.xyz vf5, vf6, vf8w\n" \
                         "sqc2 vf5, 0x0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b), "f"(t) : "$8", "memory")
#endif

#ifdef TARGET_PC
#define vecAddScaled(dst, a, n, t) \
    do { \
        int g8[4] = {0}; \
        vu0_load(7, (char *)(a)); \
        vu0_load(5, (char *)(n)); \
        { float t_ = (t); \
        __builtin_memcpy(g8, &t_, 4); \
        } \
        VF(6) = vu0_bits(g8, 16); \
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0)); \
        vu0_add(&VF(7), VU0_XYZ, VF(7), VF(5)); \
        vu0_store((char *)(dst), 7); \
    } while (0)
#else
#define vecAddScaled(dst, a, n, t) \
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n" \
                         "lqc2 vf5, 0x0(%2)\n" \
                         "mfc1 $8, %3\n" \
                         "qmtc2.ni $8, vf6\n" \
                         "vmulx.xyz vf5, vf5, vf6x\n" \
                         "vadd.xyz vf7, vf7, vf5\n" \
                         "sqc2 vf7, 0x0(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(n), "f"(t) : "$8", "memory")
#endif

static inline int sphereFar(float rr, float r, float dsq)
{
    float lim = rr + r * r;
    float two = r + r;
    if (rr < 1.0f)
        return lim + two < dsq;
    return lim + two * rr < dsq;
}

/* The sphere version of ClipCollisionDB: clips the segment a-b, widened by radius, against one collision triangle
 * and fills the hit record and the plane (w less radius). Returns 1 for a hit, 0 for a miss and 2 when the triangle
 * is out of reach. */
static int func_000A0DE8(CollisionPoint *out, Vec4 *nrm, Vec4 *a, Vec4 *b, float radius, CollisionReference *reference)
{
    Vec4 *plane = surfacePlane(reference);
    float e0;
    float e1;
    float d0;
    float d1;
    float d;
    Vec4 hit;
    Vec4 bnd;
    Vec4 ea;
    Vec4 eb;
    Vec4 dv;
    Vec4 *v[4];
    float fs;
    float ft;
    Vec4 *pos;
    float dsq;

    e0 = planeDistanceSplit(plane, b);
    d0 = e0 - radius;
    if (0.0f <= d0)
        return 2;
    e1 = planeDistanceSplit(plane, a);
    d1 = e1 - radius;
    if (0.0f < d1) {
        d = d0 - d1;
        if (d < 0.0f ? -0.00049999992f < d : d < 0.00049999992f)
            return 2;
        vecLerp(&hit, a, b, d0 / d);
    } else if (0.0f <= e1) {
        vecAddScaled(&hit, a, plane, -d1);
    } else if (0.0f < e0) {
        vecAddScaled(&hit, b, plane, -d0);
    } else {
        if (e0 < -radius)
            return 2;
        return 0;
    }
    GetCollisionDBSurfBoundary(&bnd, reference);
    dsq = vu0_distSq(&bnd, &hit);
    if (bnd.f[3] + radius < dsq) {
        return sphereFar(bnd.f[3], radius, dsq) ? 2 : 0;
    }
    {
        Vec4 *pe1 = &ea;
        Vec4 *pe2 = &eb;
        Vec4 **vp = v;
        unsigned int packed = reference->packed;
        int nodeIndex = (packed >> 24) & 0x7F;
        int shapeIndex = packed & 0xFFFFFF;
        LayoutClass *layout = GetLayoutClass(reference->object);

        if (__builtin_expect((int)reference->packed < 0, 1)) {
            func_000999E0(vp, 0, layout, nodeIndex, shapeIndex);
        } else {
            CollisionResource *resource = layout->collision->resource;
            CollisionRuntime *rt = &layout->runtime;
            int pl = resource->nodes[nodeIndex].planes.indices[shapeIndex];

            func_0009AE78(vp, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                          resource->sharedVertices, &resource->planes[pl]);
        }
#ifdef TARGET_PC
        {
            vu0_load(29, (char *)(v[1]));
        }
#else
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[1]) : "memory");
#endif
        vuLoad(v[0]);
#ifdef TARGET_PC
        {
            vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
            vu0_store((char *)(pe1), 31);
        }
#else
        __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                             "sqc2 vf31, 0x0(%0)\n" : : "r"(pe1) : "memory");
#endif
#ifdef TARGET_PC
        {
            vu0_load(29, (char *)(v[2]));
        }
#else
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[2]) : "memory");
#endif
#ifdef TARGET_PC
        {
            vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
            vu0_store((char *)(pe2), 31);
        }
#else
        __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                             "sqc2 vf31, 0x0(%0)\n" : : "r"(pe2) : "memory");
#endif
#ifdef TARGET_PC
        {
            int g8[4] = {0};
            vu0_load(29, (char *)(plane));
            { float t_ = (radius);
            __builtin_memcpy(g8, &t_, 4);
            }
            VF(30) = vu0_bits(g8, 16);
            vu0_move(&VF(31), VU0_XYZW, VF(29));
            vu0_mul(&VF(31), VU0_XYZ, VF(29), vu0_bc(VF(30), 0));
            vu0_load(29, (char *)(v[0]));
            vu0_move(&VF(30), VU0_XYZW, VF(31));
            vu0_move(&VF(31), VU0_XYZW, VF(29));
            vu0_add(&VF(31), VU0_XYZ, VF(29), VF(30));
        }
#else
        __asm__ __volatile__("lqc2 vf29, 0x0(%1)\n"
                             "mfc1 $8, %2\n"
                             "qmtc2.ni $8, vf30\n"
                             "vmove.xyzw vf31, vf29\n"
                             "vmulx.xyz vf31, vf29, vf30x\n"
                             "lqc2 vf29, 0x0(%0)\n"
                             "vmove.xyzw vf30, vf31\n"
                             "vmove.xyzw vf31, vf29\n"
                             "vadd.xyz vf31, vf29, vf30\n"
                             : : "r"(v[0]), "r"(plane), "f"(radius) : "$8", "memory");
#endif
#ifdef TARGET_PC
        {
            vu0_load(29, (char *)(&hit));
            vu0_move(&VF(30), VU0_XYZW, VF(31));
            vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        }
#else
        __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n"
                             "vmove.xyzw vf30, vf31\n"
                             "vsub.xyzw vf31, vf29, vf30\n"
                             : : "r"(&hit));
#endif
#ifdef TARGET_PC
        {
            vu0_store((char *)(&dv), 31);
        }
#else
        __asm__ __volatile__("sqc2 vf31, 0x0(%0)\n" : : "r"(&dv));
#endif
        barycentricSplit(&fs, &ft, pe1, pe2, &dv);
    }
    if (fs < -0.00002f || ft < -0.00002f || fs + ft - 1.0f > 0.00002f)
        return 0;
    out->s = fs;
    out->position.q = hit.q;
    out->t = ft;
    out->object = reference->object;
    out->packed = reference->packed;
    pos = &out->position;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local,
              layout->runtime.inverses[NODE_BYTE(reference) & 0x7F],
              pos);
        vu0_mul3(&out->local, &out->local, &layout->inverseScale);
    } else {
        out->kind = 3;
    }
    nrm->q = plane->q;
    nrm->f[3] -= radius;
    return 1;
}

static inline void planeVerticesRefs(
    Vec4 **out, VertexRef *refs, CollisionRuntime *runtime, CollisionResource *resource, int nodeIndex, int shapeIndex)
{
    CollisionWork *model = runtime->work;
    func_0009AE78(out, refs, &model->shared, model->nodes, runtime->matrices,
        resource->nodes, resource->sharedVertices,
        &resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]]);
}

static inline PackedEdge *shapeEdgesOf(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;

    return ((PackedShape *)objectNode(reference->object, nodeIndex)->shapes)[shapeIndex].edges;
}

static inline FullEdge *surfaceEdgesOf(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;

    if (reference->packed & 0x80000000)
        return ((FullShape *)resourceNode(resource, nodeIndex)->shapes)[shapeIndex].edges;
    return resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].edges;
}

static inline void shapeVertices(Vec4 **out, VertexRef *refs, CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        int indices[4];

        func_000999E0(out, indices, layout, nodeIndex, shapeIndex);
        refs[0].node = refs[1].node = refs[2].node = nodeIndex;
        refs[0].index = indices[0];
        refs[1].index = indices[1];
        refs[2].index = indices[2];
    } else {
        planeVerticesRefs(out, refs, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
}

static inline void vertexNormal(VertexNormal *out, LayoutClass *layout, VertexRef *vertex)
{
    int node = vertex->node;

    out->index = vertex->index;
    if (node != -1)
        out->cache = &layout->runtime.work->nodes[node].normals;
    else
        out->cache = &layout->runtime.work->shared.normals;
}

static inline void setPoint(CollisionPoint *out, CollisionReference *reference, Vec4 *position, float s, float t)
{
    out->position.q = position->q;
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    if (reference->packed & 0x80000000) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local, layout->runtime.inverses[NODE_BYTE(reference) & 0x7F], position);
        vu0_mul3(&out->local, &out->local, &layout->inverseScale);
    } else {
        out->kind = 3;
    }
}

#define HIT                                                                                                          \
    setPoint(out, reference, &hit, 0.0f, 0.0f);                                                                      \
    found = 1;                                                                                                       \
    end.q = hit.q;                                                                                                   \
    outNormal->q = normal.q;

/* A macro, not a function: the Original has both copies open-coded, with their variables in different slots. */
#define CLIP_SIDES(EdgeType, getEdges, nextEdge)                                                                       \
    {                                                                                                                  \
        Vec4 offset;                                                                                                   \
        EdgeType *edge = getEdges(reference);                                                                          \
        int found = 0;                                                                                                 \
        int i;                                                                                                         \
        Vec4 *plane = surfacePlane(reference);                                                                         \
        LayoutClass *layout = GetLayoutClass(reference->object);                                                       \
        Vec4 *v[4];                                                                                                    \
        Vec4 moved[3];                                                                                                 \
        VertexRef vertices[3];                                                                                         \
        Vec4 end;                                                                                                      \
        Vec4 boundary;                                                                                                 \
                                                                                                                       \
        end.q = finish->q;                                                                                             \
        GetCollisionDBSurfBoundary(&boundary, reference);                                                              \
        vu0_scale3(&offset, plane, radius);                                                                            \
        shapeVertices(v, vertices, reference);                                                                         \
        for (i = 0; i < 3; i++)                                                                                        \
            vu0_add3(&moved[i], v[i], &offset);                                                                        \
        for (i = 0; i < 3; i++, edge++) {                                                                              \
            CollisionReference next;                                                                                   \
                                                                                                                       \
            if (nextEdge(&next, reference->object, edge)) {                                                            \
                Vec4 *nextPlane = surfacePlane(&next);                                                                 \
                                                                                                                       \
                if (planeDistanceSplit(nextPlane, &boundary) < 0.0f) {                                                 \
                    Vec4 corner;                                                                                       \
                    Vec4 side;                                                                                         \
                    Vec4 bevel;                                                                                        \
                    Vec4 hit;                                                                                          \
                    Vec4 normal;                                                                                       \
                    VertexNormal vertex;                                                                               \
                    CollisionCache *cache;                                                                             \
                    int index;                                                                                         \
                                                                                                                       \
                    vu0_scale3(&corner, nextPlane, radius);                                                            \
                    vu0_add3(&corner, v[i], &corner);                                                                  \
                    vu0_sub3(&side, &moved[nextVertex[i]], &moved[i]);                                                 \
                    vu0_sub3(&bevel, &corner, &moved[i]);                                                              \
                    if (clipVectorPlaneVolume(&hit, &normal, start, &end, &moved[i], v[i], &side, &bevel) != 0) {      \
                        HIT                                                                                            \
                    }                                                                                                  \
                    vertexNormal(&vertex, layout, &vertices[i]);                                                       \
                    cache = vertex.cache;                                                                              \
                    index = vertex.index;                                                                              \
                    if (cache->flags[index] == 0) {                                                                    \
                        cache->values[index].q = plane->q;                                                             \
                        EntryModifiedManager(cache, index);                                                            \
                    } else {                                                                                           \
                        Vec4 tip;                                                                                      \
                        Vec4 push;                                                                                     \
                                                                                                                       \
                        vu0_scale4(&push, &cache->values[index], radius);                                              \
                        vu0_add3(&tip, v[i], &push);                                                                   \
                        vu0_sub3(&side, &moved[i], &tip);                                                              \
                        vu0_sub3(&bevel, &corner, &tip);                                                               \
                        if (clipVectorPlaneVolume(&hit, &normal, start, &end, &tip, v[i], &side, &bevel) != 0) {       \
                            HIT                                                                                        \
                        }                                                                                              \
                    }                                                                                                  \
                }                                                                                                      \
            }                                                                                                          \
        }                                                                                                              \
        return found;                                                                                                  \
    }

/* Clips the segment start-finish against the bevels around one collision shape, moved out by radius. For each edge
 * whose neighbour's plane has the shape's centre behind it (a convex edge), clips against the piece between the
 * moved edge and the neighbour's moved plane, then the piece towards the vertex moved along its cached normal; an
 * unset vertex normal is filled from the shape's plane instead. Each hit shortens the segment. Returns 1 if there
 * was any hit. Shapes of packed nodes have 4-byte edge records, all others 12-byte ones. The surface plane helpers
 * are func_000A2B30's. */
static int func_000A1580(
    CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, float radius, CollisionReference *reference)
{
    if (objectNode(reference->object, NODE_BYTE(reference) & 0x7F)->packedShapes != 0) {
        CLIP_SIDES(PackedEdge, shapeEdgesOf, nextPacked)
    } else {
        CLIP_SIDES(FullEdge, surfaceEdgesOf, nextFull)
    }
}

static inline void edgePointsAndThird(Vec4 **out, CollisionEdgeReference *reference)
{
    Vec4 *vertices[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int edge = reference->edge;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    out[0] = (Vec4 *)vertices[edge];
    out[1] = (Vec4 *)vertices[nextVertex[edge]];
    out[2] = (Vec4 *)vertices[previousVertex[edge]];
}

/* The scaled normal of the wall through the neighbour's edge, its up direction and the edge's point (0 or 1,
 * swapped on a reversed wall). */
static inline Vec4 *sideNormal(Vec4 *out, Vec4 **up, CollisionEdgeReference *reference, int fixed, WallFinder *finder,
                               int reversed, int point, float radius)
{
    Vec4 *points[4];

    edgePointsAndThird(points, reference);
    *up = fixed ? &finder->direction : surfacePlane((CollisionReference *)reference);
    {
        Vec4 edge;

        vu0_sub3(&edge, points[1], points[0]);
        if (reversed) {
            vu0_scale3(&edge, &edge, -1.0f);
            point = !point;
        }
        vu0_cross(out, &edge, *up);
        vu0_normalize3(out, out);
        vu0_scale3(out, out, radius);
        return points[point];
    }
}

/* Clips the segment start-finish against one wall of a wall finder: the vertical quad above a collision edge, moved
 * out by radius, then the two bevels towards the neighbouring edges' walls. The wall's up direction is the finder's
 * own or, if it has none, the edge's surface normal. Returns 0 for a miss, 3 or 4 for a hit on the quad or a bevel,
 * and 5 or 6 when the clip result is 2. The surface plane helpers are GetCollisionEdgePointerGlobalVerticalPlane's. */
static int func_000A2B30(CollisionPoint *out, Vec4 *outNormal, Vec4 *start, Vec4 *finish, float radius,
                         WallEntry *entry, WallFinder *finder)
{
    Vec4 *pair[2];
    Vec4 end;
    Vec4 *p0;
    Vec4 *p1;
    int fixed;
    int reversed;
    float height;
    Vec4 *plane;
    Vec4 *up;
    int r;

    edgePoints(pair, &entry->edge);
    end.q = finish->q;
    fixed = finder->ownDirection == 0;
    reversed = finder->reversed;
    height = finder->height;
    {
        Vec4 rise;
        Vec4 dir;

        plane = surfacePlane((CollisionReference *)&entry->edge);
        up = &finder->direction;
        if (!fixed)
            up = plane;
        if (fixed && vu0_dot3(plane, up) < 0.0f)
            return 0;
        vu0_scale3(&rise, up, height);
        if (reversed) {
            p0 = pair[1];
            p1 = pair[0];
        } else {
            p0 = pair[0];
            p1 = pair[1];
        }
        vu0_sub3(&dir, p1, p0);
        {
            Vec4 normal;
            Vec4 offset;
            Vec4 base;
            Vec4 hit;
            Vec4 diagonal;

            vu0_cross(&normal, &dir, up);
            vu0_normalize3(&normal, &normal);
            CompletePlaneD(&normal, p0);
            vu0_scale3(&offset, &normal, radius);
            vu0_add3(&base, p0, &offset);
            vu0_add3(&diagonal, &dir, &rise);
            r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &diagonal, &dir);
            if (r == 0)
                r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &rise, &diagonal);
            if (r != 0) {
                out->position.q = end.q;
                outNormal->q = hit.q;
                return r == 2 ? 5 : 3;
            }
            {
                CollisionEdgeReference *side = reversed ? entry->next : entry->previous;

                if (side != 0) {
                    Vec4 cap;
                    Vec4 *capUp;
                    Vec4 *p = sideNormal(&cap, &capUp, side, fixed, finder, reversed, 0, radius);

                    if (!fixed || planeDistanceSplit(&normal, p) < 0.0f) {
                        Vec4 span;

                        vu0_sub3(&span, &cap, &offset);
                        r = clipVectorPlaneVolume(&end, &hit, start, &end, &base, p0, &span, &rise);
                        if (r != 0) {
                            out->position.q = end.q;
                            outNormal->q = hit.q;
                            return r == 2 ? 6 : 4;
                        }
                    }
                }
            }
            {
                CollisionEdgeReference *side = reversed ? entry->previous : entry->next;

                if (side != 0) {
                    Vec4 base2;
                    Vec4 cap;
                    Vec4 span;
                    Vec4 capRise;
                    Vec4 *capUp;
                    Vec4 *p;

                    vu0_add3(&base2, p1, &offset);
                    p = sideNormal(&cap, &capUp, side, fixed, finder, reversed, 1, radius);
                    if (!fixed || planeDistanceSplit(&normal, p) < 0.0f) {
                        vu0_sub3(&span, &cap, &offset);
                        vu0_scale4(&capRise, capUp, height);
                        vu0_add3(&span, &span, &capRise);
                        r = clipVectorPlaneVolume(&end, &hit, start, &end, &base2, p1, &rise, &span);
                        if (r != 0) {
                            out->position.q = end.q;
                            outNormal->q = hit.q;
                            return r == 2 ? 6 : 4;
                        }
                    }
                }
            }
            return 0;
        }
    }
}

static inline int clipEntry(void *aux, void *e, void *start, void *pos, void *entry, float slope)
{
    return func_000A0DE8(aux, e, start, pos, slope, entry);
}

static inline void toLocal(void *d, void *e, void *s)
{
    func_0009D8F8(d, e, s, 1);
}

static inline void copyReference(CollisionReference *destination, CollisionReference *source)
{
    destination->object = source->object;
    destination->packed = source->packed;
}

static inline int clipWall(CollisionPoint *out, Vec4 *plane, Vec4 *start, KeepResult *hit, WallEntry *entry,
    float radius, WallFinder *walls)
{
    return func_000A2B30(out, plane, start, &hit->position, radius, entry, walls);
}

int ClipCollisionFinderWithKeep4DSlopeLimit(
    KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder, WallFinder *walls, float f12, float unused)
{
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;
        Vec4 tmp;

        n = walls->count;
        if (n != 0) {
            e.q = start->q;
            n--;
            cur = walls->entries;
            while (n != -1) {
                toLocal(&tmp, cur, &e);
                r = clipWall(&pt, &aux, &tmp, out, cur, f12, walls);
                if (r != 0) {
                    if (r - 5 < 2U)
                        e.q = pt.position.q;
                    ret = r;
                    out->position.q = pt.position.q;
                    out->plane.q = aux.q;
                    copyReference(&out->reference, (CollisionReference *)cur);
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 local;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0) {
                toLocal(&local, cur2, start);
                {
                    /* The Original copies through $v1. */
                    s128 t = out->position.q;
                    last.q = t;
                }
                r2 = clipEntry(&point, &normal, &local, &last, cur2, f12);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, &normal, &local, &last, f12, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

/* ClipCollisionFinderWithKeep4DSlopeLimit with a filter, and a callback told of every hit. */
int ClipCollisionFinderWithKeep4DSlopeLimitCB(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, float f12, float unused, CollisionSurfaceFilter filter, CollisionHitCallback callback,
    void *user)
{
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;
        Vec4 tmp;

        n = walls->count;
        if (n != 0) {
            e.q = start->q;
            n--;
            cur = walls->entries;
            while (n != -1) {
                if (filter((CollisionReference *)cur, user) != 0) {
                toLocal(&tmp, cur, &e);
                r = func_000A2B30(&pt, &aux, &tmp, &out->position, f12, cur, walls);
                if (r != 0) {
                    if (r - 5 < 2U)
                        e.q = pt.position.q;
                    ret = r;
                    out->position.q = pt.position.q;
                    out->plane.q = aux.q;
                    copyReference(&out->reference, (CollisionReference *)cur);
                    if (callback != 0)
                        callback((CollisionReference *)cur, ret, user);
                }
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 local;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0 && filter(cur2, user) != 0) {
                toLocal(&local, cur2, start);
                last.q = out->position.q;
                r2 = clipEntry(&point, &normal, &local, &last, cur2, f12);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, &normal, &local, &last, f12, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                    if (callback != 0)
                        callback(cur2, ret, user);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

/* ClipCollisionDB that also gives the surface's plane. The loaded quadword is pinned to $v0, where the Original
 * loads it. */
static int func_000A3F00(CollisionPoint *out, Vec4 *plane, Vec4 *a, Vec4 *b, CollisionReference *reference)
{
    int hit = ClipCollisionDB(out, a, b, reference);

    if (hit != 0) {
        Vec4 *r = surfacePlane(reference);

        ASM_BARRIER("" : "+r"(r));
        {
            register s128 q REGPIN("$2") = r->q;

            plane->q = q;
        }
    }
    return hit;
}

/* Clips a segment against the vertical quad through an edge, spanned by the edge and rise, as two triangles. On a
 * hit gives the clipped end and the quad's normal. CompletePlaneD is called with one argument, as in the Original. */
static int func_000A41A0(Vec4 *out, Vec4 *start, Vec4 *finish, CollisionEdgeReference *reference, Vec4 *parameters)
{
    Vec4 *pair[2];
    Vec4 end;
    Vec4 hit;
    int found = 0;
    edgePoints(pair, reference);
    end.q = finish->q;
    {
        Vec4 dir;
        Vec4 normal;
        Vec4 sum;
        Vec4 *p = pair[0];
    vu0_sub3(&dir, pair[1], p);
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(&dir));
        vu0_load(6, (char *)(&YUnitVector));
        vu0_opmula(VF(5), VF(6));
        vu0_opmsub(&VF(7), VF(6), VF(5));
        vu0_sub(&VF(7), VU0_W, VF(7), VF(7));
        vu0_store((char *)(&normal), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\nlqc2 vf6, 0x0(%1)\nvopmula.xyz ACC, vf5, vf6\nvopmsub.xyz vf7, vf6, vf5\n"
                         "vsub.w vf7, vf7, vf7\nsqc2 vf7, 0x0(%2)\n"
                         : : "r"(&dir), "r"(&YUnitVector), "r"(&normal) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(&normal));
        vu0_mul(&VF(7), VU0_XYZ, VF(5), VF(5));
        vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
        vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
        vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
        vu0_rsqrtq(VF(0).f[3], VF(7).f[3]);
        vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_qreg());
        vu0_store((char *)(&normal), 5);
    }
#else
    __asm__ __volatile__(
        "lqc2 vf5, 0x0(%0)\nvmul.xyz vf7, vf5, vf5\nvmulax.w ACC, vf0, vf7x\nvmadday.w ACC, vf0, vf7y\n"
        "vmaddz.w vf7, vf0, vf7z\nvrsqrt Q, vf0w, vf7w\nvwaitq\nvmulq.xyz vf5, vf5, Q\nsqc2 vf5, 0x0(%0)\n"
        :
        : "r"(&normal)
        : "memory");
#endif
#ifdef TARGET_PC
    ((void (*)(void *, void *))CompletePlaneD)(&normal, p);
#else
    ((void (*)())CompletePlaneD)(&normal);
#endif
    vu0_add3(&sum, &dir, parameters);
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

/* ClipCollisionFinderWithKeepSlopeLimitCB without its callback. pe holds e's address across the two calls. */
static inline int clipKeepCB(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder, WallFinder *walls,
                             CollisionSurfaceFilter filter, void *user, float slope)
{
    Vec4 *pe;
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;

        n = walls->count;
        if (n != 0) {
            n--;
            cur = walls->entries;
            e.q = start->q;
            while (n != -1) {
                if (filter((CollisionReference *)cur, user) != 0) {
                    r = func_000A2B30(&pt, &aux, &e, &out->position, slope, cur, walls);
                    if (r != 0) {
                        if (r - 5 < 2U)
                            e.q = pt.position.q;
                        ret = r;
                        out->position.q = pt.position.q;
                        out->plane.q = aux.q;
                        copyReference(&out->reference, (CollisionReference *)cur);
                    }
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0 && filter(cur2, user) != 0) {
                pe = &normal;
                last.q = out->position.q;
                r2 = func_000A0DE8(&point, pe, start, &last, slope, cur2);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, pe, start, &last, slope, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

/* ClipCollisionFinderWithKeepSlopeLimit. */
static inline int clipKeep(
    KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder, WallFinder *walls, float slope)
{
    Vec4 *pe;
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;

        n = walls->count;
        if (n != 0) {
            e.q = start->q;
            n--;
            cur = walls->entries;
            while (n != -1) {
                r = func_000A2B30(&pt, &aux, &e, &out->position, slope, cur, walls);
                if (r != 0) {
                    if (r - 5 < 2U)
                        e.q = pt.position.q;
                    ret = r;
                    out->position.q = pt.position.q;
                    out->plane.q = aux.q;
                    copyReference(&out->reference, (CollisionReference *)cur);
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0) {
                pe = &normal;
                last.q = out->position.q;
                r2 = func_000A0DE8(&point, pe, start, &last, slope, cur2);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, pe, start, &last, slope, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

/* attributeIndex with the assignments apart from the declarations, for objectAttribute. */
static inline int attributeIndexSplit(CollisionReference *reference)
{
    int nodeIndex;
    int shapeIndex;
    CollisionResource *resource;
    shapeIndex = reference->packed & 0xFFFFFF;
    nodeIndex = (reference->packed >> 24) & 0x7F;
    resource = GetLayoutClass(reference->object)->collision->resource;
    if ((int)reference->packed < 0) {
        CollisionNode *node = &resource->nodes[nodeIndex];
        if (node->packedShapes != 0)
            return ((PackedShape *)node->shapes)[shapeIndex].attribute;
        return ((FullShape *)node->shapes)[shapeIndex].attribute;
    }
    return resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].attribute;
}

/* A surface's attribute, with the resource taken from the object passed. */
static inline CollisionAttribute *objectAttribute(void *obj, CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(obj)->collision->resource;
    int index = attributeIndexSplit(reference);
    return &resource->attributes[index];
}

/* The next segment: target projected onto the plane, and both ends moved off the plane by keep. */
static inline void slideSegment(Vec4 *end, Vec4 *start, Vec4 *plane, Vec4 *target, Vec4 *position, float keep)
{
    Vec4 push;
    GetPlaneFittingPointForUnnormalizedPlane(end, plane, target);
    vu0_normalize3(&push, plane);
    vu0_scale3(&push, &push, keep);
    vu0_add3(end, end, &push);
    vu0_add3(start, position, &push);
}

static inline int layoutLevel(void *object)
{
    return GetLayoutClass(object)->runtime.work->level;
}

static inline void keepHit(HitSlot *best, KeepResult *hit)
{
    if (best->have == 0) {
        void *object = hit->reference.object;
        CollisionReference *ref = &hit->reference;
        if ((int)(objectAttribute(object, ref)->bits & 1) != 0) {
            *(KeepResultWords *)best = *(KeepResultWords *)hit;
            best->have = 1;
        }
    }
}

static inline void noteLevel(SlideResult *out, void *object)
{
    int level = layoutLevel(object);
    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
}

/* Continues a slide after a first hit: projects the target onto the hit plane and clips the new segment; if that
 * hits too, slides along the line where the two planes meet (or along the second plane) and clips once more.
 * Returns 2 when it followed the line between the planes, else 1. Keeps the first hit whose collision attribute has
 * bit 0 set. The slope stands before the entry in the func_000A2B30 and func_000A0DE8 prototypes only for the
 * Original's argument setup order (the EABI registers are the same). */
static int func_000A43F8(SlideResult *out, KeepResult *first, Vec4 *target, float slope, float push,
                         CollisionFinder *finder, WallFinder *walls, CollisionSurfaceFilter filter, void *user)
{
    Vec4 start;
    Vec4 end;
    KeepResult hit;
    int result = 1;
    int found;
    int level = layoutLevel(first->reference.object);

    out->highest = level;
    out->lowest = level;
    out->hit.plane.q = first->plane.q;
    copyReference(&out->hit.reference, &first->reference);
    slideSegment(&end, &start, &first->plane, target, &first->position, push);
    found = filter != 0 ? clipKeepCB(&hit, &start, &end, finder, walls, filter, user, slope)
                        : clipKeep(&hit, &start, &end, finder, walls, slope);
    if (found != 0) {
        Vec4 start2;
        Vec4 end2;
        Vec4 plane;

        /* &out->best spelled at both calls: through one shared pointer gcc reorders keepHit's copy. */
        keepHit(&out->best, &hit);
        noteLevel(out, hit.reference.object);
        if (GetVirtualVerticalPlane(&plane, &hit.plane, &first->plane, &hit.position, 0) == 0
            && planeDistance(&plane, target) < 0.0f
            && GetVirtualVerticalPlane(&plane, &first->plane, &hit.plane, &hit.position, 0) == 0) {
            slideSegment(&end2, &start2, &plane, &end, &hit.position, push);
            result = 2;
        }
        if (result != 2) {
            slideSegment(&end2, &start2, &hit.plane, target, &hit.position, push);
        }
        {
            KeepResult next;
            found = filter != 0 ? clipKeepCB(&next, &start2, &end2, finder, walls, filter, user, slope)
                                : clipKeep(&next, &start2, &end2, finder, walls, slope);
            if (found != 0) {
                out->hit.position.q = next.position.q;
                keepHit(&out->best, &next);
                noteLevel(out, next.reference.object);
            } else {
                out->hit.position.q = end2.q;
            }
        }
    } else {
        out->hit.position.q = end.q;
    }
    return result;
}

static int func_000A5028(CollisionResource *m)
{
    int n = m->nodeCount;
    int size = n * sizeof(CollisionCaches) + sizeof(CollisionWork);
    int i;
    int a;
    int b;

    for (i = 0; i < n; i++) {
        a = m->nodes[i].vertexCount;
        b = m->nodes[i].shapeCount;
        size += GetSizeOfModifiedManagerWork(a) + a * 16;
        size += GetSizeOfModifiedManagerWork(a) + a * 16;
        size += GetSizeOfModifiedManagerWork(b) + b * 16;
        size += GetSizeOfModifiedManagerWork(b) + b * 16;
    }
    a = m->sharedVertexCount;
    b = m->planeCount;
    size += GetSizeOfModifiedManagerWork(a) + a * 16;
    size += GetSizeOfModifiedManagerWork(a) + a * 16;
    size += GetSizeOfModifiedManagerWork(b) + b * 16;
    size += GetSizeOfModifiedManagerWork(b) + b * 16;
    return size;
}

void RelocateCollisionWork(char *p, CollisionResource *data)
{
    CollisionWork *work = (CollisionWork *)p;
    int count = data->nodeCount;
    int i;
    int n0;
    int n1;

    SetLayoutClassCollisionWorkAdr(work->layout, work);
    RelocateTwoWayLinkHeader(work->link);
    p += sizeof(CollisionWork);
    work->nodes = (CollisionCaches *)p;
    p += count * sizeof(CollisionCaches);
    for (i = 0; i < count; i++) {
        n0 = data->nodes[i].vertexCount;
        n1 = data->nodes[i].shapeCount;
        work->nodes[i].vertices.values = RelocateModifiedManager(&work->nodes[i].vertices, n0, p);
        p += GetSizeOfModifiedManagerWork(n0) + n0 * 16;
        work->nodes[i].normals.values = RelocateModifiedManager(&work->nodes[i].normals, n0, p);
        p += GetSizeOfModifiedManagerWork(n0) + n0 * 16;
        work->nodes[i].planes.values = RelocateModifiedManager(&work->nodes[i].planes, n1, p);
        p += GetSizeOfModifiedManagerWork(n1) + n1 * 16;
        work->nodes[i].bounds.values = RelocateModifiedManager(&work->nodes[i].bounds, n1, p);
        p += GetSizeOfModifiedManagerWork(n1) + n1 * 16;
    }
    n0 = data->sharedVertexCount;
    n1 = data->planeCount;
    work->shared.vertices.values = RelocateModifiedManager(&work->shared.vertices, n0, p);
    p += GetSizeOfModifiedManagerWork(n0) + n0 * 16;
    work->shared.normals.values = RelocateModifiedManager(&work->shared.normals, n0, p);
    p += GetSizeOfModifiedManagerWork(n0) + n0 * 16;
    work->shared.planes.values = RelocateModifiedManager(&work->shared.planes, n1, p);
    p += GetSizeOfModifiedManagerWork(n1) + n1 * 16;
    work->shared.bounds.values = RelocateModifiedManager(&work->shared.bounds, n1, p);
    p += GetSizeOfModifiedManagerWork(n1) + n1 * 16;
}

#define INIT_CACHE(m, n) do { InitModifiedManager(m, n); } while (0)

/* Allocates and initializes a collision work for a collision DB. The do-while (0) around each manager of the loop,
 * with the two counts read inside the first one, keeps gcc from merging the four entry offsets into one, as in the
 * Original. */
CollisionWork *InitCollisionWork(int heap, CollisionResource *db, void *arg, int garbage)
{
    CollisionWork *w;
    CollisionCaches *e;
    int n;
    int a;
    int b;
    int i;
    int j;
    int n0;
    int n1;

    if (garbage != 0)
        w = iosMallocInGarbagePtn(func_000A5028(db), 0x10);
    else
        w = iosMallocAlign(heap, func_000A5028(db), 0x10);
    if (w == 0) {
        vschedSetNextFrameForceGarbage();
    } else {
        w->layout = arg;
        InitTwoWayLink(w->link, 0);
        RelocateCollisionWork((char *)w, db);
        n = db->nodeCount;
        a = db->planeCount;
        b = db->sharedVertexCount;
        for (i = 0; i < n; i++) {
            do {
                n0 = db->nodes[i].vertexCount;
                n1 = db->nodes[i].shapeCount;
                InitModifiedManager(&w->nodes[i].vertices, n0);
            } while (0);
            INIT_CACHE(&w->nodes[i].normals, n0);
            INIT_CACHE(&w->nodes[i].planes, n1);
            INIT_CACHE(&w->nodes[i].bounds, n1);
        }
        INIT_CACHE(&w->shared.vertices, b);
        INIT_CACHE(&w->shared.normals, b);
        INIT_CACHE(&w->shared.planes, a);
        INIT_CACHE(&w->shared.bounds, a);
        w->level = 0x80000000;
        e = w->nodes;
        w->sphere.q = ZeroVector;
        for (j = 0; j < n; j++) {
            FlushModifiedManager(&e->vertices);
            FlushModifiedManager(&e->planes);
            FlushModifiedManager(&e->bounds);
            FlushModifiedManager(&e->normals);
            e++;
        }
        if (b != 0) {
            FlushModifiedManager(&w->shared.vertices);
            FlushModifiedManager(&w->shared.normals);
        }
        if (a != 0) {
            FlushModifiedManager(&w->shared.planes);
            FlushModifiedManager(&w->shared.bounds);
        }
        w->sphereValid = 0;
        if (garbage != 0)
            iosMallocSetExecGarbageCallback(w, func_000AE838, arg);
    }
    return w;
}

static inline int cacheWorkSize(int a) { return GetSizeOfModifiedManagerWork(a) + a * 16; }

int GetCollisionWorkSize(CollisionResource *m)
{
    int n = m->nodeCount;
    int size = n * sizeof(CollisionCaches) + sizeof(CollisionWork);
    int i;
    for (i = 0; i < n; i++) {
        int a = m->nodes[i].vertexCount, b = m->nodes[i].shapeCount;
        size += cacheWorkSize(a); size += cacheWorkSize(a); size += cacheWorkSize(b); size += cacheWorkSize(b);
    }
    {
        int a = m->sharedVertexCount, b = m->planeCount;
        size += cacheWorkSize(a); size += cacheWorkSize(a); size += cacheWorkSize(b); size += cacheWorkSize(b);
    }
    return size + 0x33;
}

int GetCollisionCameraAttributeShareArrayNumber(CollisionPoint *point)
{
    CollisionReference *reference;
    CollisionResource *resource;
    int count;
    void *object;

    if (CheckLegalCollisionGP(point)) {
        reference = GetGeometryPointerCollisionDB(point);
        resource = GetLayoutClass(reference->object)->collision->resource;
        count = -1;
        if (resource->version >= 5 && resource->cameraAttributeCount != 0) {
            object = reference->object;
            if (object != 0)
                GetLayoutClass(object);
            count = 1;
        }
        return count >= 0 ? count : 1;
    }
    return -1;
}

static inline CollisionAttribute *cameraFallbackAttribute(CollisionReference *reference)
{
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;
    int index = attributeIndex(reference);
    { register int off REGPIN("$4") = index * 16; return (CollisionAttribute *)((char *)resource->attributes + off); }
}

static inline int getCameraAttribute(CameraAttribute *out, CollisionReference *db)
{
    CollisionResource *res = GetLayoutClass(db->object)->collision->resource;
    int index;

    if (res->version >= 5 && res->cameraAttributeCount != 0) {
    if (db->object != 0) {
        CollisionResource *rr;
        int nodeIndex = (db->packed >> 24) & 0x7F;
        int shapeIndex = db->packed & 0xFFFFFF;

        rr = GetLayoutClass(db->object)->collision->resource;
        if ((int)db->packed < 0)
        {
            CollisionNode *node = &rr->nodes[nodeIndex];
            index = node->shapeCameraAttributes[shapeIndex];
        }
        else
            index = rr->planeCameraAttributes[rr->nodes[nodeIndex].planes.indices[shapeIndex]];
    } else {
        index = -1;
    }
    if (out != 0) {
        out->bits = index << 15;
        out->weight = 1.0f;
    }
    return 1;
    }
    return -1;
}

/* The camera attribute of the surface a point is on, as the only entry of a share array: from the camera tables if
 * the resource has them, else from the surface's attribute. The fallback pins the attribute's offset to $a0. */
s64 GetCollisionCameraAttributeShareArray(CameraAttribute *out, CollisionPoint *gp)
{
    s64 r = getCameraAttribute(out, GetGeometryPointerCollisionDB(gp));

    if (r < 0) {
        CollisionReference *d2 = GetGeometryPointerCollisionDB(gp);
        s64 v;

        v = cameraFallbackAttribute(d2)->bits & 0x1F8000;
        out->weight = 1.0f;
        out->bits = v;
        return v;
    }
    return r;
}

static inline Vec4 *debugPlane(CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 *v[4];
    int aux[4];
    Vec4 *v2[4];
    VertexRef aux2[4];
    if (__builtin_expect((int)reference->packed < 0, 1)) {
        CollisionCache *cache = &layout->runtime.work->nodes[nodeIndex].planes;
        Vec4 *entry = &cache->values[shapeIndex];
        if (cache->flags[shapeIndex] == 0) {
            func_000999E0(v, aux, layout, nodeIndex, shapeIndex);
            computePlane(entry, v);
        ASM_BARRIER("" : : "r"(entry));
            EntryModifiedManager(cache, shapeIndex);
        }
        return entry;
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt;
        int plane = resource->nodes[nodeIndex].planes.indices[shapeIndex];
        CollisionCache *cache = &layout->runtime.work->shared.planes;
        Vec4 *entry = &cache->values[plane];
        if (cache->flags[plane] == 0) {
            rt = &layout->runtime;
            func_0009AE78(v2, aux2, &rt->work->shared, rt->work->nodes, rt->matrices,
                resource->nodes, resource->sharedVertices, &resource->planes[plane]);
            computePlane(entry, v2);
            EntryModifiedManager(cache, plane);
        }
        return entry;
    }
}

/* Debug display of one collision triangle: draws it lifted along its plane normal by lift, then for each edge whose
 * neighbour faces away, prepares a print at the neighbour and draws a second triangle with (r2, g2, b2). */
static void func_000A5A28(CollisionReference *reference, float r1, float g1, float b1, float u4, float u5, float u6,
    float r2, float g2, float b2, float a, float off)
{
    Vec4 moved[3];
    Vec4 *verts[4];
    Vec4 *ptrs[4];
    Vec4 vec;
    Vec4 bnd0;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 *p3;
    int i;

    vu0_scale3(&vec, debugPlane(reference), off);
    GetCollisionDBSurfBoundary(&bnd0, reference);
    if (reference->packed & 0x80000000) {
        func_000999E0(verts, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(verts, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    for (i = 0; i < 3; i++) {
        vu0_add3(&moved[i], verts[i], &vec);
        ptrs[i] = &moved[i];
    }
    DebugDispTriangleVectorPointerArray(ptrs, r1, g1, b1, a, reference->packed & 0x80000000);
    for (i = 0; i < 3; i++) {
        CollisionEdgeReference edge;
        CollisionReference other;
        Vec4 bnd1;
        Vec4 *p2;

        edge.object = reference->object;
        edge.packed = reference->packed;
        edge.edge = i;
        GetCollisionDBSurfBoundary(&bnd1, reference);
        if (!GetCollisionEdgePointerOtherSideDBData(&other, &edge))
            continue;
        p2 = debugPlane(&other);
        if (0.0f <= planeDistanceSplit(p2, &bnd1))
            continue;
        p3 = p2;
        vu0_scale3(&vec, p3, off);
        iosDlPushLayer(0x18);
        {
            Vec4 pos;
            char ctx[0x40];
            Vec4 *p = &pos;

            GetCollisionDBSurfBoundary(p, &other);
            pos.f[3] = 1.0f;
            vu0_add3(p, p, &vec);
            iosInitKPrintfContext3D(ctx, p, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1);
        }
        iosDlPopLayer();
        if (planeDistanceSplit(p3, &bnd1) < 0.0f) {
            Vec4 tmp;

            vu0_add3(&tmp, verts[i], &vec);
            ptrs[0] = &moved[i];
            ptrs[1] = &moved[nextVertex[i]];
            ptrs[2] = &tmp;
            DebugDispTriangleVectorPointerArray(ptrs, r2, g2, b2, a, 1);
        }
    }
}

static void func_000A6240(CollisionReference *reference, int highlight, float r1, float g1, float b1,
    float r2, float g2, float b2, int number, float a)
{
    struct { Vec4 *vertices[4]; char ctx[0x40]; float center[4]; } L;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int drawn = 0;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000) {
        func_000999E0(L.vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(L.vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    if (highlight) {
        u64 etc = surfaceAttribute(reference)->bits & 0xF80000000ULL;
        drawn = 1;
        if (etc == 0x200000000ULL || etc == 0xB80000000ULL) {
            DebugDispTriangleVectorPointerArray(L.vertices, 1.0f, 1.0f, 0.0f, a, 1);
        } else {
            drawn = 0;
        }
    }
    if (!drawn) {
        if (reference->packed & 0x80000000) {
            DebugDispTriangleVectorPointerArray(L.vertices, r1, g1, b1, a, 1);
        } else {
            DebugDispTriangleVectorPointerArray(L.vertices, r2, g2, b2, a, 1);
        }
    }
    if (number >= 0) {
        float *c = L.center;
        vu0_add3(c, L.vertices[0], L.vertices[1]);
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(c));
            vu0_load(6, (char *)(L.vertices[2]));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(c), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                             "lqc2 vf6, 0x0(%2)\n"
                             "vadd.xyz vf5, vf5, vf6\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c), "r"(c), "r"(L.vertices[2]) : "memory");
#endif
#ifdef TARGET_PC
        {
            int g2[4] = {0};
            { float t_ = (0.33333331f);
            __builtin_memcpy(g2, &t_, 4);
            }
            vu0_load(5, (char *)(c));
            VF(6) = vu0_bits(g2, 16);
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(c), 5);
        }
#else
        __asm__ __volatile__("mfc1 $2, %1\n"
                             "lqc2 vf5, 0x0(%0)\n"
                             "qmtc2.ni $2, vf6\n"
                             "vmulx.xyz vf5, vf5, vf6x\n"
                             "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(c), "f"(0.33333331f) : "memory", "$2");
#endif
        if (iosInitKPrintfContext3D(L.ctx, c, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1)) {
            kprintfContextCentering(L.ctx, "%d", number);
        }
    }
}

void DebugDispCollisionDBEdge(CollisionReference *reference, int edge)
{
    struct { Vec4 *pair[4] __attribute__((aligned(16))); Vec4 *vertices[4]; } L;
    Vec4 **v;
    Vec4 **p;
    int nodeIndex;
    int shapeIndex;
    LayoutClass *layout;

    if (*GetGlDebugSw() == 0) {
        return;
    }
    glLoadMatrixf(&UnitMatrix);
    glEnable(3);
    iosDlPushLayer(0x17);
    glBegin(2);
    glBlendFunc(5, 6);
    glZOffset(1.08f);
    glEnd();
    glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
    glBegin(8);
    glEnable(7);
    glBlendFunc(5, 1);
    glEnd();
    shapeIndex = reference->packed & 0xFFFFFF;
    nodeIndex = (reference->packed >> 24) & 0x7F;
    v = L.vertices;
    p = L.pair;
    layout = GetLayoutClass(reference->object);
    if (reference->packed & 0x80000000) {
        func_000999E0(v, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(v, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    { Vec4 **q = v + edge; p[0] = *q; }
    { Vec4 **q = v + nextVertex[edge]; p[1] = *q; }
    glBegin(1);
    glVertex4fv(L.pair[0]);
    glVertex4fv(L.pair[1]);
    glEnd();
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(8);
    glZOffset(1.0f);
    glEnable(8);
    glBlendFunc(5, 6);
    glEnd();
    iosDlPopLayer();
    glEnable(3);
}

void DebugDispCollisionDBEdgeAngle(CollisionReference *reference, int edge, float angle)
{
    struct { Vec4 *pair[4] __attribute__((aligned(16))); Vec4 point; char context[0x40]; Vec4 *vertices[4]; } L;
    Vec4 **vertices;
    Vec4 **pair;
    int nodeIndex;
    int shapeIndex;
    LayoutClass *layout;

    DebugDispCollisionDBEdge(reference, edge);
    shapeIndex = reference->packed & 0xFFFFFF;
    nodeIndex = (reference->packed >> 24) & 0x7F;
    vertices = L.vertices;
    pair = L.pair;
    layout = GetLayoutClass(reference->object);
    if ((int)reference->packed < 0) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    { Vec4 **q = vertices + edge; pair[0] = *q; }
    { Vec4 **q = vertices + nextVertex[edge]; pair[1] = *q; }
    lerp4(&L.point, L.pair[0], L.pair[1], 0.5f);
    if (iosInitKPrintfContext3D(L.context, &L.point, 1.0f, 1.0f, 1.0f, 1.0f, 0, 1) != 0) {
        kprintfContextCentering(L.context, "%d\xC5\xD9\n", (int)angle);
    }
}

static inline void dispSurface(void *db, int flags)
{
    triangleDispSetup();
    { register float m REGPIN("$f12") = -1.0f; trianglePolyColor(1, m, m, m, m); }
    func_000A6240(db, flags, 0.6f, 0.8f, 1.0f, 1.0f, 0.7f, 0.5f, -1, 0.2f);
}

/* Debug overlay for collision edges: draws each edge's surface, then every edge as a line between its two vertices (as
 * DebugDispCollisionDBEdge does). dispSurface pins the -1.0f colour to $f12, which loads it before $a0 = 1 as in the
 * Original. */
void DebugDispCollisionEdge(CollisionEdge *entries, int count)
{
    struct { Vec4 *pair[4] __attribute__((aligned(16))); Vec4 *vertices[4]; } L;
    Vec4 **v;
    Vec4 **p;
    int nodeIndex;
    int shapeIndex;
    int edge;
    LayoutClass *layout;

    if (*GetGlDebugSw() == 0) {
        return;
    }
    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    if (count > 0) {
        CollisionEdge *e = entries;
        register int n REGPIN("$19") = count;

        for (; n != 0; n--, e++) {
            if (e->object != 0)
                dispSurface(e, 0);
        }
    }
    glLoadMatrixf(&UnitMatrix);
    glEnable(3);
    iosDlPushLayer(0x17);
    glBegin(2);
    glBlendFunc(5, 6);
    glZOffset(1.08f);
    glEnd();
    glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
    glBegin(8);
    glEnable(7);
    glBlendFunc(5, 1);
    glEnd();
    if (count > 0) {
        register int k REGPIN("$19") = count;

        for (; k != 0; k--, entries++) {
            CollisionEdge *reference = entries;

            shapeIndex = reference->packed & 0xFFFFFF;
            nodeIndex = (reference->packed >> 24) & 0x7F;
            edge = reference->edge;
            v = L.vertices;
            p = L.pair;
            layout = GetLayoutClass(reference->object);
            if (reference->packed & 0x80000000) {
                func_000999E0(v, 0, layout, nodeIndex, shapeIndex);
            } else {
                planeVertices(v, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
            }
            { Vec4 **q = v + edge; p[0] = *q; }
            { Vec4 **q = v + nextVertex[edge]; p[1] = *q; }
            glBegin(1);
            glVertex4fv(L.pair[0]);
            glVertex4fv(L.pair[1]);
            glEnd();
        }
    }
    glBegin(8);
    glBlendFunc(5, 6);
    glEnd();
    glBegin(8);
    glZOffset(1.0f);
    glEnable(8);
    glBlendFunc(5, 6);
    glEnd();
    iosDlPopLayer();
    glEnable(3);
}

static inline void shapeCenter(Vec4 *out, CollisionReference *reference)
{
    struct { Vec4 *pair[4] __attribute__((aligned(16))); Vec4 *vertices[4]; } L;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if (reference->packed & 0x80000000)
        func_000999E0(L.vertices, 0, layout, nodeIndex, shapeIndex);
    else
        planeVertices(L.vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    out->q = L.vertices[0]->q;
    vu0_add4(out, out, L.vertices[1]);
    vu0_add4(out, out, L.vertices[2]);
    out->f[3] = 1.0f;
}

static inline void edgePointsInto(CollisionEdge *reference, Vec4 **pair, Vec4 **v)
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
    { Vec4 **q = v + edge; pair[0] = *q; }
    { Vec4 **q = v + nextVertex[edge]; pair[1] = *q; }
}

static inline void drawLine(Vec4 **pair)
{
    glBegin(1);
    glVertex3fv(pair[0]);
    glVertex3fv(pair[1]);
    glEnd();
}

/* Debug overlay for a collision finder's results: draws each shape (a different colour when another entry's centre
 * is at the same place), then every edge without a neighbour. The helpers follow DebugDispCollisionEdge. */
void DebugDispCollisionFinder(CollisionFinder *finder, int mode, int flags)
{
    Vec4 center;
    Vec4 other;
    int i;
    int j;
    int n = finder->capacity < finder->count ? finder->capacity : finder->count;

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
                            if (vu0_dist3(&center, &other) < 0.1f) {
                                found = 1;
                                func_000A6240(&finder->entries[i], flags, 0.5f, 0.0f, 1.0f, 1.0f, 0.0f, 0.5f,
                                    mode ? n : -1, 0.1f);
                                break;
                            }
                        }
                    }
                }
                if (!found)
                    func_000A6240(
                        &finder->entries[i], flags, 0.2f, 0.6f, 1.0f, 1.0f, 0.4f, 0.0f, mode == 1 ? n : -1, 0.1f);
            }
        }
    }
    if (mode < 3) {
        glColor4f(0.0f, 1.0f, 0.0f, 1.0f);
        glLoadMatrixf(&UnitMatrix);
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
                    Vec4 *pair[4];
                    Vec4 *vertices[4];

                    if (info[k].attribute) {
                        edgePointsInto(&info[k], pair, vertices);
                        drawLine(pair);
                    }
                    if (!GetCollisionEdgePointerOtherSideDBData(
                            (CollisionReference *)vertices, (CollisionEdgeReference *)&info[k])) {
                        struct { Vec4 *pair[4] __attribute__((aligned(16))); Vec4 *vertices[4]; } L;

                        edgePointsInto(&info[k], L.pair, L.vertices);
                        if (info[k].attribute)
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

void DebugDispManualEdgeCollisionDB(CollisionReference *reference, void *color, void *arg)
{
    CollisionEdge edges[3];
    Vec4 line[2];
    Vec4 *pair[2];
    int i;

    GetCollisionDBEdgeInfo(edges, reference);
    for (i = 0; i < 3; i++) {
        if (edges[i].attribute != 0) {
            edgePoints(pair, (CollisionEdgeReference *)&edges[i]);
            line[0].q = pair[0]->q;
            line[1].q = pair[1]->q;
            glDrawLineStrip(line, 2, &UnitMatrix, color, arg);
        }
    }
}

void DebugDispCollisionFinderKeep(CollisionFinder *f, float t)
{
    int i;
    int n = f->capacity < f->count ? f->capacity : f->count;

    iosDlPushLayer(0x17);
    glBegin(8);
    glEnable(7);
    glBlendFunc(5, 1);
    glEnd();
    glEnable(3);
    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    for (i = 0; i < n; i++) {
        if (f->entries[i].object != 0)
            func_000A5A28(&f->entries[i], 0.5f, 0.7f, 0.5f, 0.5f, 0.7f, 0.5f, 0.5f, 0.7f, 0.7f, 0.099999996f, t);
    }
    iosDlPopLayer();
}

static const Vec4 rayDirections[4] = {{.f = {1.0f, 0.0f, 0.0f, 0.0f}}, {.f = {-1.0f, 0.0f, 0.0f, 0.0f}},
    {.f = {0.0f, 1.0f, 0.0f, 0.0f}}, {.f = {0.0f, -1.0f, 0.0f, 0.0f}}};

static inline void quatRotation(void *dst, void *q)
{
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(dst), 14);
        vu0_store((char *)(dst) + 0x10, 15);
        vu0_store((char *)(dst) + 0x20, 16);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(dst), "r"(q) : "memory");
#endif
}

static inline void quatMatrix(void *dst, void *q, void *t)
{
    quatRotation(dst, q);
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(t));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(dst) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(dst), "r"(t));
#endif
}

static inline void rotateAndMove(void *out, void *v, void *pos, void *q)
{
#ifdef TARGET_PC
    {
        vu0_load(8, (char *)(v));
        vu0_load(18, (char *)(pos));
        vu0_move(&VF(18), VU0_W, VF(0));
    }
#else
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf18, 0x0(%1)\n"
                         "vmove.w vf18, vf0\n"
                         :
                         : "r"(v), "r"(pos));
#endif
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_mul(&vu0_acc, VU0_XYZW, VF(14), vu0_bc(VF(8), 0));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(15), vu0_bc(VF(8), 1));
        vu0_madd(&vu0_acc, VU0_XYZW, VF(16), vu0_bc(VF(8), 2));
        vu0_madd(&VF(10), VU0_XYZW, VF(18), vu0_bc(VF(8), 3));
        vu0_store((char *)(out), 10);
    }
#else
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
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
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(q)
                         : "memory");
#endif
}

static inline void hitPointLastFrame(void *p, void *hit, void *pos)
{
    func_0009D8F8(p, GetGeometryPointerCollisionDB(hit), pos, 0);
}

/* Finds a point to put the camera at when the view ray from `to` back to `from` is blocked. Four parallel rays at
 * `radius` around it are tested; if one hits, the ray is turned around `to` (binary search, 7 steps) until it is
 * free, and shortened if even the full turn is blocked. Returns whether anything was hit. */
int GetRayVolumeUncollisionPoint(Vec4 *out, Vec4 *from, Vec4 *to, Vec4 *target, float radius, void *group,
    CollisionObjectFilter objectFilter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user)
{
    Vec4 offset;
    Vec4 start;
    Vec4 end;
    Vec4 normal;
    CollisionPoint hit;
    Vec4 mtx[4];
    Vec4 dir;
    Vec4 up;
    Vec4 rot;
    Vec4 plane;
    int i;
    int found;

    vu0_sub3(&dir, to, from);
    vu0_normalize3(&dir, &dir);
    iosGetArbitraryUpVectorElement(&up, &dir);
    GetQuaternionByAxisDirZY(&rot, &dir, &up);
    quatRotation(mtx, &rot);
    vu0_clear(&mtx[3]);
    for (i = 0; i < 4; i++) {
        vu0_apply(&offset, mtx, (void *)&rayDirections[i]);
        vu0_scale3(&offset, &offset, radius);
        vu0_add3(&start, from, &offset);
        vu0_add3(&end, to, &offset);
        found = ClipCollisionDirectCallBack(
            &hit, &start, &end, group, objectFilter, nodeFilter, boundsFilter, surfaceFilter, user);
        if (found) {
            hitPointLastFrame(&plane, &hit, &hit.position);
            vu0_sub3(&normal, &plane, &hit.position);
            break;
        }
    }
    if (found) {
        Vec4 toFrom;
        Vec4 ray;
        Vec4 cross;
        Vec4 away;
        Vec4 rayDir;
        Vec4 tmp;
        Vec4 result;
        Vec4 center;
        Vec4 moved;
        Vec4 m[4];
        Vec4 q;
        Vec4 p0;
        Vec4 p1;
        float angle;
        int k;
        int j;

        vu0_sub3(&cross, from, &end);
        vu0_sub3(&cross, &cross, &normal);
        vu0_normalize3(&cross, &cross);
        vu0_sub3(&ray, to, from);
        vu0_normalize3(&rayDir, &ray);
        vu0_sub3(&tmp, to, target);
        vu0_add3(&away, &tmp, &normal);
        vu0_normalize3(&away, &away);
        angle = iosGetACosfExact(vu0_dot3(&rayDir, &away));
        vu0_sub3(&toFrom, from, target);
        vu0_length3(&toFrom);
        vu0_normalize3(&toFrom, &toFrom);
        if (angle > 0.01f) {
            vu0_cross(&plane, &toFrom, &cross);
            vu0_normalize3(&plane, &plane);
        } else {
            plane.q = YUnitVector.q;
        }
        CompletePlaneD(&plane, from);
        k = 0;
        vu0_scale3(&center, &ray, -1.0f);
        offset.f[3] = 1.0f;
    again:
        if (k < 2) {
            float hi;
            float lo;
            float cur;

            center.f[3] = 1.0f;
            vu0_add3(&moved, &center, &offset);
            hi = angle;
            lo = 0.0f;
            cur = angle;
            for (j = 0; j < 7; j++) {
                SetQuaternionByAxisRotateVWithNoRegularize(&q, -(int)(cur * 32768.0f / 3.14159265f), &plane);
                quatMatrix(m, &q, to);
                vu0_apply(&p0, m, &moved);
                vu0_apply(&p1, m, &offset);
                if (ClipCollisionDirectCallBack(
                        &hit, &p0, &p1, group, objectFilter, nodeFilter, boundsFilter, surfaceFilter, user)) {
                    if (j == 0) {
                        float d;
                        float len;

                        if (!ClipCollisionDirectCallBack(
                                &hit, &p1, &p0, group, objectFilter, nodeFilter, boundsFilter, surfaceFilter, user))
                            return found;
                        d = vu0_dist3(&hit.position, &p1);
                        len = vu0_dist3(&p0, &p1);
                        vu0_scale3(&center, &center, (d > 0.2f ? d - 0.2f : 0.0f) / len);
                        k++;
                        goto again;
                    }
                    lo = cur;
                } else {
                    hi = cur;
                }
                cur = (lo + hi) * 0.5f;
            }
            SetQuaternionByAxisRotateVWithNoRegularize(&p0, -(int)(hi * 32768.0f / 3.14159265f), &plane);
            rotateAndMove(&result, &center, to, &p0);
        }
        vu0_sub3(&moved, &result, to);
        vu0_scale3(&moved, &moved, vu0_dist3(to, from) / vu0_length3(&moved));
        vu0_add3(out, to, &moved);
    } else {
        out->q = from->q;
    }
    return found;
}

static int func_000A80F0(CollisionReference *reference, void *user)
{
    u64 attr = surfaceAttribute(reference)->bits;
    u64 kind = attr & 0xF80000000ULL;
    u64 sound = attr & 0x7C000000;

    if (kind == 0x200000000ULL || kind == 0xB80000000ULL || kind == 0x300000000ULL || kind == 0x500000000ULL
        || kind == 0x380000000ULL)
        return 0;
    if (sound == 0x04000000 || sound == 0x34000000 || sound == 0x64000000 || sound == 0x68000000)
        return 0;
    return 1;
}

int CollisionPlaneJudgeCallbackParticle(CollisionReference *reference)
{
    return (surfaceAttribute(reference)->bits & 0xF80000000ULL) != 0x380000000ULL;
}

/* Judges whether a collision plane stops an arrow, from its attribute bits. */
int CollisionPlaneJudgeCallbackArrow(CollisionReference *reference)
{
    u64 attr = surfaceAttribute(reference)->bits;
    u64 kind = attr & 0xF80000000ULL;
    u64 sound = attr & 0x7C000000;
    u64 camera = attr & 0x3C0000000000ULL;
    int ret;

    if (kind == 0x380000000ULL) return 0;
    if (!(sound == 0x30000000 || sound == 0x34000000 || sound == 0x64000000 || sound == 0x68000000 ||
            sound == 0x6C000000 || sound == 0x24000000) &&
        !(kind == 0x300000000ULL || kind == 0x500000000ULL || kind == 0x200000000ULL || kind == 0xB80000000ULL ||
            kind == 0x80000000ULL || kind == 0x280000000ULL) &&
        camera != 0x80000000000ULL)
        ret = 1;
    else ret = 0;
    return ret;
}

/* Judges whether a collision plane blocks camera movement from its attribute bits. */
int CollisionPlaneJudgeCallbackCameraMove(CollisionReference *reference)
{
    u64 attr = surfaceAttribute(reference)->bits;
    u64 kind = attr & 0xF80000000ULL;
    u64 sound = attr & 0x7C000000;
    u64 camera = attr & 0x3C0000000000ULL;
    int ret;

    if (kind == 0x280000000ULL) return 1;
    if (camera == 0x200000000000ULL) return 0;
    if (!(sound == 0x30000000 || sound == 0x34000000 || sound == 0x64000000 || sound == 0x68000000 ||
            sound == 0x6C000000 || sound == 0x24000000) &&
        !(kind == 0x300000000ULL || kind == 0x500000000ULL || kind == 0x200000000ULL || kind == 0xB80000000ULL ||
            kind == 0x80000000ULL || kind == 0x280000000ULL) &&
        camera != 0x80000000000ULL)
        ret = 1;
    else ret = 0;
    return ret;
}

/* Judges whether a collision plane blocks camera visibility from its attribute bits. */
int CollisionPlaneJudgeCallbackCameraVisibility(CollisionReference *reference)
{
    u64 attr = surfaceAttribute(reference)->bits;
    u64 sound = attr & 0x7C000000;
    u64 kind = attr & 0xF80000000ULL;
    u64 camera = attr & 0x3C0000000000ULL;
    int ret;

    if (camera == 0x40000000000ULL || camera == 0x200000000000ULL) return 0;
    if (!(sound == 0x30000000 || sound == 0x34000000 || sound == 0x64000000 || sound == 0x68000000 ||
            sound == 0x6C000000 || sound == 0x24000000) &&
        !(kind == 0x300000000ULL || kind == 0x500000000ULL || kind == 0x200000000ULL || kind == 0xB80000000ULL ||
            kind == 0x80000000ULL || kind == 0x280000000ULL) &&
        camera != 0x80000000000ULL)
        ret = 1;
    else ret = 0;
    return ret;
}

int CollisionPlaneJudgeCallbackCameraLeave(CollisionReference *reference)
{
    return (surfaceAttribute(reference)->bits & 0x3C0000000000ULL) == 0x80000000000ULL;
}

int ClipEdgeLinkDBFinder(Vec4 *out, Vec4 *start, Vec4 *finish, WallFinder *finder, float height)
{
    int hits = 0;
    int remaining = finder->count;
    WallEntry *entry = finder->entries;
    if (remaining != 0) {
        Vec4 end;
        Vec4 parameters;
        memset(&parameters, 0, 16);
        parameters.f[1] = height;
        end.q = finish->q;
        if (remaining > 0) {
          do {
            if (func_000A41A0(out, start, &end, &entry->edge, &parameters)) {
                end.q = out->q;
                hits++;
            }
            remaining--;
            entry++;
          } while (remaining != 0);
        }
    }
    return hits != 0;
}

/* Resets a collision point: position and local (0, 0, 0, 1), t 1. */
void ConstructorCollisionPoint(CollisionPoint *point)
{
    /* As vectors: the first holds the reference, s and t, the fourth kind. */
    union { float vector[5][4]; CollisionPoint point;
    } initial = {{{0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 1.0f}, {0.0f, 0.0f, 0.0f, 0.0f},
        {0.0f, 0.0f, 0.0f, 0.0f}, {0.0f, 0.0f, 0.0f, 1.0f}}};

    *point = initial.point;
}

static inline void setCollisionDynamics(CollisionDynamics *dynamics, const CollisionDynamics value)
{
    *dynamics = value;
}

/* Resets a collision dynamics record: position (0, 0, 0, 1), plane normal +y, no surface. The record must go
 * through a const by-value parameter: gcc 2.96 takes reads of a const object not to overlap the initializer's
 * stores and moves them ahead of the two 1.0f stores, so the record gets zeros there, a compiler bug the Original
 * has as well. */
void ConstructorCollisionDynamics(CollisionDynamics *dynamics)
{
#ifdef TARGET_PC
    /* Zeros, as the Original's miscompiled record is (#1252). */
    __builtin_memset(dynamics, 0, sizeof(*dynamics));
    return;
#endif
    setCollisionDynamics(
        dynamics, (CollisionDynamics){{.v = {0.0f, 0.0f, 0.0f, 1.0f}}, {.v = {0.0f, 1.0f, 0.0f, 0.0f}}, {0, 0}});
}

void CopyCollisionPoint(CollisionPoint *dst, CollisionPoint *src)
{
    CopyGeometryPointer(dst, src);
    dst->position.q = src->position.q;
}

void CopyCollisionDynamics(CollisionDynamics *dst, CollisionDynamics *src)
{
    CollisionReference *from;
    CollisionReference *to;

    dst->position.q = src->position.q;
    dst->plane.q = src->plane.q;
    from = &src->reference;
    to = &dst->reference;
    to->object = from->object;
    to->packed = from->packed;
}

void FilterCopyCollisionDynamics(CollisionDynamics *dst, CollisionDynamics *src)
{
    CollisionReference *from;
    CollisionReference *to;

    dst->position.q = src->position.q;
    scale4At(&dst->plane, &src->plane, 1.0f / vu0_length3(&src->plane));
    from = &src->reference;
    to = &dst->reference;
    to->object = from->object;
    to->packed = from->packed;
}

void ConvertFromCollisionPointToDynamics(CollisionDynamics *out, CollisionPoint *point)
{
    Vec4 *plane;
    CollisionReference *reference;

    out->position.q = point->position.q;
    plane = GetGeometryPointerSurfacePlane(point);
    reference = &out->reference;
    out->plane.q = plane->q;
    reference->object = point->object;
    reference->packed = point->packed;
}

void ResetCollisionDebug(void)
{
    D_00136EF0 = 0;
}

void DebugDispCollisionDB(void *db, int flags)
{
    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    func_000A6240(db, flags, 0.6f, 0.8f, 1.0f, 1.0f, 0.7f, 0.5f, -1, 0.2f);
}

void DebugDispCollisionDBShine(void *db, float f)
{
    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    func_000A6240(db, 0, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, -1, f);
}

void dispVuCollisionDB(CollisionReference *reference, Vec4 *vertices)
{
    Vec4 *out[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    if ((int)reference->packed < 0) {
        func_000999E0(out, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(out, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    vertices[0].q = out[0]->q;
    vertices[1].q = out[1]->q;
    vertices[2].q = out[2]->q;
}

void DebugDispManualEdgeCollisionFinder(CollisionFinder *f, void *a1, void *a2)
{
    int i;

    for (i = 0; i < (f->capacity < f->count ? f->capacity : f->count); i++) {
        if (f->entries[i].object != 0) {
            DebugDispManualEdgeCollisionDB(&f->entries[i], a1, a2);
        }
    }
}

void _CalcCollisionMultiDepSurfBoundary(void *out, int unused, CollisionCaches *shared, CollisionCaches *nodes,
    Vec4 (*matrices)[4], CollisionNode *collisionNodes, int **sharedVertices, CollisionPlane *plane)
{
    Vec4 *vertices[4];

    func_0009AE78(vertices, 0, shared, nodes, matrices, collisionNodes, sharedVertices, plane);
    triangleSphereAsm(out, vertices[0], vertices[1], vertices[2], 1.0f / 3.0f);
}

int FlushCollisionWorkByWorkStruct(CollisionWork *work, int nodeCount, int planeCount, int sharedVertexCount)
{
    int n;
    CollisionCaches *caches;

    caches = work->nodes;
    if (nodeCount > 0) {
        n = nodeCount;
        do {
            n -= 1;
            FlushModifiedManager(&caches->vertices);
            FlushModifiedManager(&caches->planes);
            FlushModifiedManager(&caches->bounds);
            FlushModifiedManager(&caches->normals);
            caches++;
        } while (n != 0);
    }
    if (sharedVertexCount != 0) {
        FlushModifiedManager(&work->shared.vertices);
        FlushModifiedManager(&work->shared.normals);
    }
    if (planeCount != 0) {
        FlushModifiedManager(&work->shared.planes);
        FlushModifiedManager(&work->shared.bounds);
    }
    work->sphereValid = 0;
    return 1;
}

void ReleaseCollisionWork(void **work)
{
    iosFree(work[0]);
    work[0] = 0;
}

void FlushCollisionWorkImmediate(CollisionWork *work)
{
    DeleteAllTwoWayLink(work->link, func_000AE858);
    iosMallocSetExecGarbageCallback(work, (void *)-1, 0);
}

int Check_InVariableXZSurfJudgeFunc_LowerSurface(float *out, void *obj, Vec4 *pos)
{
    CollisionPoint result;
    Vec4 end;
    CollisionResource *judge = GetLayoutClass(obj)->collision->resource;
    WaterTriangle *target = judge->water;
    int id;

    end.q = pos->q;
    end.v.y += -1000.0f;
    if (out != 0)
        *out = 3.40282347e+38f;
    if (!ClipCollisionDirectCallBackOneObj(&result, pos, &end, obj, 0, 0, func_000AE020, 0))
        return 0;
    id = func_000AE060(GetGeometryPointerCollisionDB(&result));
    if (judge->version < 4 ? id != target->ids[0] : judge->waterIds[id] != target->ids[1])
        return 0;
    if (out != 0)
        *out = pos->v.y - result.position.v.y;
    return 1;
}

/* Finds the first group object whose variable XZ surface clips the segment, and reports the hit in object space. */
int ClipCollisionVariableXZSurfaceCB(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group, int strict,
    CollisionObjectFilter objectFilter, WaterFilter filter, WaterHitCallback callback, void *user)
{
    Vec4 *hit;
    Vec4 water[5]; /* The hit and the inverse of the object's matrix. */
    void *found = 0;
    void *object = 0;
    void **it;

    hit = water;

    for (it = isysGroupForFirst(group, 0); it; it = isysGroupForNext(it, 0)) {
        object = *it;
        if (GetLayoutClass(object)->active != 0 && (objectFilter == 0 || objectFilter(object, user) != 0)) {
            int ok;
            LayoutClass *layout;
            CollisionResource *resource = GetLayoutClass(object)->collision->resource;

            if (resource->version >= 2 && resource->waterCount != 0 &&
                func_0009C0B0(water, a, b, object, strict, filter, callback, user))
                ok = 1;
            else
                ok = 0;
            if (ok) {
                if (out) {
                    out->position.q = hit->q;
                    layout = GetLayoutClass(object);
                    out->object = object;
                    vu0_invert(&water[1], layout->runtime.localToWorld);
                    vu0_apply(&out->local, &water[1], water);
                    out->kind = 10;
                }
                found = object;
                break;
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return (int)found;
}

static inline int clipKeepEntry(CollisionPoint *point, Vec4 *auxiliary, Vec4 *start, Vec4 *cur, float keep,
                           CollisionReference *entry)
{
    Vec4 pos;
    int r;
    int k = 0;
    pos.q = cur->q;
    r = func_000A0DE8(point, auxiliary, start, &pos, keep, entry);
    if (r == 1) {
        k = 1;
        pos.q = point->position.q;
    }
    if (r == 0) {
        if (func_000A1580(point, auxiliary, start, &pos, keep, entry))
            k = 1;
    }
    return k;
}

/* Clips a segment against each entry of a finder, with a keep distance the callback chooses per object, and keeps
 * the nearest hit. */
int ClipCollisionFinderWithVariableKeepCB(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
                                          float (*getKeep)(void *object, void *user), CollisionSurfaceFilter filter,
                                          CollisionHitCallback onHit, void *user)
{
    int result = 0;
    int count;
    out->position.q = finish->q;
    count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        CollisionReference *entry = finder->entries;
        void *last = 0;
        float keep = 0.0f;
        while (--count != -1) {
            void *object = entry->object;
            if (object != 0 && (filter == 0 || filter(entry, user))) {
                int r;
                if (last != object) {
                    keep = getKeep(object, user);
                    last = object;
                }
                if (0.0f < keep)
                    r = clipKeepEntry(&point, &auxiliary, start, &out->position, keep, entry);
                else
                    r = func_000A3F00(&point, &auxiliary, start, &out->position, entry);
                if (r != 0) {
                    result = r;
                    out->position.q = point.position.q;
                    out->plane.q = auxiliary.q;
                    copyReference(&out->reference, entry);
                    if (onHit != 0)
                        onHit(entry, result, user);
                }
            }
            entry++;
        }
    }
    return result;
}

static inline int clipKeepEntry4D(CollisionPoint *point, Vec4 *auxiliary, Vec4 *start, Vec4 *cur, float keep,
                           CollisionReference *entry)
{
    Vec4 local;
    Vec4 pos;
    int r;
    int k = 0;
    func_0009D8F8(&local, entry, start, 1);
    pos.q = cur->q;
    r = func_000A0DE8(point, auxiliary, &local, &pos, keep, entry);
    if (r == 1) {
        k = 1;
        pos.q = point->position.q;
    }
    if (r == 0) {
        if (func_000A1580(point, auxiliary, &local, &pos, keep, entry))
            k = 1;
    }
    return k;
}

static inline int clipEntry4D(CollisionPoint *point, Vec4 *start, Vec4 *cur, CollisionReference *entry)
{
    Vec4 local;
    Vec4 pos;
    func_0009D8F8(&local, entry, start, 1);
    pos.q = cur->q;
    return ClipCollisionDB(point, &local, &pos, entry);
}

/* ClipCollisionFinderWithVariableKeepCB with the start point moved back to where each surface was. */
int ClipCollisionFinderWithVariableKeep4DCB(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
                                            float (*getKeep)(void *object, void *user), CollisionSurfaceFilter filter,
                                            CollisionHitCallback onHit, void *user)
{
    int result = 0;
    int count;
    out->position.q = finish->q;
    count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        CollisionReference *entry = finder->entries;
        void *last = 0;
        float keep = 0.0f;
        while (--count != -1) {
            void *object = entry->object;
            if (object != 0 && (filter == 0 || filter(entry, user))) {
                int r;
                if (last != object) {
                    keep = getKeep(object, user);
                    last = object;
                }
                r = 0.0f < keep ? clipKeepEntry4D(&point, &auxiliary, start, &out->position, keep, entry)
                                : clipEntry4D(&point, start, &out->position, entry);
                if (r != 0) {
                    result = r;
                    out->position.q = point.position.q;
                    out->plane.q = auxiliary.q;
                    copyReference(&out->reference, entry);
                    if (onHit != 0)
                        onHit(entry, result, user);
                }
            }
            entry++;
        }
    }
    return result;
}

/* GetCollisionDB with the caller's filters. */
void GetCollisionDBCallBack(CollisionFinder *finder, void *group, Vec4 *a, Vec4 *b, float margin,
    CollisionObjectFilter filter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user)
{
    FlushCollisionFinder(finder);
    addGroup(finder, group, a, b, margin, filter, nodeFilter, boundsFilter, surfaceFilter, user);
}

/* GetCollisionDBCallBack without the flush. */
void AddCollisionDBCallBack(CollisionFinder *finder, void *group, Vec4 *a, Vec4 *b, float margin,
    CollisionObjectFilter filter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user)
{
    addGroup(finder, group, a, b, margin, filter, nodeFilter, boundsFilter, surfaceFilter, user);
}

int GetCollisionDBCurrentPointOnLastPlane(Vec4 *out, CollisionReference *reference, Vec4 *point)
{
    return func_0009D8F8(out, reference, point, 0);
}

void GetCollisionDBVertexPoint(Vec4 **out, CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(out, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(out, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
}

void GetCollisionDBRegion(Vec4 *center, float *radius, Vec4 *a, Vec4 *b, float margin)
{
    float half[4];

    func_000ADFC8(center, half, a, b);
    *radius = margin + half[0];
}

void GetCollisionDBPositionWithST(float *out, CollisionReference *reference, float s, float t)
{
    float d1[4];
    float d2[4];
    float a[4];
    float b[4];
    Vec4 *v[4];
    float *pd1 = d1;
    float *pd2 = d2;
    Vec4 **pv = v;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    if ((int)reference->packed < 0) {
        func_000999E0(pv, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(pv, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[1]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[1]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(30, (char *)(v[0]));
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pd1), 31);
    }
#else
    __asm__ __volatile__("lqc2 vf30, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%1)\n"
                         : : "r"(v[0]), "r"(pd1) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[2]));
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pd2), 31);
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n"
                         "vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%1)\n"
                         : : "r"(v[2]), "r"(pd2) : "memory");
#endif
    {
        Vec4 *base = v[0];
        vu0_scale3(a, d1, s);
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(pd2));
            { __typeof__((t) + 0) t_ = (t); VF(6) = vu0_bits(&t_, sizeof(t_)); }
            vu0_mul(&VF(5), VU0_XYZ, VF(5), vu0_bc(VF(6), 0));
            vu0_store((char *)(b), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "qmtc2.ni %1, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%2)\n"
                             : : "r"(pd2), "r"(t), "r"(b) : "memory");
#endif
        vu0_add3(out, a, b);
#ifdef TARGET_PC
        {
            vu0_load(5, (char *)(base));
            vu0_load(6, (char *)(out));
            vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
            vu0_store((char *)(out), 5);
        }
#else
        __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%1)\n"
                             : : "r"(base), "r"(out) : "memory");
#endif
    }
}

void GetCollisionDBPositionWithNodeLocalPos(Vec4 *out, CollisionReference *reference, Vec4 *position)
{
    int packedNode = NODE_BYTE(reference);

    vu0_apply(out, GetLayoutClass(reference->object)->runtime.matrices[packedNode & 0x7F], position);
}

void GetCollisionDBQuaternion(Vec4 *out, CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        out->q = layout->runtime.quaternions[nodeIndex];
        return;
    }
    func_0009E2D8(out, layout, layout->collision->resource->nodes[nodeIndex].planes.indices[shapeIndex]);
}

void GetCollisionDBOriginQuatPos(Vec4 *out, CollisionReference *reference)
{
    unsigned int packed = reference->packed;
    int nodeIndex = (packed >> 24) & 0x7F;
    int shapeIndex = packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        out[0].q = layout->runtime.quaternions[nodeIndex];
        out[1].q = layout->runtime.matrices[nodeIndex][3].q;
    } else {
        out[1].q = func_0009E2D8(out, layout,
            layout->collision->resource->nodes[nodeIndex].planes.indices[shapeIndex])->q;
    }
}

void *GetCollisionDBVectorPlane(void *edgeA, void *edgeB, CollisionReference *reference)
{
    Vec4 *vertices[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    if ((int)reference->packed < 0) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(vertices[1]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(vertices[1]));
#endif
    vuLoad(vertices[0]);
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(edgeA), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n"
                         : : "r"(edgeA) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(vertices[2]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)" : : "r"(vertices[2]));
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(edgeB), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n"
                         : : "r"(edgeB) : "memory");
#endif
    return vertices[0];
}

/* The surface's plane. A single EntryModifiedManager call is shared through goto end, and __builtin_expect on the
 * packed sign gives bgez instead of bgezl. */
Vec4 *GetCollisionDBPlane(CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);
    Vec4 *entry;
    CollisionCache *mc;
    int mi;
    Vec4 *v[4];
    int aux[4];
    Vec4 *v2[4];
    VertexRef aux2[4];
    if (__builtin_expect((int)reference->packed < 0, 1)) {
        CollisionCache *cache = &layout->runtime.work->nodes[nodeIndex].planes;
        entry = &cache->values[shapeIndex];
        if (cache->flags[shapeIndex] != 0) goto end;
        func_000999E0(v, aux, layout, nodeIndex, shapeIndex);
        computePlane(entry, v);
        mc = cache; mi = shapeIndex;
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt;
        int plane = resource->nodes[nodeIndex].planes.indices[shapeIndex];
        CollisionCache *cache = &layout->runtime.work->shared.planes;
        entry = &cache->values[plane];
        if (cache->flags[plane] != 0) goto end;
        rt = &layout->runtime;
        func_0009AE78(v2, aux2, &rt->work->shared, rt->work->nodes, rt->matrices,
            resource->nodes, resource->sharedVertices, &resource->planes[plane]);
        computePlane(entry, v2);
        mc = cache; mi = plane;
    }
    EntryModifiedManager(mc, mi);
end:
    return entry;
}

void GetCollisionDBAttribute(s128 *out, CollisionReference *reference)
{
    *out = *(s128 *)surfaceAttribute(reference);
}

CollisionAttribute *GetCollisionDBAttributeAdr(CollisionReference *reference)
{
    return surfaceAttribute(reference);
}

int ClipCollisionDBDoubleSide(CollisionPoint *out, Vec4 *a, Vec4 *b, CollisionReference *reference)
{
    int result = 0;

    if (ClipCollisionDB(out, a, b, reference) != 0 || ClipCollisionDB(out, b, a, reference) != 0)
        result = 1;
    return result;
}

CollisionReference *ClipCollisionFinderCallBack(CollisionPoint *out, Vec4 *start, Vec4 *finish,
    CollisionFinder *finder, CollisionSurfaceFilter filter, void *user)
{
    int count = finder->count;

    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 end;
        CollisionReference *entry = finder->entries;
        CollisionReference *found = 0;
        int remaining;

        end.q = finish->q;
        for (remaining = count - 1; remaining != -1; remaining--) {
            if (entry->object != 0 && filter(entry, user) && ClipCollisionDB(out, start, &end, entry)) {
                end.q = out->position.q;
                found = entry;
            }
            entry++;
        }
        if (found != 0) {
            out->object = found->object;
            out->packed = found->packed;
        }
        return found;
    }
    return 0;
}

CollisionReference *ClipCollisionFinder(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder)
{
    int count = finder->count;

    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 end;
        CollisionReference *entry = finder->entries;
        CollisionReference *found = 0;
        int remaining;

        end.q = finish->q;
        for (remaining = count - 1; remaining != -1; remaining--) {
            if (entry->object != 0 && ClipCollisionDB(out, start, &end, entry)) {
                end.q = out->position.q;
                found = entry;
            }
            entry++;
        }
        if (found != 0) {
            out->object = found->object;
            out->packed = found->packed;
        }
        return found;
    }
    return 0;
}

int ClipCollisionFinder4D(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder)
{
    int count = finder->capacity < finder->count ? finder->capacity : finder->count;
    CollisionReference *entry = finder->entries;
    CollisionReference *found;
    int remaining;
    Vec4 end;
    s128 local;

    if (count != 0) {
        end.q = finish->q;
        found = 0;
        for (remaining = count - 1; remaining != -1; remaining--) {
            if (entry->object != 0) {
                func_0009D8F8((Vec4 *)&local, entry, start, 1);
                if (ClipCollisionDB(out, (Vec4 *)&local, &end, entry)) {
                    end.q = out->position.q;
                    found = entry;
                }
            }
            entry++;
        }
        if (found != 0) {
            out->object = found->object;
            out->packed = found->packed;
        }
        return 0;
    }
    return 0;
}

int ClipCollisionFinderWithKeep(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep)
{
    int count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        CollisionReference *entry = finder->entries;
        int found = 0;
        out->position.q = finish->q;
        while (--count != -1) {
            if (entry->object != 0 && func_000AE6F8(&point, &auxiliary, start, &out->position, keep, entry)) {
                found = 1;
                out->position.q = point.position.q;
                out->plane.q = auxiliary.q;
                copyReference(&out->reference, entry);
            }
            entry++;
        }
        if (found != 0)
            return 1;
    }
    return 0;
}

int ClipCollisionFinderWithKeep4D(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep)
{
    int count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        CollisionReference *entry = finder->entries;
        int found = 0;
        out->position.q = finish->q;
        while (--count != -1) {
            if (entry->object != 0 && func_000AE618(&point, &auxiliary, start, &out->position, entry, keep)) {
                found = 1;
                out->position.q = point.position.q;
                out->plane.q = auxiliary.q;
                copyReference(&out->reference, entry);
            }
            entry++;
        }
        if (found != 0)
            return 1;
    }
    return 0;
}

static inline int clipKeepLocal(CollisionPoint *p, Vec4 *a, Vec4 *s, Vec4 *e, CollisionReference *f, float k)
{
    return func_000AE618(p, a, s, e, f, k);
}

/* Whether something nips the segment: 1 once a hit's plane faces away from an earlier hit's. The call goes through an
 * inline helper, so its &auxiliary argument is rebuilt instead of reusing the register the dot product's pointer lives
 * in. */
int NippingCheckCollisionFindetWithKeep4D(Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep)
{
    int count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    if (count != 0) {
        Vec4 normal;
        Vec4 end;
        Vec4 auxiliary;
        CollisionPoint point;
        CollisionReference *entry = finder->entries;
        int found = 0;
        end.q = finish->q;
        while (--count != -1) {
            if (entry->object != 0 && clipKeepLocal(&point, &auxiliary, start, &end, entry, keep)) {
                if (found != 0 && vu0_dot3(&auxiliary, &normal) < 0.0f)
                    return 1;
                found = 1;
                end.q = point.position.q;
                normal.q = auxiliary.q;
            }
            D_00136EF0++;
            entry++;
        }
    }
    return 0;
}

int ClipCollisionFinderWithKeep_VWallOnly(KeepResult *out, Vec4 *start, Vec4 *finish, WallFinder *finder, float keep)
{
    int status = 0;
    int count;
    out->position.q = finish->q;
    count = finder->count;
    if (count != 0) {
        Vec4 begin;
        Vec4 auxiliary;
        CollisionPoint point;
        WallEntry *entry = finder->entries;
        begin.q = start->q;
        while (--count != -1) {
            int result = func_000A2B30(&point, &auxiliary, &begin, &out->position, keep, entry, finder);
            if (result != 0) {
                if (result == 5 || result == 6)
                    begin.q = point.position.q;
                status = result;
                out->position.q = point.position.q;
                out->plane.q = auxiliary.q;
                copyReference(&out->reference, (CollisionReference *)&entry->edge);
            }
            entry++;
        }
    }
    return status;
}

int ClipCollisionFinderWithKeepSlopeLimit(
    KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder, WallFinder *walls, float f12)
{
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;

        n = walls->count;
        if (n != 0) {
            e.q = start->q;
            n--;
            cur = walls->entries;
            while (n != -1) {
                r = func_000A2B30(&pt, &aux, &e, &out->position, f12, cur, walls);
                if (r != 0) {
                    if (r - 5 < 2U)
                        e.q = pt.position.q;
                    ret = r;
                    out->position.q = pt.position.q;
                    out->plane.q = aux.q;
                    copyReference(&out->reference, (CollisionReference *)cur);
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0) {
                last.q = out->position.q;
                r2 = clipEntry(&point, &normal, start, &last, cur2, f12);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, &normal, start, &last, f12, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

int ClipCollisionFinderWithKeepSlopeLimitCB(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, CollisionSurfaceFilter filter, CollisionHitCallback callback, void *user, float f12)
{
    int ret = 0;
    WallEntry *cur;
    int n;
    CollisionReference *cur2;
    int n2;
    int r;
    int r2;
    int ok;

    out->position.q = end->q;
    if (walls != 0) {
        Vec4 e;
        Vec4 aux;
        CollisionPoint pt;

        n = walls->count;
        if (n != 0) {
            n--;
            cur = walls->entries;
            e.q = start->q;
            while (n != -1) {
                if (filter((CollisionReference *)cur, user) != 0) {
                    r = func_000A2B30(&pt, &aux, &e, &out->position, f12, cur, walls);
                    if (r != 0) {
                        if (r - 5 < 2U)
                            e.q = pt.position.q;
                        ret = r;
                        out->position.q = pt.position.q;
                        out->plane.q = aux.q;
                        copyReference(&out->reference, (CollisionReference *)cur);
                        if (callback != 0)
                            callback((CollisionReference *)cur, ret, user);
                    }
                }
                n--;
                cur++;
            }
        }
    }
    n2 = finder->count;
    if (finder->capacity < n2)
        n2 = finder->capacity;
    if (n2 != 0) {
        Vec4 normal;
        CollisionPoint point;
        Vec4 last;

        n2--;
        cur2 = finder->entries;
        while (n2 != -1) {
            if (cur2->object != 0 && filter(cur2, user) != 0) {
                last.q = out->position.q;
                r2 = clipEntry(&point, &normal, start, &last, cur2, f12);
                ok = 0;
                if (r2 == 1) {
                    ok = 1;
                    last.q = point.position.q;
                }
                if (r2 == 0) {
                    if (func_000A1580(&point, &normal, start, &last, f12, cur2) != 0)
                        ok = 1;
                }
                if (ok != 0) {
                    ret = ok;
                    out->position.q = point.position.q;
                    out->plane.q = normal.q;
                    copyReference(&out->reference, cur2);
                    if (callback != 0)
                        callback(cur2, ret, user);
                }
            }
            n2--;
            cur2++;
        }
    }
    return ret;
}

int ClipCollisionFinderFarPlane(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder)
{
    int count = finder->capacity < finder->count ? finder->capacity : finder->count;
    CollisionReference *entry;
    CollisionReference *found;
    int hits;
    int i;
    Vec4 begin;

    hits = 0;
    entry = finder->entries;
    if (count != 0) {
        begin.q = start->q;
        found = 0;
        for (i = 0; i < count; i++, entry++) {
            if (entry->object != 0) {
                if (ClipCollisionDB(out, &begin, finish, entry)) {
                    hits++;
                    found = entry;
                    begin.q = out->position.q;
                }
            }
        }
        if (found != 0) {
            out->object = found->object;
            out->packed = found->packed;
        }
        return hits != 0;
    }
    return 0;
}

int ClipCollisionFinderFarPlane4D(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder)
{
    int count = finder->capacity < finder->count ? finder->capacity : finder->count;
    CollisionReference *entry;
    CollisionReference *found;
    int hits;
    int i;
    Vec4 begin;
    s128 local;

    hits = 0;
    entry = finder->entries;
    if (count != 0) {
        begin.q = start->q;
        found = 0;
        for (i = 0; i < count; i++, entry++) {
            if (entry->object != 0) {
                func_0009D8F8((Vec4 *)&local, entry, &begin, 1);
                if (ClipCollisionDB(out, (Vec4 *)&local, finish, entry)) {
                    hits++;
                    found = entry;
                    begin.q = out->position.q;
                }
            }
        }
        if (found != 0) {
            out->object = found->object;
            out->packed = found->packed;
        }
        return hits != 0;
    }
    return 0;
}

int ClipCollisionFinderFarPlaneWithKeep(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep)
{
    int found = 0;
    CollisionReference *entry;
    int count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    entry = finder->entries;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        out->position.q = start->q;
        while (--count != -1) {
            if (entry->object != 0 && func_000AE6F8(&point, &auxiliary, &out->position, finish, keep, entry)) {
                found = 1;
                out->position.q = point.position.q;
                out->plane.q = auxiliary.q;
                copyReference(&out->reference, entry);
            }
            entry++;
        }
        if (found != 0)
            return 1;
    }
    return 0;
}

int ClipCollisionFinderFarPlaneWithKeep4D(
    KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep)
{
    int found = 0;
    CollisionReference *entry;
    int count = finder->count;
    if (finder->capacity < count)
        count = finder->capacity;
    entry = finder->entries;
    if (count != 0) {
        Vec4 auxiliary;
        CollisionPoint point;
        out->position.q = start->q;
        while (--count != -1) {
            if (entry->object != 0 && func_000AE618(&point, &auxiliary, &out->position, finish, entry, keep)) {
                found = 1;
                out->position.q = point.position.q;
                out->plane.q = auxiliary.q;
                copyReference(&out->reference, entry);
            }
            entry++;
        }
        if (found != 0)
            return 1;
    }
    return 0;
}

static inline HitSlot *bestSlot(SlideResult **result)
{
    return &(*result)->best;
}

static inline void keepSlotHit(HitSlot **slot, KeepResult *hit)
{
    HitSlot *best = *slot;
    if (best->have == 0) {
        void *object = hit->reference.object;
        CollisionReference *ref = &hit->reference;
        if ((int)(objectAttribute(object, ref)->bits & 1) != 0) {
            *(KeepResultWords *)best = *(KeepResultWords *)hit;
            best->have = 1;
        }
    }
}

/* Clips a segment against the finder, keeps the first hit whose collision attribute has bit 0 set, then continues
 * in func_000A43F8. bestSlot and keepHit take the address of a pointer variable: gcc then no longer knows that the
 * result can't overlap the stack, so it keeps the order of the Original's loads and stores. */
int SlideCollisionFinder4D(SlideResult *out, Vec4 *start, Vec4 *end, float slope, float push, CollisionFinder *finder,
    WallFinder *walls)
{
    KeepResult hit;
    Vec4 spare[2]; /* unused, but in the Original's stack frame */
    s128 from;
    s128 to;
    HitSlot *best = bestSlot(&out);
    int ok;
    int r;

    from = start->q;
    to = end->q;
    best->have = 0;
    ok = ClipCollisionFinderWithKeep4DSlopeLimit(&hit, (Vec4 *)&from, (Vec4 *)&to, finder, walls, slope, push);
    if (ok != 0) {
        keepSlotHit(&best, &hit);
        r = func_000A43F8(out, &hit, (Vec4 *)&to, slope, push, finder, walls, 0, 0);
    } else {
        r = 0;
    }
    return r;
}

/* keepSlotHit without the object variable, for SlideCollisionFinder4DCB. */
static inline void keepSlotReference(HitSlot **slot, KeepResult *hit)
{
    HitSlot *best = *slot;
    if (best->have == 0) {
        CollisionReference *ref = &hit->reference;
        if ((int)(objectAttribute(ref->object, ref)->bits & 1) != 0) {
            *(KeepResultWords *)best = *(KeepResultWords *)hit;
            best->have = 1;
        }
    }
}

/* Like SlideCollisionFinder4D, with an optional filter callback: clips a segment against the finder, keeps the
 * first hit whose collision attribute has bit 0 set, then continues in func_000A43F8. bestSlot and keepHit take the
 * address of a pointer variable: gcc then no longer knows that the result can't overlap the stack, so it keeps the
 * order of the Original's loads and stores. The position of the float parameters in the prototypes only sets the
 * argument setup order (the EABI registers are the same). */
int SlideCollisionFinder4DCB(SlideResult *out, Vec4 *start, Vec4 *finish, float slope, float push,
    CollisionFinder *finder, WallFinder *walls, CollisionSurfaceFilter filter, void *user)
{
    KeepResult hit;
    Vec4 spare[2]; /* unused, but in the Original's stack frame */
    Vec4 from;
    Vec4 to;
    HitSlot *best = bestSlot(&out);
    Vec4 *end;
    int ok;
    int r;

    from.q = start->q;
    to.q = finish->q;
    best->have = 0;
    if (filter != 0) {
        end = &to;
        ok = ClipCollisionFinderWithKeep4DSlopeLimitCB(&hit, &from, end, finder, walls, slope, push, filter, 0, user);
    } else {
        end = &to;
        ok = ClipCollisionFinderWithKeep4DSlopeLimit(&hit, &from, end, finder, walls, slope, push);
    }
    if (ok != 0) {
        keepSlotReference(&best, &hit);
        r = func_000A43F8(out, &hit, end, slope, push, finder, walls, filter, user);
        return r;
    }
    return 0;
}

/* Finds the first group object whose variable XZ surface clips the segment, and reports the hit in object space. */
int ClipCollisionVariableXZSurface(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group)
{
    Vec4 *hit;
    Vec4 *inverse;
    Vec4 water[5]; /* The hit and the inverse of the object's matrix. */
    void *found = 0;
    void *object = 0;
    void **it;

    for (it = isysGroupForFirst(group, 0); it; it = isysGroupForNext(it, 0)) {
        object = *it;
        inverse = &water[1];
        hit = water;
        if (GetLayoutClass(object)->active != 0) {
            int ok;
            LayoutClass *layout;
            CollisionResource *resource = GetLayoutClass(object)->collision->resource;

            if (resource->version >= 2 && resource->waterCount != 0 && func_0009C508(water, a, b, object))
                ok = 1;
            else
                ok = 0;
            if (ok) {
                if (out) {
                    out->position.q = water->q;
                    layout = GetLayoutClass(object);
                    out->object = object;
                    vu0_invert(inverse, layout->runtime.localToWorld);
                    vu0_apply(&out->local, inverse, hit);
                    out->kind = 10;
                }
                found = object;
                break;
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return (int)found;
}

/* Same as ClipCollisionVariableXZSurface, without the bottom check in the surface test. */
int ClipCollisionVariableXZSurfaceNoBottomCheck(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group)
{
    Vec4 *hit;
    Vec4 *inverse;
    Vec4 water[5]; /* The hit and the inverse of the object's matrix. */
    void *found = 0;
    void *object = 0;
    void **it;

    for (it = isysGroupForFirst(group, 0); it; it = isysGroupForNext(it, 0)) {
        object = *it;
        inverse = &water[1];
        hit = water;
        if (GetLayoutClass(object)->active != 0) {
            int ok;
            LayoutClass *layout;
            CollisionResource *resource = GetLayoutClass(object)->collision->resource;

            if (resource->version >= 2 && resource->waterCount != 0 && func_0009C8C8(water, a, b, object))
                ok = 1;
            else
                ok = 0;
            if (ok) {
                if (out) {
                    out->position.q = water->q;
                    layout = GetLayoutClass(object);
                    out->object = object;
                    vu0_invert(inverse, layout->runtime.localToWorld);
                    vu0_apply(&out->local, inverse, hit);
                    out->kind = 10;
                }
                found = object;
                break;
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return (int)found;
}

/* Finds the first group object whose variable XZ surface lies above the point, and reports the hit in object space. */
int CheckUnderVariableXZSurface(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group)
{
    Vec4 *hit;
    Vec4 water[5]; /* The hit and the inverse of the object's matrix. */
    Vec4 *inverse;
    void *found = 0;
    void *object = 0;
    void **it;

    for (it = isysGroupForFirst(group, 0); it; it = isysGroupForNext(it, 0)) {
        object = *it;
        inverse = &water[1];
        hit = water;
        if (GetLayoutClass(object)->active != 0) {
            int ok;
            LayoutClass *layout;
            CollisionResource *resource = GetLayoutClass(object)->collision->resource;

            if (resource->version >= 2 && resource->waterCount != 0 && func_0009CC10(water, a, b, object))
                ok = 1;
            else
                ok = 0;
            if (ok) {
                if (out) {
                    out->position.q = water->q;
                    layout = GetLayoutClass(object);
                    out->object = object;
                    vu0_invert(inverse, layout->runtime.localToWorld);
                    vu0_apply(&out->local, inverse, hit);
                    out->kind = 10;
                }
                found = object;
                break;
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return (int)found;
}

int GetWaterSurfacePositionY(float *y, Vec4 *position, void *group, float low, float high)
{
    return GetWaterSurfacePositionYExtend(y, position, group, 0, low, high, 0.0f);
}

static inline int clipObject(Vec4 *water, Vec4 *a, Vec4 *b, void *object, int strict, WaterFilter filter,
    WaterHitCallback callback, void *user)
{
    CollisionResource *resource = GetLayoutClass(object)->collision->resource;

    if (resource->version >= 2 && resource->waterCount != 0
        && func_0009C0B0(water, a, b, object, strict, filter, callback, user))
        return 1;
    return 0;
}

static inline void setHit(CollisionPoint *out, void *object, Vec4 *water)
{
    LayoutClass *layout;

    if (out) {
        s128 q = water->q;
        void *o = object;
        Vec4 *hit = water;

        out->position.q = q;
        layout = GetLayoutClass(o);
        out->object = object;
        vu0_invert(&hit[1], layout->runtime.localToWorld);
        vu0_apply(&out->local, &hit[1], hit);
        out->kind = 10;
    }
}

static inline int clipSurface(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group, int strict, WaterFilter filter,
    WaterHitCallback callback, void *user)
{
    Vec4 water[5];
    void *found = 0;
    void *object = 0;
    void **it;

    for (it = isysGroupForFirst(group, 0); it; it = isysGroupForNext(it, 0)) {
        object = *it;
        if (GetLayoutClass(object)->active != 0) {
            if (clipObject(water, a, b, object, strict, filter, callback, user)) {
                setHit(out, object, water);
                found = object;
                break;
            }
        }
    }
    if (object)
        isysGroupForExit(object, 0);
    return (int)found;
}

int GetWaterSurfacePositionYExtend(float *y, Vec4 *position, void *group, int strict, float low, float high,
    float minDepth)
{
    CollisionPoint hit;
    Vec4 a;
    Vec4 b;
    float limit;

    if (strict == 1) {
        limit = minDepth;
    } else {
        limit = 0.0f;
    }
    a.q = position->q;
    b.q = position->q;
    a.f[1] = low;
    b.f[1] = high;
    if (clipSurface(&hit, &a, &b, group, strict, 0, func_000AE150, &limit)) {
        *y = hit.position.f[1];
        return 1;
    }
    return 0;
}

int IsWaterSurfaceExistAround(float *y, Vec4 *position, void *group, float radius, float depth)
{
    CollisionPoint hit;
    WaterSearch search;

    search.found = 0;
    search.height = 3.4028235e38f;
    search.position.q = position->q;
    search.radius = radius;
    search.depth = depth;
    clipSurface(&hit, position, position, group, 1, (WaterFilter)func_0009D0B0, 0, &search);
    if (search.found == 1)
        *y = search.height;
    return search.found;
}

void GetCollisionEdgePointerVertexPoint(Vec4 **out, CollisionEdgeReference *reference)
{
    edgePoints(out, reference);
}

void GetCollisionEdgePointerVertexPoint3(Vec4 **out, CollisionEdgeReference *reference)
{
    Vec4 *vertices[4];
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    int edge = reference->edge;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    out[0] = vertices[edge];
    out[1] = vertices[nextVertex[edge]];
    out[2] = vertices[previousVertex[edge]];
}

static inline void copyEdge(CollisionEdgeReference *dst, CollisionEdgeReference *src)
{
    dst->object = src->object;
    dst->packed = src->packed;
    dst->edge = src->edge;
}

static inline void makeEdge(CollisionEdgeReference *out, CollisionReference *reference, int edge)
{
    out->object = reference->object;
    out->packed = reference->packed;
    out->edge = edge;
}

int GetCollisionEdgePointerOtherSideCollisionEdge(CollisionEdgeReference *out, CollisionEdgeReference *reference)
{
    CollisionReference other;
    CollisionEdgeReference candidateBuffer;
    CollisionEdgeReference *candidate;
    CollisionReference back;
    int i;

    if (GetCollisionEdgePointerOtherSideDBData(&other, reference) != 0) {
        candidate = &candidateBuffer;
        for (i = 0; i < 3; i++) {
            makeEdge(candidate, &other, i);
            if (GetCollisionEdgePointerOtherSideDBData(&back, candidate) != 0 && back.object == reference->object
                && back.packed == reference->packed) {
                copyEdge(out, candidate);
                return 1;
            }
        }
    }
    copyEdge(out, reference);
    return 0;
}

void GetCollisionDBEdgeVertexPoint(Vec4 **out, CollisionReference *reference, int edge)
{
    Vec4 *vertices[4];
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    out[0] = vertices[edge];
    out[1] = vertices[nextVertex[edge]];
}

void GetCollisionDBEdgeVertexPoint3(Vec4 **out, CollisionReference *reference, int edge)
{
    Vec4 *vertices[4];
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(vertices, 0, layout, nodeIndex, shapeIndex);
    } else {
        planeVertices(vertices, &layout->runtime, layout->collision->resource, nodeIndex, shapeIndex);
    }
    out[0] = vertices[edge];
    out[1] = vertices[nextVertex[edge]];
    out[2] = vertices[previousVertex[edge]];
}

void CopyCollisionEdgePointer(CollisionEdgeReference *dst, CollisionEdgeReference *src)
{
    copyEdge(dst, src);
}

void CopyCollisionEdge(CollisionEdge *dst, CollisionEdge *src)
{
    dst->object = src->object;
    dst->packed = src->packed;
    dst->edge = src->edge;
    dst->attribute = src->attribute;
}

void GetCollisionEdgePositionWithS(float *out, CollisionEdgeReference *reference, float t)
{
    Vec4 *pair[2];
    edgePoints(pair, reference);
    lerp4(out, pair[0], pair[1], t);
}

void MakeCollisionEdgePointer(CollisionEdgeReference *out, CollisionReference *reference, int edge)
{
    makeEdge(out, reference, edge);
}

void GetCollisionVariableXZSurfPosition(Vec4 *out, CollisionPoint *point)
{
    vu0_apply(out, *GetLayoutClass(point->object)->runtime.localToWorld, &point->local);
}

int IsClusterCollision(CollisionResource *resource)
{
    return resource->nodeCount >= 2;
}

void MakeGeometryPointerCollisionInfo(CollisionPoint *out, Vec4 *point, CollisionReference *reference, float s,
    float t)
{
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local, layout->runtime.inverses[NODE_BYTE(reference) & 0x7F], point);
        vu0_mul3(&out->local, &out->local, &layout->inverseScale);
    } else {
        out->kind = 3;
    }
}

void MakeGeometryPointerCollisionEdgeInfo(CollisionEdgePoint *out, CollisionEdgeReference *reference, int geometry,
    float t)
{
    out->object = reference->object;
    out->packed = reference->packed;
    out->edge = reference->edge;
    out->t = t;
    out->x10 = geometry;
    out->kind = 4;
}

int GetGeometryPointerCollisionSurfSTPosition(float *s, float *t, CollisionPoint *point)
{
    if (CheckLegalCollisionGP(point) != 0) {
        *s = point->s;
        *t = point->t;
        return 0;
    }
    return -1;
}

static inline void callRef(CollisionReference *ref, void *object, unsigned int packed,
                           void (*callback)(CollisionReference *, void *), void *user)
{
    ref->object = object;
    ref->packed = packed;
    callback(ref, user);
}

void GetCollisionDBOneObjCallBack(void *object, void (*callback)(CollisionReference *, void *), void *user)
{
    LayoutClass *layout = GetLayoutClass(object);
    CollisionResource *list;
    CollisionNode *item;
    int i, j, k, n;

    if (layout->enabled == 0) return;
    if (layout->active == 0) return;
    list = layout->collision->resource;
    item = list->nodes;
    for (i = 0; i < list->nodeCount; i++, item++) {
        CollisionReference plane, sphere;

        if (item->vertices == 0) continue;
        if (item->shapeCount != 0) {
            for (j = 0; j < item->shapeCount; j++) {
                callRef(&plane, object, (i << 24) | j | 0x80000000, callback, user);
            }
        }
        n = item->planes.count;
        if (n != 0) {
            for (k = 0; k < n; k++) {
                callRef(&sphere, object, (i << 24) | k, callback, user);
            }
        }
    }
}

void GetCollisionDBGroupCallBack(void *group, void (*callback)(CollisionReference *, void *), void *user)
{
    void **it = isysGroupForFirst(group, 0);
    void *object = 0;

    while (it != 0) {
        LayoutClass *layout;

        object = *it;
        layout = GetLayoutClass(object);
        if (layout->enabled != 0 && layout->active != 0) {
            CollisionResource *resource = layout->collision->resource;
            CollisionNode *node = resource->nodes;
            int n;

            for (n = 0; n < resource->nodeCount; n++, node++) {
                int i;
                int count;
                CollisionReference shape, plane;

                if (node->vertices == 0)
                    continue;
                if (node->shapeCount != 0) {
                    for (i = 0; i < node->shapeCount; i++) {
                        callRef(&shape, object, (n << 24) | i | 0x80000000, callback, user);
                    }
                }
                count = node->planes.count;
                if (count != 0) {
                    for (i = 0; i < count; i++) {
                        callRef(&plane, object, (n << 24) | i, callback, user);
                    }
                }
            }
        }
        it = isysGroupForNext(it, 0);
    }
    if (object != 0)
        isysGroupForExit(object, 0);
}

int GetCollisionDBLastPointOnCurrentPlane(Vec4 *out, CollisionReference *reference, Vec4 *point)
{
    return func_0009D8F8(out, reference, point, 1);
}

void ChangeCollisionResourceAttribute(CollisionResource *resource, u64 mask1, u64 value1, u64 mask2, u64 value2,
    u64 clear, u64 set)
{
    int i = resource->attributeCount;
    CollisionAttribute *attribute = resource->attributes;

    while (--i != -1) {
        u64 bits = attribute->bits;

        if ((bits & mask1) == value1 && (bits & mask2) == value2)
            attribute->bits = (bits & ~clear) | set;
        attribute++;
    }
}

CollisionResource *GetCollisionResource(CollisionFileOwner *owner)
{
    return owner->collision->resource;
}

int GetRayVolumeUncollisionPointForCamera(Vec4 *out, Vec4 *from, Vec4 *to, Vec4 *target, float radius, void *group,
    void *user)
{
    return GetRayVolumeUncollisionPoint(out, from, to, target, radius, group, objfilter, 0, 0, func_000A80F0, user);
}

int CollisionObjectJudgeCallbackExceptOneObj(void *object, void *except)
{
    return object != except;
}

static inline int exceptDescendOneObj(void *object, void *except)
{
    LayoutClass *layout;

    if (except != 0) {
        for (; object != 0;
             object = layout ? (layout->parentObject ? layout->parentObject : GetLayoutParentObj(layout)) : 0) {
            if (object == except)
                return 0;
            layout = GetLayoutClass(object);
        }
    }
    return 1;
}

int CollisionObjectJudgeCallbackExceptDescendOneObj(void *object, void *except)
{
    LayoutClass *layout;

    if (except != 0) {
        for (; object != 0;
             object = layout ? (layout->parentObject ? layout->parentObject : GetLayoutParentObj(layout)) : 0) {
            if (object == except)
                return 0;
            layout = GetLayoutClass(object);
        }
    }
    return 1;
}

void ConstructorCollisionObjectJudgeCallbackData(CollisionObjectList *list)
{
    int i;

    list->count = 0;
    for (i = 4; i >= 0; i--)
        list->objects[i] = 0;
}

int CollisionObjectJudgeCallbackExceptPluralObj(void *object, CollisionObjectList *list)
{
    int i;

    for (i = 0; i < list->count; i++) {
        if (object == list->objects[i])
            return 0;
    }
    return 1;
}

int CollisionObjectJudgeCallbackExceptDescendPluralObj(void *object, CollisionObjectList *list)
{
    int i;

    for (i = 0; i < list->count; i++) {
        if (!exceptDescendOneObj(object, list->objects[i]))
            return 0;
    }
    return 1;
}

void DebugDispCollisionDBColor(void *db, float r, float g, float b, float a)
{
    triangleDispSetup();
    trianglePolyColor(1, -1.0f, -1.0f, -1.0f, -1.0f);
    func_000A6240(db, 0, r, g, b, r, g, b, -1, a);
}

int CheckCollisionInsideOfObjectBoundary(void *object, Vec4 *position, float margin)
{
    LayoutClass *layout = GetLayoutClass(object);
    float radius;

    if (!layout->active) {
        return 0;
    }
    if (!layout->enabled) {
        return 0;
    }
    radius = layout->collision->resource->radius * layout->scale.v.x + margin;
    if (vu0_distSq(position, layout->center) < radius * radius) {
        return 1;
    }
    return 0;
}

void getBossDBInfo(HitSlot *out, KeepResult *in)
{
    if (out->have == 0) {
        CollisionReference *reference = &in->reference;
        if ((int)(surfaceAttribute(reference)->bits & 1)) {
            *(KeepResultWords *)&out->hit = *(KeepResultWords *)in;
            out->have = 1;
        }
    }
}

void *getVolumeCollisionDebugMode(void)
{
    return D_00136EF4;
}

void *getCollisionDebugGraphMode(void)
{
    return D_00136EF8;
}

void *getCollisionVirtualWallDispFlag(void)
{
    return D_00136EFC;
}

static void func_000ADA50(float *bounds, CollisionTree *tree, int index, TreeCallback callback, CollisionQuery *query)
{
    WideNode *node;
    float value;
    float extent;

    for (;;) {
        node = &((WideNode *)tree->nodes)[index];
        extent = bounds[3];
        value = bounds[node->axis];
        if (value <= node->split * query->scale + extent) {
            if (node->left < 0)
                callback(query, tree, (node->left << 1) >> 1);
            else
                func_000ADA50(bounds, tree, (node->left << 1) >> 1, callback, query);
        }
        if (!(node->split * query->scale - extent <= value))
            return;
        if (node->right < 0) {
            callback(query, tree, (node->right << 1) >> 1);
            return;
        }
        index = (node->right << 1) >> 1;
    }
}

static void func_000ADB78(float *bounds, CollisionTree *tree, int index, TreeCallback callback, CollisionQuery *query)
{
    PackedNode *node;
    float value;
    float extent;

    for (;;) {
        node = &((PackedNode *)tree->nodes)[index];
        extent = bounds[3];
        value = bounds[node->axis];
        if (value <= node->split * query->scale + extent) {
            if (node->leftLeaf)
                callback(query, tree, node->left);
            else
                func_000ADB78(bounds, tree, node->left, callback, query);
        }
        if (!(node->split * query->scale - extent <= value))
            return;
        if (node->flags < 0) {
            callback(query, tree, ((unsigned int)node->flags >> 17) & 0x3FFF);
            return;
        }
        index = ((unsigned int)node->flags >> 17) & 0x3FFF;
    }
}

static void func_000ADCA8(float *box, CollisionTree *tree, int idx, TreeCallback cb, CollisionQuery *ctx)
{
    PackedNode *node;
    float r;
    float pos;

    node = &((PackedNode *)tree->nodes)[idx];
    r = box[3];
    pos = box[node->axis];
    if (pos <= node->split * ctx->scale + r) {
        if (node->leftLeaf) {
            cb(ctx, tree, node->left);
        } else {
            func_000ADCA8(box, tree, node->left, cb, ctx);
        }
    }
    if (node->split * ctx->scale - r <= pos) {
        if (node->rightLeaf) {
            cb(ctx, tree, node->right);
        } else {
            func_000ADCA8(box, tree, node->right, cb, ctx);
        }
    }
}

Vec4 *GetColMultiDepVtxInfoVertexNormal(LayoutClass *layout, VertexRef *vertex)
{
    int node = vertex->node;
    int index = vertex->index;

    if (node != -1)
        return &layout->runtime.work->nodes[node].normals.values[index];
    return &layout->runtime.work->shared.normals.values[index];
}

void GetColMultiDepVtxInfoVertexNormalWork(VertexNormal *out, LayoutClass *layout, VertexRef *vertex)
{
    vertexNormal(out, layout, vertex);
}

void iasmCalcCollisionMultiDepSurfBoundarySub(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *c, float third)
{
    triangleSphereAsm(out, a, b, c, third);
}

void CalcCollisionMultiDepSurfBoundary(Vec4 *out, LayoutClass *layout, int plane)
{
    Vec4 *vertices[4];
    CollisionRuntime *runtime = &layout->runtime;
    CollisionResource *resource = layout->collision->resource;
    CollisionWork *work = runtime->work;

    func_0009AE78(vertices, 0, &work->shared, work->nodes, runtime->matrices, resource->nodes,
        resource->sharedVertices, &resource->planes[plane]);
    triangleSphereAsm(out, vertices[0], vertices[1], vertices[2], 1.0f / 3.0f);
}

void SetColDebug(int mode)
{
    D_00136F00 = mode;
}

static void func_000ADFC8(Vec4 *center, float *radius, Vec4 *a, Vec4 *b)
{
    lerp4(center, a, b, 0.5f);
    *radius = squareRoot(vu0_distSq(a, b)) * 0.5f;
}

static int func_000AE020(CollisionReference *surface)
{
    return (GetCollisionDBAttributeAdr(surface)->bits & 0xF80000000) != 0x280000000;
}

static int func_000AE060(CollisionReference *reference)
{
    return attributeIndex(reference);
}

/* Water callback: whether the water is at least limit deep. */
static int func_000AE150(Vec4 *point, void *object, Vec4 *triangle, void *limit, float distance)
{
    return *(float *)limit <= distance ? 1 : 0;
}

static int func_000AE170(void *a, void *b)
{
    return a != b;
}

PackedEdge *GetCollisionDBNextSurfLinkComp(CollisionReference *reference)
{
    int shapeIndex = reference->packed & 0xFFFFFF;
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    CollisionFile *file = GetLayoutClass(reference->object)->collision;
    CollisionNode *node = &file->resource->nodes[nodeIndex];

    return ((PackedShape *)node->shapes)[shapeIndex].edges;
}

FullEdge *GetCollisionDBNextSurfLink(CollisionReference *reference)
{
    int nodeIndex = (reference->packed >> 24) & 0x7F;
    int shapeIndex = reference->packed & 0xFFFFFF;
    CollisionResource *resource = GetLayoutClass(reference->object)->collision->resource;

    if ((int)reference->packed < 0) {
        CollisionNode *node = &resource->nodes[nodeIndex];

        return ((FullShape *)node->shapes)[shapeIndex].edges;
    }
    return resource->planes[resource->nodes[nodeIndex].planes.indices[shapeIndex]].edges;
}

void MakeCollisionPointCollisionInfo(CollisionPoint *out, Vec4 *point, CollisionReference *reference, float s, float t)
{
    out->position.q = point->q;
    out->s = s;
    out->t = t;
    out->object = reference->object;
    out->packed = reference->packed;
    if ((int)reference->packed < 0) {
        LayoutClass *layout = GetLayoutClass(reference->object);

        out->kind = 2;
        vu0_apply(&out->local, layout->runtime.inverses[NODE_BYTE(reference) & 0x7F], point);
        vu0_mul3(&out->local, &out->local, &layout->inverseScale);
    } else {
        out->kind = 3;
    }
}

void MakeGeometryPointerGlobalInfo(CollisionPoint *point)
{
    point->kind = 0;
}

/* Whether point is inside a surface's triangle, and its s,t there. An empty asm before the last step keeps the
 * Original's register and constant-load order. */
int GetSTPositionOfCollisionDB(float *s, float *t, CollisionReference *reference, Vec4 *point)
{
    Vec4 e1;
    Vec4 e2;
    Vec4 d;
    Vec4 *v[4];
    Vec4 **vp = v;
    Vec4 *pe1 = &e1;
    Vec4 *pe2 = &e2;
    unsigned int packed = reference->packed;
    int nodeIndex = (packed >> 24) & 0x7F;
    int shapeIndex = packed & 0xFFFFFF;
    LayoutClass *layout = GetLayoutClass(reference->object);

    if ((int)reference->packed < 0) {
        func_000999E0(vp, 0, layout, nodeIndex, shapeIndex);
    } else {
        CollisionResource *resource = layout->collision->resource;
        CollisionRuntime *rt = &layout->runtime;
        int plane = resource->nodes[nodeIndex].planes.indices[shapeIndex];

        func_0009AE78(vp, 0, &rt->work->shared, rt->work->nodes, rt->matrices, resource->nodes,
                      resource->sharedVertices, &resource->planes[plane]);
    }
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[1]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[1]) : "memory");
#endif
    vuLoad(v[0]);
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe1), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n" : : "r"(pe1) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(29, (char *)(v[2]));
    }
#else
    __asm__ __volatile__("lqc2 vf29, 0x0(%0)\n" : : "r"(v[2]) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_sub(&VF(31), VU0_XYZW, VF(29), VF(30));
        vu0_store((char *)(pe2), 31);
    }
#else
    __asm__ __volatile__("vsub.xyzw vf31, vf29, vf30\n"
                         "sqc2 vf31, 0x0(%0)\n" : : "r"(pe2) : "memory");
#endif
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(point));
        vu0_load(6, (char *)(v[0]));
        vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
        vu0_store((char *)(&d), 7);
    }
#else
    __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                         "lqc2 vf6, 0x0(%1)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%2)\n"
                         : : "r"(point), "r"(v[0]), "r"(&d) : "memory");
#endif
    ASM_BARRIER_VOLATILE("");
    barycentric(s, t, &e1, pe2, &d);
    if (*s < -0.00002f)
        return 0;
    if (*t < -0.00002f)
        return 0;
    {
        int r = 1;
        if (*s + *t - 1.0f > 0.00002f)
            r = 0;
        return r;
    }
}

void MakeCollisionPointGlobalInfo(CollisionPoint *point, Vec4 *position)
{
    point->position.q = position->q;
    point->kind = 0;
}

static int func_000AE618(CollisionPoint *out, Vec4 *plane, Vec4 *start, Vec4 *finish, CollisionReference *reference,
    float keep)
{
    Vec4 local;
    Vec4 end;
    int status;
    int result = 0;

    func_0009D8F8(&local, reference, start, 1);
    end.q = finish->q;
    status = func_000A0DE8(out, plane, &local, &end, keep, reference);
    if (status == 1) {
        end.q = out->position.q;
        result = 1;
    }
    if (status == 0 && func_000A1580(out, plane, &local, &end, keep, reference))
        result = 1;
    return result;
}

static int func_000AE6F8(CollisionPoint *out, Vec4 *plane, Vec4 *start, Vec4 *finish, float keep,
    CollisionReference *reference)
{
    Vec4 end;
    int status;
    int result = 0;

    end.q = finish->q;
    status = func_000A0DE8(out, plane, start, &end, keep, reference);
    if (status == 1) {
        end.q = out->position.q;
        result = 1;
    }
    if (status == 0 && func_000A1580(out, plane, start, &end, keep, reference))
        result = 1;
    return result;
}

void GetCollisionDynamicsProjectionFloatPosition(Vec4 *out, CollisionDynamics *dynamics, Vec4 *point, float distance)
{
    Vec4 projection;
    Vec4 normal;

    GetPlaneFittingPointForUnnormalizedPlane(&projection, &dynamics->plane, point);
    vu0_normalize3(&normal, &dynamics->plane);
    vu0_scale3(&normal, &normal, distance);
    vu0_add3(out, &projection, &normal);
}

static void func_000AE838(LayoutClass *layout, void *work)
{
    CollisionFile *file = layout->collision;

    RelocateCollisionWork(work, file->resource);
}

static void func_000AE858(CollisionReference *entry)
{
    entry->object = 0;
}

int objfilter(void *object, void *except)
{
    return object != except;
}
