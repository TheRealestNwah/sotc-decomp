/* Parked: 4 diffs, same size (423 words) (was 7). An empty asm that reads
 * the two context stores and list and rewrites the flags keeps the ld at
 * 0x1B8 after them, as in the Original; wrapping the setup statements in
 * do { } while (0) (found by the permuter) fixes the list load order.
 * Remaining: prologue scheduling. The Original stores w (sw a1) before the
 * callee saves.
 */
typedef struct { int rows; int cur; int top; } Scroll;
typedef struct { char pad0[0x10]; int count; char pad14[0x10]; int f24; int f28; } List;
typedef struct {
    char pad0[0x94];
    int id;
    char pad98[0x198 - 0x98];
    float x;
    float y;
    char pad1A0[0x10];
    float w;
    int pad1B4;
    unsigned long long flags;
    char pad1C0[0x1E0 - 0x1C0];
    float wheel;
    char pad1E4[0x3E0 - 0x1E4];
    List *list;
    int pad3E4;
    Scroll *scroll;
} Win;
typedef struct { float x, y, w, h; Scroll *scroll; Win *win; } Ctx;

typedef struct { int held; int pad4[3]; int trig; } Pad;

extern Pad padManagerData;
extern void windowGetCursorPosOnWindow(int, Ctx *);
extern void windowSetCursorPosOnWindow(int, Ctx *);

static inline void clampScroll(Ctx *c)
{
    while (c->scroll->cur < c->scroll->top)
        c->scroll->top--;
    while (c->scroll->top + c->scroll->rows - 1 < c->scroll->cur)
        c->scroll->top++;
}

static inline void setCursor(Ctx *c, Ctx *d)
{
    clampScroll(d);
    c->y = (c->scroll->cur - c->scroll->top) * 16 + 8;
    windowSetCursorPosOnWindow(c->win->id, c);
}

static void func_000D06D8(int unused, int h)
{
    Ctx c;
    List *list;
    int wheel;

    c.win = (Win *)h;
    list = c.win->list;
    c.scroll = c.win->scroll;
    list->f24 = (int)(c.win->flags >> 2) & 1;
    if (!((int)(c.win->flags >> 2) & 1))
        return;
    if ((int)(c.win->flags >> 9) & 1) {
        c.win->flags &= ~0x200;
        c.x = c.win->x + c.win->w * 0.5f;
        c.y = c.win->y + list->f28 * 16;
        windowSetCursorPosOnWindow(c.win->id, &c);
        return;
    }
    if ((int)(c.win->flags >> 3) & 1) {
        wheel = c.win->wheel;
        windowGetCursorPosOnWindow(c.win->id, &c);
        c.scroll->cur = (int)c.y / 16 + c.scroll->top;
        if (c.scroll->cur < c.scroll->top)
            c.scroll->cur = c.scroll->top;
        if (c.scroll->top + c.scroll->rows - 1 < c.scroll->cur)
            c.scroll->cur = c.scroll->top + c.scroll->rows - 1;
        if (wheel != 0) {
            c.scroll->top -= wheel;
            if (c.scroll->top < 0)
                c.scroll->top = 0;
            if (list->count - c.scroll->rows < c.scroll->top)
                c.scroll->top = list->count - c.scroll->rows;
        }
    }
    if (!(padManagerData.held & 8) && (padManagerData.trig & 0x1000)) {
        if (c.y > 16.0f) {
            c.y -= 16.0f;
            windowSetCursorPosOnWindow(c.win->id, &c);
        } else {
            if (--c.scroll->cur < 0)
                c.scroll->cur = list->count - 1;
            setCursor(&c, &c);
        }
    } else if (!(padManagerData.held & 8) && (padManagerData.trig & 0x4000)) {
        if (c.y < c.scroll->rows * 16 - 16) {
            c.y += 16.0f;
            windowSetCursorPosOnWindow(c.win->id, &c);
        } else {
            if (++c.scroll->cur >= list->count)
                c.scroll->cur = 0;
            setCursor(&c, &c);
        }
    } else if ((padManagerData.trig & 0x8000) ||
               ((padManagerData.held & 8) && (padManagerData.trig & 0x1000))) {
        if (c.scroll->cur == 0) {
            c.scroll->cur = list->count - 1;
            c.scroll->top = list->count - c.scroll->rows;
        } else {
            c.scroll->cur -= c.scroll->rows;
            c.scroll->top -= c.scroll->rows;
            if (c.scroll->cur < 0)
                c.scroll->cur = 0;
            if (c.scroll->top < 0)
                c.scroll->top = 0;
        }
        setCursor(&c, &c);
    } else if ((padManagerData.trig & 0x2000) ||
               ((padManagerData.held & 8) && (padManagerData.trig & 0x4000))) {
        if (c.scroll->cur == list->count - 1) {
            c.scroll->cur = 0;
            c.scroll->top = 0;
        } else {
            c.scroll->cur += c.scroll->rows;
            c.scroll->top += c.scroll->rows;
            if (c.scroll->cur >= list->count)
                c.scroll->cur = list->count - 1;
            if (c.scroll->top >= list->count - c.scroll->rows)
                c.scroll->top = list->count - c.scroll->rows;
        }
        setCursor(&c, &c);
    }
    c.win->y = -c.scroll->top * 16;
}
