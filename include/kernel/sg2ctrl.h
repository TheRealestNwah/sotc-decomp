#ifndef KERNEL_SG2CTRL_H
#define KERNEL_SG2CTRL_H

typedef struct {
    void (*func)(void);
    int count;
} Ctrl;

int Sg2ChipInitHot(void);
int Sg2CtrlEntryTickProc(void (*proc)(void));
int Sg2CtrlEntryTickProcById(int i, void (*proc)(void));
int Sg2CtrlRemoveTickProc(void (*proc)(void));
void Sg2CtrlTickProc(void);
int Sg2CtrlSetTickMode(int arg0);
int Sg2CtrlGetTickMode(void);
int Sg2CtrlSetTickTime(int arg0);
int Sg2CtrlGetTickTime(void);
int Sg2CtrlInit(int reserved);

#endif /* KERNEL_SG2CTRL_H */
