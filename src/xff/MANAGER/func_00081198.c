/* Called by skelSegInit for each reference table of a skeleton segment: resolves every named
 * reference to a node index of skel, or to an option node (0x10000 | index); -0x100 when neither
 * exists. */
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

    return off != 0 ? *(DldTable **)((char *)h - off) : 0;
}

static inline int dldCount(int *h)
{
    DldTable *t = dldTable(h);

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}

static inline void *dldData(int *h)
{
    DldTable *t = dldTable(h);

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data : 0;
}

static inline int findRef(Skeleton *skel, char *name)
{
    int n = skel->nodeCount;
    int i;
    SkelNode *node = skel->nodes;

    for (i = 0; i < n; i++, node++) {
        if (strcmp(node->name, name) == 0)
            return i;
    }
    if (skel->optionCount > 0) {
        int m = skel->count2;
        SkelOption *opt = skel->options;
        char *names = skel->names;

        for (i = 0; i < m; i++, opt++) {
            if (strcmp(RO_00119A40, name) == 0)
                return -2;
            if (strcmp(names + opt->nameOffset, name) == 0)
                return i | 0x10000;
        }
    }
    return -0x100;
}

static void func_00081198(Skeleton *skel, int *h)
{
    int count = dldCount(h);
    SkelRef *r = dldData(h);
    int i;

    for (i = 0; i < count; i++) {
        if (!(skel->optionCount <= 0 && r[i].index > 0 && (r[i].index & 0x10000)))
            r[i].index = findRef(skel, r[i].name);
    }
}
