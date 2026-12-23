extern int DldSysUndefSymbol;
extern int D_00136C10;
typedef struct {
    int w0;
    int w4;
    void *w8;
    void *wC;
    int w10;
    int w14;
    int w18;
    int w1C;
    int w20;
    int w24;
} AliasDef;

extern char *GetLayoutClass(void *);
extern void func_00082838(void *, void *, void *, void *, AliasDef, void *, int, void *, int, int);
extern void *CreateAliasScriptLayoutObj(void *, int, void *, void *);
extern int CheckLayoutObjChainExist(void *);
extern void isysAddGroupWithLinkParam(void *, int, int, int);

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

/* The id in the resource a handle refers to, or 0. */
static inline int resolveId(unsigned int *h)
{
    char *r = dldResolve(h);
    int id = 0;

    if (r != 0)
        id = *(int *)(r + 8);
    return id;
}

/* Creates an alias layout object from its definition, and adds it to the update group when the
 * definition's third handle resolves. */
void *initAliasLayoutObj(void *owner, int *def, void *a2, int a3, void *layout, void *t1, int t2)
{
    int s7;
    int s3;
    char *lc;

    s7 = resolveId((unsigned int *)(def + 1));
    s3 = resolveId((unsigned int *)(def + 3));
    lc = GetLayoutClass(layout);
    {
        AliasDef ad = {def[0],
                       *(short *)(lc + 0x1B4),
                       dldResolve((unsigned int *)(def + 2)),
                       dldResolve((unsigned int *)(def + 4)),
                       0,
                       0,
                       a3,
                       0x1000,
                       0,
                       0};
        char buf[0xB0];
        void *obj;

        func_00082838(buf, (void *)s7, (void *)s3, owner, ad, a2, 0, t1, 0, t2);
        obj = CreateAliasScriptLayoutObj(owner, 0, buf, layout);
        if (obj != 0 && ad.w8 != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, D_00136C10 + 0x18, 0, 0);
        return obj;
    }
}
