/* The KERNEL CD driver Source group (_iosAssert .. iosCdInit). */

#include "port.h"
#include "kernel/ioscd.h"
#ifdef TARGET_PC
#include "port.h"
#endif

extern void iosJumpRecoverPoint(const char *, ...);
extern int strncmp(const char *, const char *, unsigned int);
extern char *strcpy(char *, const char *);
extern int LoaderSysFOpen(char *, int, int);
extern char RO_00041E80[];
extern char RO_00041EB0[];
extern char RO_00041EB8[];
extern CdState B_00046540;
extern CdState B_00046548;
extern CdState *B_0004654C;
extern CdState *B_00046550;
extern int B_00046554;
extern int B_00046558;
extern int B_0004655C;
extern char B_00046580[];
extern EE_LONG B_0004E580;
extern EE_LONG B_0004E588;
extern EE_LONG B_0004E590;
extern char B_0004E598[];
extern void (*D_00040590)(void);
extern void (*D_00040594)(void);
extern int sceCdInit(int mode);
extern int sceCdMmode(int mode);
extern int sceCdRead(unsigned int, int, void *, CdState *);
extern int sceCdReadIOPm(unsigned int, int, int, CdState *);
extern int sceCdDiskReady(int);
extern int sceCdStatus(void);
extern int sceCdSearchFile(CdFile *, char *);
extern int sceCdSync(int);
extern int sceCdGetError(void);
extern void DelayThread(int);
extern void LoaderSysFSeek64(int, unsigned EE_LONG, int);
extern void LoaderSysFRead(int, void *, int);
extern void iosEE2IopRequest(void *, int, int, int *);
extern int iosEE2IopEndChk(int);
extern void *memcpy(void *, const void *, unsigned int);

#define WAIT_DISC() { \
    CdFile file; \
    int cnt; \
    int st; \
 \
    cnt = 0; \
    while (sceCdDiskReady(1) != 2) { \
        st = sceCdStatus(); \
        if (st == 0) { \
            cnt++; \
        } \
        if (st == 1 || cnt >= 5) { \
            if (D_00040590 != 0) { \
                D_00040590(); \
            } \
            do { \
                do { \
                    sceCdDiskReady(0); \
                } while (sceCdSearchFile(&file, B_0004E598) == 0); \
            } while (B_00046554 != file.lsn); \
            if (D_00040594 != 0) { \
                D_00040594(); \
            } \
        } \
        DelayThread(0x823); \
    } \
}

void _iosAssert(int arg0, int arg1, int arg2)
{
    iosJumpRecoverPoint(RO_00041E80, arg0, arg1, arg2);
}

static void func_00000068(int lsn)
{
    B_0004E580 = (EE_LONG)lsn << 11;
    if (B_00046558 == 0) {
    retry:
        while (sceCdRead(lsn, 0x10, B_00046580, B_0004654C) != 1) {
            WAIT_DISC()
        }
        sceCdSync(0);
        if (sceCdGetError() != 0) {
            WAIT_DISC()
            goto retry;
        }
    } else {
        LoaderSysFSeek64(B_0004655C, (EE_LONG)lsn << 11, 0);
        LoaderSysFRead(B_0004655C, B_00046580, 0x8000);
    }
    B_0004E588 = (EE_LONG)(lsn + 0x10) << 11;
}

void iosIopRead(unsigned int lsn, int sectors, int buf)
{
    CdFile file;
    char tmp[0x2000];
    int id;
    int cnt;
    int st;
    int left;
    int n;
    unsigned int base;

    if (B_00046558 == 0) {
        base = B_00046554 + lsn;
retry:
        {
            if (sceCdReadIOPm(base, sectors, buf, B_0004654C) == 0) {
                cnt = 0;
                while (sceCdDiskReady(1) != 2) {
                    st = sceCdStatus();
                    if (st == 0) {
                        cnt++;
                    }
                    if (st == 1 || cnt >= 5) {
                        if (D_00040590 != 0) {
                            D_00040590();
                        }
                        do {
                            do {
                                sceCdDiskReady(0);
                            } while (sceCdSearchFile(&file, B_0004E598) == 0);
                        } while (B_00046554 != file.lsn);
                        if (D_00040594 != 0) {
                            D_00040594();
                        }
                    }
                    DelayThread(0x823);
                }
                goto retry;
            }
            sceCdSync(0);
            if (sceCdGetError() != 0) {
                goto retry;
            }
        }
    } else {
        left = sectors << 11;
        LoaderSysFSeek64(B_0004655C, (unsigned EE_LONG)lsn << 11, 0);
        while (left > 0) {
            n = left < 0x2001 ? left : 0x2000;
            LoaderSysFRead(B_0004655C, tmp, n);
            iosEE2IopRequest(tmp, buf, n, &id);
            while (iosEE2IopEndChk(id) == 0) {
            }
            left -= n;
            buf += n;
        }
    }
}

void iosCdStStart(int lsn)
{
    B_0004654C = B_00046550;
    B_0004E590 = (EE_LONG)(lsn + B_00046554) << 11;
}

void iosCdStStop(void)
{
}

void iosCdStRead(char *dst, int size)
{
    while (size > 0) {
        if (B_0004E590 >= B_0004E580 && B_0004E590 < B_0004E588) {
            int k = B_0004E588 - B_0004E590;
            int n = (k < size) ? k : size;
            memcpy(dst, B_00046580 + (int)(B_0004E590 - B_0004E580), n);
            size -= n;
            dst += n;
            B_0004E590 = n + B_0004E590;
        } else {
            func_00000068(B_0004E590 / 2048);
        }
    }
}

void iosCdStSkip(EE_LONG arg0)
{
    B_0004E590 += (unsigned EE_LONG) (arg0 << 0x20) >> 0x20;
}

void iosCdStSectorAlignSkip(void)
{
    int r = B_0004E590 % 2048;
    if (r != 0)
        B_0004E590 += (unsigned int)(2048 - r);
}

void iosCdSetErrorCallback(void (*arg0)(void), void (*arg1)(void))
{
    D_00040590 = arg0;
    D_00040594 = arg1;
}

void iosCdSetMode(int mode)
{
    CdState **target = &B_00046550;
    CdState *state;
    if (mode == 1)
        state = &B_00046540;
    else
        state = &B_00046548;
    *target = state;
}

void iosCdStInit(char *name)
{
    CdFile f;

    B_00046558 = strncmp(RO_00041EB0, name, 6) == 0;
    B_0004E590 = B_0004E580 = B_0004E588 = -1;
    if (B_00046558 == 0) {
        if (!sceCdSearchFile(&f, name))
#ifdef TARGET_PC
            PORT_UNIMPLEMENTED(); /* an Original break */
#else
            __asm__ volatile("break 0");
#endif
        B_00046554 = f.lsn;
        strcpy(B_0004E598, name);
    } else {
        B_0004655C = LoaderSysFOpen(name, 1, 0x1FF);
        if (B_0004655C < 0)
            iosJumpRecoverPoint(RO_00041EB8, name);
    }
}

void iosCdInit(void)
{
    sceCdInit(0);
    sceCdMmode(2);
    B_00046540.a = 0;
    B_00046540.b = 1;
    B_00046540.c = 0;
    B_00046548.a = 0;
    B_00046548.c = 0;
    B_0004654C = B_00046550 = &B_00046540;
}
