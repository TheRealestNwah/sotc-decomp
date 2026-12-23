/* MANAGER sprite menus: layers of parts with fades, cursor handling, the draw pass and the script-facing API.
 * Needs -fno-strict-aliasing. */

#include "port.h"
#include "manager/sprite_menu.h"

extern void *DldSysUndefSymbol;
extern void *iosMallocAlign(void *, int, int);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);

/* A Dld reference: the low 18 bits are the distance back to the symbol's address. */
typedef struct {
    char pad0[0xC];
    int index; /* element count of an array symbol */
    int value; /* the symbol's data */
} DldSym;

static inline DldSym *dldSym(unsigned int *ref)
{
    int off = *ref & 0x3FFFF;
    DldSym *t = off != 0 ? *(DldSym **)((char *)ref - off) : 0;

    return t;
}

static inline int symValue(unsigned int *ref)
{
    DldSym *t = dldSym(ref);

    return (t != 0 && t != DldSysUndefSymbol) ? t->value : 0;
}

static inline int symIndex(unsigned int *ref)
{
    DldSym *t = dldSym(ref);

    return (t != 0 && t != DldSysUndefSymbol) ? t->index : 0;
}

static inline void fillAnim(SpriteMenuAnim *n, SpriteMenuPart *part, SpriteMenuPartDef *d, int open, int close)
{
    int openNum = symIndex(&d->openRef);
    int closeNum = symIndex(&d->closeRef);

    part->anim = n;

    n->flags.b.menuId = d->menuId;
    n->open = openNum ? (SpriteMenuKey *)open : 0;
    n->close = closeNum ? (SpriteMenuKey *)close : 0;
    n->flags.b.openNum = openNum;
    n->flags.b.closeNum = closeNum;
}

static inline SpriteMenuAnim *newAnim(void **heap, SpriteMenuLayer *layer)
{
    SpriteMenuAnim *n = iosMallocAlign(*heap, sizeof(SpriteMenuAnim), 4);

    n->t = 0;
    n->flags.b.anim = 1;
    n->flags.b.loop = 0;
    n->next = layer->cursor.anims;
    layer->cursor.anims = n;
    return n;
}

/* Gives a part its fade animation if it needs one; returns the largest menu id seen. */
static int func_00092CE8(void **heap, SpriteMenuLayer *layer, SpriteMenuPart *part, SpriteMenuPartDef *d, int max)
{
    SpriteMenuAnim *n;
    int open;
    int close;

    part->anim = 0;
    if (d->flags & 2) {
        n = newAnim(heap, layer);
        open = symValue(&d->openRef);
        close = symValue(&d->closeRef);
        fillAnim(n, part, d, open, close);
        if (max < (int)n->flags.b.menuId) {
            max = n->flags.b.menuId;
        }
    } else {
        open = symValue(&d->openRef);
        close = symValue(&d->closeRef);
        if (open || close) {
            n = newAnim(heap, layer);
            fillAnim(n, part, d, open, close);
        }
    }
    return max;
}

/* Samples a keyframe curve at c->t, wrapping or clamping t past the last key, and stores the value in c->val.
 * The 4th argument is unused; a caller passes 0. The empty asm keeps a copy of c->t for the == test, as the
 * Original does, and orders n - 1 before it. */
static float func_00093138(SpriteMenuAnim *c, SpriteMenuKey *k, int n, int unused)
{
    SpriteMenuKey *p;
    SpriteMenuKey *q;
    int i;
    int prev;
    int nm1;
    float pt;
    float ct;

    if (c && k) {
        while (c->t > k[n - 1].t) {
            if (!c->flags.b.loop) {
                c->t = 0.0f;
                c->flags.b.anim = 1;
            } else if (k[n - 1].t == 0.0f) {
                c->t = 0.0f;
            } else {
                c->t -= k[n - 1].t;
            }
        }
        nm1 = n - 1;
        p = k;
        ct = c->t;
        ASM_BARRIER("" : "+f"(ct) : "r"(nm1));
        i = 0;
        if (i < n) {
            pt = p->t;
            prev = nm1;
            goto test;
        loop:
            if (c->t < pt) {
                q = (SpriteMenuKey *)(prev * sizeof(SpriteMenuKey) + (int)k);
                return c->val = q->v + (p->v - q->v) * (c->t - q->t) / (pt - q->t);
            }
            i++;
            p++;
            prev = i - 1;
            if (i >= n) {
                goto end;
            }
            pt = p->t;
            if (prev < 0) {
                prev = nm1;
            }
        test:
            if (ct != pt) {
                goto loop;
            }
            return c->val = p->v;
        }
    }
end:
    return 1.0f;
}

/* Moves the shown value one step of 0.05 towards the target. */
static inline void ease(SpriteMenuPart *e, SpriteMenuPartDef *o, SpriteMenuAnim *t)
{
    if (o->flags & 2) {
        float d = e->fade - t->val;

        if (d < 0.0f ? d > -0.05f : d < 0.05f)
            e->fade = t->val;
        else
            e->fade += t->val - e->fade < 0.0f ? -0.05f : t->val - e->fade > 0.0f ? 0.05f : 0.0f;
    } else {
        e->fade = t->val;
    }
}

/* Runs the fade of every part of the menu's layers: starts it (1), eases the shown value to the target (2), or
 * follows the open (3) or close (4) key curve. */
static void func_00093278(SpriteMenu *g, float dt)
{
    int i;
    int j;

    for (i = 0; i < g->layerNum; i++) {
        SpriteMenuLayer *it = &g->layers[i];
        SpriteMenuCursor *c = &it->cursor;

        for (j = 0; j < it->flags.b.partNum; j++) {
            SpriteMenuPart *e = &it->parts[j];
            SpriteMenuPartDef *o = e->def;
            SpriteMenuAnim *t = e->anim;

            if (t == 0)
                continue;
            if (o->update != 0)
                o->update(e, c);
            switch (t->flags.b.anim) {
            case 0:
                break;
            case 1:
                if (o->flags & 2) {
                    if (o->subMenuId == -1)
                        t->val = c->sel.b.menuId == o->menuId ? 1.0f : (t->open != 0 ? t->open->v : 0.0f);
                    else
                        t->val = c->sel.b.subMenuId == o->subMenuId ? 1.0f : (t->open != 0 ? t->open->v : 0.0f);
                }
                t->t = 0.0f;
                t->flags.b.anim = 2;
            case 2:
                /* ease, open-coded: each way of reaching the target ends the fade */
                if (o->flags & 2) {
                    float d = e->fade - t->val;

                    if (d < 0.0f ? d > -0.05f : d < 0.05f) {
                        e->fade = t->val;
                        t->flags.b.anim = 0;
                    } else {
                        e->fade += t->val - e->fade < 0.0f ? -0.05f : t->val - e->fade > 0.0f ? 0.05f : 0.0f;
                    }
                } else {
                    e->fade = t->val;
                    t->flags.b.anim = 0;
                }
                break;
            case 3:
                func_00093138(t, t->open, t->flags.b.openNum, 0);
                ease(e, o, t);
                t->t += dt;
                break;
            case 4:
                func_00093138(t, t->close, t->flags.b.closeNum, 0);
                ease(e, o, t);
                t->t += dt;
                break;
            }
        }
    }
}

static inline void setAnim(SpriteMenuAnim *t, int anim, int loop)
{
    t->flags.b.anim = anim;
    t->flags.b.loop = loop;
}

/* Starts or ends each fade according to whether its part is under the cursor. The 2nd argument is unused. */
static void func_000936A8(SpriteMenu *g, int on)
{
    int i;

    for (i = 0; i < g->layerNum; i++) {
        SpriteMenuLayer *it = &(*(SpriteMenuLayer *volatile *)&g->layers)[i];
        SpriteMenuCursor *c = &it->cursor;
        int j;

        for (j = 0; j < it->flags.b.partNum; j++) {
            SpriteMenuPart *e = &it->parts[j];
            SpriteMenuPartDef *o = e->def;
            SpriteMenuAnim *t = e->anim;

            if (t == 0 || !(o->flags & 2)) {
                continue;
            }
            if ((c->sel.w & 0x600) == 0) {
                if (c->sel.b.menuId == o->menuId && o->subMenuId == -1 && i == g->selectLayer) {
                    if (t->open != 0 && t->flags.b.anim == 0) {
                        t->t = 0;
                        setAnim(t, 3, 1);
                    }
                } else {
                    setAnim(t, 1, 0);
                }
            } else if ((c->sel.w & 0x600) == 0x200) {
                if (c->sel.b.menuId == o->menuId && c->sel.b.subMenuId == o->subMenuId && i == g->selectLayer) {
                    if (t->open != 0 && t->flags.b.anim == 0) {
                        t->t = 0;
                        setAnim(t, 3, 1);
                    }
                } else {
                    setAnim(t, 1, 0);
                }
            }
        }
    }
}

