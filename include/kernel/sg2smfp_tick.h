#ifndef KERNEL_SG2SMFP_TICK_H
#define KERNEL_SG2SMFP_TICK_H

typedef struct {
    int status;
    int a;
    int mod;
    char pad0C[0x20 - 0xC];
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
    unsigned char cmd;
    char pad69[0x78 - 0x69];
    double d78;
} Smfp;

void Sg2SmfpTickProc(void);
int Sg2SmfpInit(int reserved);
void debug_smfp_mod_config(int i, char *out);

#endif /* KERNEL_SG2SMFP_TICK_H */
