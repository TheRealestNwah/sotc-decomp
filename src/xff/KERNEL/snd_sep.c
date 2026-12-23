/* KERNEL sequences: requests, volume, pan, pause and stop. */
#include "port.h"
#include "kernel/snd_sep.h"

#define NB_SEP 32
#define FLAG_STOP 0x100000000LL
#define FLAG_PAUSE 0x200000000LL

extern int D_00040FAC; /* all sequences are paused */
extern const char RO_00044900[];
extern SepEntry B_000C2910[];
extern int B_000C3710;
extern int soundTickProcCnt;
extern int iosCreateSema(int, int, int);
extern unsigned int WaitSema(int);
extern void SignalSema(int);
extern void iosJumpRecoverPoint(const char *);

/* Starts a sequence in a free entry; init, when given, finishes setting it up. */
SepEntry *sndSepReq(int prepare, int tick, int done, int unk44, void (*init)(SepEntry *), int type, SepData *data)
{
    SepEntry *e = 0;
    int i;

    WaitSema(B_000C3710);
    for (i = 0; i < NB_SEP; i++) {
        if (B_000C2910[i].active == 0)
            goto found;
    }
    goto out;
found:
    e = &B_000C2910[i];
    e->prepare = prepare;
    e->tick = tick;
    e->done = done;
    e->unk44 = unk44;
    e->data = data;
    e->flags.b.stop = 0;
    e->flags.b.type = type;
    e->flags.b.on = 1;
    e->unk3C = 0;
    if (init != 0)
        init(e);
    e->startTick = soundTickProcCnt;
    e->active = 1;
out:
    SignalSema(B_000C3710);
    return e;
}

SepEntry *sndSepPlayerSrh(int player, int a, int b)
{
    SepEntry *found = 0;
    int i;

    for (i = 0; i < NB_SEP; i++) {
        SepEntry *e = &B_000C2910[i];

        if (e->active != 0 && e->a == a && e->b == b && e->data != 0 && e->data->player == player) {
            found = e;
            break;
        }
    }
    return found;
}

SepEntry *sndSepPlayerSrh2(int player, int a)
{
    SepEntry *found = 0;
    int i;

    for (i = 0; i < NB_SEP; i++) {
        SepEntry *e = &B_000C2910[i];

        if (e->active != 0 && e->a == a && e->data != 0 && e->data->player == player) {
            found = e;
            break;
        }
    }
    return found;
}

void sndSepStopReq(SepEntry *e)
{
    e->flags.d |= FLAG_STOP;
}

void sndSepSetVol(SepEntry *e, float volume)
{
    int v = (int)(volume * 127.0f * e->volume);

    if (v > 127)
        v = 127;
    else if (v < 0)
        v = 0;
    e->volTarget = v;
}

/* Pan from -1 (left) to 1 (right). */
void sndSepSetPan(SepEntry *e, float pan)
{
    float limit = 1.0f;

    if (pan > 1.0f || (limit = -1.0f, pan < -1.0f))
        pan = limit;
    e->panTarget = (int)(pan * 63.0f + 64.0f);
}

static inline void initializeMode(SepEntry *e, short vol)
{
    e->flags.mode = 12;
    e->vol = vol;
}

void sndSepSetDefaultParam(SepEntry *e)
{
    float volume = e->volume;
    int volTarget;

    initializeMode(e, -1);
    e->pan = -1.0f;
    volTarget = (int)(volume * 127.0f);
    e->panTarget = 64.0f;
    e->unk2E = e->unk30 = 1;
    e->unk2C = 0x1000;
    e->volTarget = volTarget;
}

void sndSepPauseAll(int pause)
{
    if (pause != 0) {
        D_00040FAC = 1;
        return;
    }
    D_00040FAC = 0;
}

void sndSepPause(SepEntry *e)
{
    e->flags.d |= FLAG_PAUSE;
}

void sndSepCont(SepEntry *e)
{
    e->flags.d &= ~FLAG_PAUSE;
}

/* Sets the stop bit on every active sequence of the given type. */
void sndSepStopTypeAll(int type)
{
    unsigned EE_LONG stop;
    SepEntry *e = B_000C2910;
    int i;

    stop = FLAG_STOP;
    for (i = NB_SEP - 1; i >= 0; i--, e++) {
        if (e->active != 0 && ((int)((unsigned EE_LONG)e->flags.d >> 34) & 7) == type)
            e->flags.d |= stop;
    }
}

void sndSepInitTickParam(char *data, int count, int stride)
{
    int i;
    char *current;

    if (count != NB_SEP)
        iosJumpRecoverPoint(RO_00044900);
    current = data;
    for (i = 0; i < NB_SEP; i++, current += stride)
        B_000C2910[i].tickParam = current;
}

void sndSepInit(void)
{
    int i;

    B_000C3710 = iosCreateSema(1, 1, 0);
    for (i = NB_SEP - 1; i >= 0; i--)
        B_000C2910[i].active = 0;
}
