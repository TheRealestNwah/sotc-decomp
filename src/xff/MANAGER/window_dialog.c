#include "port.h"
#include "manager/window_dialog.h"

/* MANAGER debug window dialogs. The strings, key tables and colours stay in the
 * module's asm data and are referenced by label. The whole file needs
 * -fno-strict-aliasing. */

typedef struct UsbCallback {
    void (*fn)(void *);
    struct UsbCallback *next;
} UsbCallback;
typedef struct {
    UsbCallback *mouseCallbacks;
    char mouse[0x54];
    UsbCallback *keybdCallbacks;
    char keybdModifier[4];
    char keybd[1];
} UsbStatus;
typedef struct {
    int held;
    int pad4;
    unsigned int trig;
    int padC;
    unsigned int rep;
} PadManager;
/* Working state of a list update: the cursor position and what it moves over. */
typedef struct {
    float x, y, w, h;
    WindowScroll *scroll;
    Window *window;
} ListCursor;
typedef struct { int col; int row; int active; int init; } NumCursor;
typedef struct { const char *text; const char *name; int x, y; } NumKey;
typedef struct { const char *text; const char *key; int x, y; } YesNoItem;
typedef struct { float x, y; signed char c; char pad9[3]; char *str; } KeyEnt;

extern UsbStatus B_0014DC10;
extern NumCursor B_0014E870;
extern PadManager padManagerData;
extern char rootPtn[];
extern WindowColor D_001396B0[];
extern WindowColor D_001396C0[];
extern WindowColor D_00139700;
extern int D_00139720; /* Move the cursor to the selected answer. */
extern int D_00139724; /* "Yes" is selected. */
extern char *D_STR_00139728;
extern KeyEnt D_00139730[5][13];
extern int D_00139B40; /* Selected keyboard column. */
extern int D_00139B44; /* Selected keyboard row. */
extern const char RO_00140E80[]; /* "sheet_%02d" */
extern const char RO_00140E90[]; /* "%s" */
extern const char RO_00140E98[]; /* "%10s" */
extern const char RO_00140EA0[]; /* "%10d" */
extern const char RO_00140EA8[]; /* "%10.4f" */
extern WindowFontColorData RO_00140EB0;
extern const char RO_00140ED0[]; /* "%11s" */
extern NumKey RO_00140ED8[];
extern const char RO_001410B8[]; /* "NUMINPUT" */
extern const char RO_001410C8[]; /* "YESNOINPUT" */
extern const char RO_001410D8[]; /* "Y" */
extern const char RO_001410E0[]; /* "N" */
extern WindowFontColorData RO_00141340;
extern WindowFontColorData RO_00141360;
extern WindowColor RO_00141380;
extern const char RO_00141390[];

