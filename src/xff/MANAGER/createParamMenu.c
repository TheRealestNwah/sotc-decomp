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
    char *name;
    int (*get)(void);
    int pad8[2];
    int value;
    int type;
    int pad18[8];
} ParamItem;

typedef struct WinRec WinRec;
struct WinRec {
    int w0;
    WinRec *w4;
};

typedef struct {
    char *name;
    int id;
    int pad8[2];
    float x;
    float y;
    int width;
    int rows;
    int color;
    ParamItem *items;
    int count;
    WinRec *win;
    int open;
} ParamMenu;

extern void T_000D4578();
extern void func_000D1478();
extern void func_000D2368();
extern void func_000D45D0();
extern WinRec *windowCreate(WinDesc *, int, int);
extern int strlen(const char *);

void createParamMenu(ParamMenu *p, int parent)
{
    WinDesc tmp = {
        p->name, p->id, { p->x, p->y, 0.0f, 0.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        0, 0, 0, 0, 0, 0, 0, 1, 1, 0xC, p->count,
        p, T_000D4578, func_000D1478, func_000D2368, func_000D45D0
    };
    int i;
    int len;
    int n;
    int rows;
    ParamItem *item;
    ParamItem *items;

    items = p->items;
    len = 0;
    for (i = 0; i < p->count; i++) {
        item = &items[i];
        if (item->get != 0) {
            switch (item->type) {
            case 0:
            case 1:
                item->value = item->get();
                break;
            case 2:
                item->value = item->get();
                break;
            case 3:
                item->value = item->get();
                break;
            }
        }
        n = strlen(item->name);
        if (len < n)
            len = n;
    }
    p->open = 1;
    rows = p->rows;
    if (rows >= p->count)
        rows = p->count;
    len += 12;
    if (p->width > 0)
        len = p->width;
    tmp.r.w = len * 7;
    tmp.r.h = rows * 16;
    tmp.color.a = p->color;
    p->win = windowCreate(&tmp, parent, 1);
    **(int **)((char *)p->win->w4 + 0x3E8) = rows;
}