static inline float *startOf(SpriteMenuLayer *f, int dir)
{
    switch (dir) {
    case 1:
        return &f->y;
    case 2:
        return &f->x;
    case 3:
        return &f->x;
    case 4:
        return &f->y;
    default:
        return &f->cur;
    }
}

/* Sets up a layer's slide in or out. Defined before func_00098948: as an extern prototype gcc fills its first case
 * branch as beql. */
static void func_00093880(SpriteMenuLayer *f, unsigned int dir)
{
    SpriteMenuLayerDef *def;
    int kind;

    kind = f->flags.w & 0xF;
    if (kind == 1) {
        switch (dir) {
        case 0:
            f->target = 1.0f;
            break;
        case 1:
            f->target = 0.0f;
            break;
        case 2:
            f->target = 0.0f;
            break;
        case 3:
            f->target = 0.0f;
            break;
        case 4:
            f->target = 0.0f;
            break;
        }
    } else if (kind == 4) {
        switch (dir) {
        case 0:
            f->target = 0.0f;
            break;
        case 1:
            f->target = -getDrawScreenHeight();
            break;
        case 2:
            f->target = -getDrawScreenWidth();
            break;
        case 3:
            f->target = getDrawScreenWidth();
            break;
        case 4:
            f->target = getDrawScreenHeight();
            break;
        }
    }
    def = f->def;
    if (def->fadeTime <= 0.0f)
        def = f->def;
    if (def->fadeTime <= 0.0f) {
        f->speed = (f->target - *startOf(f, dir)) * 5.0f;
    } else {
        f->speed = (f->target - *startOf(f, dir)) / f->def->fadeTime;
    }
    f->timer = def->fadeDelay;
}

static inline int fadeCheck(SpriteMenu *c, int i)
{
    SpriteMenuLayer *e = &c->layers[i];

    if (e->target != *startOf(e, e->def->type))
        return 1;
    return 0;
}

int SpriteMenuIsFadeCheckSelectLayer(SpriteMenuObj *o)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    int sel = c->selectLayer;

    if (sel != -1) {
        return fadeCheck(c, sel);
    }
    return fadeCheck(c, 0);
}

extern float rintf(float);

/* One tick of a layer's slide or fade. */
static void func_00093B38(SpriteMenuLayer *s, float dt)
{
    float *p;
    float d;
    float step;
    float t;
    int r;

    s->timer -= dt;
    if (s->timer < 0.0f) {
        s->timer = 0.0f;
        r = 0;
    } else {
        r = 1;
    }
    if (r) {
        return;
    }
    p = startOf(s, s->def->type);
    d = s->target - *p;
    step = s->speed * dt;
    if (s->def->type != 0) {
        s->cur = 1.0f;
        step = rintf(step);
        if (step < 0.0f ? step > -1.0f : step < 1.0f) {
            if (step > 0.0f) {
                step = 1.0f;
            }
            if (step < 0.0f) {
                step = -1.0f;
            }
        }
    }
    *p += step;
    t = s->target;
    if (d * (t - *p) <= 0.0f) {
        *p = t;
        if (t == 0.0f) {
            s->flags.w &= ~0xF;
        } else {
            s->flags.w = (s->flags.w & ~0xF) | 3;
        }
    }
}

static inline void startFade(SpriteMenuLayer *o)
{
    switch (o->flags.b.status) {
    case 1:
        func_00093880(o, o->def->type);
        o->flags.b.status = 2;
        break;
    case 4:
        func_00093880(o, o->def->type);
        o->flags.b.status = 5;
        break;
    }
}

/* Fade tick of every layer. Its static callees are in the same file, which gives the inlined state checks the
 * Original's branch-likely form. */
static void func_00093CD0(SpriteMenu *g, float dt)
{
    int i;

    for (i = 0; i < g->layerNum; i++) {
        SpriteMenuLayer *o = &g->layers[i];

        switch (o->flags.b.status) {
        case 0:
            break;
        case 1:
            startFade(o);
            break;
        case 2:
            func_00093B38(o, dt);
            break;
        case 3:
            break;
        case 4:
            startFade(o);
            break;
        case 5:
            func_00093B38(o, dt);
            break;
        }
    }
}

static inline SpriteMenuPart *findById(SpriteMenuLayer *t, SpriteMenuPart *list)
{
    int j;

    for (j = 0; j < t->flags.b.partNum; j++) {
        if ((list[j].def->flags & 2) && list[j].def->menuId == t->cursor.sel.b.menuId)
            return &list[j];
    }
    return 0;
}

/* The part under the layer's cursor. */
static SpriteMenuPart *func_00093E40(SpriteMenuLayer *t)
{
    int i;

    for (i = 0; i < t->flags.b.partNum; i++) {
        SpriteMenuPart *e = &t->parts[i];
        SpriteMenuPartDef *o = e->def;

        if (o->flags & 0x100)
            return findById(t, t->parts);
        if ((o->flags & 2) && o->menuId == t->cursor.sel.b.menuId && o->subMenuId == t->cursor.sel.b.subMenuId)
            return e;
    }
    return 0;
}

typedef struct {
    int pad0[2];
    int held;
    int padC;
    int trig;
} PadData;

extern PadData padManagerData;
extern signed char *D_00136E78;
extern int SeList_decide;
extern int SeList_cancel;
extern int SeList_cursor;
extern void sePlaySystemSound(int se);

static inline SpriteMenu *getMenu(SpriteMenuObj *o)
{
    if (o->type == SPRITE_MENU) {
        return &o->script.menu;
    }
    return 0;
}

static inline int padHeld(PadData *pad, signed char **map, int n) { return pad->held & (1 << (*map)[n]); }
static inline int padTrig(PadData *pad, signed char **map, int n) { return pad->trig & (1 << (*map)[n]); }
static inline SpriteMenuLayer *curLayer(SpriteMenu *w) { return &w->layers[w->selectLayer]; }

static inline int hasSel(SpriteMenuLayer *it)
{
    int i;

    for (i = 0; i < it->flags.b.partNum; i++) {
        SpriteMenuPartDef *o = it->parts[i].def;

        if ((o->flags & 0xC02) == 2 && o->subMenuId == -1 && o->menuId == it->cursor.sel.b.menuId) {
            return 1;
        }
    }
    return 0;
}

