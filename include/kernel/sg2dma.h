#ifndef KERNEL_SG2DMA_H
#define KERNEL_SG2DMA_H

int Sg2DmaTransVoice(int iop, int spu, int size);
int Sg2DmaTransStatus(int channel);
int Sg2DmaInit(int reserved);

#endif /* KERNEL_SG2DMA_H */
