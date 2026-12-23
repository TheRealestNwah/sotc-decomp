#ifndef MANAGER_COLLISION_DB_H
#define MANAGER_COLLISION_DB_H

/* The collision database: a layout object's collision surfaces, their moved positions, and the queries on them
 * (src/xff/MANAGER/collision_db.c). Fields named xNN are at offset NN with an unknown meaning. */

#include "common.h"

/* Whole-struct copies go by 8 bytes, unlike those of a Vec4. */
typedef struct { int x, y, z, w; } IVec __attribute__((aligned(8)));
typedef struct { float x, y, z, w; } FVec __attribute__((aligned(8)));
typedef union {
    s128 q;
    float f[4];
    int i[4];
    IVec iv;
    FVec v;
} Vec4;

/* One collision surface: the object, the node in bits 24-30 and the surface in bits 0-23. Bit 31 is set for a shape,
 * which follows that node alone, and clear for a plane, whose corners belong to several nodes. */
typedef struct { void *object; unsigned int packed; } CollisionReference;

/* An edge of a surface. */
typedef struct { void *object; unsigned int packed; int edge; } CollisionEdgeReference;
typedef struct { void *object; unsigned int packed; int edge; int attribute; } CollisionEdge;

/* The surfaces a query found. */
typedef struct {
    int count;
    int capacity;
    int limit; /* A script character that adds more surfaces adds none; negative: no limit. */
    CollisionReference *entries;
} CollisionFinder;

/* A point on a surface (kind 2: local is in the node's space, 3: a plane) or on an edge (kind 4). */
typedef struct {
    void *object;
    unsigned int packed;
    float s;
    float t;
    Vec4 local;
    char pad20[0x10];
    int kind;
    char pad34[0xC];
    Vec4 position;
} CollisionPoint;
typedef struct {
    void *object;
    unsigned int packed;
    int edge;
    float t;
    int x10;
    char pad14[0x1C];
    int kind;
} CollisionEdgePoint;

/* Where a character stands: a point, its surface's plane and the surface. */
typedef struct { Vec4 position; Vec4 plane; CollisionReference reference; } CollisionDynamics;

/* The nearest hit of a finder with a keep distance: the point, the plane and the surface. */
typedef struct { Vec4 position; Vec4 plane; CollisionReference reference; } KeepResult;
typedef struct { KeepResult hit; int have; } HitSlot;
typedef struct {
    KeepResult hit;
    HitSlot best;
    int lowest;
    int highest;
} SlideResult;

/* The nearest water found around a position (func_0009D0B0). */
typedef struct {
    int found;
    float height;
    char pad8[8];
    Vec4 position;
    float radius;
    float depth;
} WaterSearch;
/* A water triangle's first corner and the two sides from it. */
typedef struct { Vec4 origin; Vec4 side1; Vec4 side2; float y; } WaterCorners;

/* The edges found around a character's walls. */
typedef struct {
    CollisionEdgeReference edge;
    CollisionEdgeReference *previous;
    CollisionEdgeReference *next;
} WallEntry;
typedef struct {
    Vec4 direction;
    char pad10[2];
    signed char reversed;
    char pad13[1];
    int ownDirection;
    float height;
    char pad1C[4];
    int count;
    WallEntry *entries;
} WallFinder;

/* A collision resource. Shapes and planes are triangles; an edge names the surface on its other side. */
typedef struct { unsigned short attribute; unsigned short shape; } PackedEdge; /* attribute & 0x8000: no neighbour. */
typedef struct { int attribute; int shape; int node; } FullEdge; /* shape -1: no neighbour; node < 0: a shape. */
typedef struct { unsigned short attribute; unsigned short index[3]; PackedEdge edges[3]; } PackedShape;
typedef struct { int index[3]; FullEdge edges[3]; int attribute; } FullShape;
typedef struct { int node; int index; } VertexRef; /* node -1: a vertex shared by several nodes. */
typedef struct { VertexRef v[3]; FullEdge edges[3]; int attribute; } CollisionPlane;
typedef struct { Vec4 offset; Vec4 scale; } Dequant;

