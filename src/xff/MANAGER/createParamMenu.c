#ifdef NONMATCHING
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
    void *p60;
    void *fn64;
    void *fn68;
    void *fn6C;
} __attribute__((aligned(8))) WinDesc;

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
    void *name;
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

extern char D_000D4578[];
extern void func_000D1478();
extern void func_000D2368();
extern void func_000D45D0();
extern WinRec *windowCreate(WinDesc, int, int);
extern int strlen(const char *);

/* Parked attempt: 54 diffs (146 words, same size). The window description stores follow the Original's store order,
   and name and the first callback share one variable (from the permuter). Remaining: the description's constants and
   callback addresses land in other registers, so most of the store block differs in operands, like the
   createStringInputDialog park. The item loop and the windowCreate tail differ in a few register choices only. */
void createParamMenu(ParamMenu *p, int parent)
{
    WinDesc tmp;
    WinDesc desc;
    int i;
    int len;
    int n;
    char *nv;
    int rows;
    ParamItem *item;

    nv = p->name;
    desc.name = nv;
    desc.id = p->id;
    desc.a = 0x80;
    desc.i54 = 0xC;
    desc.x = p->x;
    desc.y = p->y;
    desc.w = 0;
    desc.h = 0;
    desc.b = 0xC0;
    desc.i50 = 1;
    nv = D_000D4578;
    desc.p60 = nv;
    desc.fn64 = func_000D1478;
    desc.fn68 = func_000D2368;
    desc.r = 0xC0;
    desc.g = 0xC0;
    desc.i30 = 0;
    desc.i34 = 0;
    desc.i38 = 0;
    desc.i3C = 0;
    desc.i40 = 0;
    desc.i44 = 0;
    desc.i48 = 0;
    desc.i4C = 1;
    desc.i58 = p->count;
    desc.user = p;
    desc.fn6C = func_000D45D0;
    tmp = desc;
    len = 0;
    for (i = 0, item = p->items; i < p->count; i++, item++) {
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
    tmp.w = len * 7;
    tmp.h = rows * 16;
    tmp.a = p->color;
    p->win = windowCreate(tmp, parent, 1);
    **(int **)((char *)p->win->w4 + 0x3E8) = rows;
}
#endif
