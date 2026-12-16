#include "kernel/sg2sep.h"

extern int B_000DE320;
extern unsigned char B_000DE220[];
extern int B_000DE210;
extern int B_000DE214;
extern unsigned char B_000DE110[];
extern void (*D_00041430[])(Sep *);
/* The soft-double libcalls are called with 64-bit integer types: gcc 2.96 never puts a
   DFmode argument move in a call delay slot, and the Original fills them. */
extern long __floatdidf(long);
extern long dpadd(long, long);
extern int dpcmp(long, long);
extern int DIntr(void);
extern int EIntr(void);
extern int Sg2ModCheckSndOn(int);
extern void Sg2ModMidiout(int, int, unsigned char *);

/* The do { } while (0) around the time update and the event loop (found by the
   permuter) fixes the &sep->ptr base order before the dpadd call. The skip test as an
   if/else with the reset in the else arm gives the Original's bnel shape, and an empty
   asm after B_000DE210 = 0 keeps the loop setup order. The remaining empty asms only
   add sched1 dependencies: the "+m" after the dpadd store puts the sd before the
   D_00041430 lo_sum, and the two "=m" asms before the loop place the B_000DE214 and
   B_000DE110 luis ahead of the loop counter, with mod pinned to $21 and kept live. */
void Sg2SepTickProc(void)
{
    long t;
    register int *mod __asm__("$21");
    int i;
    unsigned long v;
    int enabled;
    int j;
    Sep *sep;

    enabled = DIntr();
    sep = B_000DD700;
    for (i = 31; i >= 0; i--, sep++) {
        if (sep->status == 2) {
            if (Sg2ModCheckSndOn(sep->mod) == 0)
                sep->status = 0;
        }
    }
    B_000DE320 = 0;
    sep = B_000DD700;
    mod = &sep->mod;
    __asm__("" : "=m"(B_000DE214) : "r"(mod));
    __asm__("" : "=m"(B_000DE110[0]));
    for (i = 31; i >= 0; i--, mod += 0x14, sep++) {
        if (sep->status != 1)
            continue;
        B_000DE214 = 0;
        B_000DE210 = 0;
        __asm__ volatile("");
        do {
            sep->time.l = dpadd(sep->time.l, sep->tick.l);
            __asm__("" : "+m"(sep->time.l));
            while (dpcmp(sep->time.l, sep->count.l) >= 0) {
                if ((signed char)*sep->ptr < 0)
                    sep->cmd = *sep->ptr++;
                D_00041430[sep->cmd >> 4](sep);
                if (sep->status == 2)
                    break;
                if (!sep->skip) {
                    v = 0;
                    do {
                        v = (v << 7) + (*sep->ptr & 0x7F);
                    } while (*sep->ptr++ & 0x80);
                    if ((long)v >= 0) {
                        t = __floatdidf(v);
                    } else {
                        t = __floatdidf((v & 1) | (v >> 1));
                        t = dpadd(t, t);
                    }
                    { SepTime u; u.l = t; sep->count.d = u.d; }
                } else {
                    sep->skip = 0;
                    continue;
                }
                sep->time.d = 0;
            }
        } while (0);
        if (B_000DE210 != 0)
            Sg2ModMidiout(*mod, B_000DE210, B_000DE110);
    }
    if (B_000DE320 != 0) {
        for (j = 0; j < B_000DE320; j += B_000DE220[j + 1] + 2)
            Sg2ModMidiout(B_000DE220[j], B_000DE220[j + 1], &B_000DE220[j + 2]);
        __asm__("" : : "r"(mod));
        B_000DE320 = 0;
    }
    if (enabled)
        EIntr();
}

extern int B_000DE100;
extern void *memset(void *, int, unsigned int);
extern int Sg2CtrlEntryTickProcById(int, void (*)(void));

int Sg2SepInit(void)
{
    char *base = (char *)B_000DD700;
    int *p = (int *)(base + 0x10);
    register int n __asm__("$17");
    register int off __asm__("$18") = 0;
    register int m1 __asm__("$19") = -1;

    for (n = 31; n >= 0; n--) {
        memset((char *)(off + (int)base), 0, sizeof(Sep));
        off += sizeof(Sep);
        p[-4] = 0;
        p[1] = m1;
        p[2] = m1;
        p[-1] = m1;
        p += sizeof(Sep) / 4;
    }
    B_000DE100 = 1;
    Sg2CtrlEntryTickProcById(1, Sg2SepTickProc);
    return 0;
}
