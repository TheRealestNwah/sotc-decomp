/* MANAGER nicosysd link (func_000DEE30 .. nicosysdInit): exchanges packets with the NICOSYSD server on the
   development host. */
#include "port.h"
#include "manager/nicosysd.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct {
    int unk0;
    int unk4;
    int size;
    char pad[0x34];
} LoaderStat;

extern int D_00139EF0; /* the link is in use */
extern int D_00139EF4; /* FIFO to the server */
extern int D_00139EF8; /* FIFO from the server */
extern int D_00139EFC; /* set up */
extern char B_001502F8[]; /* echo buffer */
extern int B_001506E4; /* semaphore */
extern char B_001506E8[]; /* names of the FIFOs: boot, to the server, to the client */
extern char B_00150728[];
extern char B_00150768[];
extern char B_001507A8[]; /* receive buffer, 1 byte */
extern int B_001507AC; /* read position in it */
extern int B_001507B0; /* bytes left in the packet */

extern int LoaderSysCheckCDBootMode(void);
extern int LoaderSysGetstat(char *, LoaderStat *);
extern int _dsysOpen(const char *name, int type, int mode);
extern int dsysClose(int);
extern int dsysRead(int fd, void *buffer, int size);
extern int dsysWrite(int fd, void *buffer, int size);
extern void *memcpy(void *, const void *, unsigned int);
extern int memcmp(const void *, const void *, unsigned int);
extern unsigned int strlen(const char *);
extern int iosSPrintf(char *, const char *, ...);
extern void dbgPrintf(const char *, ...);
extern void iosJumpRecoverPoint(const char *, ...);
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosFree(void *);
extern int iosCreateSema(int, int, int);
extern void SignalSema(int);
extern void WaitSema(int);

/* In the order of the Original's .rodata. */
static const char RO_001417A8[] = "nicosysdBoot:%s fifo file not open";
static const char RO_001417D0[] = "createFIFOName:FIFO NAME BUFF OVER\n";
static const char RO_001417F8[] = "%s%s";
static const char RO_00141800[] = "./nicosysd/NICOSYSD_FIFO-";
static const char RO_00141820[] = "-to_boot";
static const char RO_00141830[] = "-to_server";
static const char RO_00141840[] = "-to_client";
static const char RO_00141850[] = "sendFIFO:%s fifo packet header send error\n";
static const char RO_00141880[] = "sendFIFO:%s fifo send data error\n";
static const char RO_001418A8[] = "readRecvBuff:recv size over %d < %d\n";
static const char RO_001418D0[] = "recvFIFO:%s fifo packet header recv error\n";
static const char RO_00141900[] = "recvFIFO: readFunc not entry";
static const char RO_00141920[] = "nicosysdSendDataWritesend buff over\n";
static const char RO_00141948[] = "not boot nicosysd\n";
static const char RO_00141960[] = "nicosysdEchoRead:fifo packet recv data error\n";
static const char RO_00141990[] = "%s";
static const char RO_00141998[] = "host0:%s";

static inline int recvAll(int fd, char *buf, int size)
{
    int got;
    int r;

    got = 0;
    if (LoaderSysCheckCDBootMode() == 1) {
        dsysRead(fd, buf + got, size);
        return 0;
    }
    while (size > 0) {
        r = dsysRead(fd, buf + got, size);
        if (r < 0) {
            return -1;
        }
        size -= r;
        got += r;
    }
    return 0;
}

/* recvAll with a pin, as func_000DEE30's second receive loop needs. */
static inline int recvAllPinned(int fd, char *buf, int size)
{
    register int got REGPIN("$16");
    int r;

    got = 0;
    if (LoaderSysCheckCDBootMode() == 1) {
        dsysRead(fd, buf + got, size);
        return 0;
    }
    while (size > 0) {
        r = dsysRead(fd, buf + got, size);
        if (r < 0) {
            return -1;
        }
        size -= r;
        got += r;
    }
    return 0;
}