extern void iosKeybdSetCallBackFunc(void *);
extern void iosMouseSetCallBackFunc(void *);
extern void kbGetStatus(void *, void *);
extern void kbInit();
extern void mouseGetStatus(void *);
extern void mouseInit();
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosSPrintf(char *, const char *, ...);
extern EE_LONG iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(EE_LONG);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void *memset(void *, int, unsigned int);
extern unsigned int strlen(const char *);
extern char *strcat(char *, const char *);
extern EE_LONG atol(const char *);
extern double atof(const char *);
extern WindowHandle *windowCreate(WindowDesc *, int, int);
extern Control *windowAddControl(WindowHandle *, ControlDesc *);
extern void windowCloseRequest(Window *);
extern void windowCursorBlink(void *, void *);
extern void windowFontColor(Window *, void *);
extern WindowPos *windowGetMouseStatus(int, Window *);
extern void windowGetCursorPos(WindowRect *);
extern void windowGetCursorPosOnWindow(int, void *);
extern void windowSetCursorPosOnWindow(int, void *);
extern void windowPrintf(Window *, float, float, const char *, ...);
#ifdef TARGET_PC
/* The definition takes the format before the position (same registers on the PS2). */
#define windowPrintf(w, x, y, fmt, ...) \
    ((void (*)(void *, const char *, float, float, ...))windowPrintf)(w, fmt, x, y, ##__VA_ARGS__)
#endif
extern void windowSpriteMenuArrow(Window *, int, int);
extern void windowSpriteNoTex(Window *, WindowRect *, float, void *);
#ifdef TARGET_PC
#define windowSpriteNoTex(w, r, z, color) \
    ((void (*)(void *, WindowRect, float, void *))windowSpriteNoTex)(w, *(r), z, color)
#endif

static int func_000D0628(void *status);
static int func_000D0680(void *status);
static void func_000D06D8(int unused, int h);
static void func_000D0D78(Control *w);
static void func_000D1478(int a0, Window *w);
static void func_000D2368(void *unused, Window *w);
static void func_000D2B30(int unused, Window *w);
static void func_000D2DD0(void *unused, Window *w);
static void T_000D2F18(Control *w);
static void func_000D3540(YesNoItem *items, int count, YesNoDialog *def, int parent);
static void func_000D3890(void *unused, Window *w);
static void func_000D3B80(void *unused, Window *w);
static WindowScroll *func_000D42A0(void *heap);
static void func_000D42F8(void *unused, Window *w);
static void func_000D4468(void *unused, Window *w);
static void func_000D44A8(Control *item);
static void func_000D4540(Window *w, Menu *menu);
static WindowScroll *T_000D4578(void *heap);
static void func_000D45D0(void *unused, Window *w);
static char *func_000D4610(void *heap);
static void func_000D4638(void *unused, Window *w);
static void func_000D4700(void);
static void func_000D4708(void *unused, Window *w);
static void func_000D4788(void *unused, Window *w);
static void func_000D4880(int unused, Window *w);
static void func_000D4890(Control *item);
static void func_000D4938(Control *w);
static void func_000D4A38(void *unused, Window *w);

static inline void setColors(Control *c, WindowColor *a, WindowColor *b, WindowColor *d, WindowColor *e)
{
    c->x50 = *a;
    c->x60 = *b;
    c->x80 = *d;
    c->x90 = *e;
}

static inline void clampScroll(ListCursor *c)
{
    while (c->scroll->cur < c->scroll->top)
        c->scroll->top--;
    while (c->scroll->top + c->scroll->rows - 1 < c->scroll->cur)
        c->scroll->top++;
}

static inline void setCursor(ListCursor *c, ListCursor *d)
{
    clampScroll(d);
    c->y = (c->scroll->cur - c->scroll->top) * 16 + 8;
    windowSetCursorPosOnWindow(c->window->id, c);
}

static inline int clampLen(int n)
{
    return n < 0 ? 0 : n > 10 ? 10 : n;
}

void usbdevInit(void)
{
    B_0014DC10.mouseCallbacks = 0;
    B_0014DC10.keybdCallbacks = 0;
    iosMouseSetCallBackFunc(func_000D0628);
    iosKeybdSetCallBackFunc(func_000D0680);
    mouseInit();
    kbInit();
    mouseGetStatus(B_0014DC10.mouse);
    kbGetStatus(B_0014DC10.keybd, B_0014DC10.keybdModifier);
}

void usbdevFrameInit(void)
{
    mouseGetStatus(B_0014DC10.mouse);
    kbGetStatus(B_0014DC10.keybd, B_0014DC10.keybdModifier);
}

/* Mouse callback: passes the status to every registered function. */
static int func_000D0628(void *arg)
{
    UsbCallback *h;

    for (h = B_0014DC10.mouseCallbacks; h != 0; h = h->next)
        h->fn(arg);
    return 1;
}

/* Keyboard callback, the same way. */
static int func_000D0680(void *arg)
{
    UsbCallback *h;

    for (h = B_0014DC10.keybdCallbacks; h != 0; h = h->next)
        h->fn(arg);
    return 1;
}

/* Menu update: cursor, scrolling and page moves. h is the window; an int
 * parameter gives the Original's prologue. */
static void func_000D06D8(int unused, int h)
{
    ListCursor c;
    Menu *list;
    int wheel;

    c.window = (Window *)h;
    list = c.window->user;
    c.scroll = c.window->work;
    list->focused = (int)(c.window->flags >> 2) & 1;
    if (!((int)(c.window->flags >> 2) & 1))
        return;
    if ((int)(c.window->flags >> 9) & 1) {
        c.window->flags &= ~0x200;
        c.x = c.window->x + c.window->w * 0.5f;
        c.y = c.window->y + list->cur * 16;
        windowSetCursorPosOnWindow(c.window->id, &c);
        return;
    }
    if ((int)(c.window->flags >> 3) & 1) {
        wheel = c.window->wheel;
        windowGetCursorPosOnWindow(c.window->id, &c);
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
    if (!(padManagerData.held & 8) && (padManagerData.rep & 0x1000)) {
        if (c.y > 16.0f) {
            c.y -= 16.0f;
            windowSetCursorPosOnWindow(c.window->id, &c);
        } else {
            if (--c.scroll->cur < 0)
                c.scroll->cur = list->count - 1;
            setCursor(&c, &c);
        }
    } else if (!(padManagerData.held & 8) && (padManagerData.rep & 0x4000)) {
        if (c.y < c.scroll->rows * 16 - 16) {
            c.y += 16.0f;
            windowSetCursorPosOnWindow(c.window->id, &c);
        } else {
            if (++c.scroll->cur >= list->count)
                c.scroll->cur = 0;
            setCursor(&c, &c);
        }
    } else if ((padManagerData.rep & 0x8000) ||
               ((padManagerData.held & 8) && (padManagerData.rep & 0x1000))) {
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
    } else if ((padManagerData.rep & 0x2000) ||
               ((padManagerData.held & 8) && (padManagerData.rep & 0x4000))) {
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
    c.window->y = -c.scroll->top * 16;
}

/* Menu item update: highlights it, then opens its submenu or closes the menus.
 * o is volatile, and pos goes through an opaque copy, to match the Original. */
static void func_000D0D78(Control *w)
{
    Window *volatile o = w->window;
    MenuAction *it = w->user;
    Menu *n;
    Menu *p;
    float pad[4];
#ifdef TARGET_PC
    float pos[4]; /* a whole vector; the PS2's frame had room after two */
#else
    float pos[2];
#endif

    n = o->user;
    if (it->onSelect != 0)
        it->onSelect(o, w, it);
    if ((w->buttons & 1) && n->active != 0) {
        n->cur = it->row;
        windowCursorBlink(&w->x40, &w->x60);
        w->x70 = w->x90;
        w->xA0 = w->xA8;
    } else {
        w->x40 = w->x50;
        w->x70 = w->x80;
        w->xA0 = w->xA4;
    }
    if (w->buttons & 0x20020) {
        if (it->onDecide != 0)
            it->onDecide(o, w, it, w->buttons);
        if (it->submenu != 0) {
            {
                float *pp = pos;

                ASM_BARRIER("" : "+r"(pp));
                windowGetCursorPosOnWindow(o->id, pp);
            }
            pos[0] += 56.0f;
            pos[1] += 32.0f;
            windowSetCursorPosOnWindow(o->id, pos);
            createMenu(it->submenu, n);
        } else if (it->keep == 0) {
            for (p = n; p != 0; p = p->parent)
                windowCloseRequest(p->handle->window);
        }
    } else if (w->buttons & 0x40040) {
        windowCloseRequest(o);
    }
}

/* Opens a menu at the cursor, kept on screen. */
void createMenu(Menu *m, Menu *parent)
{
    WindowRect r;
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
        int n = strlen(m->items[i].action.text);
        if (len < n)
            len = n;
        if (m->items[i].action.submenu != 0)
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
        WindowDesc tmp = {
            m->name, m->id, { r.x + hw, r.y + hh, r.w, r.h },
            { 0xC0, 0xC0, 0xC0, 0x80 },
            0, 0, 0, 0, 0, 0, 1, 1, 1, 0xC, m->count,
            m, func_000D42A0, func_000D06D8, func_000D42F8, func_000D4468
        };

        m->handle = windowCreate(&tmp, parent != 0 ? (int)parent->handle : 0, 1);
    }
    for (i = 0; i < m->count; i++) {
        MenuItem *it = &m->items[i];

        if (it->action.row == -1)
            it->action.row = i;
        if (it->action.id == -1)
            it->action.id = i;
        {
            ControlDesc c = {
                it, it->action.id, 0, { 0.0f, i * 16, 0.0f, 16.0f },
                { 0, 0, 0, 0 },
                { 0x80, 0x80, 0x80, 0x80 },
                1, it->action.text, &it->action.id, 0, func_000D44A8, func_000D0D78
            };
            Control *ctl = windowAddControl(m->handle, &c);

            setColors(ctl, &D_001396B0[0], &D_001396B0[4], &D_001396B0[2], &D_001396B0[3]);
        }
    }
    {
        int h = (int)r.h >> 4;
        WindowScroll *s;

        m->parent = parent;
        m->open = 1;
        s = m->handle->window->work;
        s->rows = h < m->count ? h : m->count;
        s->cur = m->cur;
        s->top = m->cur;
        while (m->count - s->rows < s->top)
            s->top--;
        if (m->cur != 0) {
            r.x = 20.0f;
            r.y = (s->cur - s->top) * 16 + 8;
            windowSetCursorPosOnWindow((int)m->handle, &r);
            m->handle->window->flags &= ~2;
        }
    }
}

/* Parameter menu update: cursor and scroll handling, then the int and float
 * item editors. The third changed() call for floats passes only two arguments,
 * and the merged tail of the first two keeps the function pointer in $v1. */
static void func_000D1478(int a0, Window *w)
{
    ListCursor c;
    ParamMenu *list;
    ParamItem *items;
    WindowPos *ms;
    int fp;
    int s6;
    int i;

    c.window = w;
    c.scroll = c.window->work;
    list = c.window->user;
    items = list->items;
    ms = windowGetMouseStatus(a0, c.window);
    fp = c.window->buttons & 0x20000;
    s6 = c.window->buttons & 0x20;
    if (!((int)(c.window->flags >> 2) & 1))
        return;
    if ((int)(c.window->flags >> 9) & 1) {
        c.window->flags &= ~0x200;
        c.x = c.window->x + c.window->w * 0.5f;
        c.y = c.window->y + (c.scroll->cur - c.scroll->top) * 16;
        windowSetCursorPosOnWindow(c.window->id, &c);
        return;
    }
    for (i = 0; i < list->count; i++) {
        if (items[i].get != 0) {
            switch (items[i].type) {
            case 0:
            case 1:
                items[i].value = items[i].get();
                break;
            case 2:
                items[i].value = (int)items[i].get();
                break;
            case 3:
                items[i].value = items[i].get();
                break;
            }
        }
    }
    if (list->update != 0)
        list->update(c.window, list);
    if (c.window->buttons & 0x40040)
        windowCloseRequest(c.window);
    list->x = c.window->screenX + (float)(getDrawScreenWidth() >> 1);
    list->y = c.window->screenY + (float)(getDrawScreenHeight() >> 1);
    if ((int)(c.window->flags >> 4) & 1) {
        int wheel;
        if ((int)(c.window->flags >> 3) & 1)
            wheel = c.window->wheel;
        else
            wheel = 0;
        windowGetCursorPosOnWindow(c.window->id, &c);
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
        ASM_BARRIER_VOLATILE("" ::: "memory");
        if (!(padManagerData.held & 8)) {
            if (padManagerData.rep & 0x1000) {
                if (c.y > 16.0f) {
                    c.y -= 16.0f;
                    windowSetCursorPosOnWindow(c.window->id, &c);
                } else {
                    if (--c.scroll->cur < 0)
                        c.scroll->cur = list->count - 1;
                    setCursor(&c, &c);
                }
            } else if (padManagerData.rep & 0x4000) {
                if (c.y < c.scroll->rows * 16 - 16) {
                    c.y += 16.0f;
                    windowSetCursorPosOnWindow(c.window->id, &c);
                } else {
                    if (++c.scroll->cur >= list->count)
                        c.scroll->cur = 0;
                    setCursor(&c, &c);
                }
            }
        } else {
            if (padManagerData.rep & 0x1000) {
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
            } else if (padManagerData.rep & 0x4000) {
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
        }
    } else {
        if (padManagerData.rep & 0x1000) {
            if (--c.scroll->cur < 0)
                c.scroll->cur = list->count - 1;
            clampScroll(&c);
        } else if (padManagerData.rep & 0x4000) {
            if (++c.scroll->cur >= list->count)
                c.scroll->cur = 0;
            clampScroll(&c);
        }
    }
    if (items[c.scroll->cur].value == 0)
        return;
    if (items[c.scroll->cur].select != 0)
        items[c.scroll->cur].select(c.window, &items[c.scroll->cur], c.scroll);
    if (items[c.scroll->cur].readonly != 0)
        return;
    if ((unsigned)items[c.scroll->cur].type < 2) {
        int *p = (int *)items[c.scroll->cur].value;
        int step = 1;
        if (*p < items[c.scroll->cur].min)
            *p = items[c.scroll->cur].min;
        if (items[c.scroll->cur].max < *p)
            *p = items[c.scroll->cur].max;
        if (padManagerData.held & 8)
            step = 10;
        if (padManagerData.held & 2)
            step *= 100;
        if (padManagerData.rep & 0x8000) {
            *p -= step;
            if (*p < items[c.scroll->cur].min)
                *p = items[c.scroll->cur].max;
            if (items[c.scroll->cur].changed != 0)
                items[c.scroll->cur].changed(c.window, items, c.scroll);
        } else if ((padManagerData.rep & 0x2000) || (s6 && items[c.scroll->cur].names)) {
            *p += step;
            if (items[c.scroll->cur].max < *p)
                *p = items[c.scroll->cur].min;
            if (items[c.scroll->cur].changed != 0)
                items[c.scroll->cur].changed(c.window, items, c.scroll);
        } else if (fp && items[c.scroll->cur].names) {
            if (items[c.scroll->cur].changed != 0)
                items[c.scroll->cur].changed(c.window, items, c.scroll);
        } else if (fp || s6) {
            NumDialog *d = iosMallocAlign(rootPtn, 0x30, 0x10);
            {
                const char *name = items[c.scroll->cur].name;

                d->value.i = p;
                d->name = name;
            }
            d->min = &items[c.scroll->cur].min;
            d->max = &items[c.scroll->cur].max;
            d->x = ms->x + (float)(getDrawScreenWidth() >> 1);
            d->y = ms->y + (float)(getDrawScreenHeight() >> 1);
            d->type = 0;
            d->window = c.window;
            d->items = items;
            d->index = c.scroll->cur;
            d->pad28 = 0;
            d->handle = 0;
            createNumDialog(d, c.window->id);
        }
    }
    if (items[c.scroll->cur].type == 2) {
        float *p = (float *)items[c.scroll->cur].value;
        float step = items[c.scroll->cur].step;
        if (*p < items[c.scroll->cur].min)
            *p = items[c.scroll->cur].min;
        if (items[c.scroll->cur].max < *p)
            *p = items[c.scroll->cur].max;
        if (padManagerData.held & 8)
            step *= 10.0f;
        if (padManagerData.held & 2)
            step *= 100.0f;
        if (padManagerData.rep & 0x8000) {
            *p -= step;
            if (*p < items[c.scroll->cur].min)
                *p = items[c.scroll->cur].max;
            {
                register void (*f)(Window *, ParamItem *, WindowScroll *) REGPIN("$3");

                f = items[c.scroll->cur].changed;
                if (f != 0)
                    f(c.window, items, c.scroll);
            }
        } else if ((padManagerData.rep & 0x2000) || (s6 && items[c.scroll->cur].names)) {
            *p += step;
            if (items[c.scroll->cur].max < *p)
                *p = items[c.scroll->cur].min;
            {
                register void (*f)(Window *, ParamItem *, WindowScroll *) REGPIN("$3");

                f = items[c.scroll->cur].changed;
                if (f != 0)
                    f(c.window, items, c.scroll);
            }
        } else if (fp && items[c.scroll->cur].names) {
            if (items[c.scroll->cur].changed != 0)
                ((void (*)())items[c.scroll->cur].changed)(c.window, items);
        } else if (fp || s6) {
            NumDialog *d = iosMallocAlign(rootPtn, 0x30, 0x10);
            d->name = items[c.scroll->cur].name;
            d->x = ms->x + (float)(getDrawScreenWidth() >> 1);
            d->y = ms->y + (float)(getDrawScreenHeight() >> 1);
            d->value.f = p;
            d->min = &items[c.scroll->cur].min;
            d->max = &items[c.scroll->cur].max;
            d->type = 2;
            d->window = c.window;
            d->items = items;
            d->index = c.scroll->cur;
            d->pad28 = 0;
            d->handle = 0;
            createNumDialog(d, c.window->id);
        }
    }
}

/* Draws the parameter menu: the cursor bar, the two scroll markers, then each
 * visible row's name and value. */
static void func_000D2368(void *unused, Window *w)
{
    int color[4];
    ParamMenu *menu = w->user;
    WindowScroll *scroll = w->work;
    ParamItem *items = menu->items;
    float width = w->viewW;
    float height = w->viewH;
    int i;
    WindowRect r = (WindowRect){ 0.0f, (scroll->cur - scroll->top) * 16, width, 16.0f };

    windowCursorBlink(color, &D_001396C0[3]);
    windowSpriteNoTex(w, &r, 16777215.0f, color);
    windowCursorBlink(color, &D_001396C0[4]);
    { /* this block frees the two marker rects' stack slots */
    if (scroll->top > 0) {
        WindowRect r = (WindowRect){ width - 6.0f, w->y + 2.0f, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
    if (scroll->top + scroll->rows < menu->count) {
        WindowRect r = (WindowRect){ width - 6.0f, w->y + height - 6.0f, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
    }
    for (i = 0; i < scroll->rows; i++) {
        int selected = i == scroll->cur - scroll->top;
        ParamItem *item = &items[(scroll->top + i) % menu->count];
        WindowColor *a = &D_001396C0[1];
        WindowColor *b = &D_001396C0[2];
        int *c = item->color;
        WindowFontColor name = { c[0], c[1], c[2], c[3], c[4] };
        WindowFontColor value[2] = {
            { a->v[0], a->v[1], a->v[2], a->v[3], 1 },
            { b->v[0], b->v[1], b->v[2], b->v[3], 0 }
        };

        if (selected) {
            name.flag = 0;
            name.a = 0xFF;
        }
        windowFontColor(w, &name);
        windowPrintf(w, 4.0f, i * 16, RO_00140E90, item->name);
        windowFontColor(w, &value[selected]);
        if (item->value != 0) {
            int x = w->w - 4.0f - 70.0f;

            switch (item->type) {
            case 0:
            case 1:
                if (item->names != 0) {
                    char *s = *(char **)(item->names + item->nameOffset
                                         + item->nameStride * (*(int *)item->value - (int)item->min));
                    windowPrintf(w, x - clampLen(strlen(s) - 10) * 7, i * 16, RO_00140E98, s);
                } else {
                    windowPrintf(w, x, i * 16, RO_00140EA0, *(int *)item->value);
                }
                break;
            case 2:
                windowPrintf(w, x, i * 16, RO_00140EA8, *(float *)item->value);
                break;
            case 3:
                windowPrintf(w, x - clampLen(strlen((void *)item->value) - 10) * 7, i * 16, RO_00140E98,
                             (void *)item->value);
                break;
            }
        }
    }
}

/* Opens a parameter menu wide enough for its longest name. */
void createParamMenu(ParamMenu *p, int parent)
{
    WindowDesc tmp = {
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
    tmp.color.a = p->alpha;
    p->handle = windowCreate(&tmp, parent, 1);
    *(int *)p->handle->window->work = rows;
}

/* Number dialog update: moves the cursor over the 3 x 5 key grid. */
static void func_000D2B30(int unused, Window *w)
{
#ifdef TARGET_PC
    float pos[4]; /* a whole vector; the PS2's frame had room after two */
#else
    float pos[2];
#endif

    windowGetCursorPosOnWindow(w->id, pos);
    if (B_0014E870.init == 0) {
        B_0014E870.init = 1;
        pos[0] = (float)(B_0014E870.col * 0x2B + 0x16);
        pos[1] = (float)(B_0014E870.row * 0x12 + 0x1D);
        windowSetCursorPosOnWindow(w->id, pos);
    } else if ((w->buttons & 0x40040) != 0) {
        windowCloseRequest(w);
        *(char *)w->work = 0;
    } else {
        if (padManagerData.rep & 0x2000) {
            if (++B_0014E870.col >= 3)
                B_0014E870.col = 0;
            pos[0] = (float)(B_0014E870.col * 0x2B + 0x16);
            windowSetCursorPosOnWindow(w->id, pos);
        } else if (padManagerData.rep & 0x8000) {
            if (--B_0014E870.col < 0)
                B_0014E870.col = 2;
            pos[0] = (float)(B_0014E870.col * 0x2B + 0x16);
            windowSetCursorPosOnWindow(w->id, pos);
        }
        if (padManagerData.rep & 0x1000) {
            if (--B_0014E870.row < 0)
                B_0014E870.row = 4;
            pos[1] = (float)(B_0014E870.row * 0x12 + 0x1D);
            windowSetCursorPosOnWindow(w->id, pos);
        } else if (padManagerData.rep & 0x4000) {
            if (++B_0014E870.row >= 5)
                B_0014E870.row = 0;
            pos[1] = (float)(B_0014E870.row * 0x12 + 0x1D);
            windowSetCursorPosOnWindow(w->id, pos);
        }
    }
    B_0014E870.col = (int)((pos[0] - 1.0f - 21.0f) / 43.0f);
    B_0014E870.row = (int)((pos[1] - 2.0f - 9.0f) / 18.0f - 1.0f);
}

/* Number dialog close: stores the clamped number and reports the change. */
static void func_000D2DD0(void *unused, Window *o)
{
    char *buf = o->work;
    NumDialog *info = o->user;
    ParamItem *t;

    if (*buf != 0) {
        switch (info->type) {
        case 0:
            *info->value.i = atol(buf);
            if (*info->value.i > *(int *)info->max)
                *info->value.i = *(int *)info->max;
            if (*info->value.i < *(int *)info->min)
                *info->value.i = *(int *)info->min;
            break;
        case 2:
            *info->value.f = atof(buf);
            if (*info->value.f > *info->max)
                *info->value.f = *info->max;
            if (*info->value.f < *info->min)
                *info->value.f = *info->min;
            break;
        }
        t = info->items;
        if (t != 0 && t[info->index].changed != 0)
            ((void (*)())t[info->index].changed)(info->window, t);
    }
    B_0014E870.active = 0;
    iosFree(info);
}

/* Number dialog key: digits, sign and point append to the text; O accepts, C
 * cancels and D deletes. */
static void T_000D2F18(Control *w)
{
    int flags = w->buttons;
    NumDialog *info = w->window->user;
    char *buf;
    unsigned int i;

    if (flags & 1) {
        windowCursorBlink(&w->x40, &w->x60);
        w->x70 = w->x90;
        w->xA0 = w->xA8;
    } else {
        w->x40 = w->x50;
        w->x70 = w->x80;
        w->xA0 = w->xA4;
    }
    if (w->buttons & 0x20020) {
        buf = w->window->work;
        if ((info->type == 0 || info->type == 2) && strlen(buf) < 11) {
            switch (w->key) {
            case '-':
                if (strlen(buf) != 0)
                    break;
            case '0' ... '9':
                strcat(buf, &w->key);
                break;
            case '.':
                if (info->type == 2) {
                    if (strlen(buf) >= 2 || (strlen(buf) == 1 && buf[0] != '-')) {
                        for (i = 0; i < strlen(buf); i++) {
                            if (buf[i] == w->key)
                                break;
                            if (i == strlen(buf) - 1)
                                strcat(buf, &w->key);
                        }
                    }
                }
                break;
            }
        }
        switch (w->key) {
        case 'O':
            windowCloseRequest(w->window);
            return;
        case 'C':
            windowCloseRequest(w->window);
            *buf = 0;
            break;
        case 'D':
            if (strlen(buf) != 0)
                buf[strlen(buf) - 1] = 0;
            break;
        }
    }
}

/* Opens the number dialog, moved to stay on screen. */
void createNumDialog(NumDialog *d, int parent)
{
    WindowDesc tmp = {
        RO_001410B8, (int)d->name, { d->x, d->y, 130.0f, 110.0f },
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
        d->handle = windowCreate(&tmp, parent, 1);
        for (i = 0; i < 15; i++) {
            NumKey *k = &RO_00140ED8[i];
            ControlDesc c = {
                k->name, i, 0, { k->x, k->y, 42.0f, 16.0f },
                { 0x80, 0x80, 0x80, 0x80 },
                { 0x80, 0x80, 0x80, 0x80 },
                1, k->text, 0, 0, func_000D4700, T_000D2F18
            };
            Control *ctl = windowAddControl(d->handle, &c);

            setColors(ctl, &D_001396C0[5], &D_001396C0[3], &D_001396C0[1], &D_001396C0[2]);
        }
    }
}

/* Opens a yes/no dialog with the given answer buttons. */
static void func_000D3540(YesNoItem *items, int count, YesNoDialog *def, int parent)
{
    WindowDesc tmp = {
        RO_001410C8, def->id, { def->x, def->y, 252.0f, 69.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        1, 0, 0, 0, 0, 0, 1, 1, 1, 0, count,
        def, 0, func_000D4708, func_000D4788, func_000D4880
    };
    int i;

    D_00139720 = 1;
    def->open = 1;
    def->handle = windowCreate(&tmp, parent, 1);
    D_00139724 = def->isYes;
    for (i = 0; i < count; i++) {
        YesNoItem *it = &items[i];
        Window *w = def->handle->window;
        float x = w->w * 0.5f + it->x;
        float y = w->h - it->y;
        ControlDesc c = {
            it->key, i, 0,
            { x, y, strlen(it->text) * 7, 18.0f },
            { 0x80, 0x80, 0x80, 0x80 },
            { 0x80, 0x80, 0x80, 0x80 },
            1, it->text, 0, 0, func_000D4890, func_000D4938
        };
        Control *ctl = windowAddControl(def->handle, &c);

        setColors(ctl, &D_001396C0[5], &D_001396C0[3], &D_001396C0[1], &D_001396C0[2]);
    }
}

/* String dialog update: the pad picks a key on the 13 x 5 keyboard; "=" ends
 * the text. */
static void func_000D3890(void *a0, Window *w)
{
    StringDialog *in = w->user;
    int found;
    int r, c;

    if (w->buttons & 0x40040) {
        in->buf[in->pos] = in->ch;
        in->buf[in->pos + 1] = 0;
        windowCloseRequest(w);
        return;
    }
    if (padManagerData.rep & 0x1000) {
        if (--D_00139B44 < 0)
            D_00139B44 = 4;
    }
    if (padManagerData.rep & 0x4000) {
        if (++D_00139B44 >= 5)
            D_00139B44 = 0;
    }
    if (padManagerData.rep & 0x8000) {
        if (--D_00139B40 < 0)
            D_00139B40 = 12;
    }
    if (padManagerData.rep & 0x2000) {
        if (++D_00139B40 >= 13)
            D_00139B40 = 0;
    }
    in->ch = ((KeyEnt *)D_00139730)[D_00139B44 * 13 + D_00139B40].c;
    if (in->ch == 0x3D) {
        in->buf[in->pos] = 0;
        if (padManagerData.trig & 0x20) {
            if (in->onEnter != 0)
                in->onEnter(in->buf);
            windowCloseRequest(w);
        }
        return;
    }
    found = 0;
    if (padManagerData.trig & 0x10) {
        if (--in->pos < 0) {
            in->pos = 0;
        } else {
            for (r = 0; r < 5; r++) {
                for (c = 0; c < 13; c++) {
                    if (D_00139730[r][c].c == in->buf[in->pos]) {
                        D_00139B40 = c;
                        found = 1;
                        D_00139B44 = r;
                        in->ch = D_00139730[r][c].c;
                    }
                    if (found)
                        goto out;
                }
            }
        }
    } else if (padManagerData.trig & 0x20) {
        if (++in->pos >= 0x22)
            in->pos = 0x21;
    }
out:
    in->buf[in->pos] = in->ch;
    in->buf[in->pos + 1] = 0;
}

/* Draws the string dialog: the text with a blinking caret, then the keyboard. */
static void func_000D3B80(void *unused, Window *w)
{
    int col[4];
    WindowFontColorData c1;
    WindowFontColorData c2;
    WindowFontColorData c3;
    WindowRect rect;
    WindowRect r2;
    char s[33];
    StringDialog *in;
    int blink;
    int i;
    int r;
    int c;

    in = w->user;
    memset(col, 0, sizeof(col));
    col[3] = 0x80;
    c1 = RO_00141340;
    c2 = RO_00140EB0;
    c3 = RO_00141360;
    r2.x = 0.0f;
    r2.y = 4.0f;
    r2.w = w->w;
    r2.h = 24.0f;
    rect = r2;
    blink = (int)(iosGetSecondFromTCount(iosGetTCountExtension()) * 2.0f);
    windowSpriteNoTex(w, &rect, 16777215.0f, col);
    windowFontColor(w, &c1);
    windowPrintf(w, 4.0f, 6.0f, RO_00140E90, in->buf);
    if (blink & 1) {
        for (i = 0; i <= 32; i++)
            s[i] = (i < in->pos) << 5;
        s[in->pos] = '_';
        windowFontColor(w, &c3);
        windowPrintf(w, 4.0f, 10.0f, RO_00140E90, s);
    }
    for (i = 0; i < 5; i++) {
        for (c = 0; c < 13; c++) {
            KeyEnt *k = &D_00139730[i][c];
            if (i == D_00139B44 && c == D_00139B40) {
                {
                    union { WindowRect r; WindowColor c; } t;
                    t.r.x = k->x;
                    t.r.y = k->y;
                    t.r.w = 15.0f;
                    t.r.h = 17.0f;
                    r2 = t.r;
                    t.c = RO_00141380;
                    windowSpriteNoTex(w, &r2, 16777215.0f, &t.c);
                }
                windowFontColor(w, &c1);
            } else {
                windowFontColor(w, &c2);
            }
            windowPrintf(w, k->x, k->y, RO_00140E90, k->str);
        }
    }
}

/* Opens a menu with one numbered item per sheet. */
void createSheetMenu(SheetMenu *s, Menu *parent)
{
    int i = 0;
    MenuItem *item;
    MenuItem *items;

    s->menu.name = s->name;
    s->menu.id = s->id;
    items = iosMallocAlign(rootPtn, s->count * sizeof(MenuItem), 4);
    s->menu.items = items;
    s->menu.count = s->count;
    s->menu.parent = parent;
    s->menu.onClose = func_000D4540;
    s->menu.focused = 1;
    s->menu.cur = s->cur;
    s->menu.active = 1;
    s->menu.onFree = s->onFree;
    for (item = items; i < s->menu.count; i++, item++) {
        iosSPrintf(item->name, RO_00140E80, i);
        item->action.id = i;
        item->action.row = i;
        item->action.text = *(const char **)(s->data + s->offset + s->stride * i);
        item->action.padC[0] = 0;
        item->action.padC[1] = 0;
        item->action.onDraw = 0;
        item->action.onSelect = s->onSelect;
        item->action.onDecide = s->onDecide;
        item->action.submenu = 0;
        item->action.keep = s->keep;
    }
    createMenu(&s->menu, parent);
}

void cursorLockParamMenu(ParamMenu *menu, int lock)
{
    if (menu != 0 && menu->handle != 0) {
        Window *w = menu->handle->window;

        w->flags = (EE_LONG)((w->flags & ~0x80) | ((lock & 1) << 7));
    }
}

void createYesNoDialog(YesNoDialog *dialog, int parent)
{
    YesNoItem items[2] = {
        { dialog->yes, RO_001410D8, -(strlen(dialog->yes) * 7 + 7), 24 },
        { dialog->no, RO_001410E0, 7, 24 }
    };

    func_000D3540(items, 2, dialog, parent);
}

/* Opens the string dialog with an empty text. */
void createStringInputDialog(StringDialog *d, int parent)
{
    WindowDesc tmp = {
        RO_00141390, d->id, { d->x, d->y, 214.0f, 124.0f },
        { 0xC0, 0xC0, 0xC0, 0x80 },
        1, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0,
        d, 0, func_000D3890, func_000D3B80, func_000D4A38
    };

    d->buf = iosMallocAlign(rootPtn, 0x21, 0x10);
    d->pos = 0;
    d->buf[0] = 0;
    d->handle = windowCreate(&tmp, parent, 1);
    d->ch = 0;
    d->len = strlen(D_STR_00139728);
    d->i24 = 0;
    D_00139B40 = D_00139B44 = 0;
}

/* Menu window work: a cleared WindowScroll. */
static WindowScroll *func_000D42A0(void *heap)
{
    WindowScroll *p = iosMallocAlign(heap, sizeof(WindowScroll), 4);
    WindowScroll zero;

    memset(&zero, 0, sizeof(WindowScroll));
    *p = zero;
    return p;
}

/* Draws the menu's scroll markers. */
static void func_000D42F8(void *unused, Window *w)
{
    int color[4];
    WindowScroll *list = w->work;
    float width = w->viewW;
    Menu *data = w->user;
    float height = w->viewH;

    windowCursorBlink(color, &D_00139700);
    if (list->top > 0) {
        WindowRect r = (WindowRect){ width - 6.0f, 2.0f - w->y, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
    if (list->top + list->rows < data->count) {
        WindowRect r = (WindowRect){ width - 6.0f, height - w->y - 6.0f, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
}

static void func_000D4468(void *unused, Window *w)
{
    Menu *menu = w->user;

    menu->open = 0;
    if (menu->onClose != 0)
        menu->onClose(w, menu);
    menu->cur = 0;
}

static void func_000D44A8(Control *item)
{
    MenuAction *action = item->user;
    Window *w = item->window;

    if (action->onDraw != 0)
        action->onDraw(w, item, action);
    if ((int)((EE_LONG)w->flags >> 2) & 1) {
        if (action->submenu != 0)
            windowSpriteMenuArrow(w, w->viewW, action->row << 4);
    }
}

/* onClose of a sheet menu, whose items were allocated. */
static void func_000D4540(Window *w, Menu *menu)
{
    if (menu->onFree != 0)
        menu->onFree(w, menu);
    iosFree(menu->items);
}

/* Parameter menu window work, the same way. */
static WindowScroll *T_000D4578(void *heap)
{
    WindowScroll *p = iosMallocAlign(heap, sizeof(WindowScroll), 4);
    WindowScroll zero;

    memset(&zero, 0, sizeof(WindowScroll));
    *p = zero;
    return p;
}

static void func_000D45D0(void *unused, Window *w)
{
    ParamMenu *menu = w->user;

    if (menu->onClose != 0)
        menu->onClose(w, menu);
    menu->open = 0;
}

/* Number dialog window work: the text. */
static char *func_000D4610(void *heap)
{
    char *p = iosMallocAlign(heap, 0x100, 4);

    p[0] = 0;
    return p;
}

/* Draws the number dialog's text. */
static void func_000D4638(void *unused, Window *w)
{
    WindowRect rect;

    memset(&rect, 0, sizeof(rect));
    rect.h = 16.0f;
    {
        WindowFontColorData color = RO_00140EB0;

        windowSpriteNoTex(w, &rect, 16777215.0f, D_001396C0);
        windowFontColor(w, &color);
    }
    windowPrintf(w, w->viewW - 77.0f - 2.0f, 2.0f, RO_00140ED0, w->work);
}

static void func_000D4700(void)
{
}

/* Yes/no dialog update: left and right switch the answer. */
static void func_000D4708(void *unused, Window *w)
{
    if (w->buttons & 0x40040) {
        windowCloseRequest(w);
        D_00139724 = 0;
        D_00139720 = 1;
    } else if (padManagerData.trig & 0xA000) {
        D_00139720 = 1;
        D_00139724 = D_00139724 == 0;
    }
}

/* Draws the yes/no dialog's centred text. */
static void func_000D4788(void *unused, Window *w)
{
    WindowFontColorData color = RO_00140EB0;
    YesNoDialog *dialog = w->user;
    float cx;
    float x;

    if (dialog->text == 0)
        return;
    cx = w->w * 0.5f;
    x = cx - (float)(strlen(dialog->text) * 7) * 0.5f;
    windowFontColor(w, &color);
    windowPrintf(w, x, 4.0f, RO_00140E90, dialog->text);
}

static void func_000D4880(int unused, Window *w)
{
    ((YesNoDialog *)w->user)->open = 0;
}

/* Puts the cursor on the selected answer. */
static void func_000D4890(Control *item)
{
    float pos[2];

    if (D_00139720 != 0) {
        if ((item->key == 'Y' && D_00139724 != 0) || (item->key == 'N' && D_00139724 == 0)) {
            pos[0] = item->x + item->w * 0.5f;
            pos[1] = item->y + item->h * 0.5f;
            windowSetCursorPosOnWindow(item->window->id, pos);
            D_00139720 = 0;
        }
    }
}

/* Answer button update. */
static void func_000D4938(Control *w)
{
    YesNoDialog *dialog = w->window->user;

    if (w->buttons & 1) {
        windowCursorBlink(&w->x40, &w->x60);
        w->x70 = w->x90;
        w->xA0 = w->xA8;
    } else {
        w->x40 = w->x50;
        w->x70 = w->x80;
        w->xA0 = w->xA4;
    }
    if (w->buttons & 0x20020) {
        switch (w->key) {
        case 'Y':
            windowCloseRequest(w->window);
            if (dialog->onYes != 0)
                dialog->onYes();
            break;
        case 'N':
            windowCloseRequest(w->window);
            if (dialog->onNo != 0)
                dialog->onNo();
            break;
        }
    }
}

/* String dialog close: frees the text. */
static void func_000D4A38(void *unused, Window *w)
{
    char *buf = ((StringDialog *)w->user)->buf;

    if (buf != 0)
        iosFree(buf);
}
