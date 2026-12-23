#ifndef KERNEL_IOSCD_H
#define KERNEL_IOSCD_H

#include "port.h"

typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

/* Read mode for the sceCd calls. */
typedef struct {
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char pad[5];
} CdState;

void _iosAssert(int arg0, int arg1, int arg2);
void iosIopRead(unsigned int lsn, int sectors, int buf);
void iosCdStStart(int lsn);
void iosCdStStop(void);
void iosCdStRead(char *dst, int size);
void iosCdStSkip(EE_LONG arg0);
void iosCdStSectorAlignSkip(void);
void iosCdSetErrorCallback(void (*arg0)(void), void (*arg1)(void));
void iosCdSetMode(int mode);
void iosCdStInit(char *name);
void iosCdInit(void);

#endif /* KERNEL_IOSCD_H */
