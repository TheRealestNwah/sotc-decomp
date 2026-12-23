/* The KERNEL idle thread and clock Source group (iosCreateIdleThread .. iosWaitIdleThread). */

#include "port.h"
#include "kernel/idlethread.h"

extern MsgQueue B_0004E5B0;
extern char B_0004E5D0[];
extern int *B_0004F5D0;
extern EE_LONG B_0004F5D8;
extern int D_00040598;
extern void iosCreateMsgQueue(MsgQueue *, void *, int);
extern int iosSendMsg(MsgQueue *, int, int);
extern int *iosCreateThread(void *, void *, int, int, int);
extern int iosStartThread(int *, void *);
extern int iosRecvMsg(MsgQueue *, int *, int);
extern int sceCdReadClock(sceCdCLOCK *);
extern EE_LONG mktime(struct tm *);

static void func_00000910(void);

int iosCreateIdleThread(void)
{
    iosCreateMsgQueue(&B_0004E5B0, 0, 0);
    B_0004F5D0 = iosCreateThread(func_00000910, B_0004E5D0, 0x1000, 0x7D, 0);
    return iosStartThread(B_0004F5D0, 0);
}

void iosGetClock(EE_LONG *arg0)
{
    *arg0 = B_0004F5D8;
}

EE_LONG iosGetClockSecond(unsigned char *c)
{
    struct tm t;
    if (c[0] != 0)
        return 0;
    t.tm_sec = c[1];
    t.tm_min = c[2];
    t.tm_hour = c[3];
    t.tm_mday = c[5];
    t.tm_mon = c[6] - 1;
    t.tm_year = c[7] - 1900;
    t.tm_wday = 0;
    t.tm_yday = 0;
    t.tm_isdst = 0;
    return mktime(&t);
}

#ifdef TARGET_PC
extern void ee_kernel_interrupt_point(void);
#endif

static void func_00000910(void)
{
    ClockValue value;
    for (;;) {
#ifdef TARGET_PC
        /* Only interrupts end the Original's idle loop: hand the frame back. */
        ee_kernel_interrupt_point();
#endif
        iosRecvMsg(&B_0004E5B0, 0, 0);
        if (--D_00040598 >= 0)
            continue;
        if (sceCdReadClock(&value.clock) == 1 && value.clock.stat == 0)
            B_0004F5D8 = value.raw;
        D_00040598 = 1000000;
    }
}

int iosWaitIdleThread(void)
{
    return iosSendMsg(&B_0004E5B0, 0, 1);
}
