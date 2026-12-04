typedef struct {
    char pad0[8];
    short *buf;
    char padC[4];
    int size;
    char pad14[4];
    int pos;
    char pad1C[0x1A4 - 0x1C];
    short *buf2;
    int size2;
    int pos2;
} StrmA;

extern void (*B_000E2C68)(int, short *, short *, int);

static void func_0002E5A0(StrmA *s, int n)
{
    register void (*f)(int, short *, short *, int) asm("$2") = B_000E2C68;

    f(0, s->buf + s->pos, s->buf2 + s->pos2, n * 2);
    s->pos += n;
    s->pos %= s->size;
    s->pos2 += n;
    s->pos2 %= s->size2;
}

typedef struct {
    int x0;
    char pad4[4];
    int x8;
    float xC;
    float x10;
    float x14;
    float x18;
    int x1C;
    int x20;
    char pad24[4];
    int x28;
    int x2C;
    int x30;
} AutoFilterState;

typedef struct {
    char pad0[0x14];
    AutoFilterState st;
    char iir0[0x48];
    char iir1[0x34];
} AutoFilter;

extern int DIntr(void);
extern void EIntr(void);
extern void IirInit(void *);
extern void IirParam(void *, float, float, int);

/* Resets auto filter idx in table and its two IIR filters. */
static void func_0002E640(AutoFilter *table, int idx)
{
    AutoFilter *a = &table[idx];
    float zero = 0.0f;
    int intr = DIntr();
    AutoFilterState *s = &a->st;

    s->x20 = -1;
    s->x0 = 0;
    s->x8 = 0;
    s->x18 = zero;
    s->x14 = zero;
    s->x10 = zero;
    s->xC = zero;
    s->x1C = 0;
    s->x28 = 0;
    s->x2C = 0;
    s->x30 = 0;
    IirInit(a->iir0);
    IirInit(a->iir1);
    IirParam(a->iir0, zero, zero, 1);
    IirParam(a->iir1, zero, zero, 1);
    if (intr)
        EIntr();
}
