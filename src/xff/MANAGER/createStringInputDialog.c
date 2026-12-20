#ifdef NONMATCHING
/* Parked: 33 words differ (39 before), full length (98 words). The window description is filled in by an inline setter that takes name, id, the four floats, user and the callbacks, which puts x, y, w and h in $f0-$f3 like the Original; the two trailing globals are a chained assignment. Remaining: the Original keeps id in $v1 and name in $v0, stores them first and then reuses those registers for 0xC0 and 0x80 (stored last), and the callback addresses land in a3/t0/a2. Reusing one variable for id and 0xC0 (and name and 0x80) gives that store/reload pattern but in t0/t2 with worse float registers (44-48); pinning them is worse (57). A struct initializer is much worse (115). A 30-minute permuter run on the 39-word version found nothing. */
typedef struct {
    void *name;
    int id;
    float x;
    float y;
    float w;
    float h;
    int pad18[2];
    int r;
    int g;
    int b;
    int a;
    int i30, i34, i38, i3C, i40, i44, i48, i4C, i50, i54, i58;
    void *user;
    int i60;
    void *fn64;
    void *fn68;
    void *fn6C;
} __attribute__((aligned(8))) WinDesc;
typedef struct {
    char pad0[4];
    int id;
    char pad8[4];
    float x;
    float y;
    char *buf;
    int i18;
    int i1C;
    int len;
    int i24;
    char pad28[4];
    int win;
} Dlg;
extern char RO_0011B0F0[];
extern char *D_STR_00139728;
extern int D_00139B40;
extern int D_00139B44;
extern char rootPtn[];
extern void func_000D3890();
extern void func_000D3B80();
extern void func_000D4A38();
extern void *iosMallocAlign(void *, int, int);
extern int windowCreate(WinDesc, int, int);
extern int strlen(const char *);
static inline void setDesc(WinDesc *w, void *name, int id, float x, float y, float ww, float h, void *user, void *f64, void *f68, void *f6C)
{
    w->id = id;
    w->name = name;
    w->x = x;
    w->y = y;
    w->w = ww;
    w->h = h;
    w->user = user;
    w->i60 = 0;
    w->fn64 = f64;
    w->fn68 = f68;
    w->fn6C = f6C;
    w->r = 0xC0;
    w->g = 0xC0;
    w->b = 0xC0;
    w->a = 0x80;
    w->i30 = 1;
    w->i34 = 0;
    w->i38 = 0;
    w->i3C = 0;
    w->i40 = 0;
    w->i44 = 0;
    w->i48 = 1;
    w->i4C = 1;
    w->i50 = 1;
    w->i54 = 0;
    w->i58 = 0;
}

void createStringInputDialog(Dlg *d, int parent)
{
    WinDesc tmp;
    WinDesc desc;

    setDesc(&desc, RO_0011B0F0, d->id, d->x, d->y, 214.0f, 124.0f, d, func_000D3890, func_000D3B80, func_000D4A38);
    tmp = desc;
    d->buf = iosMallocAlign(rootPtn, 0x21, 0x10);
    d->i18 = 0;
    d->buf[0] = 0;
    d->win = windowCreate(tmp, parent, 1);
    d->i1C = 0;
    d->len = strlen(D_STR_00139728);
    d->i24 = 0;
    D_00139B44 = D_00139B40 = 0;
}
#endif
