/* Sg2 SMF player, part two: closing a player slot, starting, stopping, pausing
 * and continuing playback, its status, and setting its parameters (volume, pan,
 * tempo and the other module controls). */

#include "port.h"
#include "kernel/sg2smfp.h"
#ifdef TARGET_PC
#include "port.h"
#endif

extern void (*B_000E11C8)(int, int, int);
extern unsigned char B_000E19E0[];
extern int B_000E21E0;
extern int dptoli(EE_LONG);
extern int vab_check_alive(int);
extern void Sg2ModClose(int);
extern int Sg2ModSetParam(int, int, int, int);
extern int Sg2ModCheckSndOn(int);
extern unsigned int Sg2CtrlGetTickMode(void);
extern double dpmul(double, double);
extern double dpdiv(double, double);
extern EE_LONG litodp(EE_LONG);
extern EE_LONG dpadd(EE_LONG, EE_LONG);

int Sg2SmfpStopSndOff(int i);
int Sg2SmfpPause(int handle, int pause);
int Sg2SmfpCont(int i);
int Sg2SmfpSetParam(int id, int param, int value, int arg);

int Sg2SmfpClose(int i)
{
    Smfp *s;
    if (i >= 0) {
        s = &B_000E0DC0[i];
        if (s->on != 0)
            Sg2SmfpStopSndOff(i);
        Sg2ModClose(s->mod);
        s->on = 0;
    }
    return 0;
}

int Sg2SmfpVabStopSndOff(int vab)
{
    int i;
    Smfp *s;
    if (vab_check_alive(vab)) {
        s = B_000E0DC0;
        for (i = 0; i < 8; i++, s++) {
            if (s->vab == vab)
                Sg2SmfpClose(i);
        }
    }
    return 0;
}

int Sg2SmfpPlay(int i)
{
    Smfp *s;
    double t;
    unsigned EE_LONG v;

    if (i >= 0) {
        if (i & 0x10000) {
            i &= ~0x10000;
            Sg2SmfpSetParam(B_000E0DC0[i].mod, 0x800, 1, 0);
        }
        s = &B_000E0DC0[i];
        s->tempo = 120.0;
        t = 1000000.0 / (60000000.0 / s->tempo) * s->d38;
        s->d40 = t / Sg2CtrlGetTickMode();
        s->d40 = dpmul(s->d40, s->d78.d) / 100.0;
        B_000E0DC0[i].x20 = 4;
        B_000E0DC0[i].x24 = 4;
        B_000E0DC0[i].x2C = 1;
        B_000E0DC0[i].x28 = 1;
        B_000E0DC0[i].p60 = B_000E0DC0[i].p64;
        B_000E0DC0[i].d48 = 0;
        B_000E0DC0[i].d58 = 0;
        v = 0;
        do {
            v = (v << 7) + (*s->p60 & 0x7F);
        } while (*s->p60++ & 0x80);
        B_000E0DC0[i].d50 = v;
        B_000E0DC0[i].on = 2;
    }
    return 0;
}

int Sg2SmfpStop(int i)
{
    Smfp *s;
    if (i >= 0) {
        s = &B_000E0DC0[i];
        if (s->on == 2) {
            Sg2SmfpPause(i, 0);
            Sg2SmfpCont(i);
            s->on = 1;
        }
    }
    return 0;
}

int Sg2SmfpStopSndOff(int i)
{
    Smfp *s;
    if (i >= 0) {
        s = &B_000E0DC0[i];
        if (s->on == 2) {
            Sg2SmfpPause(i, 1);
            Sg2SmfpCont(i);
            s->on = 1;
        }
    }
    return 0;
}

int Sg2SmfpPause(int handle, int pause)
{
    Smfp *p;

    if (handle >= 0) {
        if (pause) {
            p = (Smfp *)(handle << 7);
            p = (Smfp *)((char *)B_000E0DC0 + (int)p);
            Sg2ModSetParam(p->mod, 0x20, 1, 0);
            p->on = 3;
        } else {
            p = (Smfp *)(handle << 7);
            p = (Smfp *)((char *)B_000E0DC0 + (int)p);
            Sg2ModSetParam(p->mod, 0x40, 1, 0);
            p->on = 4;
        }
    }
    return 0;
}

int Sg2SmfpCont(int i)
{
    if (i >= 0)
        B_000E0DC0[i].on = 2;
    Sg2ModSetParam((B_000E0DC0 + i)->mod, 0x40, 0, 0);
    return 0;
}

