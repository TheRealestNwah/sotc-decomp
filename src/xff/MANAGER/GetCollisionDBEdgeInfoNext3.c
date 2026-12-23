/* Lists the edges leading out of a collision entry's triangle: for each of its three sides, either the side itself when
 * it has an attribute, or, when it is shared with a neighbour, the neighbour's sides that have one. Returns how many
 * were written to info. A node keeps its triangles as 20-byte shapes with short indices, or as planes and 52-byte
 * shapes. */
typedef struct { void *layout; unsigned int id; } Entry; /* id: plane 0-23, node 24-30, 31: direct shape. */
typedef struct { void *layout; unsigned int id; int edge; int attr; } EdgeInfo;
typedef struct { unsigned short attr; unsigned short next; } EdgeS; /* attr & 0x8000: no neighbour. */
typedef struct { int attr; int next; int node; } EdgeL; /* next -1: no neighbour; node < 0: a direct shape. */
typedef struct { unsigned short pad; unsigned short ix[3]; EdgeS edges[3]; } ShapeS;
typedef struct { int ix[3]; EdgeL edges[3]; int pad30; } ShapeL;
typedef struct { int v[6]; EdgeL edges[3]; int pad3C; } CollisionPlane;

typedef struct {
    char pad0[8];
    unsigned char shortIndices;
    char pad9[0xB];
    void *shapes;
    char pad18[0x3C];
    int *planeIndices;
    char pad58[0x38];
} CollisionNode;

typedef struct { char pad0[8]; CollisionNode *nodes; char padC[0xC]; CollisionPlane *planes; } CollisionResource;
typedef struct { char pad0[0x20]; CollisionResource *resource; } CollisionFile;
typedef struct { char pad0[0x184]; CollisionFile *collision; } LayoutClass;

extern LayoutClass *GetLayoutClass(void *);

static inline EdgeS *shortEdges(Entry *entry)
{
    unsigned int id = entry->id;
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(entry->layout)->collision->resource;
    CollisionNode *cn = &resource->nodes[node];

    return ((ShapeS *)cn->shapes)[plane].edges;
}

static inline EdgeL *longEdges(Entry *entry)
{
    unsigned int id = entry->id;
    int plane = id & 0xFFFFFF;
    int node = (id >> 24) & 0x7F;
    CollisionResource *resource = GetLayoutClass(entry->layout)->collision->resource;

    if ((int)entry->id < 0) {
        CollisionNode *cn = &resource->nodes[node];

        return ((ShapeL *)cn->shapes)[plane].edges;
    }
    return resource->planes[resource->nodes[node].planeIndices[plane]].edges;
}

static inline int shortNext(Entry *next, void *layout, EdgeS *e)
{
    if (e->attr & 0x8000)
        return 0;
    next->layout = layout;
    next->id = e->next | 0x80000000;
    return 1;
}

static inline int longNext(Entry *next, void *layout, EdgeL *e)
{
    int id = e->next;

    if (id == -1)
        return 0;
    next->layout = layout;
    {
        int node = e->node;
        unsigned int direct = 0x80000000;

        if (node < 0)
            next->id = (node << 24) | id | direct;
        else
            next->id = (node << 24) | id;
    }
    return 1;
}

int GetCollisionDBEdgeInfoNext3(EdgeInfo *info, Entry *entry)
{
    int node = ((unsigned char *)entry)[7] & 0x7F;
    LayoutClass *layout = GetLayoutClass(entry->layout);
    CollisionNode *cn = &layout->collision->resource->nodes[node];
    int count;
    int i;
    Entry next;

    if (cn->shortIndices) {
        EdgeS *e = shortEdges(entry);

        count = 0;
        for (i = 0; i < 3; i++, e++) {
            if ((e->attr & 0x7FFF) || !shortNext(&next, entry->layout, e)) {
                if (e->attr & 0x7FFF) {
                    info->layout = entry->layout;
                    info->id = entry->id;
                    info->edge = i;
                    info->attr = e->attr & 0x7FFF;
                    info++;
                    count++;
                }
            } else {
                EdgeS *e2 = shortEdges(&next);
                int j;

                for (j = 0; j < 3; j++, e2++) {
                    if (e2->attr & 0x7FFF) {
                        info->layout = next.layout;
                        info->id = next.id;
                        info->edge = j;
                        info->attr = e2->attr & 0x7FFF;
                        info++;
                        count++;
                    }
                }
            }
        }
        return count;
    } else {
        EdgeL *e = longEdges(entry);

        count = 0;
        for (i = 0; i < 3; i++, e++) {
            if (e->attr || !longNext(&next, entry->layout, e)) {
                if (e->attr) {
                    info->layout = entry->layout;
                    info->id = entry->id;
                    info->edge = i;
                    info->attr = e->attr;
                    info++;
                    count++;
                }
            } else {
                EdgeL *e2 = longEdges(&next);
                int j;

                for (j = 0; j < 3; j++, e2++) {
                    if (e2->attr) {
                        info->layout = next.layout;
                        info->id = next.id;
                        info->edge = j;
                        info->attr = e2->attr;
                        info++;
                        count++;
                    }
                }
            }
        }
        return count;
    }
}