/* Cursor and decide handling of the selected layer. */
static void func_00093F40(SpriteMenuObj *obj)
{
    SpriteMenu *w;
    SpriteMenuLayer *it;
    SpriteMenuCursor *c;
    SpriteMenuPart *sel;
    int i;

    w = getMenu(obj);
    if (w->selectLayer == -1) {
        return;
    }
    it = &w->layers[w->selectLayer];
    c = &it->cursor;
    for (i = 0; i < it->flags.b.partNum; i++) {
        if ((it->parts[i].def->flags & 2) && it->parts[i].def->menuId == it->cursor.sel.b.menuId) {
            sel = &it->parts[i];
            goto found;
        }
    }
    sel = 0;
found:
    if (sel != 0) {
        if (w->buttons & 0x801) {
            SpriteMenuPartDef *o = sel->def;

            if (sel->attr.w & 0xC0000000) {
                sePlaySystemSound(SeList_decide);
            }
            if (o->decide != 0) {
                o->decide(obj);
            }
            w->decideMenuId = c->sel.b.menuId;
            w->decideLayer = w->selectLayer;
            if (it->callback != 0) {
                it->callback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
            if (sel->attr.w & 0x3FF) {
                c->sel.b.mode = 1;
            }
        } else if (w->buttons & 2) {
            if (sel->attr.w & 0xC0000000) {
                sePlaySystemSound(SeList_cancel);
            }
            if (it->callback != 0) {
                it->callback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
        } else if (w->buttons & 4) {
            int old2 = c->sel.b.menuId;

            do {
                if (--c->sel.b.menuId < 0) {
                    c->sel.b.menuId = c->sel.b.menuNum - 1;
                }
                if (c->sel.b.menuId == old2) {
                    break;
                }
            } while (!hasSel(it));
            if (old2 != c->sel.b.menuId) {
                sePlaySystemSound(SeList_cursor);
            }
            if (w->padCallback != 0) {
                w->padCallback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
            if (it->callback != 0) {
                it->callback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
        } else if (w->buttons & 8) {
            int old2 = c->sel.b.menuId;

            do {
                if (++c->sel.b.menuId > c->sel.b.menuNum - 1) {
                    c->sel.b.menuId = 0;
                }
                if (c->sel.b.menuId == old2) {
                    break;
                }
            } while (!hasSel(it));
            if (old2 != c->sel.b.menuId) {
                sePlaySystemSound(SeList_cursor);
            }
            if (w->padCallback != 0) {
                w->padCallback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
            if (it->callback != 0) {
                it->callback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
        } else if (w->buttons & 0x780) {
            if (it->callback != 0) {
                it->callback(obj, w->param, w->buttons, c->sel.b.menuId);
            }
        }
    }
    if (w->buttons != 0 && w->padCallback != 0) {
        w->padCallback(obj, w->param, w->buttons, c->sel.b.menuId);
    }
}

/* Slider and list handling of the selected layer. */
static void func_000943F8(SpriteMenuObj *o)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e;
    SpriteMenuCursor *sub;
    register SpriteMenuPart *l REGPIN("$17");
    register SpriteMenuPartDef *info REGPIN("$20");
    int flags;
    int old;
    int n;

    if (c->selectLayer == -1)
        return;
    e = &c->layers[c->selectLayer];
    sub = &e->cursor;
    l = func_00093E40(e);
    if (l == 0)
        return;
    flags = c->buttons;
    info = l->def;
    if (flags & 0x801) {
        sub->sel.b.mode = 0;
        if (l->attr.w & 0xC0000000)
            sePlaySystemSound(SeList_decide);
        if (info->flags & 0x100) {
            if (e->subCallback)
                e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, l->value);
        } else {
            if (e->subCallback)
                e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, sub->sel.b.subMenuId);
        }
    } else if (flags & 2) {
        sub->sel.b.mode = 0;
        if (l->attr.w & 0xC0000000)
            sePlaySystemSound(SeList_cancel);
        if (info->flags & 0x100) {
            if (e->subCallback)
                e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, l->value);
        } else {
            if (e->subCallback)
                e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, sub->sel.b.subMenuId);
        }
    } else if (flags & 0x30) {
        if (info->flags & 0x100) {
            if (flags & 0x10) {
                n = l->value - 1;
                if (n < 0)
                    n = 0;
                old = l->value;
                l->value = n;
                if (old != n)
                    goto play;
            } else if (flags & 0x20) {
                int o2 = l->value;

                l->value = o2 + 1;
                if (l->value > 0x10)
                    l->value = 0x10;
                if (o2 != l->value) {
                play:
                    sePlaySystemSound(SeList_cursor);
                    if (e->subCallback)
                        e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, l->value);
                }
            }
        } else {
            if (flags & 0x10) {
                old = sub->sel.b.subMenuId;
                if (--sub->sel.b.subMenuId < 0)
                    sub->sel.b.subMenuId = l->attr.b.num - 1;
            } else if (flags & 0x20) {
                old = sub->sel.b.subMenuId;
                if (++sub->sel.b.subMenuId > l->attr.b.num - 1)
                    sub->sel.b.subMenuId = 0;
            } else {
                return;
            }
            if (old == sub->sel.b.subMenuId)
                return;
            sePlaySystemSound(SeList_cursor);
            if (e->subCallback)
                e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, sub->sel.b.subMenuId);
        }
    } else if (flags & 0x780) {
        if (e->subCallback)
            e->subCallback(o, c->param, c->buttons, sub->sel.b.menuId, sub->sel.b.subMenuId);
    }
}

/* The menu object's update: turns the pad into buttons, then runs the fades and the cursor. */
static void T_00094740(SpriteMenuObj *obj, int flags, void (*callback)(), int param, float t)
{
    SpriteMenu *w = getMenu(obj);
    int on = flags & 1;
    int f8 = flags & 8;
    int m;

    w->buttons = 0;
    getMenu(obj)->param = param;
    getMenu(obj)->padCallback = callback;
    if (w->selectLayer != -1 && curLayer(w)->flags.b.status == 3 && on) {
        if (padHeld(&padManagerData, &D_00136E78, 0)) {
            w->buttons |= 1;
        }
        if ((padHeld(&padManagerData, &D_00136E78, 10)) && f8) {
            w->buttons |= 0x801;
        }
        if (padHeld(&padManagerData, &D_00136E78, 1)) {
            w->buttons |= 2;
        }
        if (flags & 4) {
            if (padTrig(&padManagerData, &D_00136E78, 2)) {
                w->buttons |= 0x10;
            }
            if (padTrig(&padManagerData, &D_00136E78, 3)) {
                w->buttons |= 0x20;
            }
            if (padTrig(&padManagerData, &D_00136E78, 4)) {
                w->buttons |= 4;
            }
            if (padTrig(&padManagerData, &D_00136E78, 5)) {
                w->buttons |= 8;
            }
        } else {
            if (padTrig(&padManagerData, &D_00136E78, 2)) {
                w->buttons |= 4;
            }
            if (padTrig(&padManagerData, &D_00136E78, 3)) {
                w->buttons |= 8;
            }
            if (padTrig(&padManagerData, &D_00136E78, 4)) {
                w->buttons |= 0x10;
            }
            if (padTrig(&padManagerData, &D_00136E78, 5)) {
                w->buttons |= 0x20;
            }
        }
        if (padHeld(&padManagerData, &D_00136E78, 6)) {
            w->buttons |= 0x80;
        }
        if (padHeld(&padManagerData, &D_00136E78, 7)) {
            w->buttons |= 0x100;
        }
        if (padHeld(&padManagerData, &D_00136E78, 8)) {
            w->buttons |= 0x200;
        }
        if (padHeld(&padManagerData, &D_00136E78, 9)) {
            w->buttons |= 0x400;
        }
    }
    func_00093CD0(w, t);
    if (w->selectLayer != -1) {
        m = curLayer(w)->cursor.sel.w & 0x600;
        if (m == 0) {
            func_00093F40(obj);
        } else if (m == 0x200) {
            func_000943F8(obj);
        }
    }
    func_000936A8(w, on);
    func_00093278(w, t);
}

/* The texture of a part: its Dld symbol's data, from 0xC. */
typedef struct {
    char pad0[0xC];
    SpriteTexture *tex;
} TexRef;

/* Loads a sprite with a part's texture and definition. */
void SpriteMenuSetSpriteObjectParam(Sprite *obj, SpriteMenuPart *mp)
{
    int mode = 0;
    SpriteMenuPartDef *p = mp->def;
    SpriteTexture *tex = mp->tex;

    if (tex == 0)
        tex = ((TexRef *)symValue(&p->ref))->tex;
    spriteInitObject(obj, tex);
    spriteSetFade(obj, mp->fade);
    spriteSetPosition(obj, p->x, p->y);
    spriteSetTextureCoordinateUV(obj, p->u, p->v, p->w, p->h);
    spriteSetColor(obj, (u8)(unsigned int)p->r, (u8)(unsigned int)p->g, (u8)(unsigned int)p->b,
                   (u8)(unsigned int)mp->alpha);
    spriteSetScale(obj, p->scaleX, p->scaleY);
    spriteSetRotation(obj, p->rotation);
    spriteSetPriority(obj, 1);
    switch (p->blendMode) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    case 5:
        mode = 5;
        break;
    case 6:
        mode = 6;
        break;
    }
    spriteSetBlendMode(obj, mode, p->blendSource, p->blendDestination);
}

extern char rootPtn[];
extern void iosFree(void *);

typedef union {
    float f[2];
    int i[2];
} Point;

static int func_00094D40(Point *, SpriteMenuLayer *, SpriteMenuPartDef *);
static void func_00095218(Sprite *, SpriteMenuLayer *, SpriteMenuPartDef *, float);
static void func_00095458(Sprite *, SpriteMenuLayer *, SpriteMenuPartDef *, int, float);
static void func_000957B0(Sprite *, SpriteMenuLayer *, SpriteMenuPartDef *, int, float);

static inline int findSel(SpriteMenuLayer *m)
{
    int i;

    for (i = 0; i < m->flags.b.partNum; i++) {
        SpriteMenuPartDef *e = m->parts[i].def;

        if ((e->flags & 0xC02) == 2 && e->subMenuId == -1 && e->menuId == m->cursor.sel.b.menuId)
            return 1;
    }
    return 0;
}

