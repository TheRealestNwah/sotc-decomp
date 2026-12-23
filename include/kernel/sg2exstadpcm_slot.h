#ifndef KERNEL_SG2EXSTADPCM_SLOT_H
#define KERNEL_SG2EXSTADPCM_SLOT_H

void Sg2ExStAdpcmQuit(void);
int Sg2ExStAdpcmSlotMalloc(int count);
int Sg2ExStAdpcmSlotReserv(int core, int count);
int Sg2ExStAdpcmSlotFree(void);
void Sg2ExStAdpcmInit(void);
void Sg2ExStAdpcmStopMode(int mode);

#endif /* KERNEL_SG2EXSTADPCM_SLOT_H */
