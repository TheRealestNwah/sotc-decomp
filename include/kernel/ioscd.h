#ifndef KERNEL_IOSCD_H
#define KERNEL_IOSCD_H

typedef struct {
    unsigned int lsn;
    unsigned int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

void _iosAssert(int arg0, int arg1, int arg2);
void iosIopRead(unsigned int lsn, int sectors, int buf);
void iosCdStStart(int lsn);
void iosCdStStop(void);
void iosCdStRead(char *dst, int size);

#endif /* KERNEL_IOSCD_H */
