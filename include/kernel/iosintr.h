#ifndef KERNEL_IOSINTR_H
#define KERNEL_IOSINTR_H

#include "port.h"

typedef struct {
    int id;
    int intc;
    int (*handler)(int);
} IntcEntry;

typedef struct { int count; int max_count; int init_count; int wait_threads; int attr; int option; } SemaParam;

typedef void (*ResetCallback)(void);

void iosAddIntcHandler(int id, int (*handler)(int));
int iosCreateSema(int init, int max, int unused);
int iosDeleteSema(int sema);
void iosInitIntrSystem(void);
EE_LONG iosGetTCount(void);
EE_LONG iosGetTCountExtension(void);
float iosGetSecondFromTCount(unsigned EE_LONG ticks);
void iosResetCpuRapCounter(int mode);
float iosGetCpuRapCountPar1Int(void);
void iosDI(void);
int iosEI(void);
void iosLoaderResetEntry(ResetCallback fn);

#endif /* KERNEL_IOSINTR_H */
