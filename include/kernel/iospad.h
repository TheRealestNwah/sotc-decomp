#ifndef KERNEL_IOSPAD_H
#define KERNEL_IOSPAD_H

/* 0x78 bytes: a pad's buttons, sticks and vibration. */
typedef struct {
    unsigned int now;
    unsigned int old;
    unsigned int trig;
    unsigned int rel;
    unsigned int rep; /* auto-repeat */
    union PadTime {
        float f;
        unsigned int u;
    } time[16]; /* when each button repeats next */
    unsigned char lx, ly, rx, ry;
    struct Shock {
        char d[0x10];
        unsigned char m0, m1;
        char pad[2];
    } shock;
    char motor[4];
    char acr[8];
} PadData;

typedef struct {
    char pad0[0x104];
    unsigned char b0, b1;
    unsigned char rx, ry, lx, ly;
    char pad10A[0x118 - 0x10A];
    int vib;
} PadSys;

void iosPadTickProc(void);
void iosPadGetXZInputL(float *v, PadData *p);
void iosPadGetXZInputLwithThreshold(float *v, PadData *p, float th);
void iosPadGetXZInputLwithThresholdIndepAxis(float *v, PadData *p, float th);
void iosPadGetXZInputR(float *v, PadData *p);
void iosPadEntryTickFunc(void (*arg0)(void));
void iosPadRead(int port, PadData *out);
int iosPadChkConnect(int port);
void iosPadInit(void);

#endif /* KERNEL_IOSPAD_H */
