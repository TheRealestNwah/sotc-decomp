#ifndef KERNEL_IOSIOPDEV_H
#define KERNEL_IOSIOPDEV_H

typedef struct {
    int port;
    int pad;
    int b[4];
} MouseEvent;

void InitIopDev(void);
int iosKeybdInit(void);
int iosKeybdSetCallBackFunc(int f);
void iosKeybdGetInfo(void *buf);
int iosMouseInit(void);
int iosMouseSetCallBackFunc(int f);

#endif /* KERNEL_IOSIOPDEV_H */
