/* KERNEL Sg2 streamed ADPCM: requests to the Sound driver. id is a mask of the 48 voices. */
#include "port.h"
#include "kernel/sg2stadpcm.h"

extern int Sg2RemoteSend(int, int, int, int);
extern int Sg2RemoteGetAdpStmAdr(int);

int Sg2StAdpcmOpen(OpenParameters *parameters)
{
    unsigned int first, second, third;
    first = (unsigned int)parameters->mode << 24;
    first |= parameters->value04 & 0xFF0000;
    first |= parameters->value14 & 0xFF00;
    first |= (parameters->value10 & 0xFF0000) >> 16;
    second = (parameters->value10 << 16) |
             ((parameters->value0C >> 8) & 0xFFFF);
    third = (parameters->value0C << 24) |
            (parameters->value08 & 0xFFFFFF);
    Sg2RemoteSend(0x18, first, second, third);
    return 0;
}

int Sg2StAdpcmClose(int a)
{
    Sg2RemoteSend(0x19, a, 0, 0);
    return 0;
}

int Sg2StAdpcmSetVolume(unsigned EE_LONG id, unsigned int l, int r)
{
    if (l < 0x4000 && r >= 0 && r < 0x4000 && id != 0) {
        Sg2RemoteSend(0x1A, id & 0xFFFFFF, (id >> 24) & 0xFFFFFF, (l << 16) | r);
        return 0;
    }
    return -1;
}

int Sg2StAdpcmSetPitch(unsigned EE_LONG id, unsigned int pitch)
{
    if (pitch <= 0x2EE00 && id != 0) {
        Sg2RemoteSend(0x1B, id & 0xFFFFFF, (id >> 24) & 0xFFFFFF, pitch);
        return 0;
    }
    return -1;
}

int Sg2StAdpcmPlay(unsigned EE_LONG id)
{
    if (id != 0)
        Sg2RemoteSend(0x1C, id & 0xFFFFFF, (id >> 24) & 0xFFFFFF, 0);
    return 0;
}

int Sg2StAdpcmStop(unsigned EE_LONG id)
{
    if (id != 0)
        Sg2RemoteSend(0x1D, id & 0xFFFFFF, (id >> 24) & 0xFFFFFF, 0);
    return 0;
}

int Sg2StAdpcmIopReadAdr(int channel)
{
    return Sg2RemoteGetAdpStmAdr(channel);
}

int Sg2StAdpcmInit(void)
{
    Sg2RemoteSend(0x16, 0, 0, 0);
    return 0;
}

int Sg2StAdpcmQuit(void)
{
    Sg2RemoteSend(0x17, 0, 0, 0);
    return 0;
}
