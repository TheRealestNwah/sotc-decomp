#ifndef KERNEL_IOSIOP_H
#define KERNEL_IOSIOP_H

int iosAllocIopHeap(int arg0);
int iosFreeIopHeap(int p);
int iosLoadIopModule(void *path, void *name, int args, int argp);
int iosGetIopTotalFreeMemSize(void);
int iosGetIopTotalMemSize(void);
void iosWaitIopSema(void);
void iosSignalIopSema(void);

#endif /* KERNEL_IOSIOP_H */
