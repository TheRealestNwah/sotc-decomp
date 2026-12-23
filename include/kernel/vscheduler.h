#ifndef KERNEL_VSCHEDULER_H
#define KERNEL_VSCHEDULER_H

#include "port.h"

typedef struct {
    void (*func)(int);
    int arg;
} SchedSubFunc;

typedef struct { int start; float ofs; } VTime;

typedef struct Thread {
    char pad[0x28];
    struct Thread *next;
} Thread;

typedef struct {
    int msg;
    int unk4;
} MsgEntry;

typedef struct {
    MsgEntry *buf;
    int size;
    int count;
    int wr;
    int unk10;
    int recv;
    Thread *send;
} MsgQueue;

typedef struct { void *func; int arg; } ITask;

void isysObjSignalSema(void);
int getVIntrCnt(void);
void setVIntrBaseTime(VTime *time);
float getVIntrDiffTime(VTime *t);
void addVIntrTime(VTime *t, float dt);
void waitVscheduler(void);
void bootSchedulerThread(void);
void iosAddISchedulerTaskList(void *func, int arg);
int iosGetISchedulerExecCnt(void);
void ischedStop(void);
void ischedRestart(void);
void iosSetISchedulerSubthreadTask(void (*arg0)(void));
void iosSetIVSyncMode(int arg0);
int iosGetIVSyncMode(void);
void vschedSetNextFrameForceGarbage(void);
EE_LONG GetGarbageTime(void);

#endif /* KERNEL_VSCHEDULER_H */
