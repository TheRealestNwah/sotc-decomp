/* Advances a character's motion frame (calcFrame), then requests the pending motion (request) through
   func_00053F80 / func_00054F18 and copies the work block back. The register pins, the asm that orders
   the f0 store before the pair's a, and the separate entry test reproduce the Original's schedule. */
typedef struct {
    char pad0[0x3C];
    float f3C;
    float f40;
    char pad44[0x50 - 0x44];
    char f50[0xC];
    int i5C;
} Mot;

typedef struct {
    Mot *mot;
    int f4;
    float f8;
    float fC;
    int f10;
    int f14;
    float f18;
    float f1C;
    int i20;
    int f24;
    float f28;
    int f2C;
    int f30, f34, f38, f3C;
} MotWork;

typedef struct {
    int a, b;
} Pair;

typedef struct {
    char pad0[0x1C0];
    MotWork w;
    char pad200[0x362 - 0x200];
    char b362;
    char pad363[0x374 - 0x363];
    float f374;
    char pad378[0x430 - 0x378];
    int i430;
    float f434;
    char pad438[0x524 - 0x438];
    float f524;
    char pad528[0x6B0 - 0x528];
    float f6B0;
    char pad6B4[0xC40 - 0x6B4];
    char bC40;
    char padC41[3];
    Pair pC44;
    char padC4C[0x10CC - 0xC4C];
    float f10CC;
} Cls;

typedef struct {
    int f0, f4, f8;
} MotReq;

extern Cls *GetCharacterClass(int);
extern int GetMotionFrame(float *, float *, void *, float, float);
extern int func_00053F80(MotReq *, Cls *, MotWork *, Mot *);
extern void func_00054F18(MotReq *, Cls *, MotWork *, Mot *);

static inline void calcFrame(Cls *c, MotWork *w, float dt)
{
    MotWork *ws = &c->w;
    if (ws->mot != 0) {
        float s, r;
        Mot *m = ws->mot;
        void *mf = m->f50;
        if (c->b362 && c->f10CC > m->f40)
            s = m->f3C;
        else
            s = 1.0f;
        r = (float)m->i5C * c->f374 * ws->f1C * c->f524 * s * ws->f28;
        c->f6B0 = r * (1.0f / 30.0f);
        w->fC = ws->f8;
        w->i20 = GetMotionFrame(&w->f8, &w->f18, mf, r, dt);
    } else {
        w->i20 = 1;
    }
}

static inline void request(MotReq *req, Cls *c, MotWork *w)
{
    Pair list[1];
    Pair *p;
    Mot *cur;
    int n, hit;
    register int i asm("$20");

    n = c->bC40 != 0;
    {
        register int a asm("$4") = c->pC44.a;
        register int b asm("$3") = c->pC44.b;
        int f = n ? a : 0;

        __asm__("" : "+r"(a) : "r"(f));
        req->f0 = f;
        list[0].b = b;
        list[0].a = a;
    }
    req->f8 = 0;
    cur = w->mot;
    hit = 0;
    if (n != 0) {
        int z = 0;
        int go = z < n;

        i = 0;
        if (go) {
            p = list;
            do {
                int r;

                {
                    register int a asm("$8") = p->a;
                    int b = p->b;

                    req->f0 = a;
                    req->f4 = b;
                }
                p++;
                r = func_00053F80(req, c, w, cur);
                if (r < 0)
                    return;
                if (r)
                    hit = 1;
                i++;
            } while (i < n);
        }
    }
    if (!hit)
        func_00054F18(req, c, w, cur);
}

static void func_00056780(MotReq *req, int id, float dt)
{
    Cls *c = GetCharacterClass(id);
    MotWork *ws = &c->w;
    MotWork w = *ws;

    if (c->bC40) {
        if (c->pC44.a != c->i430) {
            c->i430 = c->pC44.a;
            c->f434 = w.f18;
        }
    } else {
        c->i430 = 0;
    }
    calcFrame(c, &w, dt);
    request(req, c, &w);
    *ws = w;
    c->bC40 = 0;
}
