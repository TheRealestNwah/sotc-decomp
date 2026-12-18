#ifndef KERNEL_SG2DSP_MASTERVOL_H
#define KERNEL_SG2DSP_MASTERVOL_H

typedef struct { int v; char pad[0x14]; } E;

void Sg2DspSetMasterVolume(int i, int l, int r);
void Sg2DspSetMasterVolumeMax(void);

#endif /* KERNEL_SG2DSP_MASTERVOL_H */
