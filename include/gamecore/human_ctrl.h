#ifndef GAMECORE_HUMAN_CTRL_H
#define GAMECORE_HUMAN_CTRL_H

typedef int u128 __attribute__((mode(TI)));

typedef struct { float x, y, z, w; } Vec4 __attribute__((aligned(16)));

typedef struct { long long d[4]; } Save;

typedef struct { int pad0; void *ctrl; } ScriptCtrlDef;

typedef struct {
    int *state;
    char *path;
    int obj;
    int w0;
    int w1;
    char *chr;
    int layout;
    void *in;
    Vec4 mtx[4];
    Vec4 inv[4];
    char pad0A0[0x20];
    char mp[8];
    int fC8;
    char *st;
    Vec4 fD0;
    Vec4 fE0;
    Vec4 fF0;
    Vec4 f100;
    Vec4 f110;
    char x120[0x10];
    float x130;
    float x134;
    float x138;
    float x13C;
    float x140;
    int f144;
    char pad148[0x8];
    Vec4 f150;
} HumanWork;

/* The human control work kept between frames. xNNN fields are not understood yet. */
typedef struct HumanCtrl {
    char pad000[0x4];
    int x004;
    char pad008[0x8];
    char x010[0x10];
    int x020;
    char pad024[0xC];
    int x030;
    float x034;
    char pad038[0x8];
} HumanCtrl;

void updateHumanCtrlWork(int obj, HumanCtrl *st, char *path);
void createHumanCtrlWork(void *w, HumanCtrl *ctrl, unsigned int *h, void *path);
void deleteHumanCtrlWork(void);
void setDashHumanCtrlWork(void *st, int dash);

#endif /* GAMECORE_HUMAN_CTRL_H */