/* Places the cursor part ref beside the part it points at; -1 for no menu, 0 if that part isn't there. */
static int func_00094D40(Point *out, SpriteMenuLayer *m, SpriteMenuPartDef *ref)
{
    SpriteMenuCursor *sub = &m->cursor;
    SpriteMenuPart *sel = 0;
    float dy = 0.0f;
    SpriteMenuPartDef *it = 0;
    SpriteMenuPartDef *found = 0;
    SpriteMenuSelect b = sub->sel;
    int t = ref->menuId;
    float dx = dy;
    int i;

    if (b.b.menuNum == 0)
        return -1;
    if (!findSel(m) && (b.w & 0x600) == 0) {
        int start = b.b.menuId;

        while (!findSel(m)) {
            it = m->parts[++sub->sel.b.menuId].def;
            if (sub->sel.b.menuId == start) {
                sub->sel.b.menuId = -1;
                return -1;
            }
            if (it->menuId == sub->sel.b.menuId && it->ownerId == t)
                break;
            if (sub->sel.b.menuId != sub->sel.b.menuNum)
                continue;
            sub->sel.b.menuId = 0;
            break;
        }
    }
    for (i = 0; i < m->flags.b.partNum; i++) {
        int fl;

        it = m->parts[i].def;
        fl = it->flags;
        if (!(fl & 2))
            continue;
        if (it->subMenuId == -1) {
            if ((sub->sel.w & 0x600) == 0 && it->menuId == sub->sel.b.menuId && it->ownerId == t)
                goto hit;
            continue;
        } else {
            if (it->ownerId != t)
                continue;
            if (!((sub->sel.w & 0x600) == 0x200 && it->menuId == sub->sel.b.menuId
                  && it->subMenuId == sub->sel.b.subMenuId)) {
                if (!(fl & 0x100))
                    continue;
            }
        }
    hit:
        sel = &m->parts[i];
        found = it;
        break;
    }
    if (found == 0)
        return 0;
    switch (found->align) {
    case 0:
        out->f[0] = found->x;
        out->f[1] = found->y - found->scaleY * found->h * 0.5f;
        break;
    case 2:
        out->f[0] = found->x + found->scaleX * found->w * 0.5f;
        out->f[1] = found->y;
        break;
    case 3:
        out->f[0] = found->x;
        out->f[1] = found->y + found->scaleY * found->h * 0.5f;
        break;
    default:
        out->f[0] = found->x - found->scaleX * found->w * 0.5f;
        out->f[1] = found->y;
        found->align = 1;
        break;
    }
    switch (it->align) {
    case 0:
        dy = -ref->h * 0.5f * ref->scaleY;
        break;
    case 2:
        dx = ref->w * 0.5f * ref->scaleX;
        break;
    case 3:
        dy = ref->h * 0.5f * ref->scaleY;
        break;
    default:
        dx = -ref->w * 0.5f * ref->scaleX;
        break;
    }
    out->f[0] += dx;
    out->f[1] += dy;
    if (it->flags & 0x100)
        out->f[0] += it->w * sel->value * 0.0625f - it->w * 0.5f;
    return 1;
}

/* As symValue, reading the reference again. */
static inline int symValueAgain(unsigned int *ref)
{
    unsigned int off = *(volatile unsigned int *)ref & 0x3FFFF;
    DldSym *t = off != 0 ? *(DldSym **)((char *)ref - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t->value : 0;
}

/* Draws the glyph parts whose x8 is the part's value. */
static void func_00095218(Sprite *out, SpriteMenuLayer *dp, SpriteMenuPartDef *obj, float alpha)
{
    unsigned int *ref = &obj->glyphRef;
    int n;
    SpriteMenuPartDef *e;
    float y;
    int i;
    SpriteMenuPartDef *p;
    float x;

    n = symIndex(ref);
    e = (SpriteMenuPartDef *)symValueAgain(ref);
    if (e == 0) {
        return;
    }
    if (n <= 0) {
        return;
    }
    for (p = e, i = n; i != 0; i--, p++) {
        int h;
        unsigned int fl;

        if (p->x8 != obj->value) {
            continue;
        }
        {
            register Sprite *o4 REGPIN("$4");
            SpriteTexture *v = ((TexRef *)symValueAgain(&p->ref))->tex;

            o4 = out;
            out->tex = v;
            ASM_BARRIER_VOLATILE("");
            spriteSetPosition(o4, obj->x + p->x, obj->y + p->y);
        }
        spriteSetScale(out, p->scaleX, p->scaleY);
        spriteSetTextureCoordinateUV(out, p->u, p->v, p->w, p->h);
        h = (getDrawScreenHeight() < 0x1C0) ? dp->def->progressiveOffset : 0;
        y = dp->y + (float)h;
        fl = dp->flags.w;
        x = dp->x;
        spriteDrawSprite(out, dp->z, x, y, dp->scaleX, dp->scaleY, dp->rotation,
                         (((fl >> 20) & 1) == 0 && (dp->cursor.sel.w & 0x1FF) != 0) ? alpha * 0.6f : alpha,
                         (fl >> 14) & 0xF, obj->cell);
    }
}

extern void iosSPrintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);

typedef struct {
    char c[11];
} Table11;

/* Draws a part's value as glyphs, padded to width digits. The empty asm after the iosSPrintf puts `a0 = buf` in its
 * delay slot, as in the Original. */
static void func_00095458(Sprite *spr, SpriteMenuLayer *layout, SpriteMenuPartDef *text, int width, float alpha)
{
    SpriteMenuPartDef *glyphs;
    SpriteMenuPartDef *g0;
    Table11 table;
    char buf[16];
    char pad[16];
    int i, j;
    float x;
    float y;
    float f;

    g0 = (SpriteMenuPartDef *)symValue(&text->glyphRef);
    glyphs = g0;
    if (width > 0 && glyphs != 0) {
        table = *(Table11 *)"0123456789";
        iosSPrintf(buf, "%d", text->value);
        ASM_BARRIER_VOLATILE("");
        x = 0.0f;
        y = x;
        if (strlen(buf) < (unsigned int)width) {
            char n = strlen(buf);

            strcpy(pad, buf);
            buf[0] = 0;
            while (strlen(buf) < (unsigned int)(width - n))
                strcat(buf, " ");
            strcat(buf, pad);
        }
        for (i = 0; (unsigned int)i < strlen(buf); i++) {
            unsigned int found = -1;
            unsigned int k;

            for (k = 0; k < strlen(table.c); k++)
                found = (table.c[k] == buf[i]) ? k : found;
            if ((int)found >= 0) {
                SpriteMenuPartDef *g = &glyphs[found];

                if (i > 0)
                    x += g->w * 0.5f;
                spr->tex = ((TexRef *)symValue(&g->ref))->tex;
                spriteSetPosition(spr, text->x + x, text->y + y);
                spriteSetScale(spr, g->scaleX, g->scaleY);
                spriteSetTextureCoordinateUV(spr, g->u, g->v, g->w, g->h);
                {
                    int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : layout->def->progressiveOffset;
                    float fdy = (float)dy;
                    float lx = layout->x;
                    unsigned int flags = layout->flags.w;

                    spriteDrawSprite(spr, layout->z, lx, layout->y + fdy, layout->scaleX, layout->scaleY,
                                     layout->rotation,
                                     (!((flags >> 20) & 1) && (layout->cursor.sel.w & 0x1FF)) ? alpha * 0.6f : alpha,
                                     (flags >> 14) & 0xF, text->cell);
                }
                f = g->w;
                f *= 0.5f;
                x += f;
            } else {
                if (i > 0)
                    x += glyphs->w;
                else
                    x += glyphs->w * 0.5f;
            }
        }
    }
}

/* Draws a part's value as a time, from frames (mode 0) or centiseconds. The time value is read from the text each time
 * it is needed, and the divisions are split into steps so gcc doesn't fold t / 100 / 60 into t / 6000. */
