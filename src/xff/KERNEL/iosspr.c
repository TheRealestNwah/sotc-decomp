/* KERNEL scratchpad DMA. */
#include "kernel/iosspr.h"
#ifdef TARGET_PC
#include "port.h"
#endif

extern int iosWaitDMA(void);

int iosSrpWaitDMA(void)
{
#ifdef TARGET_PC
    /* sync */
#else
    __asm__ __volatile__("sync");
#endif
    return iosWaitDMA();
}

#ifdef TARGET_PC
void iosMemToSprDmaAdrCopy(int madr, int qwc, int sadr)
{
    __builtin_memcpy((char *)(0x70000000 + (sadr & 0x3FF0)), (const void *)madr, (unsigned int)qwc * 16);
}
#else
void iosMemToSprDmaAdrCopy(int madr, int qwc, int sadr)
{
    *(volatile int *)0x1000E020 = -0x400;
    *(volatile int *)0x1000E010 = 0x200;
    *(volatile int *)0x1000D410 = madr;
    *(volatile int *)0x1000D420 = qwc;
    *(volatile int *)0x1000D480 = sadr;
    *(volatile int *)0x1000E020 |= 0x200;
    *(volatile int *)0x1000D400 = 0x101;
}
#endif

#ifdef TARGET_PC
void iosSprToMemDmaAdrCopy(int madr, int qwc, int sadr)
{
    __builtin_memcpy((void *)madr, (char *)(0x70000000 + (sadr & 0x3FF0)), (unsigned int)qwc * 16);
}
#else
void iosSprToMemDmaAdrCopy(int madr, int qwc, int sadr)
{
    *(volatile int *)0x1000E020 = -0x400;
    *(volatile int *)0x1000E010 = 0x100;
    *(volatile int *)0x1000D010 = madr;
    *(volatile int *)0x1000D020 = qwc;
    *(volatile int *)0x1000D080 = sadr;
    *(volatile int *)0x1000E020 |= 0x100;
    *(volatile int *)0x1000D000 = 0x100;
}
#endif
