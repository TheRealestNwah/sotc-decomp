#ifndef MANAGER_COLLISION_FINDER_H
#define MANAGER_COLLISION_FINDER_H

#include "manager/two_way_link.h"

/* One searchable collision: a layout object and the data ID on it. */
typedef struct {
    void *object;
    int id; /* The low 24 bits are what CheckCollisionFinderExistData compares. */
} CollisionFinderEntry;

/* A list of collisions to search. Each slot also has a link in its object's finder list. */
typedef struct {
    int count; /* Entries asked for; may exceed max, the excess is dropped. */
    int max;
    int relyNumber; /* -1 from InitCollisionFinder. */
    CollisionFinderEntry *entries;
    TwoWayLink *nodes; /* nodes[i].data is &entries[i]. */
} CollisionFinder;

int InitializeCollisionFinder(CollisionFinder *finder, CollisionFinderEntry *entries, TwoWayLink *nodes, int max,
                              int relyNumber);
void FlushCollisionFinder(CollisionFinder *finder);
int InitCollisionFinder(CollisionFinder *finder, int partition, int max);
int InitCollisionFinderWithRelyNumber(CollisionFinder *finder, int partition, int max, int relyNumber);
void EntryCollisionFinder(CollisionFinder *finder, void *object, int id);
int DeleteCollisionFinder(CollisionFinder *finder, int index);
int GetCollisionFinderWorkSize(int max);
void CopyCollisionFinder(CollisionFinder *dst, CollisionFinder *src);
int ReleaseCollisionFinder(CollisionFinder *finder);
int CheckCollisionFinderAlive(CollisionFinder *finder);
int CheckCollisionFinderExistData(CollisionFinder *finder, int start, int id);

#endif /* MANAGER_COLLISION_FINDER_H */
