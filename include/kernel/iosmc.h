#ifndef KERNEL_IOSMC_H
#define KERNEL_IOSMC_H

typedef struct {
    char *buf;
    int port;
    int type;
    int slot;
    int unk10;
    char pad[0x14];
} McPortEx;

typedef struct { int port; char pad[0x24]; } McPort;

typedef struct { int code; int ret; int pad; } McErr;

void iosMcInit(void);
int iosMcGetInfo(int port, int verbose, int *out);
int iosMcChDir(int port, int verbose, int dir);
int iosMcMkDir(int port, int verbose, int name);
int iosMcCreateFile(int port, int verbose, int name);
int iosMcDeleteFile(int port, int verbose, int name);
int iosMcReadFile(int port, int verbose, int a, int b, int c, int d);
int iosMcWriteFile(int port, int verbose, int a, int b, int c, int d);
int iosMcFormat(int port, int verbose);
int iosMcUnformat(int port, int verbose);
int iosMcGetDir(int port, int verbose, int a, int b, int c, int d, int e2);

#endif /* KERNEL_IOSMC_H */
