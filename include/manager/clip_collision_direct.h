#ifndef MANAGER_CLIP_COLLISION_DIRECT_H
#define MANAGER_CLIP_COLLISION_DIRECT_H

/* Segment tests against the collision of layout objects (src/xff/MANAGER/clip_collision_direct.c). Structs are padded
 * views: only the fields the file reads are named. */

typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

/* One collision surface: the object, and the node in bits 24-30 with the surface in bits 0-23. Bit 31 is set for a
 * surface that follows a single node, clear for one skinned to several. */
typedef struct { int obj; unsigned int id; } SurfaceKey;

typedef struct {
    SurfaceKey key;
    char pad8[0x38];
    Vec4 pos;
} ClipHit;

/* Optional tests of the CallBack functions; returning 0 skips the item. */
typedef int (*ClipObjectFilter)(void *obj, void *user);
typedef int (*ClipNodeFilter)(Vec4 *center, float radius, Vec4 *segment, Vec4 *segmentInv, void *user);
typedef int (*ClipBoundaryFilter)(Vec4 *boundary, Vec4 *segmentInv, void *user);
typedef int (*ClipSurfaceFilter)(SurfaceKey *key, void *user);

/* Which way round a surface is tested. */
enum {
    CLIP_FORWARD = 0, /* From p0 to p1. */
    CLIP_BOTH = 1,
    CLIP_BACKWARD = 2
};

/* A tree over the surfaces of an object's first node. Leaves name runs of idx. There are three layouts:
 * WideNode with WideLeaf and int indices, PackedNode with ShortLeaf, and PackedNode with ByteLeaf (version 3 on). */
typedef struct {
    void *idx;
    void *leaves;
    void *nodes;
    int root;
    int wide;
} CollisionTree;

typedef struct { int count; int start; } WideLeaf;
typedef struct { unsigned short count; unsigned short start; } ShortLeaf;
typedef struct { unsigned int count : 8; unsigned int start : 24; } ByteLeaf;

/* A child below 0 is a leaf. */
typedef struct { int axis; float split; int low; int high; } WideNode;

/* flags: axis in bits 0-1, low child in bits 2-15, set if it's a leaf in bit 16, high child in bits 17-30, set if it's
 * a leaf in bit 31. */
typedef struct { float split; unsigned int flags; } PackedNode;

/* What the tree walk passes down unchanged. */
typedef struct {
    void *obj;
    struct LayoutClass *layout;
    float length;
    Vec4 *toWorld;
    Vec4 *segmentInv;
    float scale;
    int mode;
    ClipBoundaryFilter boundaryFilter;
    ClipSurfaceFilter surfaceFilter;
    void *user;
} TreeWalk;

typedef struct {
    char pad0[4];
    int used;
    char pad8[8];
    int indepCount; /* Surfaces that follow this node alone. */
    char pad14[8];
    float indepRadius;
    Vec4 indepCenter;
    char pad30[0x20];
    int depCount; /* Surfaces skinned to several nodes. */
    int *depIndices;
    Vec4 *depBounds;
    float depRadius;
    Vec4 depCenter;
    char pad70[0x20];
} CollisionNode;

typedef struct {
    int version;
    int nodeCount;
    CollisionNode *nodes;
    char padC[8];
    void *vertices;
    char *planes;
    CollisionTree *tree;
    char pad20[0xC];
    float radius; /* 0: not checked. */
} CollisionResource;

typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;

/* Boundaries of the skinned surfaces, worked out on first use. */
typedef struct {
    char pad0[8];
    unsigned char *flags;
    char padC[8];
    Vec4 *values;
} BoundaryCache;

typedef struct { char pad0[0x24]; void *nodes; char geometry[0x48]; BoundaryCache cache; } CollisionModel;

typedef struct LayoutClass {
    char pad0[0x90];
    float scale;
    char pad94[0xA0];
    Vec4 *center;
    char pad138[0x20];
    Vec4 *nodeToWorld; /* Four rows per node, like the next two. */
    Vec4 *nodeMatrices;
    char pad160[4];
    Vec4 *nodeInverses;
    char pad168[0xC];
    CollisionModel *model;
    char pad178[0xC];
    CollisionFile *collision;
    char pad188[0x30];
    char active;
    char pad1B9[2];
    char enabled;
} LayoutClass;

int CheckCollisionInsideOfSurfaceXZ(long long *attribute, void *obj, Vec4 *pos);
int ClipCollisionDirectCallBackOneObj(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, ClipNodeFilter nodeFilter,
    ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirectCallBack(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, ClipObjectFilter objectFilter,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirectCallBackObjAry(ClipHit *out, Vec4 *p0, Vec4 *p1, void **objs, int count,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirect(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group);
int ClipCollisionDirectCallBackObjAryDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void **objs, int count, int mode,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirectCallBackDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, int mode,
    ClipObjectFilter objectFilter, ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter,
    ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirectCallBackOneObjDoubleSide(ClipHit *out, Vec4 *p0, Vec4 *p1, void *obj, int mode,
    ClipNodeFilter nodeFilter, ClipBoundaryFilter boundaryFilter, ClipSurfaceFilter surfaceFilter, void *user);
int ClipCollisionDirectExceptObj(ClipHit *out, Vec4 *p0, Vec4 *p1, void *group, void *except);

#endif /* MANAGER_CLIP_COLLISION_DIRECT_H */