/* Reads size bytes of the packet: what is buffered first, then the rest from the FIFO. */
static int func_000DEE30(int fd, char *buf, int size)
{
    int done = 0;
    int n;
    register int rest REGPIN("$6");
    int ac;

    if (B_001507B0 < size) {
        iosJumpRecoverPoint(RO_001418A8, B_001507B0, size);
    }
    while (size != 0) {
        n = 1 - B_001507AC;
        n = n < size ? n : size;
        if (n != 0) {
            memcpy(buf + done, B_001507A8 + B_001507AC, n);
            size -= n;
            done += n;
            B_001507AC += n;
            B_001507B0 -= n;
        }
        if (size > 0) {
            recvAll(fd, buf + done, size);
            B_001507B0 -= size;
            size = 0;
        }
        rest = B_001507B0;
        if (rest != 0) {
            ac = B_001507AC;
            if (ac == 1) {
                register int m REGPIN("$16");
                int z;

                m = rest;
                ASM_BARRIER("" : "+r"(m));
                z = m;
                if (m >= 2)
                    z = ac;
                B_001507AC = 0;
                recvAllPinned(fd, B_001507A8, z);
            }
        }
    }
    return 0;
}

static void func_000DF038(char *hdr, NicoReadFunc func)
{
    char *name = B_00150768;
    int fd = D_00139EF8;
    int size;

    if (recvAll(fd, hdr, 12) != 0) {
        iosJumpRecoverPoint(RO_001418D0, name);
    }
    size = *(int *)(hdr + 8);
    if (size != 0) {
        B_001507AC = 0;
        B_001507B0 = size;
        recvAll(fd, B_001507A8, size < 2 ? size : 1);
        if (func == 0) {
            iosJumpRecoverPoint(RO_00141900);
        }
        func(fd, (NicoReply *)hdr);
    }
}

static inline int openFIFO(void)
{
    if (D_00139EFC != 0) {
        if (D_00139EF4 != 0) {
            return 1;
        }
        D_00139EF4 = _dsysOpen(B_00150728, 0, 2);
        if (D_00139EF4 == 0) {
            iosJumpRecoverPoint(RO_001417A8, B_00150728);
        }
        D_00139EF8 = _dsysOpen(B_00150768, 0, 1);
        if (D_00139EF8 == 0) {
            iosJumpRecoverPoint(RO_001417A8, B_00150768);
        }
        return 0;
    }
    return -1;
}

static inline int sendAll(int fd, char *buf, int size)
{
    int sent;
    int r;

    sent = 0;
    while (size > 0) {
        r = dsysWrite(fd, buf + sent, size);
        if (r < 0) {
            return -1;
        }
        size -= r;
        sent += r;
    }
    return 0;
}

static inline void sendFIFO(char *name, int fd, NicoPacket *pkt)
{
    char *data;
    int size;

    data = pkt->buf;
    if (sendAll(fd, pkt, 12) != 0) {
        iosJumpRecoverPoint(RO_00141850, name);
    }
    size = pkt->pos;
    if (size != 0) {
        if (sendAll(fd, data, size) != 0) {
            iosJumpRecoverPoint(RO_00141880, name);
        }
    }
}

static void func_000DF1B0(NicoPacket *pkt)
{
    if (openFIFO() < 0) {
        iosJumpRecoverPoint(RO_00141948);
    }
    sendFIFO(B_00150728, D_00139EF4, pkt);
    iosFree(pkt->buf);
}

void nicosysdRebootRequest(void)
{
    int fd;
    LoaderStat st;
    int left;
    int done;
    int n;
    int i;

    if (D_00139EF0 != 0) {
        fd = _dsysOpen(B_001506E8, 0, 2);
        if (fd != 0) {
            char path[strlen(B_00150728) + 0x20];
            iosSPrintf(path, RO_00141998, B_00150728);
            if (LoaderSysGetstat(path, &st) != 0)
#ifdef TARGET_PC
                {
                    __builtin_trap(); /* break 0 */
                }
#else
                __asm__ __volatile__("break 0");
#endif
            {
                char msg[] = "reboot";
                LoaderStat now;
                left = 7;
                done = 0;
                do {
                    n = dsysWrite(fd, msg + done, left);
                    if (n < 0)
                        break;
                    left -= n;
                    done += n;
                } while (left > 0);
                dsysClose(fd);
                while (LoaderSysGetstat(path, &now) != 0 || memcmp((char *)&st + 0xC, (char *)&now + 0xC, 8) == 0) {
                    i = 999999;
                    do {
                        i -= 4;
                        /* The nop is in the Original source (delay-loop idiom): an empty loop gets the same
                           padding nops, but gcc then scales the step (-25 or -100 instead of -4). */
#ifdef TARGET_PC
                        {
                        }
#else
                        __asm__ __volatile__("nop");
#endif
                    } while (i != -1);
                }
            }
        }
    }
}

