/* KERNEL pads: button edges and repeat, stick input without its dead zone, vibration. */
#include "kernel/iospad.h"
#include "vu0.h"

extern int ShockVoiceSetCommon;
extern PadData iosDefaultPadData[];
extern void (*D_000407F8)(void);
extern int iosGetTCountExtension(void);
extern float iosGetSecondFromTCount(int);
#ifdef TARGET_PC
#define iosGetSecondFromTCount(a0) ((float (*)(long long))iosGetSecondFromTCount)(a0)
#endif
extern void padSysTickProc(void);
extern PadSys *padSysGet(int, int);
extern void Shock_Decode(void *, void *, void *);
extern void Shock_SetMotor(int, int, void *, int, int);
extern void padSysVibSetAcrParam(void *, void *);
extern void Init_Shock(void);
extern void Shock_SetShockVoiceSet(int, int);
extern void Init_Controler(void *);
extern void Init_Player(void *);

#define DEAD_ZONE 0.4f

#define ABS(x) ((x) < 0.0f ? -(x) : (x))
#define SGN(x) ((x) < 0.0f ? -1.0f : 1.0f)
/* A stick axis without its dead zone t, stretched so that it still reaches a. */
#define AXIS(x, t, a) (ABS(x) < (t) ? 0.0f : SGN(x) * ((ABS(x) - (t)) * ((a) / ((a) - (t)))))
#define AXIS_INDEP(x, th) (ABS(x) < (th) ? 0.0f : SGN(x) * ((ABS(x) - (th)) * (1.0f / (1.0f - (th)))))

void iosPadTickProc(void)
{
    int port;
    float now = iosGetSecondFromTCount(iosGetTCountExtension());

    padSysTickProc();
    for (port = 0; port < 2; port++) {
        PadData *p = &iosDefaultPadData[port];
        PadSys *s = padSysGet(port, 0);
        unsigned int btn, chg;
        int i;
        union PadTime *tp;
        struct Shock *sh;

        p->old = p->now;
        btn = (s->b0 << 8) | s->b1;
        p->rep = 0;
        chg = btn ^ p->old;
        p->trig = chg & btn;
        p->rel = chg & ~btn;
        p->now = btn;
        for (i = 0, tp = p->time; i < 16; i++, tp++) {
            unsigned int bit = 1 << i;
            float t;
            if (p->trig & bit) {
                t = now + 0.4f;
            } else if ((p->now & bit) && tp->f < now) {
                t = now + 0.08f;
            } else {
                continue;
            }
            tp->f = t;
            p->rep |= bit;
        }
        p->rx = s->rx;
        p->ry = s->ry;
        p->lx = s->lx;
        p->ly = s->ly;
        sh = &p->shock;
        Shock_Decode(sh, &p->shock.m0, &p->shock.m1);
        if (s->vib == 1) {
            Shock_SetMotor(sh->m0, sh->m1, p->motor, port, 0);
            padSysVibSetAcrParam(s, p->acr);
        }
    }
    if (D_000407F8 != 0) {
        D_000407F8();
    }
}

void iosPadGetXZInputL(float *v, PadData *p)
{
    float x, z, len, inv, nx, nz, ax, az, tx, tz;

    v[0] = x = p->lx * (1.0f / 127.5f) - 1.0f;
    v[1] = 0.0f;
    v[2] = z = p->ly * (1.0f / 127.5f) - 1.0f;
    v[3] = 0;
    if (x * x + z * z < DEAD_ZONE * DEAD_ZONE) {
        v[2] = v[1];
        v[0] = v[1];
        return;
    }
    len = vu0_sqrt(x * x + z * z);
    inv = 1.0f / len;
    nz = z * inv;
    nx = x * inv;
    if (len > 1.0f) {
        v[0] = nx;
        v[2] = nz;
        return;
    }
    ax = ABS(nx);
    az = ABS(nz);
    tx = DEAD_ZONE * ax;
    tz = DEAD_ZONE * az;
    v[0] = AXIS(v[0], tx, ax);
    v[2] = AXIS(v[2], tz, az);
}

void iosPadGetXZInputLwithThreshold(float *v, PadData *p, float th)
{
    float x, z, len, inv, nx, nz, ax, az, tx, tz;

    v[0] = x = p->lx * (1.0f / 127.5f) - 1.0f;
    v[1] = 0.0f;
    v[2] = z = p->ly * (1.0f / 127.5f) - 1.0f;
    v[3] = 0;
    if (x * x + z * z < th * th) {
        v[2] = v[1];
        v[0] = v[1];
        return;
    }
    len = vu0_sqrt(x * x + z * z);
    inv = 1.0f / len;
    nz = z * inv;
    nx = x * inv;
    if (len > 1.0f) {
        v[0] = nx;
        v[2] = nz;
        return;
    }
    ax = ABS(nx);
    az = ABS(nz);
    tx = th * ax;
    tz = th * az;
    v[0] = AXIS(v[0], tx, ax);
    v[2] = AXIS(v[2], tz, az);
}

void iosPadGetXZInputLwithThresholdIndepAxis(float *v, PadData *p, float th)
{
    v[0] = p->lx * (1.0f / 127.5f) - 1.0f;
    v[1] = 0.0f;
    v[2] = p->ly * (1.0f / 127.5f) - 1.0f;
    v[3] = v[1];
    v[0] = AXIS_INDEP(v[0], th);
    v[2] = AXIS_INDEP(v[2], th);
}

void iosPadGetXZInputR(float *v, PadData *p)
{
    float x, z, len, inv, nx, nz, ax, az, tx, tz;

    v[0] = x = p->rx * (1.0f / 127.5f) - 1.0f;
    v[1] = 0.0f;
    v[2] = z = p->ry * (1.0f / 127.5f) - 1.0f;
    v[3] = 0;
    if (x * x + z * z < DEAD_ZONE * DEAD_ZONE) {
        v[2] = v[1];
        v[0] = v[1];
        return;
    }
    len = vu0_sqrt(x * x + z * z);
    inv = 1.0f / len;
    nz = z * inv;
    nx = x * inv;
    if (len > 1.0f) {
        v[0] = nx;
        v[2] = nz;
        return;
    }
    ax = ABS(nx);
    az = ABS(nz);
    tx = DEAD_ZONE * ax;
    tz = DEAD_ZONE * az;
    v[0] = AXIS(v[0], tx, ax);
    v[2] = AXIS(v[2], tz, az);
}

void iosPadEntryTickFunc(void (*arg0)(void))
{
    D_000407F8 = arg0;
}

void iosPadRead(int port, PadData *out)
{
    *out = iosDefaultPadData[port];
}

int iosPadChkConnect(int port)
{
    return (unsigned int)(padSysGet(port, 0)->vib - 1) < 2;
}

void iosPadInit(void)
{
    Init_Shock();
    Shock_SetShockVoiceSet(0, ShockVoiceSetCommon);
    Init_Controler(iosDefaultPadData[0].motor);
    Init_Controler(iosDefaultPadData[1].motor);
    Init_Player(&iosDefaultPadData[0].shock);
    Init_Player(&iosDefaultPadData[1].shock);
}