typedef struct {
    int count;
    int *indices;
    Vec4 *bounds;
    float radius;
    Vec4 center;
} CollisionPlaneList;

typedef struct {
    int vertexCount;
    void *vertices;
    unsigned char packedShapes;   /* shapes are PackedShape, not FullShape. */
    unsigned char packedVertices; /* vertices are three shorts, decoded by dequant. */
    char padA[2];
    Dequant *dequant;
    int shapeCount;
    void *shapes;
    void *shapeBounds;
    float shapeRadius;
    Vec4 shapeCenter;
    char pad30[4];
    unsigned short *shapeCameraAttributes;
    char pad38[0x18];
    CollisionPlaneList planes;
    char pad70[0x20];
} CollisionNode;

/* A tree over the shapes of an object's first node. Leaves name runs of indices. There are three layouts: WideNode with
 * WideLeaf and int indices, PackedNode with ShortLeaf, and PackedNode with ByteLeaf (version 3 on). */
typedef struct {
    void *indices;
    void *leaves;
    void *nodes;
    int root;
    int wide;
} CollisionTree;

typedef struct { int count; int start; } WideLeaf;
typedef struct { unsigned short count; unsigned short start; } ShortLeaf;
typedef struct { unsigned int count : 8; unsigned int start : 24; } ByteLeaf;
typedef struct { int axis; float split; int left; int right; } WideNode; /* A child below 0 is a leaf. */
typedef struct {
    float split;
    union {
        struct {
            unsigned int axis : 2;
            unsigned int left : 14;
            unsigned int leftLeaf : 1;
            unsigned int right : 14;
            unsigned int rightLeaf : 1;
        };
        int flags;
    };
} PackedNode;

typedef struct { u64 bits; u64 x8; } CollisionAttribute;

typedef struct {
    unsigned short ids[2]; /* The surface's attribute number: [0] up to version 3, [1] from version 4. */
    float y;
    float x0, z0;
    float x1, z1;
    float x2, z2;
} WaterTriangle;

typedef struct {
    int version;
    int nodeCount;
    CollisionNode *nodes;
    int sharedVertexCount;
    int planeCount;
    int **sharedVertices; /* Each a count, then the VertexRefs the vertex is the sum of. */
    CollisionPlane *planes;
    CollisionTree *tree;
    char pad20[0xC];
    float radius; /* 0: not checked. */
    int attributeCount;
    CollisionAttribute *attributes;
    int waterCount;
    WaterTriangle *water;
    short *waterIds;
    int cameraAttributeCount; /* From version 5. */
    char pad48[0xC];
    unsigned short *planeCameraAttributes;
} CollisionResource;

typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;

/* What GetCollisionResource takes. */
typedef struct { char pad0[8]; CollisionFile *collision; } CollisionFileOwner;

/* Values worked out on first use since the last flush (a ModifiedManager, src/xff/MANAGER/modified_manager.c). */
typedef struct {
    int used;
    int current;
    unsigned char *flags;
    int width;
    void *modified;
    Vec4 *values;
} CollisionCache;

typedef struct {
    CollisionCache vertices;
    CollisionCache normals;
    CollisionCache planes;
    CollisionCache bounds;
} CollisionCaches;

/* An object's collision state. */
typedef struct {
    Vec4 sphere;
    char link[0xC]; /* The finder entries on this object (a two-way link). */
    int sphereValid;
    int level;
    CollisionCaches *nodes;
    CollisionCaches shared; /* Of the shared vertices and the planes. */
    void *layout;
    char pad8C[4];
} CollisionWork;

typedef struct {
    s128 *quaternions;
    Vec4 (*localToWorld)[4];
    Vec4 (*matrices)[4]; /* Moves a node's vertices. */
    char padC[4];
    Vec4 (*inverses)[4];
    Vec4 (*x14)[4];
    Vec4 (*x18)[4];
    Vec4 (*x1C)[4];
    CollisionWork *work;
    char pad24[0xC];
} CollisionRuntime;

