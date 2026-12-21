/* Parked attempt: 48 diffs (same size, 193 words).
 * Work size of a character object: the layout object, node and part work, the
 * collision finders, the per-class extension callbacks and the judge volumes.
 * Remaining: the Original tests obj->res with a likely branch (beql) where ours
 * uses bnel, and keeps obj->def in $a2 (copying it to $a0 for the flag tests)
 * where ours uses $a1, which shifts the temp registers that follow. partWork and
 * the memory barrier between the volume blocks keep gcc from folding the multiplies and
 * reusing the volume count, as the Original does not. A 30-minute permuter run
 * found nothing better. */
#ifdef NONMATCHING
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
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline int partWork(int nodes, int parts)
{
    return (nodes * 0x10 + 0x80) * parts;
}

static inline int volumeWork(CharDef *def)
{
    return def->volumeCount != 0 ? def->volumeCount * 0x10 + 0x33 : 0;
}

int GetCharacterObjWorkSize(CharObj *obj)
{
    int nodes;
    int motions;
    int layout;
    int finders;
    int parts;
    int size;
    int i;
    int big;
    CharDef *def;
    WorkSizeFn *fn;

    if (obj->res == 0)
        nodes = obj->nodeCount;
    else
        nodes = obj->res->skel->nodeCount;
    motions = -1;
    if (obj->res != 0)
        motions = obj->res->skel->motionCount;
    obj->nodeCount = nodes;
    layout = GetLayoutObjWorkSize(obj);
    def = obj->def;
    if (def->flags50 & 1)
        finders = obj->finderCount != 0 ? obj->finderCount * 4 : 0;
    else
        finders = obj->finderCount;
    big = (def->flags38 >> 6) & 1;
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
    size = layout + size + nodes * 2 + 0x33;
    def = obj->def;
    size += dldCount(&def->list134) * 0x10 + 0x33;
    size += dldCount(&def->list130) * 0x10 + 0x33;
    for (i = 0; i < 4; i++) {
        fn = dldElement(&obj->def->ext[i]);
        if (fn != 0 && *fn != 0)
            size += (*fn)(obj);
    }
    size += GetJudgeVolumeClassWorkSize(obj->def->volumes);
    def = obj->def;
    size += volumeWork(def);
    __asm__("" ::: "memory"); /* the Original reads volumeCount again */
    size += volumeWork(def);
    if (def->flags50 & 2)
        size += GetCollisionEdgeLinkDBWorkSize(obj->finderCount);
    return size;
}
#endif
