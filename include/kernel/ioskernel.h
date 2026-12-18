#ifndef KERNEL_IOSKERNEL_H
#define KERNEL_IOSKERNEL_H

typedef char *va_list;

typedef struct {
    char pad0[0x18];
    int start;
    int size;
    char pad20[0x50];
} MemoryInfo;

typedef void (*PrintFn)(const char *, ...);

int ioskernel(int verbose, char *version);
void iosJumpRecoverPoint(const char *fmt, ...);
int iosResetKernel(int a, int b, int c, int d);

#endif /* KERNEL_IOSKERNEL_H */
