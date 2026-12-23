#ifndef KERNEL_IDLETHREAD_H
#define KERNEL_IDLETHREAD_H

#include "port.h"

typedef struct { void *buf; int n; char pad[0x14]; } MsgQueue;

typedef struct {
    unsigned char stat, second, minute, hour, pad, day, month, year;
} sceCdCLOCK;

typedef union { sceCdCLOCK clock; EE_LONG raw; } ClockValue;

struct tm { int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday, tm_isdst; };

int iosCreateIdleThread(void);
void iosGetClock(EE_LONG *arg0);
EE_LONG iosGetClockSecond(unsigned char *c);
int iosWaitIdleThread(void);

#endif /* KERNEL_IDLETHREAD_H */