static void func_000957B0(Sprite *spr, SpriteMenuLayer *layout, SpriteMenuPartDef *text, int mode, float alpha)
{
    SpriteMenuPartDef *glyphs;
    int i;
    unsigned int k;
    int found;
    float x;
    float y;
    int t;

    glyphs = (SpriteMenuPartDef *)symValue(&text->glyphRef);
    if (glyphs != 0) {
        char table[14] = "0123456789:/-";
        char buf[0x40];
        const char *signs[2] = {" ", "-"};

        x = 0.0f;
        y = x;
        if (text->value == 0) {
            iosSPrintf(buf, "/--:--:--");
        } else if (mode) {
            int sg;
            float f;

            t = text->value;
            f = (float)t;
            sg = f < x ? -1 : (x < f ? 1 : 0);
            t *= sg;
            if (t > 5999999)
                t = 5999999;
            {
                int cs = t % 100;
                int s;

                t /= 100;
                s = t % 60;
                t /= 60;
                iosSPrintf(buf, "/%s%d:%02d:%02d", signs[sg < 0], t % 60, s, cs);
            }
        } else {
            int sg;
            float f;

            t = text->value / 60;
            f = (float)t;
            sg = f < x ? -1 : (x < f ? 1 : 0);
            t *= sg;
            if (t > 3599999)
                t = 3599999;
            {
                int s = t % 60;
                int m;

                t /= 60;
                m = t % 60;
                t /= 60;
                iosSPrintf(buf, "/%s%d:%02d:%02d", signs[sg < 0], t, m, s);
            }
        }
        for (i = 0; (unsigned int)i < strlen(buf); i++) {
            found = -1;
            for (k = 0; k < strlen(table); k++)
                found = (table[k] == buf[i]) ? k : found;
            if (found >= 0) {
                SpriteMenuPartDef *g = &glyphs[found];
                float f;

                if (i > 0)
                    x += g->w * 0.5f;
                spr->tex = ((TexRef *)symValue(&g->ref))->tex;
                spriteSetPosition(spr, text->x + x, text->y + y);
                spriteSetScale(spr, g->scaleX, g->scaleY);
                spriteSetTextureCoordinateUV(spr, g->u, g->v, g->w, g->h);
                {
                    int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : layout->def->progressiveOffset;
                    float fdy = (float)dy;
                    float lx = layout->x;
                    unsigned int flags = layout->flags.w;

                    spriteDrawSprite(spr, layout->z, lx, layout->y + fdy, layout->scaleX, layout->scaleY,
                                     layout->rotation,
                                     (!((flags >> 20) & 1) && (layout->cursor.sel.w & 0x1FF)) ? alpha * 0.6f : alpha,
                                     (flags >> 14) & 0xF, text->cell);
                }
                f = g->w;
                f *= 0.5f;
                x += f;
            } else if (glyphs) {
                x += glyphs->w;
            }
        }
    }
}

/* Draws a layer's parts. The 1st argument is unused. */
static void func_00095C08(SpriteMenuObj *unused, SpriteMenuLayer *m, float scale)
{
    float alpha = m->cur * scale;
    Sprite *spr = iosMallocAlign(rootPtn, sizeof(Sprite), 0x10);
    int i;
    unsigned int f;
    Point out;

    for (i = 0; i < (int)(((f = m->flags.w) >> 4) & 0x3FF); i++) {
        SpriteMenuPart *ent = (SpriteMenuPart *)(i * sizeof(SpriteMenuPart) + (int)m->parts);
        SpriteMenuPartDef *o = ent->def;
        unsigned int fl = o->flags;

        if (fl & 0x800)
            continue;
        if (fl & 4) {
            SpriteMenuSetSpriteObjectParam(spr, ent);
            if (func_00094D40(&out, m, o) == 0)
                continue;
            spr->x = out.f[0];
            spr->y = out.f[1];
        draw:
            {
                int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : m->def->progressiveOffset;
                float lx = m->x;

                f = m->flags.w;

                spriteDrawSprite(spr, m->z, lx, m->y + (float)dy, m->scaleX, m->scaleY, m->rotation,
                                 (!((f >> 20) & 1) && (m->cursor.sel.w & 0x1FF)) ? alpha * 0.6f : alpha,
                                 (f >> 14) & 0xF, o->cell);
            }
        } else if (fl & 0x10) {
            SpriteMenuSetSpriteObjectParam(spr, ent);
            func_00095218(spr, m, o, alpha);
        } else if (fl & 0x40) {
            SpriteMenuSetSpriteObjectParam(spr, ent);
            {
                unsigned int g = o->flags;

                if (g & 0x2000)
                    func_00095458(spr, m, o, (m->parts[i].attr.w << 4) >> 24, alpha);
                else if (g & 0xC000)
                    func_000957B0(spr, m, o, ((int)g >> 15) & 1, alpha);
            }
        } else if (fl & 0x200) {
            float s;

            SpriteMenuSetSpriteObjectParam(spr, ent);
            s = (float)o->value * 0.01f;
            {
                register float h REGPIN("$f15");
                register float w REGPIN("$f14") = o->w;

                h = o->h;
                ASM_BARRIER("" : "+r"(o) : "f"(h)); /* the UV loads come last, as in the Original */
                spriteSetTextureCoordinateUV(spr, o->u, o->v, w * s, h);
            }
            spriteSetScale(spr, o->scaleX * s, o->scaleY);
            goto draw;
        } else {
            SpriteMenuSetSpriteObjectParam(spr, ent);
            {
                int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : m->def->progressiveOffset;
                float lx = m->x;
                float a = alpha;

                f = m->flags.w;

                spriteDrawSprite(spr, m->z, lx, m->y + (float)dy, m->scaleX, m->scaleY, m->rotation,
                                 (!((f >> 20) & 1) && (m->cursor.sel.w & 0x1FF)) ? a * 0.6f : a,
                                 (f >> 14) & 0xF, o->cell);
            }
        }
    }
    iosFree(spr);
}

/* Resets a layer's cursor (n is its largest menu id) and its parts' fades. */
static void func_00095F38(SpriteMenuLayer *o, int n)
{
    SpriteMenuCursor *h = &o->cursor;
    int i;

    if (n >= 0) {
        h->sel.b.menuNum = n + 1;
    } else {
        h->sel.b.menuNum = 0;
    }
    h->anims = 0;
    h->sel.b.mode = 0;
    h->sel.b.menuId = 0;
    h->sel.b.subMenuId = 0;
    i = 0;
    if (o->flags.b.partNum != 0) {
        do {
            SpriteMenuPart *e = o->parts + i;
            SpriteMenuAnim *p = e->anim;
            SpriteMenuPartDef *r = e->def;

            if (p != 0) {
                SpriteMenuKey *q = p->open;

                if (q != 0 && !(r->flags & 4)) {
                    p->t = 0;
                    p->flags.w = (p->flags.w & 0x87FFFFFF) | 0x08000000;
                    p->val = q->v;
                } else {
                    float f = 0.0f;

                    if (q != 0)
                        f = q->v;
                    p->val = f;
                    p->t = 0;
                    p->flags.w = (p->flags.w & 0x87FFFFFF) | 0x08000000;
                }
            } else {
                e->fade = 1.0f;
            }
            i++;
        } while (i < (int)((u32)((volatile SpriteMenuLayer *)o)->flags.w >> 4 & 0x3FF));
    }
}

static void func_000989D0(SpriteMenuObj *);


/* Builds the menu's layers, parts and fade animations from its definition. */
static void func_00096070(SpriteMenuObj *obj, SpriteMenuDef *def)
{
    SpriteMenu *ctx = obj->type != SPRITE_MENU ? 0 : &obj->script.menu;
    SpriteMenuLayerDef *data0 = (SpriteMenuLayerDef *)symValueAgain(def->ref);
    SpriteMenuLayerDef *outer;
    int count = symIndex(def->ref);
    int i = 0;

    ctx->name = iosMallocAlign(obj->heap, 0x40, 0x10);
    iosSPrintf(ctx->name, "%s", def->name);
    ctx->layers = iosMallocAlign(obj->heap, count * sizeof(SpriteMenuLayer), 4);
    ctx->padCallback = 0;
    ctx->update = (void (*)())T_00094740;
    ctx->draw = (void (*)())func_000989D0;
    /* store order: the Original keeps decideLayer last of this group */
    ctx->layerNum = count;
    ctx->selectLayer = -1;
    ctx->buttons = 0;
    ctx->decideMenuId = -1;
    ctx->decideLayer = -1;
    ctx->param = 0;
    if (count > 0) {
        outer = data0;
        do {
            SpriteMenuLayer *e = &ctx->layers[i];
            SpriteMenuPartDef *data = (SpriteMenuPartDef *)symValueAgain(&outer->ref);
            int n = symIndex(&outer->ref);
            int k;
            int m;
            int last = -1;

            e->def = outer;
            e->flags.b.status = 0;
            e->target = 0;
            e->cur = def->alpha;
            e->parts = iosMallocAlign(obj->heap, n * sizeof(SpriteMenuPart), 0x10);
            e->flags.b.partNum = n;
            e->x = def->x;
            e->y = def->y;
            e->z = 0xFFFFFF;
            e->scaleX = def->scaleX;
            e->scaleY = def->scaleY;
            e->rotation = def->rotation;
            e->flags.b.priority = def->priority;
            e->callback = 0;
            e->subCallback = 0;
            e->flags.b.x18 = 0;
            e->flags.b.x19 = 0;
            e->flags.b.selected = 0;
            for (k = 0; k < e->flags.b.partNum; k++) {
                SpriteMenuPart *s = &e->parts[k];
                SpriteMenuPartDef *d = &data[k];

                s->def = d;
                s->tex = 0;
                s->fade = 1.0f;
                s->alpha = d->a;
                s->attr.b.num = 0;
                s->attr.b.numFormat = 1;
                s->attr.b.x28 = 0;
                s->attr.b.soundSwitch = 1;
                for (m = 0; m < e->flags.b.partNum; m++) {
                    SpriteMenuPartDef *o = &data[m];

                    if (o->menuId == d->menuId) {
                        int v = o->subMenuId;

                        if (v != -1 && s->attr.b.num < v + 1)
                            s->attr.b.num = v + 1;
                    }
                }
            }
            for (k = 0; k < e->flags.b.partNum; k++)
                last = func_00092CE8(&obj->heap, e, &e->parts[k], &data[k], last);
            func_00095F38(e, last);
            i++;
            outer++;
        } while (i < ctx->layerNum);
    }
}

