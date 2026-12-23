#ifndef KERNEL_IOSSPR_H
#define KERNEL_IOSSPR_H

int iosSrpWaitDMA(void);
void iosMemToSprDmaAdrCopy(int madr, int qwc, int sadr);
void iosSprToMemDmaAdrCopy(int madr, int qwc, int sadr);

#endif /* KERNEL_IOSSPR_H */
