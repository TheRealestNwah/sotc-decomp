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
    void *name;
    int a;
    int b;
    struct { float x, y, w, h; } r;
    Color col0;
    Color col1;
    int i40;
    const char *text;
    void *p48;
    int i4C;
    void *fn50;
    void *fn54;
} ControlDesc;
typedef struct {
    char pad0[0x50];
    Rect x50;
    Rect x60;
    Rect x70;
    Rect x80;
    Rect x90;
} Control;
typedef struct { float x, y, w, h; } FRect;
typedef struct { int rows; int cur; int top; } Scroll;
typedef struct {
    char pad0[0x1B8];
    unsigned long long flags;
    char pad1C0[0x3E8 - 0x1C0];
    Scroll *scroll;
} Body;
typedef struct Win {
    int id;
    Body *body;
} Win;
typedef struct {
    char pad0[0x20];
    int x20;
    int x24;
    const char *text;
    char pad2C[0x14];
    void *submenu;
    char pad44[4];
} MenuItem;
typedef struct {
    Win *win;
    const char *name;
    int id;
    MenuItem *items;
    int count;
    char pad14[8];
    Win *parent;
    int open;
    char pad24[4];
    int cur;
} Menu;

extern Rect D_001396B0[];
extern void func_000D42A0();
extern void func_000D06D8();
extern void func_000D42F8();
extern void func_000D4468();
extern void func_000D44A8();
extern void func_000D0D78();
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void windowGetCursorPos(FRect *);
extern void windowSetCursorPosOnWindow(Win *, FRect *);
extern Win *windowCreate(WinDesc *, int, int);
extern Control *windowAddControl(Win *, ControlDesc *);
extern int strlen(const char *);

static inline void setColors(Control *c, Rect *a, Rect *b, Rect *d, Rect *e)
{
    c->x50 = *a;
    c->x60 = *b;
    c->x80 = *d;
    c->x90 = *e;
}

void createMenu(Menu *m, Win *parent)
{
    FRect r;
    int sub = 0;
    int count;
    int len;
    int i;
    int tot;
    int sw, sh, tw, th, hw, hh;

    if (m->open != 0)
        return;
    count = m->count;
    if (count == 0)
        return;
    len = 0;
    for (i = 0; i < count; i++) {
        int n = strlen(m->items[i].text);
        if (len < n)
            len = n;
        if (m->items[i].submenu != 0)
            sub = 1;
    }
    tot = len + sub;
    sw = getDrawScreenWidth() - 0x30;
    sh = getDrawScreenHeight() - 0x30;
    windowGetCursorPos(&r);
    tw = tot * 7;
    th = count * 16;
    hw = sw >> 1;
    hh = sh >> 1;
    r.w = tw;
    r.h = th;
    if (r.x > hw - tw - 0x18)
        r.x = hw - tw - 0x18;
    if (r.x < 0x18 - hw)
        r.x = 0x18 - hw;
    if (r.y > hh - th - 0x18)
        r.y = hh - th - 0x18;
    if (r.y < 0x18 - hh)
        r.y = 0x18 - hh;
    if (r.w > sw)
        r.w = sw;
    if (r.h > sh)
        r.h = sh;
    {
        WinDesc tmp = {
            m->name, m->id, { r.x + hw, r.y + hh, r.w, r.h },
            { 0xC0, 0xC0, 0xC0, 0x80 },
            0, 0, 0, 0, 0, 0, 1, 1, 1, 0xC, m->count,
            m, func_000D42A0, func_000D06D8, func_000D42F8, func_000D4468
        };

        m->win = windowCreate(&tmp, parent != 0 ? parent->id : 0, 1);
    }
    for (i = 0; i < m->count; i++) {
        MenuItem *it = &m->items[i];

        if (it->x24 == -1)
            it->x24 = i;
        if (it->x20 == -1)
            it->x20 = i;
        {
            ControlDesc c = {
                it, it->x20, 0, { 0.0f, i * 16, 0.0f, 16.0f },
                { 0, 0, 0, 0 },
                { 0x80, 0x80, 0x80, 0x80 },
                1, it->text, &it->x20, 0, func_000D44A8, func_000D0D78
            };
            Control *ctl = windowAddControl(m->win, &c);

            setColors(ctl, &D_001396B0[0], &D_001396B0[4], &D_001396B0[2], &D_001396B0[3]);
        }
    }
    {
        int h = (int)r.h >> 4;
        Scroll *s;

        m->parent = parent;
        m->open = 1;
        s = m->win->body->scroll;
        s->rows = h < m->count ? h : m->count;
        s->cur = m->cur;
        s->top = m->cur;
        while (m->count - s->rows < s->top)
            s->top--;
        if (m->cur != 0) {
            r.x = 20.0f;
            r.y = (s->cur - s->top) * 16 + 8;
            windowSetCursorPosOnWindow(m->win, &r);
            m->win->body->flags &= ~2;
        }
    }
}
