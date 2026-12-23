/* The KERNEL loader file I/O Source group (iosLoaderGetFileSizeName .. iosFileRead). */

#include "kernel/iosfile.h"
#ifdef TARGET_PC
#include "port.h"
#endif

extern FileEnt B_000543A8[8];
extern int LoaderSysFOpen(char *, int, int);
extern int LoaderSysFClose(int);
extern int LoaderSysFRead();
extern int LoaderSysGetstat(char *, LoaderStat *);

static inline FileEnt *file_find(int fd)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (B_000543A8[i].fd == fd)
            goto found;
    }
    return 0;
found:
    return &B_000543A8[i];
}

static inline int file_open(char *name)
{
    LoaderStat st;
    FileEnt *e;
    int fd;

    fd = LoaderSysFOpen(name, 1, 0);
    if (fd < 0)
        return fd;
    {
        e = file_find(-1);
        e->fd = fd;
        LoaderSysGetstat(name, &st);
        e->size = st.size;
    }
    return fd;
}

static inline int file_size(int fd)
{
    FileEnt *e = file_find(fd);
    if (e)
        return e->size;
    return 0;
}

static inline void file_close(int fd)
{
    int i;
    LoaderSysFClose(fd);
    for (i = 0; i < 8; i++) {
        if (B_000543A8[i].fd == fd)
            goto found;
    }
#ifdef TARGET_PC
    PORT_UNIMPLEMENTED(); /* an Original break */
#else
    __asm__ volatile("break 0");
#endif
    return;
found:
    B_000543A8[i].fd = -1;
}

int iosLoaderGetFileSizeName(char *name)
{
    int fd;
    int size;

    fd = file_open(name);
    if (fd < 0)
        return -1;
    size = file_size(fd);
    file_close(fd);
    return size;
}

int iosFileRead(char *name, void *buf, int max)
{
    int size;
    int fd;

    size = iosLoaderGetFileSizeName(name);
    fd = file_open(name);
    if (fd < 0)
        return -1;
    if (size <= max)
        LoaderSysFRead(fd, buf, size);
    else
        LoaderSysFRead(fd, buf, max);
    file_close(fd);
    return size;
}

int iosLoaderFOpen(char *name, int flags, int mode)
{
    LoaderStat st;
    FileEnt *e;
    int fd;

    fd = LoaderSysFOpen(name, flags, mode);
    if (fd < 0)
        return fd;
    e = file_find(-1);
    e->fd = fd;
    LoaderSysGetstat(name, &st);
    e->size = st.size;
    return fd;
}

int iosLoaderFClose(int fd)
{
    int result = LoaderSysFClose(fd);
    int i;

    for (i = 0; i < 8; i++) {
        if (B_000543A8[i].fd == fd)
            goto found;
    }
#ifdef TARGET_PC
    PORT_UNIMPLEMENTED(); /* an Original break */
#else
    __asm__ volatile("break 0");
#endif
    goto end;
found:
    B_000543A8[i].fd = -1;
end:
    return result;
}

int iosLoaderFRead(int a, int b, int c, int d)
{
    return LoaderSysFRead(a, b, c, d);
}

int iosLoaderGetFileSize(int fd)
{
    FileEnt *e = file_find(fd);

    if (e == 0) {
        return 0;
    }
    return e->size;
}