/* The same reference with the offset as a bit field, which func_00096530 needs. */
typedef struct {
    unsigned int offset : 18;
    unsigned int index : 12;
} DldRef;

static inline DldSym *dldTable(unsigned int *ref)
{
    int offset = ((DldRef *)ref)->offset;

    return offset != 0 ? *(DldSym **)((char *)ref - offset) : 0;
}

static inline void *dldData(unsigned int *ref)
{
    DldSym *table = dldTable(ref);

    if (table != 0 && table != DldSysUndefSymbol)
        return (void *)table->value;
    return 0;
}

static inline int dldCount(unsigned int *ref)
{
    DldSym *table = dldTable(ref);

    if (table != 0 && table != DldSysUndefSymbol)
        return table->index;
    return 0;
}

/* Size of the menu's work area: 0x77 bytes per layer, 0x4F per part, 0x4B per part with a menu id, and 0x40 for the
 * frame. Clears each part's value on the way. */
static int func_00096530(SpriteMenuDef *file)
{
    SpriteMenuLayerDef *groups;
    int n;
    int total;
    int i;
    void *p;

    p = dldData(file->ref);
    n = dldCount(file->ref);
    total = n * 0x77;
    groups = p;
    for (i = 0; i < n; i++) {
        SpriteMenuPartDef *item = dldData(&groups[i].ref);
        int used = 0;
        int m = dldCount(&groups[i].ref);
        int j;

        total += m * 0x4F;
        for (j = 0; j < m; j++, item++) {
            item->value = 0;
            if (item->menuId >= 0) {
                /* Looked up but not used; the Original still reads both tables. */
                p = dldData(&item->openRef);
                p = dldData(&item->closeRef);
                used++;
            }
        }
        total += used * 0x4B;
    }
    return total + 0x40;
}

SpriteMenu *GetSpriteMenuClass(SpriteMenuObj *p)
{
    if (p->type != SPRITE_MENU) {
        return 0;
    }
    return &p->script.menu;
}

SpriteMenuScript *GetScriptSpriteMenuClass(SpriteMenuObj *p)
{
    if (p->type != SPRITE_MENU) {
        return 0;
    }
    return &p->script;
}

static inline SpriteMenuLayer *layerAt(SpriteMenu *c, int off)
{
    return (SpriteMenuLayer *)((char *)c->layers + off);
}

void SpriteMenuSetPadEventCallback(SpriteMenuObj *o, int i, void (*cb)())
{
    int off = i * sizeof(SpriteMenuLayer);
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;

    layerAt(c, off)->callback = cb;
}

void SpriteSubMenuSetPadEventCallback(SpriteMenuObj *o, int i, void (*cb)())
{
    int off = i * sizeof(SpriteMenuLayer);
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;

    layerAt(c, off)->subCallback = cb;
}

static void func_00098948(SpriteMenuLayer *);

void SpriteMenuSetDispFlag(SpriteMenuObj *o, int i, int disp)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[i];

    if (disp) {
        switch (e->flags.w & 0xF) {
        case 0:
        case 4:
        case 5:
            e->flags.w = (e->flags.w & ~0xF) | 1;
            break;
        }
    } else {
        switch (e->flags.w & 0xF) {
        case 1:
        case 2:
        case 3:
            e->flags.w = (e->flags.w & ~0xF) | 4;
            break;
        }
    }
}

void SpriteMenuSetDispFlagNoFade(SpriteMenuObj *o, int i, int disp)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[i];

    if (disp) {
        switch (e->flags.w & 0xF) {
        case 0:
        case 4:
        case 5:
            e->flags.w = (e->flags.w & ~0xF) | 3;
            func_00098948(e);
            return;
        }
    } else {
        switch (e->flags.w & 0xF) {
        case 1:
        case 2:
        case 3:
            e->flags.w = e->flags.w & ~0xF;
            func_00098948(e);
            break;
        }
    }
}

static inline int getLayerNo(SpriteMenuObj *o, int type, int hash)
{
    SpriteMenu *c = type == SPRITE_MENU ? &o->script.menu : 0;
    int no = -1;
    SpriteMenuLayer *r = 0;
    int i;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == hash) {
            no = i;
            break;
        }
    }
    return no;
}

static inline void setDispFlag(SpriteMenuObj *o, int type, int i, int disp)
{
    register int ne REGPIN("$3") = type ^ SPRITE_MENU;
    SpriteMenu *c;
    register int state REGPIN("$5");
    SpriteMenuLayer *e;

    ASM_BARRIER("" : "+r"(ne));
    c = ne ? 0 : &o->script.menu;
    e = &c->layers[i];
    if (disp) {
        int flags = e->flags.w;

        state = flags & 0xF;
        switch (state) {
        case 0:
        case 4:
        case 5:
            e->flags.w = (flags & ~0xF) | 1;
            return;
        }
    } else {
        int flags = e->flags.w;

        state = flags & 0xF;
        switch (state) {
        case 1:
        case 2:
        case 3:
            e->flags.w = (flags & ~0xF) | 4;
            break;
        }
    }
    ASM_BARRIER("" : : "r"(state));
}

/* SpriteMenuSetDispFlag on the layer SpriteMenuGetLayerNoByHash finds, both inlined. The object type is read once and
 * shared; the empty asm keeps gcc from also sharing the menu address, which the Original computes again. */
void SpriteMenuSetDispFlagByHash(SpriteMenuObj *o_, int hash, int disp)
{
    register SpriteMenuObj *o REGPIN("$4") = o_;
    int type = o->type;
    int no = getLayerNo(o, type, hash);

    ASM_BARRIER("" : "+r"(o));
    setDispFlag(o, type, no, disp);
}

void SpriteMenuSetDispFlagAll(SpriteMenuObj *o, int disp)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = c->layers;
    int i;

    for (i = 0; i < c->layerNum; i++, e++) {
        if (disp) {
            switch (e->flags.b.status) {
            case 0:
            case 4:
            case 5:
                e->flags.b.status = 1;
                func_00098948(e);
                break;
            }
        } else {
            switch (e->flags.b.status) {
            case 1:
            case 2:
            case 3:
                e->flags.b.status = 4;
                func_00098948(e);
                break;
            }
        }
    }
}

/* Shows or hides the parts of a layer that have the menu id. */
void SpriteMenuSetMenuDispFlag(SpriteMenuObj *o, int layer, int id, int disp)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[layer];
    int i;

    for (i = 0; i < e->flags.b.partNum; i++) {
        SpriteMenuPartDef *item = e->parts[i].def;

        if ((item->flags & 2) && item->menuId == id) {
            if (disp) {
                item->flags &= ~0x800;
            } else {
                item->flags |= 0x800;
            }
        }
    }
}

int SpriteMenuGetSpriteMenuClassParam(SpriteMenuObj *p)
{
    SpriteMenu *c = p->type != SPRITE_MENU ? 0 : &p->script.menu;

    return c->param;
}

void SpriteMenuSetLayer(SpriteMenuObj *o, int no)
{
    SpriteMenu *c = getMenu(o);
    SpriteMenuLayer *l = &c->layers[c->selectLayer];

    if (c->selectLayer != no) {
        l->flags.w &= ~0x100000;
        c->selectLayer = no;
        l = &c->layers[no];
        l->flags.w |= 0x100000;
    }
}

void SpriteMenuSetLayerPriority(SpriteMenuObj *p, int i, int v)
{
    SpriteMenu *m = p->type != SPRITE_MENU ? 0 : &p->script.menu;
    SpriteMenuLayer *e = m->layers + i;

    e->flags.b.priority = v;
}

void SpriteMenuSetLayerPriorityAllLayer(SpriteMenuObj *o, int priority)
{
    SpriteMenu *c = getMenu(o);
    int i;

    for (i = 0; i < c->layerNum; i++) {
        SpriteMenuLayer *r = &getMenu(o)->layers[i];

        r->flags.w = (r->flags.w & 0xFFFC3FFF) | ((priority & 0xF) << 14);
    }
}

