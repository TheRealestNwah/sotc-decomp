#ifndef KERNEL_ISYSSUBTHREAD_H
#define KERNEL_ISYSSUBTHREAD_H

#include "port.h"

typedef unsigned int u128 __attribute__((mode(TI)));

typedef unsigned EE_LONG u64;

typedef union {
    u128 q;
    int w[4];
} Q;

typedef struct {
    int sp, base, a, start, end, size, x18, x1C;
} Env8;

typedef struct {
    int sp, base, a, start, end, size, alloc;
} Env7;

typedef struct {
    int sp, base, a, start, end, size;
} Env6;

typedef struct {
    int d0;
    int d4;
    char pad8[4];
    int dC;
    int d10;
    int d14;
    char pad18[8];
} SubWork;

int isysStartSubThread(unsigned char *o, unsigned int arg);
void isysDeleteSubThread(unsigned char *o);
void isysDumpSubThreadStatus(unsigned char *o);
int isysWakeupSubThread(unsigned char *o);
void *isysGetThisSubThread(void);
int isysInitSubThreadObj(unsigned char *o, int func, int arg, int size);
unsigned char *isysCreateSubThreadS(int stack, void *heap, int size);
void isysSleepSubThreadM(int arg0);
void isysJumpSubThread(void *fn, int arg);
void InitSubThread(void);
void isysInitSubThreadExecEnv(unsigned char *o, int stack);
int isysGetSubThreadWorkSize(int size);
float isysGetSubThreadStackUse(unsigned char *o);
int isysGetSubThreadStackSize(unsigned char *o);
void isysDumpSubThreadPC(void);

#endif /* KERNEL_ISYSSUBTHREAD_H */
