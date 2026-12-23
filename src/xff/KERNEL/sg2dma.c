/* KERNEL Sg2 transfers of samples to sound memory. */
#include "kernel/sg2dma.h"

extern int Sg2RemoteSendDmaCom(int, int, int, int);
extern int Sg2RemoteDmaTransStatus(int);

int Sg2DmaTransVoice(int iop, int spu, int size)
{
    return Sg2RemoteSendDmaCom(0x13, iop, spu, size);
}

int Sg2DmaTransStatus(int channel)
{
    return Sg2RemoteDmaTransStatus(channel);
}

int Sg2DmaInit(int reserved)
{
    return 0;
}
