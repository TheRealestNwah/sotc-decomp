/* Work size of a character object: the layout object, node and part work, the collision finders,
 * the per-class extension callbacks and the judge volumes. */
extern int DldSysUndefSymbol;
extern int GetLayoutObjWorkSize(void *);
extern int GetCollisionFinderWorkSize(int, int, int);
extern int GetJudgeVolumeClassWorkSize(void *);
extern int GetCollisionEdgeLinkDBWorkSize(int);

typedef struct {
    char pad0[8];
    struct {
        char pad0[0xC];
        int size;
    } *type;
    int count;
    char *data;
} DldTable;

typedef struct {
    char pad0[4];
    int nodeCount;
    char pad8[0x18];
    int motionCount;
} Skel;

typedef struct {
    char pad0[0x20];
    Skel *skel;
} SkelRes;

typedef struct {
    char pad0[0x38];
    unsigned int flags38;
    char pad3C[0x14];
    int flags50;
    char pad54[0xDC];
    int list130;
    int list134;
    char pad138[4];
    int ext[4];
    char pad14C[8];
    int volumeCount;
    char volumes[4];
} CharDef;

typedef struct {
    char pad0[4];
    int nodeCount;
    char pad8[0x7C];
    SkelRes *res;
    char pad88[0xC];
    int finderCount;
    int partCount;
    char pad9C[0x7C];
    CharDef *def;
} CharObj;

typedef int (*WorkSizeFn)(CharObj *);

static inline DldTable *dldTable(int *h)
{
    int off = *h & 0x3FFFF;
    return off != 0 ? *(DldTable **)((char *)h - off) : 0;
}

static inline int dldCount(int *h)
{
    DldTable *t = dldTable(h);
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}

static inline void *dldElement(int *h)
{
    DldTable *t = dldTable(h);
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

static inline int partWork(int nodes, int parts) { return (nodes * 0x10 + 0x80) * parts; }

static inline int volumeWork(CharDef *def)
{
    return def->volumeCount != 0 ? def->volumeCount * 0x10 + 0x33 : 0;
}

static inline int finderSlots(CharObj *obj, CharDef *def)
{
    if (def->flags50 & 1)
        return obj->finderCount != 0 ? obj->finderCount * 4 : 0;
    return obj->finderCount;
}

int GetCharacterObjWorkSize(CharObj *obj)
{
    int nodes;
    int motions;
    int layout;
    int finders;
    int parts;
    int size;
    int total;
    int i;
    int big;
    WorkSizeFn *fn;

    if (obj->res != 0)
        nodes = obj->res->skel->nodeCount;
    else
        nodes = obj->nodeCount;
    motions = -1;
    if (obj->res != 0)
        motions = obj->res->skel->motionCount;
    obj->nodeCount = nodes;
    layout = GetLayoutObjWorkSize(obj);
    finders = finderSlots(obj, obj->def);
    big = (obj->def->flags38 >> 6) & 1;
    parts = obj->partCount;
    size = nodes * 0x108 + 0x33;
    if (parts != 0) {
        int t = size + parts * 8;

        t += partWork(nodes, parts);
        size = t + 0x66;
    }
    if (motions != 0)
        size = size + (big ? motions * 0x17A : motions * 0x12A) + 0x33;
    size += 0x333;
    size += GetCollisionFinderWorkSize(finders, parts, finders);
    total = layout + size;
    total += nodes * 2 + 0x33;
    total += dldCount(&obj->def->list134) * 0x10 + 0x33;
    total += dldCount(&obj->def->list130) * 0x10 + 0x33;
    for (i = 0; i < 4; i++) {
        fn = dldElement(&obj->def->ext[i]);
        if (fn != 0 && *fn != 0)
            total += (*fn)(obj);
    }
    total += GetJudgeVolumeClassWorkSize(obj->def->volumes);
    total += volumeWork(obj->def);
    total += volumeWork(obj->def);
    if (obj->def->flags50 & 2)
        total += GetCollisionEdgeLinkDBWorkSize(obj->finderCount);
    return total;
}
