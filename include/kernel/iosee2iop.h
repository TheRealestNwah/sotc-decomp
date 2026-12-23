#ifndef KERNEL_IOSEE2IOP_H
#define KERNEL_IOSEE2IOP_H

typedef struct {
    int data;
    int addr;
    int size;
    int mode;
} SifDma;

void iosEE2IopRequest(int data, int addr, int size);
int iosEE2IopEndChk(void);

#endif /* KERNEL_IOSEE2IOP_H */