typedef struct {
    char pad0[0x90];
    Vec4 scale;
    Vec4 inverseScale;
    char padB0[0x84];
    Vec4 *center;
    Vec4 *x138; /* With center, the ends of what sphere covers. */
    char pad13C[0x18];
    CollisionRuntime runtime;
    CollisionFile *collision;
    char pad188[0xC];
    void *parentObject;
    char pad198[0x20];
    char active;
    char pad1B9[2];
    char enabled;
} LayoutClass;

/* A vertex's place in the cache of vertex normals. */
typedef struct { int index; CollisionCache *cache; } VertexNormal;

/* Up to five objects the judge callbacks except. */
typedef struct { int count; void *objects[5]; } CollisionObjectList;

/* Optional tests of the queries; returning 0 skips the item. */
typedef int (*CollisionObjectFilter)(void *object, void *user);
typedef int (*CollisionNodeFilter)(Vec4 *center, float radius, Vec4 *matrix, Vec4 *inverse, void *user);
typedef int (*CollisionBoundsFilter)(Vec4 *bounds, Vec4 *matrix, void *user);
typedef int (*CollisionSurfaceFilter)(CollisionReference *reference, void *user);
/* Told of every hit. */
typedef void (*CollisionHitCallback)(CollisionReference *reference, int result, void *user);
/* The same for the triangles of a water surface. */
typedef int (*WaterFilter)(void *object, Vec4 *triangle, void *user);
typedef int (*WaterHitCallback)(Vec4 *point, void *object, Vec4 *triangle, void *user, float distance);

/* An attribute from the camera tables, and its weight. */
typedef struct { s64 bits; float weight; } CameraAttribute;

void AddCollisionDB(CollisionFinder *finder, void *group, void *user, Vec4 *a, Vec4 *b, float margin);
void GetCollisionDB(CollisionFinder *finder, void *group, float margin, int unused, Vec4 *a, Vec4 *b);
int GetLayoutObjCollisionDBWithTargetAttributeJudgeFunc(CollisionReference *ref, void *obj0, int (*judge)(void *));
Vec4 *getLayoutClassCollisionIndepSurfBoundary(LayoutClass *layout, int node, int idx);
void GetCollisionDBSurfBoundary(Vec4 *out, CollisionReference *reference);
void GetCollisionDBPlaneNormalZQuaternion(Vec4 *out, CollisionReference *reference);
void GetCollisionEdgeHangQuaternion(void *out, CollisionEdgeReference *reference, int flip);
int GetCollisionEdgePointerGlobalVerticalPlane(Vec4 **pts, Vec4 *outDir, Vec4 *outPlane,
    CollisionEdgeReference *reference);
int GetCollisionEdgePointerHVPlane(Vec4 *outH, Vec4 *outDir, Vec4 *outBack, Vec4 *outV,
    CollisionEdgeReference *reference);
int GetCollisionEdgePointerOtherSideDBData(CollisionReference *next, CollisionEdgeReference *edge);
int GetCollisionDBEdgeInfoNext3(CollisionEdge *info, CollisionReference *entry);
int GetCollisionDBNext3(CollisionReference *out, CollisionReference *reference);
int GetCollisionDBNext3Direct(CollisionReference *out, CollisionReference *reference);
void GetCollisionDBEdgeInfo(CollisionEdge *out, CollisionReference *reference);
void GetGeometryPointerWithCollisionDBDataGlobalPoint(CollisionPoint *out, CollisionReference *edge, Vec4 *point);
void GetGeometryPointerWithCollisionEdgeGlobalPoint(CollisionEdgePoint *out, CollisionEdgeReference *reference,
    Vec4 *point, int geometry);
int ClipCollisionDB(CollisionPoint *out, Vec4 *a, Vec4 *b, CollisionReference *reference);
int ClipCollisionFinderWithKeep4DSlopeLimit(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, float f12, float unused);
int ClipCollisionFinderWithKeep4DSlopeLimitCB(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, float f12, float unused, CollisionSurfaceFilter filter, CollisionHitCallback callback,
    void *user);
