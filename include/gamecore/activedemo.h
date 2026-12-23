#ifndef GAMECORE_ACTIVEDEMO_H
#define GAMECORE_ACTIVEDEMO_H

typedef struct { int *entry; int pad; } ColiEntry;
typedef struct { int num; int max; int pad8; ColiEntry *list; int pad10; } CollisionFinder;
typedef struct { int a; int b; CollisionFinder finder; int c; } VuColiDisp;

typedef struct {
    unsigned int f0 : 2;
    unsigned int end : 1;
    unsigned int loaded : 1;
    int b;
    char *arg;
    void *obj;
} DemoInfo;

typedef struct { int w[5]; } StageEnt;

typedef struct {
    unsigned int active : 1;
    unsigned int end : 1;
    unsigned int pad2 : 1;
    unsigned int ready : 1;
    int b;
    int arg;
    void *obj;
} DemoInfo_st_activedemoflow;

typedef struct Ptn Ptn;

void initVuColiDispWork(int a);
void activedemoflowDemoEnd(void);
int getActivedemoStage(void);
int chkActiveDemoStart(void);
void st_activedemoflow(void);
void activeDemoAbort(void);
void activeDemoStandby(void *a);
void activeDemoCancel(int id);
void activeDemoStart(int arg);

#endif /* GAMECORE_ACTIVEDEMO_H */
