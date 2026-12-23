/* Collision finder: the list of collisions to search, each slot linked into its object's finder list. */
#include "manager/collision_finder.h"

/* The parts of a layout class used here. */
typedef struct {
    char x0[0x10];
    TwoWayLink finders;
} CollisionModel;

typedef struct {
    char x0[0x174];
    CollisionModel *model;
} LayoutClass;

extern LayoutClass *GetLayoutClass(void *);
extern void InitTwoWayLink(TwoWayLink *, void *);
extern int AddTwoWayLinkNext(TwoWayLink *, TwoWayLink *);
extern int DeleteTwoWayLink(TwoWayLink *);
extern void *iosMallocAlign(int, int, int);
extern void iosFree(void *);
extern void iosJumpRecoverPoint(const char *, ...);
extern char D_00140858[];

/* Unlinks every used slot and empties the finder. */
static inline void finder_flush(CollisionFinder *finder)
{
    int n = finder->count;
    CollisionFinderEntry *e;
    TwoWayLink *node;

    if (finder->max < n)
        n = finder->max;
    node = finder->nodes;
    e = finder->entries;
    while (--n != -1) {
        if (e->object != 0)
            DeleteTwoWayLink(node);
        e++;
        node++;
    }
    finder->count = 0;
}

static inline int finder_alive(CollisionFinder *finder)
{
    if (finder->entries == 0) {
        goto no;
    }
    if (finder->nodes == 0) {
        goto no;
    }
    return 1;
no:
    return 0;
}

static inline int initialize_finder(CollisionFinder *finder, CollisionFinderEntry *entries, TwoWayLink *nodes,
                                    int max, int relyNumber)
{
    finder->max = max;
    finder->relyNumber = relyNumber;
    finder->entries = entries;
    finder->nodes = nodes;
    if (finder_alive(finder)) {
        finder->count = 0;
        finder_flush(finder);
        return 1;
    }
    iosJumpRecoverPoint(D_00140858);
    return 0;
}

int InitializeCollisionFinder(CollisionFinder *finder, CollisionFinderEntry *entries, TwoWayLink *nodes, int max,
                              int relyNumber)
{
    return initialize_finder(finder, entries, nodes, max, relyNumber);
}

void FlushCollisionFinder(CollisionFinder *finder)
{
    finder_flush(finder);
}

int InitCollisionFinder(CollisionFinder *finder, int partition, int max)
{
    CollisionFinderEntry *entries = iosMallocAlign(partition, max * sizeof(CollisionFinderEntry), 4);
    TwoWayLink *nodes = iosMallocAlign(partition, max * sizeof(TwoWayLink), 4);

    return initialize_finder(finder, entries, nodes, max, -1);
}

int InitCollisionFinderWithRelyNumber(CollisionFinder *finder, int partition, int max, int relyNumber)
{
    CollisionFinderEntry *entries = iosMallocAlign(partition, max * sizeof(CollisionFinderEntry), 4);
    TwoWayLink *nodes = iosMallocAlign(partition, max * sizeof(TwoWayLink), 4);

    return initialize_finder(finder, entries, nodes, max, relyNumber);
}

void EntryCollisionFinder(CollisionFinder *finder, void *object, int id)
{
    int i = finder->count;

    if (i < finder->max) {
        CollisionFinderEntry *entry = &finder->entries[i];
        TwoWayLink *node = &finder->nodes[i];

        entry->id = id;
        entry->object = object;
        InitTwoWayLink(node, entry);
        AddTwoWayLinkNext(&GetLayoutClass(object)->model->finders, node);
    }
    finder->count++;
}

int DeleteCollisionFinder(CollisionFinder *finder, int index)
{
    finder->entries[index].object = 0;
    return DeleteTwoWayLink(&finder->nodes[index]);
}

int GetCollisionFinderWorkSize(int max)
{
    unsigned int entries = max * sizeof(CollisionFinderEntry);
    unsigned int nodes = max * sizeof(TwoWayLink);

    return entries + nodes + 0x66;
}

void CopyCollisionFinder(CollisionFinder *dst, CollisionFinder *src)
{
    *dst = *src;
}

int ReleaseCollisionFinder(CollisionFinder *finder)
{
    if (finder_alive(finder)) {
        finder_flush(finder);
        iosFree(finder->entries);
        iosFree(finder->nodes);
        finder->entries = 0;
        finder->nodes = 0;
    }
    return 1;
}

/* Same body as finder_alive: returning the inline's result does not match. */
int CheckCollisionFinderAlive(CollisionFinder *finder)
{
    if (finder->entries == 0) {
        goto no;
    }
    if (finder->nodes == 0) {
        goto no;
    }
    return 1;
no:
    return 0;
}

int CheckCollisionFinderExistData(CollisionFinder *finder, int start, int id)
{
    int i;
    int max = finder->max;
    int n = finder->count;
    CollisionFinderEntry *e;

    if (max < n) {
        n = max;
    }
    e = &finder->entries[start];
    for (i = start; i < n; i++, e++) {
        if ((e->id & 0xFFFFFF) == id) {
            return 1;
        }
    }
    return 0;
}