void RelocateCollisionWork(char *p, CollisionResource *data);
CollisionWork *InitCollisionWork(int heap, CollisionResource *db, void *arg, int garbage);
int GetCollisionWorkSize(CollisionResource *m);
int GetCollisionCameraAttributeShareArrayNumber(CollisionPoint *point);
s64 GetCollisionCameraAttributeShareArray(CameraAttribute *out, CollisionPoint *gp);
void DebugDispCollisionDBEdge(CollisionReference *reference, int edge);
void DebugDispCollisionDBEdgeAngle(CollisionReference *reference, int edge, float angle);
void DebugDispCollisionEdge(CollisionEdge *entries, int count);
void DebugDispCollisionFinder(CollisionFinder *finder, int mode, int flags);
void DebugDispManualEdgeCollisionDB(CollisionReference *reference, void *color, void *arg);
void DebugDispCollisionFinderKeep(CollisionFinder *f, float t);
int GetRayVolumeUncollisionPoint(Vec4 *out, Vec4 *from, Vec4 *to, Vec4 *target, float radius, void *group,
    CollisionObjectFilter objectFilter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user);
int CollisionPlaneJudgeCallbackParticle(CollisionReference *reference);
int CollisionPlaneJudgeCallbackArrow(CollisionReference *reference);
int CollisionPlaneJudgeCallbackCameraMove(CollisionReference *reference);
int CollisionPlaneJudgeCallbackCameraVisibility(CollisionReference *reference);
int CollisionPlaneJudgeCallbackCameraLeave(CollisionReference *reference);
int ClipEdgeLinkDBFinder(Vec4 *out, Vec4 *start, Vec4 *finish, WallFinder *finder, float height);
void ConstructorCollisionPoint(CollisionPoint *point);
void ConstructorCollisionDynamics(CollisionDynamics *dynamics);
void CopyCollisionPoint(CollisionPoint *dst, CollisionPoint *src);
void CopyCollisionDynamics(CollisionDynamics *dst, CollisionDynamics *src);
void FilterCopyCollisionDynamics(CollisionDynamics *dst, CollisionDynamics *src);
void ConvertFromCollisionPointToDynamics(CollisionDynamics *out, CollisionPoint *point);
void ResetCollisionDebug(void);
void DebugDispCollisionDB(void *db, int flags);
void DebugDispCollisionDBShine(void *db, float f);
void dispVuCollisionDB(CollisionReference *reference, Vec4 *vertices);
void DebugDispManualEdgeCollisionFinder(CollisionFinder *f, void *a1, void *a2);
void _CalcCollisionMultiDepSurfBoundary(void *out, int unused, CollisionCaches *shared, CollisionCaches *nodes,
    Vec4 (*matrices)[4], CollisionNode *collisionNodes, int **sharedVertices, CollisionPlane *plane);
int FlushCollisionWorkByWorkStruct(CollisionWork *work, int nodeCount, int planeCount, int sharedVertexCount);
void ReleaseCollisionWork(void **work);
void FlushCollisionWorkImmediate(CollisionWork *work);
int Check_InVariableXZSurfJudgeFunc_LowerSurface(float *out, void *obj, Vec4 *pos);
int ClipCollisionVariableXZSurfaceCB(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group, int strict,
    CollisionObjectFilter objectFilter, WaterFilter filter, WaterHitCallback callback, void *user);
int ClipCollisionFinderWithVariableKeepCB(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
    float (*getKeep)(void *object, void *user), CollisionSurfaceFilter filter, CollisionHitCallback onHit, void *user);
int ClipCollisionFinderWithVariableKeep4DCB(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
    float (*getKeep)(void *object, void *user), CollisionSurfaceFilter filter, CollisionHitCallback onHit, void *user);
void GetCollisionDBCallBack(CollisionFinder *finder, void *group, Vec4 *a, Vec4 *b, float margin,
    CollisionObjectFilter filter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user);
void AddCollisionDBCallBack(CollisionFinder *finder, void *group, Vec4 *a, Vec4 *b, float margin,
    CollisionObjectFilter filter, CollisionNodeFilter nodeFilter, CollisionBoundsFilter boundsFilter,
    CollisionSurfaceFilter surfaceFilter, void *user);
