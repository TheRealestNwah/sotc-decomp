extern void *DldSysUndefSymbol;

typedef struct {
    char pad0[4];
    unsigned int ref4;
    unsigned short id8;
    char padA[0x12];
    unsigned int ref1C;
    unsigned short id20;
    char pad22[0x12];
} Entry;

typedef struct DldType {
    char pad[0xC];
    int size;
} DldType;
typedef struct DldTable {
    char pad[8];
    DldType *type;
    int count;
    char *data;
} DldTable;
static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}
static inline char *dldElement(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

static void func_00081388(unsigned int *reference)
{
    int count = dldCount(reference);
    Entry *e;
    char *r;
    unsigned int *p;

    if (count == 0)
        return;
    e = (Entry *)dldElement(reference);
    while (count--) {
        r = dldElement(&e->ref4);
        p = &e->ref1C;
        e->id8 = *(unsigned short *)(r + 8);
        asm("");
        r = dldElement(p);
        if (r != 0)
            e->id20 = *(unsigned short *)(r + 8);
        else
            e->id20 = -1;
        e++;
    }
}
