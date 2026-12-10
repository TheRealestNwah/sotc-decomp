typedef struct FadeA {
    struct FadeA *parent;
    int pad4;
    int flags;
    float start0;
    float pos;
    float rate;
    float time;
    float start1;
    float start2;
} FadeA;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);

static inline float *startOf(FadeA *f, int dir)
{
    switch (dir) {
    case 1:
        return &f->start2;
    case 2:
        return &f->start1;
    case 3:
        return &f->start1;
    case 4:
        return &f->start2;
    default:
        return &f->start0;
    }
}


/* Defined before func_00098948: as an extern prototype gcc fills its first case branch as beql. */
static void func_00093880(FadeA *f, unsigned int dir)
{
    FadeA *parent;
    int kind;
    float rate;
    kind = f->flags & 0xF;

    if (kind == 1) {
        switch (dir) {
        case 0:
            f->pos = 1.0f;
            break;
        case 1:
            f->pos = 0.0f;
            break;
        case 2:
            f->pos = 0.0f;
            break;
        case 3:
            f->pos = 0.0f;
            break;
        case 4:
            f->pos = 0.0f;
            break;
        }
    } else if (kind == 4) {
        switch (dir) {
        case 0:
            f->pos = 0.0f;
            break;
        case 1:
            f->pos = -getDrawScreenHeight();
            break;
        case 2:
            f->pos = -getDrawScreenWidth();
            break;
        case 3:
            f->pos = getDrawScreenWidth();
            break;
        case 4:
            f->pos = getDrawScreenHeight();
            break;
        }
    }
    parent = f->parent;
    if (parent->pos <= 0.0f)
    parent = f->parent;
    if (parent->pos <= 0.0f) {
        f->rate = (f->pos - *startOf(f, dir)) * 5.0f;
    } else {
        f->rate = (f->pos - *startOf(f, dir)) / f->parent->pos;
    }
    f->time = parent->rate;
}

typedef struct { int *p; int pad; unsigned int state : 4; } ObjA;

static void func_00098948(ObjA *o)
{
    switch (o->state) {
    case 1:
        func_00093880((FadeA *)o, o->p[3]);
        o->state = 2;
        break;
    case 4:
        func_00093880((FadeA *)o, o->p[3]);
        o->state = 5;
        break;
    }
}

typedef struct ObjB {
    int pad0[3];
    int type;
} ObjB;

typedef struct FadeB {
    ObjB *obj;
    int pad4;
    unsigned int flags;
    float cur;
    float target;
    float speed;
    float timer;
    float v1C;
    float v20;
} FadeB;

extern float rintf(float);

static void func_00093B38(FadeB *s, float dt)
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
    switch (s->obj->type) {
    case 1:
        p = &s->v20;
        break;
    case 2:
        p = &s->v1C;
        break;
    case 3:
        p = &s->v1C;
        break;
    case 4:
        p = &s->v20;
        break;
    default:
        p = &s->cur;
        break;
    }
    d = s->target - *p;
    step = s->speed * dt;
    if (s->obj->type != 0) {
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
            s->flags &= ~0xF;
        } else {
            s->flags = (s->flags & ~0xF) | 3;
        }
    }
}

/* Fade-group tick (func_00093CD0) lives here with its static callees func_00093880 and func_00093B38: with their bodies in the same file, the inlined state checks get the Original's branch-likely form. */
typedef struct { int *p; int pad; unsigned int state : 4; char pad2[0x38]; } FadeObj;
typedef struct { int pad0; FadeObj *items; int count; } FadeGroup;


static inline void start(FadeObj *o)
{
    switch (o->state) {
    case 1:
        func_00093880((void *)o, o->p[3]);
        o->state = 2;
        break;
    case 4:
        func_00093880((void *)o, o->p[3]);
        o->state = 5;
        break;
    }
}

static void func_00093CD0(FadeGroup *g, float dt)
{
    int i;
    for (i = 0; i < g->count; i++) {
        FadeObj *o = (FadeObj *)((char *)g->items + i * 0x44);
        switch (o->state) {
        case 0:
            break;
        case 1:
            start(o);
            break;
        case 2:
            func_00093B38((void *)o, dt);
            break;
        case 3:
            break;
        case 4:
            start(o);
            break;
        case 5:
            func_00093B38((void *)o, dt);
            break;
        }
    }
}