int Sg2SmfpStatus(int id)
{
    int r;
    if (id >= 0) {
        r = B_000E0DC0[id].on;
        /* The Original assembler didn't put the load in the return's delay slot here. */
#ifdef TARGET_PC
        (void)r;
#else
        __asm__ __volatile__(".set noreorder
.set reorder" : : "r"(r));
#endif
        return r;
    }
    return 1;
}

int Sg2SmfpCheckSndOn(int i)
{
    if (i >= 0)
        return Sg2ModCheckSndOn(B_000E0DC0[i].mod);
    return 0;
}

/* Case 0x10: y lives in $s0 and its quotient comes back through $v0 (the pinned temporary and
   empty asm keep gcc from dividing straight into $s0); x is divided in place. */
int Sg2SmfpSetParam(int id, int param, int value, int arg)
{
    Smfp *s;
    int a, b;
    int x;
    register int y REGPIN("$16");
    SmfpTime t, d, r, m;
    int tick;

    if (id >= 0) {
    s = &B_000E0DC0[id];
    if (s->on == 0)
        return -1;
    switch (param) {
    case 2:
        B_000E0DC0[id].x10 = value;
        B_000E0DC0[id].x14 = value;
        Sg2ModSetParam(s->mod, 1, value, arg);
        break;
    case 0x8000:
        B_000E0DC0[id].x10 = value;
        B_000E0DC0[id].x14 = arg;
        Sg2ModSetParam(s->mod, 0x10000, value, arg);
        break;
    case 4:
        B_000E0DC0[id].x18 = value;
        Sg2ModSetParam(s->mod, param, value, arg);
        break;
    case 8:
        B_000E0DC0[id].x1C = value;
        Sg2ModSetParam(s->mod, param, value, arg);
        break;
    case 0x10:
        b = B_000E0DC0[id].x10;
        a = B_000E0DC0[id].x14;
        x = value;
        y = value;
        if (a < b) {
            y = value * a;
            { register int t REGPIN("$2") = y / b; ASM_BARRIER("" : "+r"(t)); y = t; }
        } else if (b < a) {
            x = value * b;
            x = x / a;
        }
        B_000E0DC0[id].x10 = x;
        B_000E0DC0[id].x14 = y;
        Sg2ModSetParam(B_000E0DC0[id].mod, 0x100, value, arg);
        break;
    case 0x20:
        Sg2ModSetParam(s->mod, param, 1, 0);
        break;
    case 0x40:
        Sg2ModSetParam(s->mod, 0x20, 0, 0);
        break;
    case 0x80:
        Sg2ModSetParam(s->mod, 0x200, value, 0);
        break;
    case 0x100:
        Sg2ModSetParam(s->mod, 0x400, value, arg);
        break;
    case 0x200:
        s->tempo = B_000E0DC0[id].tempo = value;
        t.d = 1000000.0 / (60000000.0 / s->tempo) * s->d38;
        tick = Sg2CtrlGetTickMode();
        d.l = litodp(tick);
        if (tick < 0)
            d.l = dpadd(d.l, 0x41F0000000000000);
        ASM_BARRIER_VOLATILE("");
#ifdef TARGET_PC
        r.d = dpdiv(t.d, d.d);
#else
        r.l = ((EE_LONG (*)(EE_LONG, EE_LONG))dpdiv)(t.l, d.l);
#endif
        s->d40 = r.d;
#ifdef TARGET_PC
        m.d = dpmul(r.d, s->d78.d);
#else
        m.l = ((EE_LONG (*)(EE_LONG, EE_LONG))dpmul)(r.l, s->d78.l);
#endif
        s->d40 = m.d / 100.0;
        break;
    case 0x400:
        Sg2ModSetParam(s->mod, 0x800, value, 0);
        break;
    case 0x800:
        Sg2ModSetParam(s->mod, 0x1000, value, 0);
        break;
    case 0x1000:
        Sg2ModSetParam(s->mod, 0x2000, value, arg);
        break;
    case 0x2000:
        Sg2ModSetParam(s->mod, 0x4000, value, arg);
        break;
    case 0x4000:
        Sg2ModSetParam(s->mod, 0x8000, value, arg);
        break;
    }
    }
    return 0;
}

int Sg2SmfpGetParam(int id, int param)
{
    /* Unsupported selectors retain the original unspecified result. */
    int result;

    if (id >= 0) {
        switch (param) {
        case 2:
            result = B_000E0DC0[id].x10;
            break;
        case 4:
            result = B_000E0DC0[id].x18;
            break;
        case 8:
            result = B_000E0DC0[id].x1C;
            break;
        case 0x200:
            result = dptoli(*(EE_LONG *)&B_000E0DC0[id].tempo);
            break;
        }
    } else {
        result = 0;
    }
    return result;
}

static inline void writeMidiPayload(int length, const unsigned char *data)
{
    while (length != 0) {
        B_000E19E0[B_000E21E0++] = *data++;
        length--;
    }
}

int Sg2SmfpMidiOut(int id, int length, const unsigned char *data)
{
    if (id >= 0) {
        Smfp *player;

        id <<= 7;
        player = (Smfp *)((char *)B_000E0DC0 + id);
        if (player->on == 0)
            return -1;
        B_000E19E0[B_000E21E0++] = player->mod;
        B_000E19E0[B_000E21E0++] = length;
        writeMidiPayload(length, data);
    }
    return 0;
}

void Sg2SmfpSetSignal(void (*signal)(int, int, int))
{
    B_000E11C8 = signal;
}