void nicosysdSendDataStart(NicoPacket *b, int id, Ptn *ptn, int size)
{
    if (D_00139EF0 != 0) {
        b->max = size;
        if (size != 0)
            b->buf = iosMallocAlign(ptn, size, 16);
        b->id = id;
        b->pos = 0;
    }
}

void nicosysdSendDataWrite(NicoPacket *b, const void *src, int n)
{
    if (D_00139EF0 != 0) {
        memcpy(b->buf + b->pos, src, n);
        b->pos += n;
        if (b->max < b->pos) {
            iosJumpRecoverPoint(RO_00141920);
            b = 0;
        }
    }
}

int nicosysdRecvDataRead(int fd, void *buffer, int size)
{
    if (D_00139EF0 == 0)
        return 0;
    return func_000DEE30(fd, buffer, size);
}

void nicosysdExec(NicoPacket *send, int *reply, NicoReadFunc read)
{
    if (D_00139EF0 != 0) {
        WaitSema(B_001506E4);
        func_000DF1B0(send);
        func_000DF038((char *)reply, read);
        SignalSema(B_001506E4);
    }
}

static inline int receive(int reader, char *buffer, int size)
{
    if (D_00139EF0 == 0)
        return 0;
    return func_000DEE30(reader, buffer, size);
}

void nicosysdDummyReadCallBack(int reader, NicoReply *packet)
{
    if (D_00139EF0) {
        int remaining = packet->size;
        while (remaining > 0) {
            int chunk = remaining > 1000 ? 1000 : remaining;
            if (receive(reader, B_001502F8, chunk))
                iosJumpRecoverPoint(RO_00141960);
            remaining -= chunk;
        }
    }
}

void nicosysdEchoReadCallBack(int reader, NicoReply *packet)
{
    if (D_00139EF0) {
        int remaining = packet->size;
        while (remaining > 0) {
            int chunk = remaining > 1000 ? 1000 : remaining;
            if (receive(reader, B_001502F8, chunk))
                iosJumpRecoverPoint(RO_00141960);
            B_001502F8[chunk] = 0;
            remaining -= chunk;
        }
    }
}

void nicosysdForceEchoReadCallBack(int reader, NicoReply *packet)
{
    if (D_00139EF0) {
        int remaining = packet->size;
        while (remaining > 0) {
            int chunk = remaining > 1000 ? 1000 : remaining;
            if (receive(reader, B_001502F8, chunk))
                iosJumpRecoverPoint(RO_00141960);
            B_001502F8[chunk] = 0;
            remaining -= chunk;
        }
    }
}

void nicosysdEchoDdebugPrintReadCallBack(int reader, NicoReply *packet)
{
    if (D_00139EF0) {
        int remaining = packet->size;
        while (remaining > 0) {
            int chunk = remaining > 1000 ? 1000 : remaining;
            if (receive(reader, B_001502F8, chunk))
                iosJumpRecoverPoint(RO_00141960);
            B_001502F8[chunk] = 0;
            dbgPrintf(RO_00141990, B_001502F8);
            remaining -= chunk;
        }
    }
}

int nicosysdInit(void)
{
    if (D_00139EF0) {
        iosSPrintf(B_001506E8, RO_001417F8, RO_00141800, RO_00141820);
        iosSPrintf(B_00150728, RO_001417F8, RO_00141800, RO_00141830);
        iosSPrintf(B_00150768, RO_001417F8, RO_00141800, RO_00141840);
        nicosysdRebootRequest();
        D_00139EFC = 1;
        return B_001506E4 = iosCreateSema(1, 1, 0);
    }
}
