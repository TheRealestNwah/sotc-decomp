/* Needs -fno-strict-aliasing.
 * Runs the fade of every entry of a group's items: starts it (1), eases the shown value to the target (2), or follows
 * the open (3) or close (4) key curve. */
typedef struct {
    float t;
    float v;
} Key;

typedef struct {
    Key *open;
    Key *close;
    unsigned int openNum : 9;
    unsigned int closeNum : 9;
    unsigned int prio : 9;
    unsigned int anim : 4;
    unsigned int loop : 1;
    float t;
    float val;
} Ctl;

typedef struct {
    int lo : 9;
    unsigned mode : 2;
    int f1 : 10;
    int f2 : 10;
    unsigned top : 1;
} CfgBits;

typedef struct {
    int pad;
    CfgBits b;
} Cfg;

struct Ent;
typedef struct {
    int pad0[4];
    int flags;
    int f14;
    int f18;
    char pad1C[0x64 - 0x1C];
    void (*update)(struct Ent *, Cfg *);
} Obj2;

typedef struct Ent {
    Obj2 *o;
    Ctl *t;
    int pad8[2];
    float cur;
    int pad14[2];
} Ent;

typedef struct {
    int has;
    Ent *ents;
    unsigned kind : 4;
    unsigned cnt : 10;
    unsigned rest : 18;
    char padC[0x34 - 0xC];
    Cfg sub;
    char pad3C[0x44 - 0x3C];
} Item;

typedef struct {
    int pad0;
    Item *items;
    int count;
} Group;

extern float func_00093138(Ctl *c, Key *k, int n, int unused);

/* Moves the shown value one step of 0.05 towards the target. */
static inline void ease(Ent *e, Obj2 *o, Ctl *t)
{
    if (o->flags & 2) {
        float d = e->cur - t->val;

        if (d < 0.0f ? d > -0.05f : d < 0.05f)
            e->cur = t->val;
        else
            e->cur += t->val - e->cur < 0.0f ? -0.05f : t->val - e->cur > 0.0f ? 0.05f : 0.0f;
    } else {
        e->cur = t->val;
    }
}

static void func_00093278(Group *g, float dt)
{
    int i;
    int j;

    for (i = 0; i < g->count; i++) {
        Item *it = &g->items[i];
        Cfg *c = &it->sub;

        for (j = 0; j < it->cnt; j++) {
            Ent *e = &it->ents[j];
            Obj2 *o = e->o;
            Ctl *t = e->t;

            if (t == 0)
                continue;
            if (o->update != 0)
                o->update(e, c);
            switch (t->anim) {
            case 0:
                break;
            case 1:
                if (o->flags & 2) {
                    if (o->f18 == -1)
                        t->val = c->b.f1 == o->f14 ? 1.0f : (t->open != 0 ? t->open->v : 0.0f);
                    else
                        t->val = c->b.f2 == o->f18 ? 1.0f : (t->open != 0 ? t->open->v : 0.0f);
                }
                t->t = 0.0f;
                t->anim = 2;
            case 2:
                /* ease, open-coded: each way of reaching the target ends the fade */
                if (o->flags & 2) {
                    float d = e->cur - t->val;

                    if (d < 0.0f ? d > -0.05f : d < 0.05f) {
                        e->cur = t->val;
                        t->anim = 0;
                    } else {
                        e->cur += t->val - e->cur < 0.0f ? -0.05f : t->val - e->cur > 0.0f ? 0.05f : 0.0f;
                    }
                } else {
                    e->cur = t->val;
                    t->anim = 0;
                }
                break;
            case 3:
                func_00093138(t, t->open, t->openNum, 0);
                ease(e, o, t);
                t->t += dt;
                break;
            case 4:
                func_00093138(t, t->close, t->closeNum, 0);
                ease(e, o, t);
                t->t += dt;
                break;
            }
        }
    }
}