int SpriteMenuGetLayerStatus(SpriteMenuObj *o, int i)
{
    int off = i * sizeof(SpriteMenuLayer);
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;

    return layerAt(c, off)->flags.w & 0xF;
}

SpriteMenuLayer *SpriteMenuGetLayerByHash(SpriteMenuObj *o, int hash)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *r = 0;
    int i;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == hash)
            break;
    }
    return r;
}

/* Index of the layer whose definition has the name hash, or -1. */
int SpriteMenuGetLayerNoByHash(SpriteMenuObj *o, int hash)
{
    return getLayerNo(o, o->type, hash);
}

extern int MakeStrHashValue(const char *string);

static inline SpriteMenuPart *getPartsParam(SpriteMenuObj *o, int layerHash, int partsHash)
{
    SpriteMenu *c = getMenu(o);
    SpriteMenuLayer *r = 0;
    int i, j;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == layerHash)
            break;
    }
    for (j = 0; j < r->flags.b.partNum; j++) {
        if (r->parts[j].def->hash == partsHash)
            return &r->parts[j];
    }
    return 0;
}

static inline SpriteMenuPartDef *getPartsDef(SpriteMenuObj *o, int layerHash, int partsHash)
{
    SpriteMenuPart *p = getPartsParam(o, layerHash, partsHash);

    return p ? p->def : 0;
}

SpriteMenuPart *SpriteMenuGetPartsParamByHash(SpriteMenuObj *o, int layerHash, int partsHash)
{
    return getPartsParam(o, layerHash, partsHash);
}

SpriteMenuPart *SpriteMenuGetPartsParamByHashStr(SpriteMenuObj *o, const char *layer, const char *parts)
{
    int layerHash = MakeStrHashValue(layer);

    return getPartsParam(o, layerHash, MakeStrHashValue(parts));
}

SpriteMenuPartDef *SpriteMenuGetPartsDefByHash(SpriteMenuObj *o, int layerHash, int partsHash)
{
    return getPartsDef(o, layerHash, partsHash);
}

SpriteMenuPartDef *SpriteMenuGetPartsDefByHashStr(SpriteMenuObj *o, const char *layer, const char *parts)
{
    int layerHash = MakeStrHashValue(layer);

    return getPartsDef(o, layerHash, MakeStrHashValue(parts));
}

int SpriteMenuGetPartsDefValueByHash(SpriteMenuObj *o, int layerHash, int partsHash)
{
    return getPartsDef(o, layerHash, partsHash)->value;
}

int SpriteMenuGetPartsDefValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts)
{
    int layerHash = MakeStrHashValue(layer);

    return getPartsDef(o, layerHash, MakeStrHashValue(parts))->value;
}

void SpriteMenuSetPartsDefValueByHash(SpriteMenuObj *o, int layerHash, int partsHash, int value)
{
    getPartsDef(o, layerHash, partsHash)->value = value;
}

void SpriteMenuSetPartsDefValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int value)
{
    int layerHash = MakeStrHashValue(layer);

    getPartsDef(o, layerHash, MakeStrHashValue(parts))->value = value;
}

void SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(SpriteMenuObj *o, const char *layerName,
                                                          const char *partName, int value)
{
    SpriteMenuLayer *r = 0;
    SpriteMenuPart *p = 0;
    SpriteMenuPartDef *def = 0;
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    int layerHash = MakeStrHashValue(layerName);
    int partHash = MakeStrHashValue(partName);
    int i;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == layerHash)
            break;
    }
    for (i = 0; i < r->flags.b.partNum; i++) {
        p = &r->parts[i];
        if (p->def->hash == partHash)
            break;
    }
    if (p)
        def = p->def;
    if (def)
        def->value = value;
}

void SpriteMenuSetSpriteMenuSoundSwitchByHash(SpriteMenuObj *o, int layerHash, int partsHash, int on)
{
    getPartsParam(o, layerHash, partsHash)->attr.b.soundSwitch = on;
}

void SpriteMenuSetSpriteMenuSoundSwitchByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int on)
{
    int layerHash = MakeStrHashValue(layer);

    getPartsParam(o, layerHash, MakeStrHashValue(parts))->attr.b.soundSwitch = on;
}

int SpriteMenuGetSelectLayer(SpriteMenuObj *p)
{
    SpriteMenu *c = p->type != SPRITE_MENU ? 0 : &p->script.menu;

    return c->selectLayer;
}

int SpriteMenuGetPadEvent(SpriteMenuObj *p)
{
    SpriteMenu *c = p->type != SPRITE_MENU ? 0 : &p->script.menu;

    return c->buttons;
}

/* A layer's y offset on screens shorter than 448 lines. */
int SpriteMenuGetProgressiveOffset(SpriteMenuLayer *layer)
{
    int offset = 0;

    if (getDrawScreenHeight() < 0x1C0) {
        offset = layer->def->progressiveOffset;
    }
    return offset;
}

int SpriteMenuGetMenuIdByPartsId(SpriteMenuObj *o, int menu, int part)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[menu];
    int id;

    if (part > 0 && part < (int)e->flags.b.partNum) {
        id = e->parts[part].def->menuId;
        if (id != -1)
            return id;
    }
    return -1;
}

static inline int getMenuIdByHash(SpriteMenuObj *o, int layerHash, int partHash)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    int id = -1;
    SpriteMenuLayer *r = 0;
    int i;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == layerHash)
            break;
    }
    i = 0;
    if (r->flags.b.partNum) {
        SpriteMenuPart *parts = r->parts;
        SpriteMenuPart *p = parts;
        SpriteMenuPartDef *def = p->def;

        goto test;
    loop:
        i++;
        if (i >= (int)r->flags.b.partNum)
            goto out;
        p = &parts[i];
        def = p->def;
    test:
        if (def->hash != partHash)
            goto loop;
        id = def->menuId;
    }
out:
    return id;
}

int SpriteMenuGetMenuIdByHash(SpriteMenuObj *o, int layerHash, int partHash)
{
    return getMenuIdByHash(o, layerHash, partHash);
}

int SpriteMenuGetMenuIdByHashStr(SpriteMenuObj *o, const char *layerName, const char *partName)
{
    int layerHash = MakeStrHashValue(layerName);

    return getMenuIdByHash(o, layerHash, MakeStrHashValue(partName));
}

static inline int getSelectMenuId(SpriteMenu *menu)
{
    int index = menu->selectLayer;

    if (index != -1) {
        SpriteMenuSelect *bits
            = &((SpriteMenuLayer *)((unsigned int)menu->layers + index * sizeof(SpriteMenuLayer)))->cursor.sel;

        return bits->b.menuId;
    }
    return -1;
}

int SpriteMenuGetSelectMenuIdBySpriteMenuClass(SpriteMenu *menu)
{
    int index = menu->selectLayer;
    SpriteMenuSelect *bits;

    if (index != -1) {
        bits = &((SpriteMenuLayer *)((unsigned int)menu->layers + index * sizeof(SpriteMenuLayer)))->cursor.sel;
        return bits->b.menuId;
    }
    return -1;
}

int SpriteMenuGetSelectMenuId(SpriteMenuObj *p)
{
    return getSelectMenuId(p->type == SPRITE_MENU ? &p->script.menu : 0);
}

void SpriteMenuSetSelectMenuId(SpriteMenuObj *p, int id)
{
    SpriteMenu *m = p->type == SPRITE_MENU ? &p->script.menu : 0;
    int i = m->selectLayer;

    if (i != -1) {
        SpriteMenuLayer *e = m->layers + i;

        e->cursor.sel.b.menuId = id;
    }
}

int SpriteMenuGetSelectSubMenuId(SpriteMenuObj *p)
{
    SpriteMenu *m = p->type == SPRITE_MENU ? &p->script.menu : 0;
    int i = m->selectLayer;

    if (i != -1) {
        SpriteMenuLayer *e = m->layers + i;

        return e->cursor.sel.b.subMenuId;
    }
    return -1;
}

static inline SpriteMenuPart *getSelectParts(SpriteMenuLayer *l)
{
    int i;

    for (i = 0; i < l->flags.b.partNum; i++) {
        if ((l->parts[i].def->flags & 2) && l->parts[i].def->menuId == l->cursor.sel.b.menuId)
            return &l->parts[i];
    }
    return 0;
}

