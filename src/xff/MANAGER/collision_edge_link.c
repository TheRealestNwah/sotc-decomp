/* Collision edge link database: the collision edges around a character, each linked to its neighbours. */
#include "manager/collision_edge_link.h"

extern Vec4 YUnitVector;
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void GetCollisionEdgePointerVertexPoint3(void **, CollisionEdgeLink *);
extern void GetCollisionEdgePointerVertexPoint(void **, CollisionEdgeLink *);

/* Collects the finder's edges and links those that share an end vertex. */
static inline int collectVWallLinks(CollisionEdgeLinkDB *db, CollisionFinder *finder)
{
    int count = 0;
    int m = finder->count;

    if (finder->max < m) {
        m = finder->max;
    }
    if (m != 0) {
        CollisionEdgeLink *a;
        CollisionEdgeLink *links;
        int i;

        if (db->collect != 0) {
            count = db->collect(db, finder);
            a = db->links;
            links = a;
            for (i = count - 1; i != -1; i--, a++) {
                void *va[4];
                void *vb[4];
                CollisionEdgeLink *b;
                int j;

                GetCollisionEdgePointerVertexPoint3(va, a);
                a->next = 0;
                a->prev = 0;
                b = links;
                for (j = count - 1; j != -1; j--, b++) {
                    if (a == b) {
                        continue;
                    }
                    GetCollisionEdgePointerVertexPoint(vb, b);
                    if (va[0] == vb[0] || va[0] == vb[1]) {
                        a->prev = b;
                    }
                    if (va[1] == vb[0] || va[1] == vb[1]) {
                        a->next = b;
                    }
                }
            }
        }
    }
    db->count = count;
    return count;
}

void FlushCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db)
{
    db->count = 0;
}

int GetCollisionEdgeLinkDBWorkSize(int max)
{
    if (max != 0) {
        return max * sizeof(CollisionEdgeLink) + 0x96;
    }
    return 0;
}

CollisionEdgeLinkDB *InitCollisionEdgeLinkDB(void *heap, int max)
{
    CollisionEdgeLinkDB *db;
    void *links;

    if (max != 0) {
        db = iosMallocAlign(heap, sizeof(CollisionEdgeLinkDB), 0x10);
        links = iosMallocAlign(heap, max * sizeof(CollisionEdgeLink), 4);
        db->x14 = -1;
        db->u.b.x12 = 0;
        db->x18 = 0;
        db->collect = 0;
        db->direction.q = YUnitVector.q;
        db->links = links;
        db->u.max = max;
        db->count = 0;
        return db;
    }
    return 0;
}

void ReleaseCollisionEdgeLinkDB(CollisionEdgeLinkDB **db)
{
    CollisionEdgeLinkDB *p = *db;

    if (p != 0) {
        iosFree(p->links);
        iosFree(p);
        *db = 0;
    }
}

int GetCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db, CollisionFinder *finder)
{
    return collectVWallLinks(db, finder);
}

/* Collects again, only if the last collection found anything. */
int ReconstructCollisionEdgeLinkDBVWallFinder(CollisionEdgeLinkDB *db, CollisionFinder *finder)
{
    if (db->count != 0) {
        return collectVWallLinks(db, finder);
    }
    return 0;
}

void SetCollisionEdgeLinkDBFinderVWallDirectionStatus(CollisionEdgeLinkDB *db, Vec4 *direction)
{
    db->direction.q = direction->q;
}

void SetCollisionEdgeLinkDBFinderCollectStatus(CollisionEdgeLinkDB *db, int x14, int x12, Vec4 *direction,
                                               int (*collect)(CollisionEdgeLinkDB *, CollisionFinder *), float x18)
{
    db->x14 = x14;
    db->x18 = x18;
    db->u.b.x12 = x12;
    db->collect = collect;
    db->direction.q = direction->q;
}