int GetCollisionDBCurrentPointOnLastPlane(Vec4 *out, CollisionReference *reference, Vec4 *point);
void GetCollisionDBVertexPoint(Vec4 **out, CollisionReference *reference);
void GetCollisionDBRegion(Vec4 *center, float *radius, Vec4 *a, Vec4 *b, float margin);
void GetCollisionDBPositionWithST(float *out, CollisionReference *reference, float s, float t);
void GetCollisionDBPositionWithNodeLocalPos(Vec4 *out, CollisionReference *reference, Vec4 *position);
void GetCollisionDBQuaternion(Vec4 *out, CollisionReference *reference);
void GetCollisionDBOriginQuatPos(Vec4 *out, CollisionReference *reference);
void *GetCollisionDBVectorPlane(void *edgeA, void *edgeB, CollisionReference *reference);
Vec4 *GetCollisionDBPlane(CollisionReference *reference);
void GetCollisionDBAttribute(s128 *out, CollisionReference *reference);
CollisionAttribute *GetCollisionDBAttributeAdr(CollisionReference *reference);
int ClipCollisionDBDoubleSide(CollisionPoint *out, Vec4 *a, Vec4 *b, CollisionReference *reference);
CollisionReference *ClipCollisionFinderCallBack(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
    CollisionSurfaceFilter filter, void *user);
CollisionReference *ClipCollisionFinder(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder);
int ClipCollisionFinder4D(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder);
int ClipCollisionFinderWithKeep(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep);
int ClipCollisionFinderWithKeep4D(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep);
int NippingCheckCollisionFindetWithKeep4D(Vec4 *start, Vec4 *finish, CollisionFinder *finder, float keep);
int ClipCollisionFinderWithKeep_VWallOnly(KeepResult *out, Vec4 *start, Vec4 *finish, WallFinder *finder, float keep);
int ClipCollisionFinderWithKeepSlopeLimit(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, float f12);
int ClipCollisionFinderWithKeepSlopeLimitCB(KeepResult *out, Vec4 *start, Vec4 *end, CollisionFinder *finder,
    WallFinder *walls, CollisionSurfaceFilter filter, CollisionHitCallback callback, void *user, float f12);
int ClipCollisionFinderFarPlane(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder);
int ClipCollisionFinderFarPlane4D(CollisionPoint *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder);
int ClipCollisionFinderFarPlaneWithKeep(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
    float keep);
int ClipCollisionFinderFarPlaneWithKeep4D(KeepResult *out, Vec4 *start, Vec4 *finish, CollisionFinder *finder,
    float keep);
int SlideCollisionFinder4D(SlideResult *out, Vec4 *start, Vec4 *end, float slope, float push, CollisionFinder *finder,
    WallFinder *walls);
int SlideCollisionFinder4DCB(SlideResult *out, Vec4 *start, Vec4 *finish, float slope, float push,
    CollisionFinder *finder, WallFinder *walls, CollisionSurfaceFilter filter, void *user);
int ClipCollisionVariableXZSurface(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group);
int ClipCollisionVariableXZSurfaceNoBottomCheck(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group);
int CheckUnderVariableXZSurface(CollisionPoint *out, Vec4 *a, Vec4 *b, void *group);
int GetWaterSurfacePositionY(float *y, Vec4 *position, void *group, float low, float high);
int GetWaterSurfacePositionYExtend(float *y, Vec4 *position, void *group, int strict, float low, float high,
    float minDepth);
