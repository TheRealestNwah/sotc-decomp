/* KERNEL Sg2 sequences: MIDI output, the tick that plays them and their events. */
#include "port.h"
#include "kernel/sg2sep.h"

extern int B_000DE100;
extern unsigned char B_000DE110[];
extern int B_000DE210;
extern int B_000DE214;
extern unsigned char B_000DE220[];
extern int B_000DE320;
extern int D_00041470;
extern int D_00041474;
extern int D_00041478;
extern void (*D_00041430[])(Sep *);
extern EE_LONG dpadd(EE_LONG, EE_LONG);
extern int dpcmp(EE_LONG, EE_LONG);
/* The soft-double libcalls are called with 64-bit integer types: gcc 2.96 never puts a
   DFmode argument move in a call delay slot, and the Original fills them. */
extern EE_LONG __floatdidf(EE_LONG);
extern int DIntr(void);
extern int EIntr(void);
extern int Sg2ModCheckSndOn(int);
extern void Sg2ModMidiout(int, int, unsigned char *);
extern void *memset(void *, int, unsigned int);
extern int Sg2CtrlEntryTickProcById(int, void (*)(void));
extern int vab_check_alive(int);
extern int vab_set_semastervol(int, int);
extern int Sg2ModSetParam(int, int, int, int);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int sprintf(char *, const char *, ...);

int Sg2SepMidiOut(unsigned int id, int n, unsigned char *data)
{
    int status;
    int i;
    unsigned char *p;

    if (id < 32) {
        status = B_000DD700[id].status;
        if (status == 0 || status == 2) {
            return -1;
        }
        B_000DE220[B_000DE320++] = B_000DD700[id].mod;
        B_000DE220[B_000DE320++] = n;
        p = data;
        i = n;
        while (i != 0) {
            B_000DE220[B_000DE320++] = *p++;
            i--;
        }
    }
    return 0;
}

int Sg2SepMasterVol(int vab, int volume)
{
    int i;
    Sep *sep;
    if (!vab_check_alive(vab)) {
        return -1;
    }
    vab_set_semastervol(vab, volume);
    sep = B_000DD700;
    for (i = 31; i >= 0; i--, sep++) {
        if (sep->vab == vab) {
            Sg2ModSetParam(sep->mod, 2, volume, 0);
        }
    }
    return volume;
}

/* The do { } while (0) around the time update and the event loop (found by the
   permuter) fixes the &sep->ptr base order before the dpadd call. The skip test as an
   if/else with the reset in the else arm gives the Original's bnel shape, and an empty
   asm after B_000DE210 = 0 keeps the loop setup order. The remaining empty asms only
   add sched1 dependencies: the "+m" after the dpadd store puts the sd before the
   D_00041430 lo_sum, and the two "=m" asms before the loop place the B_000DE214 and
   B_000DE110 luis ahead of the loop counter, with mod pinned to $21 and kept live. */
