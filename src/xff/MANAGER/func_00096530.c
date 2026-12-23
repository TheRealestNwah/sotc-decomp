/* Size of the text needed to write out a dld file: 0x77 characters per group, 0x4F per item, 0x4B per item in use, and
 * 0x40 for the frame. Clears each item's 0xC field on the way. */

/* Self-relative reference to a table: the table's address is stored offset bytes before the reference. */
typedef struct {
    unsigned int offset : 18;
    unsigned int index : 12;
} DldRef;

typedef struct {
    char pad0[0xC];
    int count;
    void *data;
} DldTable;

typedef struct {
    char pad0[0xC];
    int unkC;
    char pad10[4];
    int unk14; /* Negative when the item isn't used. */
    char pad18[0x50];
    DldRef ref68;
    DldRef ref6C;
    char pad70[0x10];
} DldItem;

typedef struct {
    DldRef items;
    char pad4[0x14];
} DldGroup;

typedef struct {
    char pad0[8];
    DldRef *groups;
} DldFile;

extern DldTable *DldSysUndefSymbol;

static inline DldTable *dldTable(DldRef *ref)
{
    int offset = ref->offset;

    return offset != 0 ? *(DldTable **)((char *)ref - offset) : 0;
}

static inline void *dldData(DldRef *ref)
{
    DldTable *table = dldTable(ref);

    if (table != 0 && table != DldSysUndefSymbol)
        return table->data;
    return 0;
}

static inline int dldCount(DldRef *ref)
{
    DldTable *table = dldTable(ref);

    if (table != 0 && table != DldSysUndefSymbol)
        return table->count;
    return 0;
}

static int func_00096530(DldFile *file)
{
    DldGroup *groups;
    int n;
    int total;
    int i;
    void *p;

    p = dldData(file->groups);
    n = dldCount(file->groups);
    total = n * 0x77;
    groups = p;
    for (i = 0; i < n; i++) {
        DldItem *item = dldData(&groups[i].items);
        int used = 0;
        int m = dldCount(&groups[i].items);
        int j;

        total += m * 0x4F;
        for (j = 0; j < m; j++, item++) {
            item->unkC = 0;
            if (item->unk14 >= 0) {
                /* Looked up but not used; the Original still reads both tables. */
                p = dldData(&item->ref68);
                p = dldData(&item->ref6C);
                used++;
            }
        }
        total += used * 0x4B;
    }
    return total + 0x40;
}
