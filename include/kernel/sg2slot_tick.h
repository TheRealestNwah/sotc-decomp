#ifndef KERNEL_SG2SLOT_TICK_H
#define KERNEL_SG2SLOT_TICK_H

typedef struct {
    unsigned int ctl;
    unsigned int depth;
    unsigned int count;
    unsigned char *tbl;
} Lfo;

typedef struct {
    int f90;
    int f94;
    int f98;
    void *f9C;
    void *fA0;
    void *fA4;
} LfoV;

typedef struct {
    float a;
    float b;
    float cur;
} STime;

typedef struct {
    int start;
    int cur;
    int target;
    float step;
    float time;
} SPolta;

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    unsigned int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    Lfo lp;
    void *f88;
    void *f8C;
    LfoV lv;
    STime tv;
    STime tp;
    STime tq;
    SPolta po;
} Slot;

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    int f78;
    int f7C;
    int f80;
    void *f84;
    void *f88;
    void *f8C;
    int f90;
    int f94;
    int f98;
    void *f9C;
    void *fA0;
    void *fA4;
    int fA8;
    int fAC;
    float fB0;
    int fB4;
    int fB8;
    float fBC;
    int fC0;
    int fC4;
    float fC8;
    int fCC;
    int fD0;
    int fD4;
    float fD8;
    float fDC;
} SlotInitView;

typedef struct {
    int v;
} W;

void Sg2SlotTickProc(void);
int Sg2SlotInit(void);
void Sg2SlotTbl(int n, char *buf);

#endif /* KERNEL_SG2SLOT_TICK_H */