void Sg2SepTickProc(void)
{
    EE_LONG t;
    register int *mod REGPIN("$21");
    int i;
    unsigned EE_LONG v;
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
    ASM_BARRIER("" : "=m"(B_000DE214) : "r"(mod));
    ASM_BARRIER("" : "=m"(B_000DE110[0]));
    for (i = 31; i >= 0; i--, mod += 0x14, sep++) {
        if (sep->status != 1)
            continue;
        B_000DE214 = 0;
        B_000DE210 = 0;
        ASM_BARRIER_VOLATILE("");
        do {
            sep->time.l = dpadd(sep->time.l, sep->tick.l);
            ASM_BARRIER("" : "+m"(sep->time.l));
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
                    if ((EE_LONG)v >= 0) {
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
        ASM_BARRIER("" : : "r"(mod));
        B_000DE320 = 0;
    }
    if (enabled)
        EIntr();
}

int Sg2SepInit(void)
{
    char *base = (char *)B_000DD700;
    int *p = (int *)(base + 0x10);
    register int n REGPIN("$17");
    register int off REGPIN("$18") = 0;
    register int m1 REGPIN("$19") = -1;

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

static inline void split(double t, int *m, int *s, int *ms)
{
    int v;
    v = t / 60.0;
    if (v < 0)
        v = 0;
    *m = v;
    v = t - v * 60;
    if (v < 0)
        v = 0;
    *s = v;
    *ms = (t - (int)t) * 1000.0;
    if (*ms < 0)
        *ms = 0;
}

void debug_sep_config(int i, char *out)
{
    char buf[0x200];
    Sep *sep = &B_000DD700[i];
    double pos, t;
    int v;

    strcpy(out, "");
    if (i >= 0) {
        pos = sep->time.d;
        if (pos != 0.0) {
            t = pos / 480.0;
            if (t < 0.0)
                t = 0.0;
            split(t, &D_00041470, &D_00041474, &D_00041478);
        }
    }
    if (D_00041478 > 500)
        sprintf(buf, "[ Seq Position ] : %02d %02d %03d\n", D_00041470, D_00041474, D_00041478);
    else
        sprintf(buf, "[ Seq Position ] : %02d:%02d:%03d\n", D_00041470, D_00041474, D_00041478);
    strcat(out, buf);
}

static void func_00026AC8(void)
{
}

static void func_00026AD0(Sep *sep)
{
    register int *pp REGPIN("$5") = (int *)&sep->ptr;
    int *cur;
    int old;
    unsigned char st, a, b, c;
    do {
        cur = &B_000DE214;
        st = *(unsigned char *)&sep->cmd;
        a = *(unsigned char *)(*pp)++;
        old = *cur;
        b = *(unsigned char *)(*pp)++;
        c = *(unsigned char *)(*pp)++;
    } while (0);
    if (old != st) {
        *cur = st;
        B_000DE110[B_000DE210++] = st;
    }
    B_000DE110[B_000DE210++] = a;
    B_000DE110[B_000DE210++] = b;
    B_000DE110[B_000DE210++] = c;
}

#define PUT(x) B_000DE110[B_000DE210++] = (x)

#define STATUS(s)                                                                                                      \
    if (B_000DE214 != (s)) {                                                                                           \
        B_000DE214 = (s);                                                                                              \
        {                                                                                                              \
            unsigned char *bp = B_000DE110;                                                                            \
            bp += B_000DE210++;                                                                                        \
            *bp = (s);                                                                                                 \
        }                                                                                                              \
    }

/* Sysex bytes are written one at a time through PUT, as the Original's chained copies
   show; count is reread through a volatile access after the __floatdidf libcall, which
   gcc would otherwise keep in a register. Built with --asm-fill-delay-slots: the Original
   fills the conversion's jal slot with daddu a0,a1. */
static void func_00026B80(Sep *s) {
    int type;
    unsigned int a, b, c, d;
    unsigned EE_LONG v;

    type = *s->ptr++;
    a = *s->ptr++;
    b = *s->ptr++;
    c = *s->ptr++;
    switch (type) {
    case 0xA:
        d = *s->ptr++;
        STATUS(0xF0);
        PUT(0);
        PUT(0x7E);
        PUT(0);
        PUT(a >> 4);
        PUT(a & 0xF);
        PUT(b >> 4);
        PUT(b & 0xF);
        PUT(c);
        PUT(d);
        PUT(0xF7);
        break;
    case 0x7:
        d = *s->ptr++;
        STATUS(0xF0);
        PUT(0);
        PUT(0x7E);
        PUT(1);
        PUT(a >> 4);
        PUT(a & 0xF);
        PUT(b >> 4);
        PUT(b & 0xF);
        PUT(c);
        PUT(d);
        PUT(0xF7);
        break;
    case 0x41:
        d = *s->ptr++;
        STATUS(0xF0);
        PUT(0);
        PUT(0x7E);
        PUT(2);
        PUT(a >> 4);
        PUT(a & 0xF);
        PUT(b >> 4);
        PUT(b & 0xF);
        PUT(c);
        PUT(d);
        PUT(0xF7);
        break;
    case 0x1:
        STATUS(0xF0);
        PUT(0);
        PUT(0x7F);
        PUT(type);
        PUT(a);
        PUT(b);
        PUT(c);
        PUT(0xF7);
        break;
    case 0x2:
        STATUS(0xF0);
        PUT(0);
        PUT(0x7F);
        PUT(type);
        PUT(a);
        PUT(b);
        PUT(c);
        PUT(0xF7);
        break;
    case 0x60:
        if (c != 0) {
            if (*(volatile int *)&s->x38 == c) {
                s->x38 = 0;
            } else {
                s->skip = 1;
                v = 0;
                do {
                    v = (v << 7) + (*s->ptr & 0x7F);
                } while (*s->ptr++ & 0x80);
                s->count.d = v;
                s->x38++;
                s->ptr = (unsigned char *)s->data + ((b << 8) | a);
                s->time.d = 0;
            }
        } else {
            s->skip = 1;
            v = 0;
            do {
                v = (v << 7) + (*s->ptr & 0x7F);
            } while (*s->ptr++ & 0x80);
            s->count.d = v;
            s->time.d = 0;
            s->ptr = (unsigned char *)s->data + ((b << 8) | a);
        }
        break;
    }
}

static void func_000270E8(Sep *sep)
{
    int st = sep->cmd;

    if (st == 0xFF) {
        unsigned char type = *sep->ptr++;
        unsigned char len = *sep->ptr++;

        if (type == 0x2F) {
            sep->ptr = 0;
            sep->status = 2;
            type = 0x3F;
            if (B_000DE214 != st) {
                B_000DE214 = st;
                B_000DE110[B_000DE210++] = st;
            }
            B_000DE110[B_000DE210++] = type;
            B_000DE110[B_000DE210++] = len;
        }
    }
}
