#ifndef KERNEL_SG2SMFP_OPEN_H
#define KERNEL_SG2SMFP_OPEN_H

typedef struct {
    int on;
    int a;
    int mod;
    int xC;
    int x10;
    int x14;
    int x18;
    int x1C;
    int x20;
    int x24;
    int x28;
    int x2C;
    double tempo;
    double d38;
    double d40;
    double d48;
    double d50;
    double d58;
    unsigned char *p60;
    unsigned char *p64;
    char x68;
    char x69;
    char pad6A[2];
    int x6C;
    int x70;
    char pad74[0x78 - 0x74];
    double d78;
} Smfp;

void Sg2SlotEnvTbl(char *output);
int Sg2SmfpOpen(int vab, unsigned char *data, int arg);
int Sg2SmfpOpenSelCore(int vab, unsigned char *data, int arg);

#endif /* KERNEL_SG2SMFP_OPEN_H */
