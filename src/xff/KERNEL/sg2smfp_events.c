#include "port.h"
#include "kernel/sg2smfp.h"

extern unsigned char B_000E11C0;
extern void (*B_000E11C8)(int, int, int);
extern unsigned char B_000E11D0[];
extern int B_000E19D0;
extern int B_000E19D4;

/* Called by name: as an operator, gcc drops the intermediate d40 store below as dead. */
extern double dpmul(double, double);
extern unsigned int Sg2CtrlGetTickMode(void);

void debug_set_smfp_time_count_delta_per(int i, int delta)
{
    Smfp *s = &B_000E0DC0[i];
    if (s->mod >= 0) {
        double t, tp;
        s->d78.d = delta;
        tp = s->tempo;
        s->tempo = tp;
        t = 1000000.0 / (60000000.0 / tp) * s->d38;
        s->d40 = t / Sg2CtrlGetTickMode();
        s->d40 = dpmul(s->d40, s->d78.d) / 100.0;
    }
}

static void func_0002CC68(void)
{
}

static void func_0002CC70(Smfp *p)
{
    unsigned char a;
    unsigned char b;
    int status;
    int last = B_000E19D4;

    a = *p->p60++;
    b = *p->p60++;
    status = p->status;
    if (last != status) {
        B_000E19D4 = status;
        B_000E11D0[B_000E19D0++] = status;
    }
    B_000E11D0[B_000E19D0++] = a;
    B_000E11D0[B_000E19D0++] = b;
}

static void func_0002CD00(Smfp *p)
{
    unsigned char ctrl;
    unsigned char val;
    int pass = 0;
    int status;
    int loop;

    ctrl = *p->p60++;
    val = *p->p60++;
    switch (ctrl) {
    case 99:
        switch (val) {
        case 20:
            p->loopStatus = p->status;
            p->loopStart = p->p60;
            break;
        case 30:
            loop = p->loopCount;
            if (loop != 0x7F) {
                int next = loop - 1;

                p->loopCount = next;
                loop = next;
            }
            if (loop > 0) {
                p->status = p->loopStatus;
                p->p60 = p->loopStart;
            }
            break;
        default:
            pass = 1;
            break;
        }
        break;
    case 90:
        if (B_000E11C8)
            B_000E11C8(B_000E11C0, p->status & 0xF, val);
        break;
    case 102:
        p->loopCount = val;
        break;
    default:
        pass = 1;
        break;
    }
    if (pass) {
        status = p->status;
        if (B_000E19D4 != status) {
            B_000E19D4 = status;
            B_000E11D0[B_000E19D0++] = status;
        }
        B_000E11D0[B_000E19D0++] = ctrl;
        B_000E11D0[B_000E19D0++] = val;
    }
}

static void func_0002CE90(Smfp *p)
{
    unsigned char a;
    int status;
    int last = B_000E19D4;

    a = *p->p60++;
    status = p->status;
    if (last != status) {
        B_000E19D4 = status;
        B_000E11D0[B_000E19D0++] = status;
    }
    B_000E11D0[B_000E19D0++] = a;
}

static inline void copySysEx(Smfp *p, unsigned EE_LONG len)
{
    unsigned char *src = p->p60;
    unsigned int n = len;

    for (; n != 0; n--) {
        B_000E11D0[B_000E19D0++] = *src++;
    }
    /* Keep the full length live so GCC truncates it again after the copy. */
    ASM_BARRIER("" : "+r"(len));
    p->p60 += (int)len;
}

static void func_0002CF10(Smfp *p)
{
    unsigned EE_LONG len;
    unsigned char type;
    unsigned char size;
    unsigned int tempo;
    double t;

    switch (p->status) {
    case 0xF0:
        len = 0;
        do {
            len = (len << 7) + (*p->p60 & 0x7F);
        } while (*p->p60++ & 0x80);
        B_000E11D0[B_000E19D0++] = 0xF0;
        copySysEx(p, len);
        break;
    case 0xF7:
        len = 0;
        do {
            len = (len << 7) + (*p->p60 & 0x7F);
        } while (*p->p60++ & 0x80);
        copySysEx(p, len);
        break;
    case 0xFF:
        type = *p->p60++;
        size = *p->p60++;
        switch (type) {
        case 0x2F:
            p->p60 = 0;
            p->on = 1;
            if (B_000E19D4 != p->status) {
                B_000E19D4 = p->status;
                B_000E11D0[B_000E19D0++] = p->status;
            }
            B_000E11D0[B_000E19D0++] = type;
            B_000E11D0[B_000E19D0++] = size;
            break;
        case 0x51:
            tempo = *p->p60++ << 16;
            tempo |= *p->p60++ << 8;
            tempo |= *p->p60++;
            p->tempo = 60000000.0 / tempo;
            t = 1000000.0 / (60000000.0 / p->tempo) * p->d38;
            p->d40 = t / Sg2CtrlGetTickMode();
            p->d40 = p->d40 * p->d78.d / 100.0;
            break;
        case 0x58:
            p->x24 = *p->p60++;
            p->x20 = *p->p60 * *p->p60;
            p->p60 += 3;
            break;
        default:
            p->p60 += size;
            break;
        }
        break;
    }
}
