/* KERNEL Sg2 sound chip set-up. */
#include "kernel/sg2chip.h"

extern int Sg2RemoteSend(int, int, int, int);
extern void Sg2CtrlSetTickTime(int);

int Sg2ChipSetDigitalOutputMode(int m)
{
    Sg2RemoteSend(5, 1, m, 0);
    return 0;
}

int Sg2ChipInit(int reserved)
{
    Sg2CtrlSetTickTime(0);
    Sg2RemoteSend(0x11, 0, 0, 0);
    return 0;
}
