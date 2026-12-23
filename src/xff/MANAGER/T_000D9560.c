/* A debug window's thread: title bar, close box, moving and resizing with the mouse, then its controls. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct { float x, y, w, h; } Rect;
typedef struct {
    unsigned int b0 : 1;
    unsigned int b1 : 1;
    unsigned int b2 : 1;
    unsigned int b3 : 1;
    unsigned long rest : 60;
} WinFlags;
typedef struct Control {
    char pad0[0x2C];
    Rect rect;
    char pad3C[0xB4 - 0x3C];
    int state;
    char padB8[0xC4 - 0xB8];
    void (*update)(struct Control *);
    struct Control *next;
} Control;
typedef struct Window {
    char pad0[0x198];
    float ox;
    float oy;
    char pad1A0[0x1A8 - 0x1A0];
    Rect rect;
    union {
        unsigned long l;
        int i;
        struct { int low; int drag; } p;
    } flags;
    int closed;
    int status;
    int raise;
    int destroy;
    char pad1D0[8];
    float curX;
    float curY;
    float wheel;
    char pad1E4[0x230 - 0x1E4];
    int hasTitle;
    int hasClose;
    char pad238[0x254 - 0x238];
    Rect r[24];
    char pad3D4[0x3E4 - 0x3D4];
    Control *controls;
} Window;
typedef struct {
    float x, y, dx, dy;
    float wheel;
    int held[3];
    int trig[3];
    int dbl[3];
    int rel[3];
} Mouse;
typedef struct {
    int a;
    Mouse *mouse;
    int x8;
    int xC;
    Vec4 cur;
} WinState;

extern WinState D_00139B80;
extern int isysGetThisSubThread(void);
extern Window *GetWindowClass(int);
extern void isysSleepSubThread(void);
extern void func_000D93F0(Window *);
extern void func_000D7AF0(Window *);
extern void func_000D8380(Window *);
extern int func_000D8DF0(Window *);

#define FLAG(w, n) ((int)((w)->flags.l >> (n)) & 1)

static inline int isInsideRect(float *rect, float *pos)
{
    int inside = 0;
    if (pos[0] >= rect[0] && pos[1] >= rect[1] && pos[0] < rect[0] + rect[2] && pos[1] < rect[1] + rect[3])
        inside = 1;
    return inside;
}

static inline int isInsideRectWin(Window *w, float *rect, float *pos)
{
    int inside;
    float x, y;
    if (w == 0)
        return isInsideRect(rect, pos);
    inside = 0;
    x = rect[0] + w->ox;
    if (x <= pos[0]) {
        y = rect[1] + w->oy;
        if (y <= pos[1] && pos[0] < x + rect[2] && pos[1] < y + rect[3])
            inside = 1;
    }
    return inside;
}
#define HIT(i) isInsideRect(&w->r[i].x, D_00139B80.cur.f)

static inline void windowDelete(Window *w)
{
    if (w != 0)
        w->destroy = 1;
}

static inline Rect controlRect(Control *c, Rect *r)
{
    Rect o;

    o.x = r[1].x + c->rect.x;
    o.y = r[1].y + c->rect.y;
    o.w = c->rect.w == 0.0f ? r[1].w : c->rect.w;
    o.h = c->rect.h == 0.0f ? r[1].h : c->rect.h;
    return o;
}

static inline void controlSetState(Control *c, int state)
{
    c->state = state;
    if (c->update != 0)
        c->update(c);
}

static inline void controlsRelease(Window *w)
{
    Control *c;

    for (c = w->controls; c != 0; c = c->next) {
        if (c->state & 1)
            controlSetState(c, 2);
        else
            c->state = 0;
    }
}

static void T_000D9560(void)
{
    Window *w = GetWindowClass(isysGetThisSubThread());
    Rect *r = w->r;

    for (;;) {
        if (w->destroy) {
            func_000D93F0(w);
        } else if (!(w->flags.i & 1) && FLAG(w, 5) && !FLAG(w, 8) && !FLAG(w, 9)) {
            if (FLAG(w, 3)) {
                if (D_00139B80.mouse->dbl[0] && w->hasTitle && (w->flags.l & 0xC0) == 0x40 && HIT(3))
                    w->closed ^= 1;
                if (D_00139B80.mouse->trig[0]) {
                    int size = 0;

                    if (FLAG(w, 6))
                        size = w->closed == 0;
                    if (size && HIT(8))
                        w->flags.p.drag = 7;
                    else if (size && HIT(10))
                        w->flags.p.drag = 8;
                    else if (size && HIT(13))
                        w->flags.p.drag = 9;
                    else if (size && HIT(15))
                        w->flags.p.drag = 10;
                    else if (size && HIT(9))
                        w->flags.p.drag = 3;
                    else if (size && HIT(11))
                        w->flags.p.drag = 4;
                    else if (size && HIT(12))
                        w->flags.p.drag = 5;
                    else if (size && HIT(14))
                        w->flags.p.drag = 6;
                    else if (w->hasTitle && w->hasClose && HIT(5))
                        windowDelete(w);
                    else if (w->hasTitle && HIT(3))
                        w->flags.p.drag = 1;
                    if (!FLAG(w, 2))
                        w->raise = 1;
                }
                if (D_00139B80.mouse->trig[2] && isInsideRect(&w->rect.x, D_00139B80.cur.f))
                    w->flags.p.drag = 2;
            }
            if (FLAG(w, 2)) {
                if (D_00139B80.mouse->held[2] && w->flags.p.drag == 2) {
                    w->rect.x += D_00139B80.mouse->dx;
                    w->rect.y += D_00139B80.mouse->dy;
                }
                if (D_00139B80.mouse->held[0]) {
                    switch (w->flags.p.drag) {
                    case 1:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.y += D_00139B80.mouse->dy;
                        break;
                    case 2:
                        break;
                    case 3:
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case 4:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.w -= D_00139B80.mouse->dx;
                        break;
                    case 5:
                        w->rect.w += D_00139B80.mouse->dx;
                        break;
                    case 6:
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    case 7:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.w -= D_00139B80.mouse->dx;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case 8:
                        w->rect.y += D_00139B80.mouse->dy;
                        w->rect.w += D_00139B80.mouse->dx;
                        w->rect.h -= D_00139B80.mouse->dy;
                        break;
                    case 9:
                        w->rect.x += D_00139B80.mouse->dx;
                        w->rect.w -= D_00139B80.mouse->dx;
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    case 10:
                        w->rect.w += D_00139B80.mouse->dx;
                        w->rect.h += D_00139B80.mouse->dy;
                        break;
                    }
                }
            }
            if (D_00139B80.mouse->rel[2] && w->flags.p.drag == 2)
                w->flags.p.drag = 0;
            if (D_00139B80.mouse->rel[0] && w->flags.p.drag != 0) {
                w->flags.p.drag = 0;
                if (w->rect.w < 16.0f)
                    w->rect.w = 16.0f;
                if (w->rect.h < 16.0f)
                    w->rect.h = 16.0f;
            }
            w->status = 0;
            w->wheel = 0.0f;
            func_000D7AF0(w);
            if ((w->flags.l & 0x84) == 0x84)
                func_000D8380(w);
            if (FLAG(w, 2)) {
                w->status = func_000D8DF0(w);
                w->curX = D_00139B80.cur.f[0] - r[1].x;
                w->curY = D_00139B80.cur.f[1] - r[1].y;
                w->wheel = D_00139B80.mouse->wheel;
                if (HIT(1)) {
                    Control *c;

                    for (c = w->controls; c != 0; c = c->next) {
                        Rect rc = controlRect(c, r);
                        int state;

                        if (isInsideRectWin(w, &rc.x, D_00139B80.cur.f)) {
                            state = func_000D8DF0(w);
                            controlSetState(c, state);
                        } else if (c->state & 1) {
                            state = 2;
                            controlSetState(c, state);
                        } else {
                            c->state = 0;
                        }
                    }
                } else {
                    controlsRelease(w);
                }
            } else {
                controlsRelease(w);
            }
        }
        isysSleepSubThread();
    }
}
