extern int DldSysUndefSymbol;
extern char *ControlDef_ELSE_ALWAYS;
extern char _ControlDef[];
extern char *D_00139F78;
extern char *D_00139F7C;
extern char *D_00139F80;
extern char *GetLayoutClass(char *);
extern void GetControlCheckStatusFromGP(void *, char *);
extern int CheckControlDefByStatus(void *, void *);
extern int CheckControlDef(char *, char *, char *, void *);
extern int execCondition(char *, void *);
extern int func_000ED618(void *, void *);

static inline char *dldModule(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module;

    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol)
        return module;
    return 0;
}

static inline char *dldEntry(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != (int *)DldSysUndefSymbol ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

typedef struct {
    unsigned int ref;
    int data;
} Entry;

/* Runs the first entry of a SECondKind list whose condition holds (or is ELSE_ALWAYS) and that starts something.
   Both loops share i, set once at the top; the first has to be a while loop with i++ in the body (a for loop
   changes which address gets strength-reduced). */
static int func_000EC698(unsigned int *list, void *ctx)
{
    Entry *first = (Entry *)dldEntry(list);
    char *elseAlways = ControlDef_ELSE_ALWAYS;
    char *e;
    int r;
    int i = 0;

    if (D_00139F7C) {
        while ((e = dldEntry(&first[i].ref)) != 0) {
            Entry *ent = &first[i];

            if (e != elseAlways) {
                if (*(char **)(dldModule(&ent->ref) + 8) == _ControlDef) {
                    if (CheckControlDef(D_00139F78, D_00139F7C, D_00139F7C + 0x760, ent) <= 0)
                        goto next;
                } else {
                    if (!execCondition(D_00139F78, ent))
                        goto next;
                }
            }
            r = func_000ED618(&first[i].data, ctx);
            if (r)
                return r;
        next:;
            i++;
        }
    } else {
        int status[8];
        char *gp;
        char *lgp = 0;
        char *lc;

        if (D_00139F78) {
            lc = GetLayoutClass(D_00139F78);
            if (lc && *(int *)(lc + 0x124))
                lgp = lc + 0xC0;
        }
        if (!lgp)
            gp = D_00139F80;
        else
            gp = lgp;
        if (gp)
            GetControlCheckStatusFromGP(status, gp);
        for (; (e = dldEntry(&first[i].ref)) != 0; i++) {
            if (e != elseAlways) {
                if (!gp)
                    continue;
                if (CheckControlDefByStatus(status, &first[i]) <= 0)
                    continue;
            }
            r = func_000ED618(&first[i].data, ctx);
            if (r)
                return r;
        }
    }
    return 0;
}
