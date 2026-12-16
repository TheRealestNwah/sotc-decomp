typedef struct {
    int a;
    int b;
    int c;
    int d;
} Filter;

typedef struct {
    char pad0[0x30];
    Filter filter;
    char pad40[0xC4 - 0x40];
} PcmOutput;

extern int DIntr(void);
extern int EIntr(void);
extern PcmOutput B_000E2368[];
extern void func_0002E728(PcmOutput *out, int ch, int arg1, int arg2, float f0, float f1);

/*
 * The inline's parameter copy is pinned to $a0 and the filter pointer to $a1,
 * reproducing the original's `daddu $a0, $a1` copy.
 */
static inline void filterReset(Filter *f)
{
    register Filter *g __asm__("$4") = f;
    __asm__("" : "+r"(g));
    f->b = -1;
    g->d = 0;
}

/*
 * The empty "+r" asm on base after DIntr makes CSE forget that base is a symbol
 * constant, so base + foff keeps base first like the Original; the filter.a store is
 * then written offset-first. Its unused input t = ch * 3 (the first step of the multiply) delays the
 * asm by one tick so it doesn't push the -1 constant down in sched2.
 */
void Sg2ExPcmOutputSetAutoFilterDirect(int ch, int arg1, int arg2, float f0, float f1)
{
    PcmOutput *base = B_000E2368;
    int intr = DIntr();

    {
        int t = ch * 3; int off; register int foff __asm__("$4"); register Filter *fp __asm__("$5");
        __asm__("" : "+r"(base) : "r"(t)); off = ch * sizeof(PcmOutput);
        foff = off + 0x30;
        fp = (Filter *)((char *)base + foff);
        ((PcmOutput *)(off + (int)base))->filter.a = 0;
        filterReset(fp);
    }
    if (intr) {
        EIntr();
    }
    func_0002E728(base, ch, arg1, arg2 != -1000 ? arg2 : 0, f0, f1);
}
