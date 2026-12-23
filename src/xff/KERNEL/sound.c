/* KERNEL sound: start-up, the tick, reverb and output modes. */
#include "kernel/sound.h"

extern int D_00040FB0; /* 1 stereo, 2 mono */
extern int D_00040FB8; /* muted */
extern SoundTickCallback B_000C3948;
extern SoundTickCallback B_000C394C;
extern int sg2NicoReverbMode;
extern int soundTickProcCnt;
extern int Sg2CtrlInit(int);
extern int Sg2RemoteInit(int);
extern int Sg2ChipInit(int);
extern int Sg2CtrlSetTickMode(int);
extern int Sg2DspInit(int);
extern int Sg2ModInit(int);
extern int Sg2SepInit(int);
extern int Sg2SmfpInit(int);
extern int Sg2SlotInit(int);
extern int Sg2DmaInit(int);
extern int Sg2VabInit(int);
extern int Sg2ExPcmInit(int);
extern int Sg2ChipSetDigitalOutputMode(int);
extern int Sg2DspEffectSetEndAdr(int, int);
extern int Sg2DspEffectSetType(int, int);
extern short Sg2DspEffectSetDepth(int, short);
extern int Sg2DspEffectChange(int);
extern void Sg2DspSetMasterVolume(int, int, int);
extern void Sg2DspSetMasterVolumeMax(void);
extern int Sg2RemoteSyncStatus(void);
extern int Sg2SlotSetOutputMode(int);
extern int Sg2SlotTbl();
extern void Sg2CtrlTickProc(void);
extern void Sg2ExPcmTickProc(void);
extern void Sg2ExStAdpcmInit(void);
extern void sndSepInit(void);
extern void sndVabInit(void);

int initSound(void)
{
    B_000C3948 = 0;
    sg2NicoReverbMode = 0;
    Sg2CtrlInit(0);
    Sg2RemoteInit(0);
    Sg2ChipInit(0);
    Sg2CtrlSetTickMode(60);
    Sg2ExStAdpcmInit();
    Sg2DspInit(0);
    Sg2ModInit(0);
    Sg2SepInit(0);
    Sg2SmfpInit(0);
    Sg2SlotInit(0);
    Sg2DmaInit(0);
    Sg2VabInit(0);
    Sg2ExPcmInit(0);
    Sg2ChipSetDigitalOutputMode(0x880);
    Sg2DspEffectSetEndAdr(0, 0x1FFFFF);
    Sg2DspEffectSetEndAdr(1, 0x1DFFFF);
    Sg2DspEffectSetType(0, 0x104);
    Sg2DspEffectSetType(1, 0x104);
    Sg2DspEffectSetDepth(0, 60);
    Sg2DspEffectSetDepth(1, 60);
    Sg2DspEffectChange(0);
    Sg2DspEffectChange(1);
    Sg2DspSetMasterVolumeMax();
    sndVabInit();
    sndSepInit();
    return Sg2SlotSetOutputMode(D_00040FB0);
}

void tickProcSound(int muted)
{
    if (D_00040FB8 != muted) {
        if (muted) {
            Sg2DspSetMasterVolume(0, 0, 0);
            Sg2DspSetMasterVolume(1, 0, 0);
        } else {
            Sg2DspSetMasterVolumeMax();
        }
    }
    if (!muted || !D_00040FB8) {
        if (Sg2RemoteSyncStatus() == 0)
            Sg2CtrlTickProc();
        soundTickProcCnt++;
        Sg2ExPcmTickProc();
        if (B_000C394C)
            B_000C394C();
        if (B_000C3948)
            B_000C3948();
    }
    D_00040FB8 = muted;
}

void addAdpcmTickProcFunc(SoundTickCallback callback)
{
    B_000C3948 = callback;
}

void setPcmTickProcFunc(SoundTickCallback callback)
{
    B_000C394C = callback;
}

int soundGetTickProcCnt(void)
{
    return soundTickProcCnt;
}

void soundSetRevMode(int clear, int mode)
{
    if (clear == 0) {
        sg2NicoReverbMode |= mode;
        return;
    }
    sg2NicoReverbMode &= ~mode;
}

int soundGetRevMode(void)
{
    return sg2NicoReverbMode;
}

int getSlotInfo(int a, int b, int c, int d)
{
#ifdef TARGET_PC
    ((void (*)(int, int))Sg2SlotTbl)(a, b);
    return 0;
#else
    return Sg2SlotTbl(a, b, c, d);
#endif
}

int setSoundMode(int m)
{
    int v = m ? 1 : 2;

    D_00040FB0 = v;
    return Sg2SlotSetOutputMode(v);
}

int getSoundMode(void)
{
    return D_00040FB0 == 1;
}
