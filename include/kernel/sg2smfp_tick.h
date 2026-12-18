#ifndef KERNEL_SG2SMFP_TICK_H
#define KERNEL_SG2SMFP_TICK_H

typedef struct {
    int status;
    int a;
    int mod;
    char pad0C[0x24 - 0xC];
    int x24;
    int x28;
    int x2C;
    char pad30[8];
    double d38;
    double d40;
    double d48;
    double d50;
    double d58;
    unsigned char *p60;
    unsigned char *p64;
    unsigned char cmd;
    char pad69[0x78 - 0x69];
    double d78;
} Smfp;

void Sg2SmfpTickProc(void);
int Sg2SmfpInit(int reserved);

#endif /* KERNEL_SG2SMFP_TICK_H */
