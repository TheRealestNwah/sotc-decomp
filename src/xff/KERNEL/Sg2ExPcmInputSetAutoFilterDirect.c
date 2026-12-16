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
} PcmChannel;

typedef struct {
    PcmChannel ch[2];
    char pad188[0x1D4 - 0x188];
} PcmInput;

extern int DIntr(void);
extern int EIntr(void);
extern PcmInput B_000E251C[];
extern void func_0002E728(PcmChannel *in, int ch, int arg1, int arg2, float f0, float f1);

#ifdef NONMATCHING
/*
 * Parked: 3 differing words, try_compilers -O2 -G0 (6 before). base is copied to b0
 * before the stores so g can be pinned to $s0, the callback argument is computed before
 * the stores (the test through a 64-bit temp, from the permuter), and -1 is a variable
 * pinned to $v1. Left: the xor for the callback test and `daddu s0,t1` / `li v1,-1`
 * are scheduled differently.
 */

void Sg2ExPcmInputSetAutoFilterDirect(unsigned int port, int ch, int arg1, int arg2, float f0, float f1) {
    unsigned long long t;
    PcmChannel *base;
    register int intr __asm__("$17");

    if (port >= 4) {
        return;
    }
    base = B_000E251C[port].ch;
    intr = DIntr();
    {
        PcmChannel *b0;
        int cb;
        register int m1 __asm__("$3");
        int off = ch * sizeof(PcmChannel);
        register int foff __asm__("$8") = off + 0x30;
        register Filter *fp __asm__("$9") = (Filter *)((char *)base + foff);
        register Filter *g __asm__("$16");
        __asm__("" : "+r"(fp));
        {
            register int x __asm__("$3") = -1000;
            x ^= arg2;
            cb = (t = x) ? arg2 : 0;
        }
        __asm__("" : "+r"(cb));
        b0 = base;
        g = fp;
        __asm__("" : "+r"(g));
        m1 = -1;
        ((PcmChannel *)((char *)b0 + ch * sizeof(PcmChannel)))->filter.a = 0;
        fp->b = m1;
        g->d = 0;
        func_0002E728(b0, ch, arg1, cb, f0, f1);
    }

    if (intr) {
        EIntr();
    }
}
#endif
