/* KERNEL Sg2 streamed PCM: requests to the Sound driver. */
#include "kernel/sg2stpcm.h"

extern int Sg2RemoteSend(int, int, int, int);
extern int Sg2RemoteGetPcmStmTransOffset(void);

int Sg2StPcmStart(int ch, int arg)
{
    Sg2RemoteSend(0x20, ch, arg, 0);
    return 0;
}

int Sg2StPcmStop(void)
{
    Sg2RemoteSend(0x21, 0, 0, 0);
    return 0;
}

int Sg2StPcmSetVolume(int ch, int vol)
{
    Sg2RemoteSend(0x22, ch, vol, 0);
    return 0;
}

int Sg2StPcmSetEffect(int a)
{
    Sg2RemoteSend(0x23, a, 0, 0);
    return 0;
}

int Sg2StPcmIopTransOffset(void)
{
    return Sg2RemoteGetPcmStmTransOffset();
}

int Sg2StPcmInit(int unused)
{
    Sg2RemoteSend(0x1E, 0, 0, 0);
    return 0;
}

int Sg2StPcmQuit(void)
{
    Sg2RemoteSend(0x1F, 0, 0, 0);
    return 0;
}
