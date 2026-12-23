/* Draws every debug window back to front, raises the ones asked for, and picks
 * the window under the cursor. func_000D59E8 has to be in this file: gcc fills a
 * delay slot of windowDraw differently when it has seen the callee. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct { char pad[0x190]; } DC;
typedef struct { char pad0[0x1C]; DC *dc; } WinRes;
typedef struct {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned int b4 : 1;
    unsigned int b5 : 1;
    unsigned long rest : 58;
} WinFlags;
#define F(w) ((WinFlags *)&(w)->flags)
static inline int isInsideRect(float *rect, Vec4 *pos)
{
    int inside = 0;
    if (pos->f[0] >= rect[0] && pos->f[1] >= rect[1] && pos->f[0] < rect[0] + rect[2] && pos->f[1] < rect[1] + rect[3])
        inside = 1;
    return inside;
}
struct Win;
typedef union { unsigned long l; struct Win *p; int i; } Flags;
typedef struct Win {
    char pad0[0x1B8];
    Flags flags;
    unsigned int flags2;
    char pad1C4[4];
    int x1C8;
    int x1CC;
    char pad1D0[0x264 - 0x1D0];
    float x;
    float y;
    float w;
    float h;
    char pad274[0x3E4 - 0x274];
    int x3E4;
    char pad3E8[0x3F0 - 0x3E8];
    void (*draw)(int, struct Win *);
    void (*draw2)(int, struct Win *);
} Win;
typedef struct WinRec {
    int *obj;
    Win *win;
    WinRes *res;
    float time;
    int x10;
    struct WinRec *parent;
    struct WinRec *next;
    struct WinRec *prev;
} WinRec;
typedef struct {
    int a;
    float *mouse;
    int x8;
    int xC;
    Vec4 cur;
    char pad20[4];
    WinRec *head;
    WinRec *tail;
    char pad2C[0x44 - 0x2C];
    int mode;
} WinState;

extern WinState D_00139B80;
extern Vec4 D_00139B90;
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int iosDlGetWorkBufId(void);
extern void iosDlLockObj(int *);
extern void iosPushDC(DC *);
extern void iosPopDC(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosSetDCViewPortCenter(DC *, int, int, int, int, int, int);
static WinRec *func_000D59E8(void);
extern void func_000D5F00(Win *, int);
extern void func_000D73F0(Win *, int);
extern void func_000D84C8(int);
extern void mouseSetCursorPosition(float, float);
extern void *memset(void *, int, int);

static WinRec *func_000D59E8(void)
{
    WinRec *w;

    for (w = D_00139B80.tail; w != 0; w = w->prev) {
        if ((int)(w->win->flags.l >> 5) & 1) {
            if (isInsideRect((float *)((char *)w->win + 0x254), &D_00139B80.cur))
                return w;
        }
    }
    return 0;
}

static inline void listAppend(WinRec *r)
{
    WinRec *t;

    t = D_00139B80.tail;
    r->prev = t;
    if (t != 0)
        t->next = r;
    D_00139B80.tail = r;
    if (D_00139B80.head == 0)
        D_00139B80.head = r;
}

static inline void listRemove(WinRec *r)
{
    if (r->prev != 0)
        r->prev->next = r->next;
    if (r->next != 0)
        r->next->prev = r->prev;
    if (r == D_00139B80.head)
        D_00139B80.head = r->next;
    if (r == D_00139B80.tail)
        D_00139B80.tail = r->prev;
    r->prev = 0;
    r->next = 0;
}

static inline void setCursorPos(Vec4 *position)
{
    D_00139B80.cur.q = position->q;
    mouseSetCursorPosition(position->f[0], position->f[1]);
    D_00139B80.mouse[0] = position->f[0];
    D_00139B80.mouse[1] = position->f[1];
}

static inline void onWindow(WinRec *r, float *o)
{
    Vec4 v;
    Win *ww = r->win;

    memset(&v, 0, 16);
    v.f[0] = o[0] + ww->x;
    v.f[1] = o[1] + ww->y;
    setCursorPos(&v);
}

void windowDraw(void)
{
    WinRec *r;
    WinRec *sel;
    int id;
    int buf;

    iosDlPushLayer(0x1E);
    if (D_00139B80.head) {
        for (r = D_00139B80.tail; r; r = r->prev) {
            Win *w = r->win;
            w->flags.l &= ~4;
            if (w->x1C8) {
                Win *w2 = r->win;
                listRemove(r);
                listAppend(r);
                w2->x1C8 = 0;
            }
        }
        D_00139B80.tail->win->flags.l |= 4;
        sel = func_000D59E8();
        for (r = D_00139B80.tail; r; r = r->prev) {
            Win *w = r->win;
            F(w)->b3 = r == sel;
            F(w)->b4 = isInsideRect(&w->x, &D_00139B80.cur);
        }
        buf = 0xFFE3D0;
        for (r = D_00139B80.head; r; r = r->next, buf += 0x10) {
            Win *w;
            DC *dc;
            w = r->win;
            id = iosDlGetWorkBufId();
            dc = &r->res->dc[id];
            if (w->x1CC || (w->flags.i & 1))
                continue;
            switch (D_00139B80.mode) {
            case 0:
                break;
            case 1:
                if (!((int)(w->flags.l >> 2) & 1))
                    continue;
                break;
            case 2:
                continue;
            }
            iosDlLockObj(r->obj);
            if ((int)(w->flags.l >> 5) & 1) {
                Win *v;
                int sw, sh, x, y, ww, hh, ox, oy;
                func_000D5F00(w, buf);
                v = r->win;
                sw = getDrawScreenWidth();
                sh = getDrawScreenHeight();
                x = v->x + (float)(sw >> 1);
                y = v->y + (float)(sh >> 1);
                ww = v->w;
                hh = v->h;
                ox = -x - ww / 2;
                oy = -y - hh / 2;
                if (x < 0) {
                    ww += x;
                    x = 0;
                } else if (sw - 1 < x) {
                    x = sw - 1;
                }
                if (y < 0) {
                    hh += y;
                    y = 0;
                } else if (sh - 1 < y) {
                    y = sh - 1;
                }
                if (sw - 1 < x + ww)
                    ww = sw - x - 1;
                if (sh - 1 < y + hh)
                    hh = sh - y - 1;
                iosSetDCViewPortCenter(dc, x, y, ww, (v->flags2 & 1) ? 0 : hh, ox, oy);
            }
            iosPushDC(dc);
            if (w->draw)
                w->draw(*r->obj, w);
            if ((int)(w->flags.l >> 5) & 1) {
                if (w->x3E4)
                    func_000D73F0(w, buf);
                if (w->draw2)
                    w->draw2(*r->obj, w);
            }
            iosPopDC();
        }
        for (r = D_00139B80.head; r; r = r->next) {
            Win *w = r->win;
            if (w->flags.i & 1) {
                if (w == D_00139B80.tail->win && ((int)(w->flags.l >> 1) & 1)) {
                    float off[2];
                    off[0] = 4.0f;
                    off[1] = 4.0f;
                    onWindow(r, off);
                }
                w->flags.l &= ~1;
            }
        }
    }
    func_000D84C8(D_00139B80.mode != 2);
    iosDlPopLayer();
}
