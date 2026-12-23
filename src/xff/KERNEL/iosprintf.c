/* KERNEL formatted output. */
#include "kernel/iosprintf.h"

#define va_start(ap, last) \
    (ap = (char *)__builtin_next_arg(last) - (__builtin_args_info(2) < 8 ? (8 - __builtin_args_info(2)) * 8 : 0))

extern unsigned char D_000408F0[];
extern int vsprintf(char *, const char *, va_list);
extern void usbSerialSysPutString(char *);

int iosSPrintf(char *buf, const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    return vsprintf(buf, fmt, ap);
}

void iosUsbSerialPrintf(const char *fmt, ...)
{
    char buf[0x100];
    va_list ap;
    va_start(ap, fmt);
    vsprintf(buf, fmt, ap);
    usbSerialSysPutString(buf);
}

void iosCreatePrintMgr(void)
{
}

void *iosGetPrintfMode(void)
{
    return D_000408F0;
}
