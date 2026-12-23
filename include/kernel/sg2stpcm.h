#ifndef KERNEL_SG2STPCM_H
#define KERNEL_SG2STPCM_H

int Sg2StPcmStart(int ch, int arg);
int Sg2StPcmStop(void);
int Sg2StPcmSetVolume(int ch, int vol);
int Sg2StPcmSetEffect(int a);
int Sg2StPcmIopTransOffset(void);
int Sg2StPcmInit(int unused);
int Sg2StPcmQuit(void);

#endif /* KERNEL_SG2STPCM_H */
