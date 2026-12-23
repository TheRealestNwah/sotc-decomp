#ifndef MANAGER_COLLISION_EDGE_LINK_H
#define MANAGER_COLLISION_EDGE_LINK_H

#include "manager/collision_finder.h"
#include "manager/geometry_pointer.h"

/* A collision edge pointer with its neighbours along the wall. */
typedef struct CollisionEdgeLink {
    void *object;
    unsigned int id;
    int edge;
    struct CollisionEdgeLink *prev;
    struct CollisionEdgeLink *next;
} CollisionEdgeLink;

typedef struct CollisionEdgeLinkDB {
    Vec4 direction; /* YUnitVector by default. */
    union {
        int max; /* 0x10, links allocated */
        struct {
            char x10[2];
            unsigned char x12; /* Overlaps max; SetCollisionEdgeLinkDBFinderCollectStatus sets it. */
        } b;
    } u;
    int x14;
    float x18;
    int (*collect)(struct CollisionEdgeLinkDB *db, CollisionFinder *finder); /* Fills links. */
    int count; /* 0x20, links collected */
    CollisionEdgeLink *links;
} CollisionEdgeLinkDB;

void FlushCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db);
int GetCollisionEdgeLinkDBWorkSize(int max);
CollisionEdgeLinkDB *InitCollisionEdgeLinkDB(void *heap, int max);
void ReleaseCollisionEdgeLinkDB(CollisionEdgeLinkDB **db);
int GetCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db, CollisionFinder *finder);
int ReconstructCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db, CollisionFinder *finder);
void SetCollisionEdgeLinkDBFinderVWallDirectionStatus(CollisionEdgeLinkDB *db, Vec4 *direction);
void SetCollisionEdgeLinkDBFinderCollectStatus(CollisionEdgeLinkDB *db, int x14, int x12, Vec4 *direction,
                                               int (*collect)(CollisionEdgeLinkDB *, CollisionFinder *), float x18);

#endif /* MANAGER_COLLISION_EDGE_LINK_H */
