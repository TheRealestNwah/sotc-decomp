/* Parked attempt: 6 differing words, try_compilers -O2 -G0 (151 before).
 * The mouse polling thread. Same recipe as the keyboard thread func_0001ED70: msInfo
 * and msCall return early (so CSE doesn't share one address register across them),
 * and the inner event loop leaves with goto rather than break, which keeps its test
 * at the top like the Original. The outer top:/while (msInfo(info) != 0) {} form stays
 * (the for (;;)/continue form scores 144 here).
 * Left: the store order of the MouseEvent initializer; the Original stores b[0..3]
 * before port and pad. Field-by-field stores score 130, and a {0, 0, {...}} initializer
 * followed by e.port = i scores 26.
 */
#ifdef NONMATCHING
extern int B_000C4A60;
extern char B_000C4A00[];
extern int B_000C4A40;
extern int D_00040FC4;
typedef struct {
    int port;
    int pad;
    int b[4];
} MouseEvent;
extern void (*D_00040FC8)(MouseEvent);
extern void func_0001F338();
extern void WaitSema(int);
extern void SignalSema(int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern void waitVscheduler(void);

static inline int msInfo(void *rbuf)
{
    if (D_00040FC4 == 0) return 0;
    WaitSema(B_000C4A60);
    return sceSifCallRpc(B_000C4A00, 1, 1, &B_000C4A40, 0x20, rbuf, 0x20, func_0001F338, 0);
}

static inline int msCall(int fn, int arg, void *rbuf)
{
    if (D_00040FC4 == 0) return 0;
    WaitSema(B_000C4A60);
    B_000C4A40 = arg;
    return sceSifCallRpc(B_000C4A00, fn, 1, &B_000C4A40, 0x20, rbuf, 0x20, func_0001F338, 0);
}

static inline void msSync(void)
{
    if (D_00040FC4) {
        WaitSema(B_000C4A60);
        SignalSema(B_000C4A60);
    }
}

static void func_0001F070(void)
{
    unsigned char info[0x80];
    unsigned char st[0x80];
    signed char ev[0x80];
    int i;

    for (;;) {
    if (msInfo(info) != 0) continue;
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
            if (msCall(2, i, ev) != 0) goto next;
            msSync();
            if (ev[0] == 0) goto next;
            if (D_00040FC8) {
                MouseEvent e = {i, 0, {ev[1], ev[2], ev[3], ev[4]}};
                D_00040FC8(e);
            }
        }
next:;
    }
    waitVscheduler();
    }
}
#endif
