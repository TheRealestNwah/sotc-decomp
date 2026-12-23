#ifndef KERNEL_IOSDEBPC_H
#define KERNEL_IOSDEBPC_H

void iosInitDebPc(void);
void iosStopPc(void);
void iosDebPcVsyncCounterCheck(void);
int iosGetCnt0Pc(void);
int iosGetCnt1Pc(void);
void InitDebPc(void);

#endif /* KERNEL_IOSDEBPC_H */
