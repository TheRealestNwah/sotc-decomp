extern void *DldSysUndefSymbol;
extern const char RO_001406C0[];
extern void *iosMallocAlign(int, int, int);
extern void iosSPrintf(char *, const char *, ...);
extern int func_00092CE8(void *, void *, void *, void *, int);
extern void func_00095F38(void *, int);
extern void T_00094740(void);
extern void func_000989D0(char *);

typedef struct {
    unsigned int lo : 4;
    unsigned int cnt : 10;
    unsigned int mode : 4;
    unsigned int b18 : 1;
    unsigned int b19 : 1;
    unsigned int b20 : 1;
    unsigned int rest : 11;
} EFlags;

typedef struct {
    int lim : 10;
    unsigned int mid : 10;
    unsigned int k : 8;
    unsigned int z : 2;
    unsigned int one : 2;
} SFlags;

typedef struct {
    char *src;
    int pad4;
    int w8;
    int padC;
    float f10;
    float f14;
    SFlags fl;
} Sub;

typedef struct {
    unsigned int *ref;
    Sub *subs;
    EFlags fl;
    float fC;
    int f10;
    int pad14[2];
    float f1C;
    float f20;
    int f24;
    float f28;
    float f2C;
    float f30;
    int pad34[2];
    int f3C;
    int f40;
} Ent;

typedef struct {
    char *name;
    Ent *ents;
    int count;
    int fC;
    int f10;
    int f14;
    int f18;
    int pad1C;
    int f20;
    int f24;
    void *f28;
    void *f2C;
} Ctx;

typedef struct {
    int name;
    int pad4;
    unsigned int *ref;
    float fC;
    float f10;
    float f14;
    float f18;
    float f1C;
    float f20;
    int f24;
} Def;

static inline char *refModule(unsigned int *reference)
{
    unsigned int offset = *(volatile unsigned int *)reference & 0x3FFFF;
    if (offset)
        return *(char **)((char *)reference - offset);
    return 0;
}

static inline char *moduleData(unsigned int *reference)
{
    char *module = refModule(reference);
    if (module && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10);
    return 0;
}

static inline int moduleCount(unsigned int *reference)
{
    char *module = refModule(reference);
    if (module && module != DldSysUndefSymbol)
        return *(int *)(module + 0xC);
    return 0;
}

static void func_00096070(unsigned char *obj, Def *def)
{
    Ctx *ctx = obj[8] != 0x21 ? 0 : (Ctx *)(obj + 0x90);
    unsigned int *data0 = (unsigned int *)moduleData(def->ref);
    unsigned int *outer;
    int count = moduleCount(def->ref);
    int i = 0;

    ctx->name = iosMallocAlign(*(int *)obj, 0x40, 0x10);
    iosSPrintf(ctx->name, RO_001406C0, def->name);
    ctx->ents = iosMallocAlign(*(int *)obj, count * 0x44, 4);
    ctx->f24 = 0;
    ctx->f28 = T_00094740;
    ctx->f2C = func_000989D0;
    /* store order: the Original keeps f14 last of this group */
    ctx->count = count;
    ctx->fC = -1;
    ctx->f10 = 0;
    ctx->f18 = -1;
    ctx->f14 = -1;
    ctx->f20 = 0;
    if (count > 0) {
    outer = data0;
    do {
        Ent *e = &ctx->ents[i];
        char *data = moduleData(outer);
        int n = moduleCount(outer);
        int k;
        int m;
        int last = -1;

        e->ref = outer;
        e->fl.lo = 0;
        e->f10 = 0;
        e->fC = def->f20;
        e->subs = iosMallocAlign(*(int *)obj, n * 0x1C, 0x10);
        e->fl.cnt = n;
        e->f1C = def->fC;
         e->f20 = def->f10;
        e->f24 = 0xFFFFFF; 
        e->f28 = def->f14;
        e->f2C = def->f18;
        e->f30 = def->f1C;
         e->fl.mode = def->f24;
        e->f3C = 0;
        e->f40 = 0; 
        e->fl.b18 = 0;
        e->fl.b19 = 0;
        e->fl.b20 = 0;
        for (k = 0; k < e->fl.cnt; k++) {
            Sub *s = &e->subs[k];
            char *d = data + k * 0x80;

            s->src = d;
            s->w8 = 0;
            s->f10 = 1.0f;
            s->f14 = *(float *)(d + 0x48);
            s->fl.lim = 0;
            s->fl.k = 1;
            s->fl.z = 0;
            s->fl.one = 1;
            for (m = 0; m < e->fl.cnt; m++) {
                char *o = data + m * 0x80;

                if (*(int *)(o + 0x14) == *(int *)(d + 0x14)) {
                    int v = *(int *)(o + 0x18);

                    if (v != -1 && s->fl.lim < v + 1)
                        s->fl.lim = v + 1;
                }
            }
        }
        for (k = 0; k < e->fl.cnt; k++)
            last = func_00092CE8(obj, e, &e->subs[k], data + k * 0x80, last);
        func_00095F38(e, last);
        i++;
        outer += 6;
    } while (i < ctx->count);
    }
}
