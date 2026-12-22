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
    const char *text;
    const char *key;
    int x;
    int y;
} DialogItem;
typedef struct Win {
    int id;
    char *body;
} Win;
typedef struct {
    int id;
    int pad4[5];
    float x;
    float y;
    int i20;
    int i24;
    Win *win;
} DialogDefinition;
typedef struct {
    char pad0[0x50];
    Rect x50;
    Rect x60;
    Rect x70;
    Rect x80;
    Rect x90;
} Control;

extern const char RO_001410C8[];
extern Rect D_001396C0[];
extern int D_00139720;
extern int D_00139724;
extern void func_000D4708();
extern void func_000D4788();
extern void func_000D4880();
extern void func_000D4890();
extern void func_000D4938();
extern Win *windowCreate(WinDesc *, void *, int);
extern Control *windowAddControl(Win *, ControlDesc *);
extern unsigned int strlen(const char *);

static inline void setColors(Control *c, Rect *a, Rect *b, Rect *d, Rect *e)
{
    c->x50 = *a;
    c->x60 = *b;
    c->x80 = *d;
    c->x90 = *e;
}

static void func_000D3540(DialogItem *items, int count, DialogDefinition *def, void *parent)
{
    WinDesc tmp = {
        RO_001410C8, def->id, { def->x, def->y, 252.0f, 69.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        1, 0, 0, 0, 0, 0, 1, 1, 1, 0, count,
        def, 0, func_000D4708, func_000D4788, func_000D4880
    };
    int i;

    D_00139720 = 1;
    def->i24 = 1;
    def->win = windowCreate(&tmp, parent, 1);
    D_00139724 = def->i20;
    for (i = 0; i < count; i++) {
        DialogItem *it = &items[i];
        char *w = def->win->body;
        float x = *(float *)(w + 0x1B0) * 0.5f + it->x;
        float y = *(float *)(w + 0x1B4) - it->y;
        ControlDesc c = {
            it->key, i, 0,
            { x, y, strlen(it->text) * 7, 18.0f },
            { 0x80, 0x80, 0x80, 0x80 },
            { 0x80, 0x80, 0x80, 0x80 },
            1, (int)it->text, 0, 0, func_000D4890, func_000D4938
        };
        Control *ctl = windowAddControl(def->win, &c);

        setColors(ctl, &D_001396C0[5], &D_001396C0[3], &D_001396C0[1], &D_001396C0[2]);
    }
}
