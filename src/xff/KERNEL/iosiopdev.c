/* IOP device init and the keyboard and mouse polling (sceSifCallRpc to the IOP). */

#include "port.h"
#include "kernel/iosiopdev.h"

extern int B_000C3950;
extern int B_000C3980;
extern char B_000C3988[];
extern int B_000C39C0;
extern int B_000C4A40;
extern char B_000C4A00[];
extern int B_000C4A60;
extern int D_00040FBC;
extern void (*D_00040FC0)(void *);
extern int D_00040FC4;
extern void (*D_00040FC8)(MouseEvent);

extern int iosCreateSema(int, int, int);
extern void WaitSema(int);
extern void SignalSema(int);
extern int iSignalSema();
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void sceSifInitRpc(int mode);
extern void waitVscheduler(void);

static int func_0001EFE8(void);
static int func_0001F338(void);

void InitIopDev(void) { B_000C3950 = iosCreateSema(1, 1, 0); }

static inline int kbCall(int fn, int arg, void *rbuf) {
    if (D_00040FBC == 0)
        return 0;
    WaitSema(B_000C3980);
    B_000C39C0 = arg;
    return sceSifCallRpc(B_000C3988, fn, 1, &B_000C39C0, 0x20, rbuf, 0x20, func_0001EFE8, 0);
}
static inline void kbSync(void) {
    if (D_00040FBC) {
        WaitSema(B_000C3980);
        SignalSema(B_000C3980);
    }
}
static inline int kbInfo(void *buf) {
    WaitSema(B_000C3980);
    return sceSifCallRpc(B_000C3988, 1, 1, &B_000C39C0, 0x20, buf, 0x20, func_0001EFE8, 0);
}
static void func_0001ED70(void) {
    unsigned char info[0x80];
    unsigned char st[0x80];
    signed char ev[0x80];
    int i;
    for (;;) {
        if (kbInfo(info) != 0)
            continue;
        kbSync();
        for (i = 0; i < info[0]; i++) {
            if (info[2 + i] == 0)
                continue;
            if (kbCall(3, 0, st) != 0)
                continue;
            kbSync();
            for (;;) {
                if (kbCall(2, i, ev) != 0)
                    goto next;
                kbSync();
                if (ev[1] == 0)
                    goto next;
                if (D_00040FC0)
                    D_00040FC0(ev);
            }
        next:;
        }
        waitVscheduler();
    }
}

/* The empty loop after the return (found by the permuter) gives the original
   epilogue order: s0 restored before ra. */
int iosKeybdInit(void) {
    int *p = &D_00040FBC;

    *p = 0;
    sceSifInitRpc(0);
    return *p;
    do {
    } while (0);
}

int iosKeybdSetCallBackFunc(int f) {
    if (D_00040FBC == 0) {
        return 0;
    }
    D_00040FC0 = (void (*)(void *))f;
    return 1;
}

static int func_0001EFE8(void) { return iSignalSema(B_000C3980); }

void iosKeybdGetInfo(void *buf) {
    WaitSema(B_000C3980);
    sceSifCallRpc(B_000C3988, 1, 1, &B_000C39C0, 0x20, buf, 0x20, func_0001EFE8, 0);
}

/* The mouse polling thread. Same recipe as the keyboard thread func_0001ED70: msInfo
 * and msCall return early (so CSE doesn't share one address register across them),
 * and the inner event loop leaves with goto rather than break.
 * The event is filled field by field (b[] first) and copied for the by-value call.
 */
static inline int msInfo(void *rbuf) {
    if (D_00040FC4 == 0)
        return 0;
    WaitSema(B_000C4A60);
    return sceSifCallRpc(B_000C4A00, 1, 1, &B_000C4A40, 0x20, rbuf, 0x20, func_0001F338, 0);
}

static inline int msCall(int fn, int arg, void *rbuf) {
    if (D_00040FC4 == 0)
        return 0;
    WaitSema(B_000C4A60);
    B_000C4A40 = arg;
    return sceSifCallRpc(B_000C4A00, fn, 1, &B_000C4A40, 0x20, rbuf, 0x20, func_0001F338, 0);
}

static inline void msSync(void) {
    if (D_00040FC4) {
        WaitSema(B_000C4A60);
        SignalSema(B_000C4A60);
    }
}

static void func_0001F070(void) {
    unsigned char info[0x80];
    unsigned char st[0x80];
    signed char ev[0x80];
    int i;

    for (;;) {
        if (msInfo(info) != 0)
            continue;
        msSync();
        for (i = 0; i < info[0]; i++) {
            if (info[2 + i] == 0) {
                continue;
            }
            if (msCall(3, 0, st) != 0) {
                continue;
            }
            msSync();
            for (;;) {
                if (msCall(2, i, ev) != 0)
                    goto next;
                msSync();
                if (ev[0] == 0)
                    goto next;
                if (D_00040FC8) {
                    MouseEvent t;
                    MouseEvent e;
                    int b0;

                    b0 = ev[1];
                    /* Not a barrier (it has an output): makes the port and pad stores wait
                     * for the first load, so sched1 keeps them after the b[] stores. */
                    ASM_BARRIER("" : "=m"(t.port) : "m"(e.port), "m"(e.pad), "r"(b0));
                    e.b[0] = b0;
                    e.b[1] = ev[2];
                    e.b[2] = ev[3];
                    e.b[3] = ev[4];
                    e.port = i;
                    e.pad = 0;
                    t = e;
                    D_00040FC8(t);
                }
            }
        next:;
        }
        waitVscheduler();
    }
}

/* The empty loop after the return gives the original order: the 0 return
   value is set before ra is restored. */
int iosMouseInit(void) {
    D_00040FC4 = 0;
    sceSifInitRpc(0);
    return 0;
    do {
    } while (0);
}

int iosMouseSetCallBackFunc(int f) {
    if (D_00040FC4 == 0) {
        return 0;
    }
    D_00040FC8 = (void (*)(MouseEvent))f;
    return 1;
}

static int func_0001F338(void) { return iSignalSema(B_000C4A60); }
