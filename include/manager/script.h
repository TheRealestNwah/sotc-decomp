#ifndef MANAGER_SCRIPT_H
#define MANAGER_SCRIPT_H

typedef void (*ScriptCallBack)(void *, int);
typedef struct ScriptClass {
    int thread;
    char pad4[0x1C];
    int priority;
    int entry;
    unsigned char state; /* 0 not started, 1 running, 2 finished */
    unsigned char flags;
    char pad2A[2];
    int parent;
    int group;
    int work; /* freed with iosFree */
    int reset;
    int *env;
    int w40;
    int w44;
    int w48;
    ScriptCallBack finish;
    int finishArg;
    ScriptCallBack del;
    int delArg;
    ScriptCallBack del2;
    int del2Arg;
} ScriptClass;
typedef struct ScriptParam {
    int func;
    int arg4;
    int arg8;
    int priority;
    int parent;
    int flag14;
    int w18;
    int w1C;
    int w20;
} ScriptParam;
typedef void (*Hook)(void *, void *);

void *GetScriptClass(void *obj);
void initScriptObj(void *obj, ScriptParam *p, int stack);
void initScriptSystem(void);
int *createScriptObj(int script, int param, void *parent, int thread, int workSize,
                     int arg0, int arg1, int arg2);
void flushScriptObj(void *obj);
void execScript(void);
void flushScriptObjImmediate(void *obj);
int GetScriptObjWorkSize(int *p);
void SetScriptObjDeleteCallBackFunc(void *actor, ScriptCallBack func, int arg);
void SetScriptObjDeleteCallBackFunc2(void *actor, ScriptCallBack func, int arg);
void SetScriptObjFinishCallBackFunc(void *actor, ScriptCallBack func, int arg);
int *GetScriptPriorityGroup(int priority);
void setScriptObjArgument(void *object, int argument);

#endif /* MANAGER_SCRIPT_H */
