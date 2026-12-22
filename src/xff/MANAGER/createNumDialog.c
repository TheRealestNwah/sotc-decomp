typedef struct { int r, g, b, a; } __attribute__((aligned(16))) Color;
typedef struct { int v[4]; } __attribute__((aligned(8))) Rect;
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
    const char *name;
    int a;
    int b;
    struct { float x, y, w, h; } r;
    Color col0;
    Color col1;
    int i40;
    int key;
    int i48, i4C;
    void *fn50;
    void *fn54;
} ControlDesc;
typedef struct {
    int id;
    float x;
    float y;
    char padC[0x20];
    int win;
} Dlg;
typedef struct {
    char pad0[0x50];
    Rect x50;
    Rect x60;
    Rect x70;
    Rect x80;
    Rect x90;
} Control;
typedef struct { int col; int row; int active; int init; } Sel;
typedef struct { int key; const char *name; int x, y; } NumKey;

extern Sel B_0014E870;
extern NumKey RO_00140ED8[];
extern const char RO_001410B8[];
extern Rect D_001396C0[];
extern void func_000D4610();
extern void func_000D2B30();
extern void func_000D4638();
extern void func_000D2DD0();
extern void func_000D4700();
extern void T_000D2F18();
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int windowCreate(WinDesc *, int, int);
extern Control *windowAddControl(int, ControlDesc *);

static inline void setColors(Control *c, Rect *a, Rect *b, Rect *d, Rect *e)
{
    c->x50 = *a;
    c->x60 = *b;
    c->x80 = *d;
    c->x90 = *e;
}

void createNumDialog(Dlg *d, int parent)
{
    WinDesc tmp = {
        RO_001410B8, d->id, { d->x, d->y, 130.0f, 110.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        1, 0, 0, 0, 0, 0, 1, 1, 1, 0x100, 0xF,
        d, func_000D4610, func_000D2B30, func_000D4638, func_000D2DD0
    };
    unsigned int i;

    if (B_0014E870.active == 0) {
        float sw = (float)(getDrawScreenWidth() - 32);
        float sh = (float)(getDrawScreenHeight() - 32);
        float right = d->x + 130.0f;
        float bottom = d->y + 110.0f;
        float dx = sw < right ? sw - right : 0.0f;
        float dy = sh < bottom ? sh - bottom : 0.0f;
        tmp.r.x += dx;
        tmp.r.y += dy;
        B_0014E870.active = 1;
        B_0014E870.row = 0;
        B_0014E870.col = 0;
        B_0014E870.init = 0;
        d->win = windowCreate(&tmp, parent, 1);
        for (i = 0; i < 15; i++) {
            NumKey *k = &RO_00140ED8[i];
            ControlDesc c = {
                k->name, i, 0, { k->x, k->y, 42.0f, 16.0f },
                { 0x80, 0x80, 0x80, 0x80 },
                { 0x80, 0x80, 0x80, 0x80 },
                1, k->key, 0, 0, func_000D4700, T_000D2F18
            };
            Control *ctl = windowAddControl(d->win, &c);

            setColors(ctl, &D_001396C0[5], &D_001396C0[3], &D_001396C0[1], &D_001396C0[2]);
        }
    }
}