int IsWaterSurfaceExistAround(float *y, Vec4 *position, void *group, float radius, float depth);
void GetCollisionEdgePointerVertexPoint(Vec4 **out, CollisionEdgeReference *reference);
void GetCollisionEdgePointerVertexPoint3(Vec4 **out, CollisionEdgeReference *reference);
int GetCollisionEdgePointerOtherSideCollisionEdge(CollisionEdgeReference *out, CollisionEdgeReference *reference);
void GetCollisionDBEdgeVertexPoint(Vec4 **out, CollisionReference *reference, int edge);
void GetCollisionDBEdgeVertexPoint3(Vec4 **out, CollisionReference *reference, int edge);
void CopyCollisionEdgePointer(CollisionEdgeReference *dst, CollisionEdgeReference *src);
void CopyCollisionEdge(CollisionEdge *dst, CollisionEdge *src);
void GetCollisionEdgePositionWithS(float *out, CollisionEdgeReference *reference, float t);
void MakeCollisionEdgePointer(CollisionEdgeReference *out, CollisionReference *reference, int edge);
void GetCollisionVariableXZSurfPosition(Vec4 *out, CollisionPoint *point);
int IsClusterCollision(CollisionResource *resource);
void MakeGeometryPointerCollisionInfo(CollisionPoint *out, Vec4 *point, CollisionReference *reference, float s,
    float t);
void MakeGeometryPointerCollisionEdgeInfo(CollisionEdgePoint *out, CollisionEdgeReference *reference, int geometry,
    float t);
int GetGeometryPointerCollisionSurfSTPosition(float *s, float *t, CollisionPoint *point);
void GetCollisionDBOneObjCallBack(void *object, void (*callback)(CollisionReference *, void *), void *user);
void GetCollisionDBGroupCallBack(void *group, void (*callback)(CollisionReference *, void *), void *user);
int GetCollisionDBLastPointOnCurrentPlane(Vec4 *out, CollisionReference *reference, Vec4 *point);
void ChangeCollisionResourceAttribute(CollisionResource *resource, u64 mask1, u64 value1, u64 mask2, u64 value2,
    u64 clear, u64 set);
CollisionResource *GetCollisionResource(CollisionFileOwner *owner);
int GetRayVolumeUncollisionPointForCamera(Vec4 *out, Vec4 *from, Vec4 *to, Vec4 *target, float radius, void *group,
    void *user);
int CollisionObjectJudgeCallbackExceptOneObj(void *object, void *except);
int CollisionObjectJudgeCallbackExceptDescendOneObj(void *object, void *except);
void ConstructorCollisionObjectJudgeCallbackData(CollisionObjectList *list);
int CollisionObjectJudgeCallbackExceptPluralObj(void *object, CollisionObjectList *list);
int CollisionObjectJudgeCallbackExceptDescendPluralObj(void *object, CollisionObjectList *list);
void DebugDispCollisionDBColor(void *db, float r, float g, float b, float a);
int CheckCollisionInsideOfObjectBoundary(void *object, Vec4 *position, float margin);
void getBossDBInfo(HitSlot *out, KeepResult *in);
void *getVolumeCollisionDebugMode(void);
void *getCollisionDebugGraphMode(void);
void *getCollisionVirtualWallDispFlag(void);
Vec4 *GetColMultiDepVtxInfoVertexNormal(LayoutClass *layout, VertexRef *vertex);
void GetColMultiDepVtxInfoVertexNormalWork(VertexNormal *out, LayoutClass *layout, VertexRef *vertex);
void iasmCalcCollisionMultiDepSurfBoundarySub(Vec4 *out, Vec4 *a, Vec4 *b, Vec4 *c, float third);
void CalcCollisionMultiDepSurfBoundary(Vec4 *out, LayoutClass *layout, int plane);
void SetColDebug(int mode);
PackedEdge *GetCollisionDBNextSurfLinkComp(CollisionReference *reference);
FullEdge *GetCollisionDBNextSurfLink(CollisionReference *reference);
void MakeCollisionPointCollisionInfo(CollisionPoint *out, Vec4 *point, CollisionReference *reference, float s, float t);
void MakeGeometryPointerGlobalInfo(CollisionPoint *point);
int GetSTPositionOfCollisionDB(float *s, float *t, CollisionReference *reference, Vec4 *point);
void MakeCollisionPointGlobalInfo(CollisionPoint *point, Vec4 *position);
void GetCollisionDynamicsProjectionFloatPosition(Vec4 *out, CollisionDynamics *dynamics, Vec4 *point, float distance);
int objfilter(void *object, void *except);

#endif /* MANAGER_COLLISION_DB_H */
