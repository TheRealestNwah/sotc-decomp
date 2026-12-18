#ifndef KERNEL_IOSFILE_H
#define KERNEL_IOSFILE_H

typedef struct {
    int fd;
    int size;
} FileEnt;

typedef struct {
    int unk0;
    int unk4;
    int size;
    char pad[0x34];
} LoaderStat;

int iosLoaderGetFileSizeName(char *name);
int iosFileRead(char *name, void *buf, int max);
int iosLoaderFOpen(char *name, int flags, int mode);
int iosLoaderFClose(int fd);
int iosLoaderFRead(int a, int b, int c, int d);
int iosLoaderGetFileSize(int fd);

#endif /* KERNEL_IOSFILE_H */
