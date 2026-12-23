/* Sets up a model's display class: the two light/matrix packet blocks, the flags gathered from the
 * model's elements, the draw layers they use and the cleared draw state. */
typedef struct {
    unsigned long a : 9;
    unsigned int cnt : 15;
    unsigned long b : 40;
} LF;
typedef struct {
    unsigned long tag;
    int t8, tC;
    char light[0x40];
    char light2[0x40];
    char mtx[0x40];
    float v0[4];
    float v1[4];
    int g0, g4, g8, gC;
    unsigned int n;
    int pad[3];
} Blk;
typedef struct {
    int a2;
    int p4, p8;
    Blk *cur;
    Blk b[2];
    int z[3];
    int z3;
    int z40, z44, z48, z4C;
    float f;
    unsigned char c;
    unsigned long k : 3;
    int l;
    int pad5c;
    union {
        unsigned long x;
        struct {
            unsigned long f0 : 1;
            unsigned char f1 : 1, f2 : 1;
            unsigned long f3 : 1, f4 : 1, f5 : 1, f6 : 1, f7 : 1, f8 : 1, f9 : 1, f10 : 1;
        } s;
    } fl;
    int pad268[2];
    unsigned int q[4] __attribute__((aligned(16)));
} Disp;
typedef unsigned int u128 __attribute__((mode(TI)));
typedef struct {
    char pad[0x18];
    union {
        unsigned long x;
        struct {
            unsigned long l0 : 4;
            unsigned char b4 : 1;
            unsigned long l5 : 4;
            unsigned long b9 : 1;
            unsigned long l10 : 2;
            unsigned char b12 : 1;
            unsigned long b13 : 1;
            unsigned long l14 : 11;
            unsigned long b25 : 1;
        } s;
    } u;
    char pad20[0x120 - 0x20];
} Elem;
typedef struct {
    char pad[0x14];
    int *p14;
    LF lf;
    u128 w20;
    char pad30[0x20];
    Elem *e;
    unsigned int n;
} Model;

extern void setLight(void *, void *);
extern void iosUnitMatrix(void *);
extern float *getSpecularity(void);
extern int modelGetDlLayer(Model *, char *, int);

static inline unsigned long elemFlags(Elem *e, unsigned long m) { return e->u.x & m; }

void modelInitDispModelClass(int unused, Disp *d, int a2, Model *m, int c)
{
    Blk *b0, *b1;
    float s, one;
    unsigned int i;
    int i1;
    int j;
    int k8, kC, kg;
    unsigned long kt;

    int *p = m->p14;
    d->a2 = a2;
    m->lf.cnt++;
    if (p) {
        d->p4 = p[0];
        d->p8 = p[1];
    } else {
        d->p4 = 0;
        d->p8 = 0;
    }
    kt = 0x2000000F;
    k8 = 0x1000101;
    kC = 0x6C0E03D8;
    b0 = &d->b[0];
    d->cur = b0;
    b0->tag = ((unsigned long)d->b[0].n << 32) | kt;
    b0->t8 = k8;
    b0->tC = kC;
    setLight(b0->light2, b0->light);
    iosUnitMatrix(b0->mtx);
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->b[0].v0));
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->b[0].v1));
    kg = 0x14000008;
    one = 1.0f;
    s = *getSpecularity();
    b0->v0[2] = s;
    b0->v0[1] = s;
    b0->v0[3] = one;
    b0->g0 = kg;
    b0->g4 = 0;
    b0->g8 = 0;
    b0->gC = 0;
    b1 = &d->b[1];
    b1->tag = ((unsigned long)d->b[1].n << 32) | kt;
    b1->t8 = k8;
    b1->tC = kC;
    setLight(b1->light2, b1->light);
    iosUnitMatrix(b1->mtx);
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->b[1].v0));
    asm volatile("sqc2 $vf0, 0(%0)" : : "r"(d->b[1].v1));
    s = *getSpecularity();
    b1->v0[2] = s;
    b1->v0[1] = s;
    b1->v0[3] = one;
    b1->g0 = kg;
    b1->g4 = 0;
    b1->g8 = 0;
    b1->gC = 0;
    d->fl.s.f1 = 0;
    d->fl.s.f2 = 0;
    d->fl.s.f3 = 0;
    for (i1 = 0; i1 < m->n; i1++) {
        Elem *e = &m->e[i1];
        d->fl.s.f1 = d->fl.s.f1 | e->u.s.b4;
        d->fl.s.f2 = d->fl.s.f2 | e->u.s.b12;
    }
    d->l = 0;
    for (i = 0; i < m->n; i++) {
        Elem *e = &m->e[i];
        for (j = 0; j < 2; j++)
            d->l |= 1 << modelGetDlLayer(m, (char *)e, j);
        if ((int)(e->u.x >> 25) & 1)
            d->l |= 0x4000;
        else if (elemFlags(e, 0x2200) == 0x2200)
            d->l |= 0x8200;
    }
    d->c = c;
    d->fl.s.f4 = 0;
    d->fl.s.f5 = 0;
    d->fl.s.f6 = 0;
    d->fl.s.f7 = 0;
    d->fl.s.f8 = 0;
    d->fl.s.f9 = 0;
    d->fl.s.f10 = 0;
    d->k = 2;
    d->f = 1.0f;
    d->z44 = 0;
    d->z48 = 0;
    d->z4C = 0;
    for (i1 = 0; i1 < 3; i1++)
        d->z[i1] = 0;
    *(u128 *)d->q = m->w20;
}