void SpriteMenuSetSelectSubMenuId(SpriteMenuObj *o, int id)
{
    SpriteMenu *c = getMenu(o);
    SpriteMenuLayer *l;
    SpriteMenuPart *p;

    if (c->selectLayer == -1)
        return;
    l = &c->layers[c->selectLayer];
    p = getSelectParts(l);
    if (p == 0)
        return;
    if (p->def->flags & 0x100)
        p->value = id;
    else
        l->cursor.sel.w = (l->cursor.sel.w & 0x801FFFFF) | ((id & 0x3FF) << 21);
}

int SpriteMenuGetSelectMenuMode(SpriteMenuObj *p)
{
    SpriteMenu *m = p->type == SPRITE_MENU ? &p->script.menu : 0;
    int i = m->selectLayer;

    if (i != -1) {
        SpriteMenuLayer *e = m->layers + i;

        return e->cursor.sel.s.mode;
    }
    return -1;
}

void SpriteMenuSetSelectMenuMode(SpriteMenuObj *p, int mode)
{
    SpriteMenu *m = p->type == SPRITE_MENU ? &p->script.menu : 0;
    int i = m->selectLayer;

    if (i != -1) {
        SpriteMenuLayer *e = m->layers + i;

        e->cursor.sel.b.mode = mode;
    }
}

void SpriteMenuSetDefaultSelectMenu(SpriteMenuObj *p, int i, int v)
{
    SpriteMenu *m = p->type != SPRITE_MENU ? 0 : &p->script.menu;
    SpriteMenuLayer *e = m->layers + i;

    e->cursor.sel.b.menuId = v;
}

void SpriteMenuSetSliderValue(SpriteMenuObj *o, int value)
{
    SpriteMenu *c = getMenu(o);
    SpriteMenuLayer *l;
    SpriteMenuPart *p;

    if (c->selectLayer == -1)
        return;
    l = &c->layers[c->selectLayer];
    p = getSelectParts(l);
    if (p == 0)
        return;
    if (p->def->flags & 0x100)
        p->value = value;
    else
        l->cursor.sel.w = (l->cursor.sel.w & 0x801FFFFF) | ((value & 0x3FF) << 21);
}

void SpriteMenuSetSliderValueByHash(SpriteMenuObj *o, int layerHash, int partsHash, int value)
{
    getPartsParam(o, layerHash, partsHash)->value = value;
}

void SpriteMenuSetSliderValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int value)
{
    int layerHash = MakeStrHashValue(layer);

    getPartsParam(o, layerHash, MakeStrHashValue(parts))->value = value;
}

void SpriteMenuSetCheckBoxByPartsId(SpriteMenuObj *o, int id, int idx, unsigned int val)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[id];

    if (idx > 0 && idx < (int)e->flags.b.partNum) {
        SpriteMenuPartDef *p = e->parts[idx].def;

        if (val < 2)
            p->value = val;
    }
}

int SpriteMenuSetCheckBoxByHash(SpriteMenuObj *o, int layerHash, int partHash, unsigned int value)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    int idx = -1;
    SpriteMenuLayer *r = 0;
    SpriteMenuPart *p = 0;
    int i;

    for (i = 0; i < c->layerNum; i++) {
        r = &c->layers[i];
        if (r->def->hash == layerHash)
            break;
    }
    for (i = 0; i < r->flags.b.partNum; i++) {
        p = &r->parts[i];
        if (p->def->hash == partHash) {
            idx = i;
            if (value < 2)
                p->def->value = value;
            break;
        }
    }
    return idx;
}

void SpriteMenuSetNumPartsFormatByHash(SpriteMenuObj *o, int layerHash, int partsHash, int format)
{
    getPartsParam(o, layerHash, partsHash)->attr.b.numFormat = format;
}

void SpriteMenuSetNumPartsFormatByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int format)
{
    int layerHash = MakeStrHashValue(layer);

    getPartsParam(o, layerHash, MakeStrHashValue(parts))->attr.b.numFormat = format;
}

/* The 1st argument is unused. */
void SpriteMenuSetNumPartsFormatByPartsParam(SpriteMenuObj *o, SpriteMenuPart *p, u8 f)
{
    p->attr.w = (p->attr.w & 0xF00FFFFF) | (f << 20);
}

void SpriteMenuSetAnimParam(SpriteMenuAnim *anim, int no, int loop, int force, float t)
{
    int old;
    unsigned int flags;

    if (anim != 0 && ((flags = anim->flags.w, old = (flags >> 27) & 0xF, old == 0) || force != 0)) {
        if (old != no) {
            anim->t = t;
        }
        anim->flags.w = (((flags & 0x87FFFFFF) | ((no & 0xF) << 27)) & 0x7FFFFFFF) | (loop << 31);
    }
}

int SpriteMenuIsFadeCheckAllLayer(SpriteMenuObj *object)
{
    SpriteMenu *menu = getMenu(object);
    int i;

    for (i = 0; i < menu->layerNum; i++) {
        if (SpriteMenuIsFadeCheckLayer(object, i))
            return 1;
    }
    return 0;
}

int SpriteMenuIsFadeCheckLayer(SpriteMenuObj *o, int i)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;

    return fadeCheck(c, i);
}

float SpriteMenuGetFadeByLayer(SpriteMenuObj *o, int i)
{
    SpriteMenu *c = o->type == SPRITE_MENU ? &o->script.menu : 0;
    SpriteMenuLayer *e = &c->layers[i];

    return *startOf(e, e->def->type);
}

extern void flushScriptObj(SpriteMenuObj *);
extern void flushScriptObjImmediate(void);

void DeleteScriptSpriteMenuObj(SpriteMenuObj *p)
{
    SpriteMenuScript *m = p->type != SPRITE_MENU ? 0 : &p->script;
    void (*f)(SpriteMenuObj *);

    flushScriptObj(p);
    f = m->menu.deleteFunc;
    if (f != 0)
        f(p);
}

extern int GetScriptObjWorkSize(int *);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void initScriptObj(void *, void *, void *);
#ifdef TARGET_PC
static void func_00098A70(void *obj);
#else
static void func_00098A70(void);
#endif

SpriteMenuObj *CreateScriptSpriteMenuObj(void *heap, int extra, SpriteMenuDef *def)
{
    int *script = def->script;
    int work = func_00096530(def);
    int scriptWork = GetScriptObjWorkSize(script);
    SpriteMenuObj *obj = _isysCreateObj(heap, SPRITE_MENU, 0xD0, extra + work + scriptWork,
                                        (int)DeleteScriptSpriteMenuObj, 16);

    if (obj) {
        SpriteMenuScript *cls;

        isysSetObjImmediateDeleteFunc(obj, (int)func_00098A70);
        initScriptObj(obj, script, obj->heap);
        func_00096070(obj, def);
        cls = obj->type != SPRITE_MENU ? 0 : &obj->script;
        cls->menu.deleteFunc = def->deleteFunc;
    }
    return obj;
}

extern signed char *MenuControlButtonContext_control_america;

void setDefaultMenuControlButton(void)
{
    D_00136E78 = MenuControlButtonContext_control_america;
}

static inline int padBit(int key)
{
    return 1 << key;
}

/* 1 for decide, -1 for cancel, 0 otherwise. */
int spriteMenuCheckSelectPushPad(void)
{
    signed char *keys = D_00136E78;
    int trigger = padManagerData.held;

    return (trigger & padBit(keys[0])) ? 1 : (trigger & padBit(keys[1])) ? -1 : 0;
}

extern void mcGetCompleteTimeAttack(int *, int *);

int spriteMenuObjPadChangeHorse(void)
{
    int normal, hard;

    mcGetCompleteTimeAttack(&normal, &hard);
    if (hard != 0 && normal != 0 && (padManagerData.pad0[0] & padBit(D_00136E78[11])))
        return 1;
    if ((hard != 0 || normal != 0) && (padManagerData.pad0[0] & padBit(D_00136E78[12])))
        return 2;
    return 0;
}

static void func_00098948(SpriteMenuLayer *o)
{
    startFade(o);
}

/* The menu object's draw. */
static void func_000989D0(SpriteMenuObj *p)
{
    SpriteMenu *s = 0;
    int i;

    if (p->type == SPRITE_MENU)
        s = &p->script.menu;
    for (i = 0; i < s->layerNum; i++) {
        SpriteMenuLayer *item = &s->layers[i];

        if (item->flags.w & 0xF)
            func_00095C08(p, item, 1.0f);
    }
}

#ifdef TARGET_PC
static void func_00098A70(void *obj)
#else
static void func_00098A70(void)
#endif
{
#ifdef TARGET_PC
    ((void (*)(void *))flushScriptObjImmediate)(obj);
#else
    flushScriptObjImmediate();
#endif
}
