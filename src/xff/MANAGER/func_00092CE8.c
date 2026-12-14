/* Static linker-node allocator (DeleteSortList .. ExecScriptSpriteObj group). Needs -fno-strict-aliasing. */
/* Allocates a link node for the two Dld references of a definition and pushes it on the owner's list. */
extern void *DldSysUndefSymbol;
extern void *iosMallocAlign(void *, int, int);

typedef struct {
    char pad0[0xC];
    int index;
    int value;
} DldSym;

typedef struct LinkNode {
    int a;
    int b;
    unsigned int f0 : 9;
    unsigned int f1 : 9;
    unsigned int f2 : 9;
    unsigned int f3 : 4;
    unsigned int f4 : 1;
    int unkC;
    int unk10;
    int next;
} LinkNode;

typedef struct {
    char pad0[0x34];
    int list;
} LinkOwner;

typedef struct {
    int unk0;
    LinkNode *node;
} LinkOut;

typedef struct {
    char pad0[0x10];
    int flags;
    int prio;
    char pad18[0x68 - 0x18];
    int refA;
    int refB;
} LinkDef;

static inline DldSym *dldSym(int *h)
{
    int off = *h & 0x3FFFF;
    DldSym *t = off != 0 ? *(DldSym **)((char *)h - off) : 0;
    return t;
}

static inline int symValue(int *h)
{
    DldSym *t = dldSym(h);
    return (t != 0 && t != DldSysUndefSymbol) ? t->value : 0;
}

static inline int symIndex(int *h)
{
    DldSym *t = dldSym(h);
    return (t != 0 && t != DldSysUndefSymbol) ? t->index : 0;
}

static inline void fillNode(LinkNode *n, LinkOut *out, LinkDef *d, int va, int vb)
{
    int ia = symIndex(&d->refA);
    int ib = symIndex(&d->refB);

    out->node = n;

    n->f2 = d->prio;
    n->a = ia ? va : 0;
    n->b = ib ? vb : 0;
    n->f0 = ia;
    n->f1 = ib;
}

static inline LinkNode *newNode(void **heap, LinkOwner *o)
{
    LinkNode *n = iosMallocAlign(*heap, 0x18, 4);

    n->unkC = 0;
    n->f3 = 1;
    n->f4 = 0;
    n->next = o->list;
    o->list = (int)n;
    return n;
}

static int func_00092CE8(void **heap, LinkOwner *o, LinkOut *out, LinkDef *d, int max)
{
    LinkNode *n;
    int va;
    int vb;

    out->node = 0;
    if (d->flags & 2) {
        n = newNode(heap, o);
        va = symValue(&d->refA);
        vb = symValue(&d->refB);
        fillNode(n, out, d, va, vb);
        if (max < (int)n->f2) {
            max = n->f2;
        }
    } else {
        va = symValue(&d->refA);
        vb = symValue(&d->refB);
        if (va || vb) {
            n = newNode(heap, o);
            fillNode(n, out, d, va, vb);
        }
    }
    return max;
}
