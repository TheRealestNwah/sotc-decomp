#ifndef GAMECORE_SCRIPT_DATA_H
#define GAMECORE_SCRIPT_DATA_H
#include "port.h"
#include "script_ctrl_work.h"

typedef int (*CondFunc)(void *, int, int, int, float, float, float, EE_LONG, EE_LONG, EE_LONG, void *, void *, void *);

typedef struct {
    int mode;
    int result;
    CondFunc func;
    int a1;
    int a2;
    int a3;
    float f0;
    float f1;
    float f2;
    int pad24;
    EE_LONG l0;
    EE_LONG l1;
    EE_LONG l2;
    int p40;
    int p44;
    int p48;
    int pad4C;
} Cond;

typedef void (*AIInitFn)(void *, int, int, float, float, float, float, long long, long long, int *, int *, int *, int *);

typedef struct {
    AIInitFn fn;
    int a;
    int b;
    float f0;
    float f1;
    float f2;
    float f3;
    int pad1C;
    long long c;
    long long d;
    int p30;
    int p34;
    int p38;
    int p3C;
} AIInitEnt;

typedef void (*SCRBaseFunc)(void *, int, int, float, float, float, float, EE_LONG, EE_LONG, int *, int *, int *, int *);

typedef struct {
    SCRBaseFunc func;
    int a;
    int b;
    float f0;
    float f1;
    float f2;
    float f3;
    int pad;
    EE_LONG l0;
    EE_LONG l1;
    int p0;
    int p1;
    int p2;
    int p3;
} SCRBaseEntry;

void initScriptDataSystem(void *obj, unsigned int *h);
void updateScriptDataSystem(void *obj);
void setSCRGazeStatus(void *obj, void *w0, void *h0);
int getDPGroupID(void *a0, int *h);
int execCondition(void *obj, void *h0);
void checkDeadMotionLoadByScriptDataSystem(PS2_VOID(void *self));
void *getSCRDataCtrlWork(void *actor);
void execSCRBaseFunc(void *actor, void *h);
void setSCRAttainRange(void *w, void *h);
void loadRequestMotList(void *object, void *handle);
int finishLoadMotList(void *h0);

#endif /* GAMECORE_SCRIPT_DATA_H */
