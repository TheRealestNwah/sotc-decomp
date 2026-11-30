extern void *DldSysUndefSymbol;
extern void *MotionKind_ALWAYS;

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
typedef struct Kind {
    char pad[0xD4];
    unsigned int *next;
    int count;
} Kind;
static inline int dldCount(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}
static inline char *dldData(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data : 0;
}
static inline char *dldElement(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

typedef struct Elem {
    unsigned int w[7];
} Elem;

void OptimizeMotionOrient(unsigned int *h)
{
    int n = dldCount(h);
    Elem *base, *p, *first, *last;
    Kind *cur, *k;
    void *always;

    if (n == 0)
        return;
    first = (Elem *)dldData(h);
    p = first;
    always = MotionKind_ALWAYS;
    cur = (Kind *)dldElement(p->w);
    base = p;
    p++;
    for (n -= 2; n != -1; n--, p++) {
        k = (Kind *)dldElement(p->w);
        if (k != cur && cur != always) {
            cur->next = base->w;
            last = p - 1;
            cur->count = (last - base) + 1;
            base = p;
            cur = k;
        }
    }
    if (cur != always) {
        cur->next = base->w;
        last = p - 1;
        cur->count = (last - base) + 1;
    }
}
