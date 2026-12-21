/* Parked attempt: 56 diffs (same size). Static, called by skelSegInit for each
 * reference table of a skeleton segment. Remaining: the Original keeps skel in
 * $s6 inside the inlined search (ours copies it to $s0 and reuses $fp for the
 * node pointer), loads the table words straight into $a0/$v0 and preloads
 * nodeCount in the likely-branch delay slots. The reassignment of c in the skip
 * path is dead; it came from a permuter run (99 -> 56) and keeps t live. */
#ifdef NONMATCHING
extern int DldSysUndefSymbol;
extern char RO_00119A40[];
extern int strcmp(const char *, const char *);

typedef struct {
    char pad0[0xC];
    int count;
    void *data;
} DldTable;

typedef struct {
    char *name;
    int w4;
    int index;
} SkelRef;

typedef struct {
    char *name;
    char pad4[0x3C];
} SkelNode;

typedef struct {
    int nameOffset;
    char pad4[0x3C];
} SkelOption;

typedef struct {
    int optionCount;
    int nodeCount;
    SkelNode *nodes;
    char padC[0x14];
    int count2;
    SkelOption *options;
    char *names;
} Skeleton;

static inline DldTable *dldTable(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return t;
}

static inline int findRef(Skeleton *skel, char *name)
{
    SkelNode *node;
    SkelOption *opt;
    char *names;
    int n;
    int i;

    n = skel->nodeCount;
    i = 0;
    node = skel->nodes;
    for (; i < n; i++, node++) {
        if (strcmp(node->name, name) == 0)
            return i;
    }
    if (skel->optionCount > 0) {
        n = skel->count2;
        i = 0;
        opt = skel->options;
        names = skel->names;
        for (; i < n; i++, opt++) {
            if (strcmp(RO_00119A40, name) == 0)
                return -2;
            if (strcmp(names + opt->nameOffset, name) == 0)
                return i | 0x10000;
        }
    }
    return -0x100;
}

/* Resolves each named reference in the table to a node index of skel, or to
   an option node (0x10000 | index); -0x100 when none is found. */
void func_00081198(Skeleton *skel0, int *h)
{
    register Skeleton *skel asm("$22") = skel0;
    DldTable *t;
    register int count asm("$30");
    register SkelRef *r asm("$21");
    int c;
    SkelRef *p;

    t = dldTable(h);
    c = (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
    t = dldTable(h);
    p = (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data : 0;
    if (c > 0) {
        r = p;
        count = c;
        do {
            if (skel->optionCount <= 0 && r->index > 0 && (r->index & 0x10000)) {
                c = (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
                continue;
            }
            r->index = findRef(skel, r->name);
        } while (r++, --count != 0);
    }
}
#endif
