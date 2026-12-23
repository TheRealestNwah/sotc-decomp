/* KERNEL Sg2 effects and master volume of the two sound cores. */
#include "kernel/sg2dsp.h"

extern DspCore B_000C5B08[2];
extern int DIntr(void);
extern int EIntr(void);
extern int Sg2RemoteSend(int, int, int, int);

int Sg2DspEffectSetEndAdr(int core, int endAdr)
{
    int old;
    int s = DIntr();

    old = B_000C5B08[core].endAdr;
    B_000C5B08[core].endAdr = endAdr;
    if (s)
        EIntr();
    return old;
}

int Sg2DspEffectSetType(int core, int type)
{
    int old;
    int s = DIntr();

    old = B_000C5B08[core].type;
    B_000C5B08[core].type = type;
    if (s)
        EIntr();
    return old;
}

short Sg2DspEffectSetDepth(int core, short depth)
{
    short old;
    int s = DIntr();
    DspCore *dsp = &B_000C5B08[core];

    old = dsp->depthL;
    dsp->depthR = depth;
    dsp->depthL = depth;
    if (s)
        EIntr();
    return old;
}

short Sg2DspEffectSetDepth2(int core, short left, short right)
{
    short old;
    int s = DIntr();
    DspCore *dsp = &B_000C5B08[core];

    dsp->depthR = right;
    old = dsp->depthL;
    dsp->depthL = left;
    if (s)
        EIntr();
    return old;
}

int Sg2DspEffectSetDelay(int core, int delay)
{
    int old;
    int s = DIntr();

    old = B_000C5B08[core].delay;
    B_000C5B08[core].delay = delay;
    if (s)
        EIntr();
    return old;
}

int Sg2DspEffectSetFeedBack(int core, int feedback)
{
    int old;
    int s = DIntr();

    old = B_000C5B08[core].feedback;
    B_000C5B08[core].feedback = feedback;
    if (s)
        EIntr();
    return old;
}

int Sg2DspEffectChange(int core)
{
    int s = DIntr();
    int l = B_000C5B08[core].depthL * 0x7FFF / 127;
    int r = B_000C5B08[core].depthR * 0x7FFF / 127;
    int t;

    Sg2RemoteSend(0xB, core, B_000C5B08[core].endAdr, 0);
    Sg2RemoteSend(0x10, core, B_000C5B08[core].feedback, 0);
    Sg2RemoteSend(0xF, core, B_000C5B08[core].delay, 0);
    Sg2RemoteSend(0xE, core, l, r);
    t = B_000C5B08[core].type;
    B_000C5B08[core].type = t & ~0x100;
    Sg2RemoteSend((t & 0x100) ? 0xD : 0xC, core, t & ~0x100, 0);
    if (s)
        EIntr();
    return 0;
}

int Sg2DspEffectSetSwitch(int first, int second)
{
    return Sg2RemoteSend(9, 0, first, second);
}

void Sg2DspSetMasterVolume(int i, int l, int r)
{
    int intr;

    intr = DIntr();
    B_000C5B08[i].masterVolume = l;
    Sg2RemoteSend(6, i, l, r);
    if (intr != 0) {
        EIntr();
    }
}

void Sg2DspSetMasterVolumeMax(void)
{
    Sg2DspSetMasterVolume(0, 0x3FFF, 0x3FFF);
    Sg2DspSetMasterVolume(1, 0x3FFF, 0x3FFF);
}

int Sg2DspGetMasterVolume(int i)
{
    return B_000C5B08[i].masterVolume;
}

int Sg2DspInit(int reserved)
{
    DspCore *dsp;
    int i;

    for (i = 1, dsp = B_000C5B08; i >= 0; i--, dsp++) {
        dsp->masterVolume = 0;
        dsp->type = 0;
        dsp->depthL = 0;
        dsp->depthR = 0;
        dsp->delay = 0;
        dsp->feedback = 0;
    }
    return 0;
}
