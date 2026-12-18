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
    char padA0[0xC0 - 0xA0];
    char mp[8];
    int fC8;
    char *st;
    Vec4 fD0;
    Vec4 fE0;
    Vec4 fF0;
    Vec4 f100;
    Vec4 f110;
    char pad120[0x144 - 0x120];
    int f144;
    char pad148[8];
    Vec4 f150;
} HumanWork;

void updateHumanCtrlWork(int obj, char *st, char *path);
void createHumanCtrlWork(void *w, char *ctrl, unsigned int *h, void *path);
void deleteHumanCtrlWork(void);
void setDashHumanCtrlWork(void *st, int dash);

#endif /* GAMECORE_HUMAN_CTRL_H */
