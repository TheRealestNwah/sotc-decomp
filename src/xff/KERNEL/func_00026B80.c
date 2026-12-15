typedef struct {
    char pad[0x28];
    double t28;
    double t30;
    int count;
    unsigned char *base;
    unsigned char *p;
    char flag;
} Seq;

extern unsigned char B_000DE110[];
extern int B_000DE210;
extern int B_000DE214;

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
static void func_00026B80(Seq *s) {
    int type;
    unsigned int a, b, c, d;
    unsigned long v;

    type = *s->p++;
    a = *s->p++;
    b = *s->p++;
    c = *s->p++;
    switch (type) {
    case 0xA:
        d = *s->p++;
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
        d = *s->p++;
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
        d = *s->p++;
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
            if (*(volatile int *)&s->count == c) {
                s->count = 0;
            } else {
                s->flag = 1;
                v = 0;
                do {
                    v = (v << 7) + (*s->p & 0x7F);
                } while (*s->p++ & 0x80);
                s->t30 = v;
                s->count++;
                s->p = s->base + ((b << 8) | a);
                s->t28 = 0;
            }
        } else {
            s->flag = 1;
            v = 0;
            do {
                v = (v << 7) + (*s->p & 0x7F);
            } while (*s->p++ & 0x80);
            s->t30 = v;
            s->t28 = 0;
            s->p = s->base + ((b << 8) | a);
        }
        break;
    }
}
