typedef struct { int r, g, b, a; } __attribute__((aligned(16))) Color;
typedef struct {
    const char *name;
    int id;
    struct { float x, y, w, h; } r;
    Color color;
    int i30, i34, i38, i3C, i40, i44, i48, i4C, i50, i54, i58;
    void *user;
    void *fn60;
    void *fn64;
    void *fn68;
    void *fn6C;
} WinDesc;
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
extern const char RO_00141390[];
extern char *D_STR_00139728;
extern int D_00139B40;
extern int D_00139B44;
extern char rootPtn[];
extern void func_000D3890();
extern void func_000D3B80();
extern void func_000D4A38();
extern void *iosMallocAlign(void *, int, int);
extern int windowCreate(WinDesc *, int, int);
extern int strlen(const char *);

void createStringInputDialog(Dlg *d, int parent)
{
    WinDesc tmp = {
        RO_00141390, d->id, { d->x, d->y, 214.0f, 124.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0,
        d, 0, func_000D3890, func_000D3B80, func_000D4A38
    };

    d->buf = iosMallocAlign(rootPtn, 0x21, 0x10);
    d->i18 = 0;
    d->buf[0] = 0;
    d->win = windowCreate(&tmp, parent, 1);
    d->i1C = 0;
    d->len = strlen(D_STR_00139728);
    d->i24 = 0;
    D_00139B40 = D_00139B44 = 0;
}
