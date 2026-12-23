#ifndef KERNEL_IOSPRINTF_H
#define KERNEL_IOSPRINTF_H

typedef char *va_list;

int iosSPrintf(char *buf, const char *fmt, ...);
void iosUsbSerialPrintf(const char *fmt, ...);
void iosCreatePrintMgr(void);
void *iosGetPrintfMode(void);

#endif /* KERNEL_IOSPRINTF_H */
