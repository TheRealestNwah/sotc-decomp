#ifndef KERNEL_SG2DSP_H
#define KERNEL_SG2DSP_H

typedef struct {
    int masterVolume;
    int type;
    int endAdr;
    short depthL;
    short depthR;
    int delay;
    int feedback;
} DspCore;

int Sg2DspEffectSetEndAdr(int core, int endAdr);
int Sg2DspEffectSetType(int core, int type);
short Sg2DspEffectSetDepth(int core, short depth);
short Sg2DspEffectSetDepth2(int core, short left, short right);
int Sg2DspEffectSetDelay(int core, int delay);
int Sg2DspEffectSetFeedBack(int core, int feedback);
int Sg2DspEffectChange(int core);
int Sg2DspEffectSetSwitch(int first, int second);
void Sg2DspSetMasterVolume(int i, int l, int r);
void Sg2DspSetMasterVolumeMax(void);
int Sg2DspGetMasterVolume(int i);
int Sg2DspInit(int reserved);

#endif /* KERNEL_SG2DSP_H */
