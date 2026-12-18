/* The KERNEL Sg2 DSP master volume Source group (Sg2DspSetMasterVolume .. Sg2DspSetMasterVolumeMax). */

#include "kernel/sg2dsp_mastervol.h"

extern E B_000C5B08[];
extern int DIntr();
extern int EIntr(void);
extern void Sg2RemoteSend(int, int, int, int);

void Sg2DspSetMasterVolume(int i, int l, int r)
{
    int intr;

    intr = DIntr();
    B_000C5B08[i].v = l;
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
