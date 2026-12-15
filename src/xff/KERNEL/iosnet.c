typedef struct Thread {
    char pad[0x28];
    struct Thread *next;
} Thread;

typedef struct {
    int msg;
    int unk4;
} MsgEntry;

typedef struct {
    MsgEntry *buf;
    int size;
    int count;
    int wr;
    int unk10;
    int recv;
    Thread *send;
} MsgQueue;

typedef struct {
    int cid;
    unsigned int *buf;
    char client[0x3C];
} NetConn;

typedef struct {
    int id;
    int handle;
    char data[0x3C];
} NetSlot;

typedef struct {
    int type;
    int local_port;
    char remote_addr[0x10];
    int remote_port;
    char pad1C[0x24];
} InetParam;

typedef struct {
    int currentCount;
    int maxCount;
    int initCount;
    int numWaitThreads;
    unsigned int attr;
    unsigned int option;
} SemaParam;

typedef struct {
    char pad0[0x24];
    void *serve;
    char pad28[8];
} SifClientData;

extern int iosSystemSema;
extern unsigned char RO_00042628[];
extern char RO_00042668[];
extern char RO_00042690[];
extern int D_000407F0;
extern int B_0004F880[];
extern SifClientData B_00050880;
extern int B_000508A8;
extern NetConn B_000508B0[];
extern char rootPtn[];
extern int B_0004F880_s __asm__("B_0004F880");
extern NetSlot B_000508B0_slot[] __asm__("B_000508B0");

extern Thread *iosGetThread(void);
extern void iosSleepThread(void);
extern void iosWakeupThread(Thread *);
extern void iosJumpRecoverPoint(void *, ...);
extern void iosCallBackThreadMgr(void (*)(Thread *), Thread *);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosLoadIopModule(const char *, const char *, int, int);
extern int WaitSema(int);
extern int SignalSema(int);
extern int CreateSema(SemaParam *);
extern void *memset(void *, int, unsigned int);
extern void *memcpy(void *, const void *, unsigned int);
extern char *strcpy(char *, const char *);
extern char *strncpy(char *, const char *, unsigned int);
extern unsigned int strlen(const char *);
extern int sscanf(const char *, const char *, ...);
extern int LoaderSysCheckCDBootMode(void);
extern void LoaderSysInitTCP(void);
extern void sceSifInitRpc(int);
extern void sceSifMInitRpc(int);
extern int sceSifBindRpc(SifClientData *, int, int);
extern int sceSifCallRpc(void *, int, int, void *, int, void *, int, void *, void *);
extern int sceLibnetInitialize(void *, int, int, int);
extern int sceLibnetTerminate(void *);
extern int sceLibnetRegisterHandler(void *, unsigned int *);
extern int sceInetName2Address(void *, unsigned int *, int, void *, const char *, int, int);
extern int sceInetCreate(void *, unsigned int *, InetParam *);
extern int sceInetOpen(void *, unsigned int *, int, int);
extern int sceInetClose(void *, unsigned int *, int, int);
extern int sceInetRecv(void *, int, int, void *, int, int *, int);
extern int sceInetSend(void *, unsigned int *, int, void *, int, int *, int);

static void func_000049C8(Thread *t);
static void T_000049E0(Thread *n);

int iosSendMsg(MsgQueue *q, int msg, int wait) {
    Thread *self;
    Thread *wake;
    Thread *t;
    int ret;
    int wr;

    wake = 0;
    self = iosGetThread();
loop:
    WaitSema(iosSystemSema);
    if (q->count < q->size) {
        ret = 0;
        q->buf[q->wr].msg = msg;
        wr = q->wr + 1;
        if (wr >= q->size)
            wr = 0;
        q->count++;
        q->wr = wr;
        if (q->recv) {
            if (wake)
                __asm__ volatile("break 0");
            wake = (Thread *)q->recv;
            q->recv = 0;
        }
    } else {
        ret = -1;
    }
    if (ret == -1 && wait == 1) {
        t = q->send;
        self->next = 0;
        if (t != 0) {
            while (t->next)
                t = t->next;
            t->next = self;
        } else {
            q->send = self;
        }
        SignalSema(iosSystemSema);
        iosSleepThread();
        if (q->buf != 0)
            goto loop;
        return ret;
    }
    if (wake)
        iosCallBackThreadMgr(func_000049C8, wake);
    SignalSema(iosSystemSema);
    return ret;
}

int iosRecvMsg(MsgQueue *q, int *msg, int wait) {
    Thread *all;
    int ret;
    Thread *wake;
    int i;

    wake = 0;
    all = 0;
    if (q->recv)
        iosJumpRecoverPoint(RO_00042628);
loop:
    WaitSema(iosSystemSema);
    q->recv = (int)iosGetThread();
    if (q->buf != 0) {
        if (q->count != 0) {
            i = q->wr - q->count;
            if (i < 0)
                i = q->size + (q->wr - q->count);
            if (msg)
                *msg = q->buf[i].msg;
            q->count--;
            ret = 0;
            if (q->send) {
                wake = q->send;
                q->send = wake->next;
            }
        } else {
            ret = -1;
            if (wait == 1) {
                SignalSema(iosSystemSema);
                iosSleepThread();
                goto loop;
            }
        }
    } else {
        all = q->send;
        ret = 0;
        q->send = 0;
    }
    q->recv = 0;
    if (wake)
        iosCallBackThreadMgr(func_000049C8, q->send);
    if (all)
        iosCallBackThreadMgr(T_000049E0, all);
    SignalSema(iosSystemSema);
    return ret;
}

void iosInitMessageSystem(void) {}

void iosCreateMsgQueue(MsgQueue *q, void *buf, int n) {
    memset(q, 0, 0x1C);
    if (buf != 0 && n > 0)
        memset(buf, 0, n * 8);
    q->buf = buf;
    q->size = n;
}

static void func_000049C8(Thread *t) { iosWakeupThread(t); }

static void T_000049E0(Thread *n) {
    while (n != 0) {
        iosWakeupThread(n);
        n = n->next;
    }
}

/* Finds a free NetEntry, parses host:port and opens a connection. The sceInetOpen
   check is a while loop: with an if, the final cid store reuses the addresses of the
   calls above it instead of recomputing them as the Original does. */
static int func_00004A20(const char *host) {
    unsigned int k;
    InetParam *param;
    char *nm;
    int cid;
    int i;
    char name[0x100];
    InetParam p;
    int slot;
    int off;
    unsigned int **buffer;
    NetConn *base;
    char *client;
    register unsigned int **buf __asm__("$16");

    for (i = 0; i < 10; i++) {
        if (B_000508B0[i].cid == -1) {
            slot = i;
            goto found;
        }
    }
    slot = -1;
found:
    /* The Original clears cid in the branch delay slot even on failure. */
    B_000508B0[slot].cid = 0;
    if (slot < 0)
        return -1;

    param = &p;
    memset(param, 0, sizeof(p));
    p.type = 1;
    p.local_port = -1;
    p.remote_port = -1;
    strcpy(name, host);
    nm = name;
    for (k = 0; k < strlen(nm); k++) {
        if (name[k] == ':') {
            name[k] = 0;
            sscanf(&name[k + 1], "%d", &p.remote_port);
            break;
        }
    }

    sceSifMInitRpc(0);
    B_000508B0[slot].buf = iosMallocAlign(rootPtn, 0x800, 0x40);
    sceLibnetInitialize(B_000508B0[slot].client, 0x800, 0x2000, 0x20);
    sceLibnetRegisterHandler(B_000508B0[slot].client, B_000508B0[slot].buf);
    sceInetName2Address(B_000508B0[slot].client, B_000508B0[slot].buf, 0, p.remote_addr, nm, -1, -1);
    cid = sceInetCreate(B_000508B0[slot].client, B_000508B0[slot].buf, param);
    while (sceInetOpen(B_000508B0[slot].client, B_000508B0[slot].buf, cid, -1) != 0)
        return -1;
    B_000508B0[slot].cid = cid;
    return slot;
}

static int func_00004C30(int handle, int ms) {
    sceInetClose(B_000508B0[handle].client, B_000508B0[handle].buf, B_000508B0[handle].cid, ms);
    B_000508B0[handle].cid = -1;
    sceLibnetTerminate(B_000508B0[handle].client);
    iosFree(B_000508B0[handle].buf);
    B_000508B0[handle].buf = 0;
    return 1;
}

int iosNetRecvMsg(int sock, char *buf, int len, int timeout) {
    int remain = len;
    int ret;

    while (remain > 0) {
        int n;
        int size;
        int rs;
        int r;

        if (D_000407F0) {
            int flags;
            size = remain;
            if (remain > 0x700) {
                size = 0x700;
            }
            flags = 0;
            n = sceInetRecv(B_000508B0_slot[sock].data, B_000508B0_slot[sock].handle, B_000508B0_slot[sock].id, buf,
                            size, &flags, timeout);
        } else {
            size = remain;
            if (remain > 0xF00) {
                size = 0xF00;
            }
            rs = size + 4;
            B_0004F880_s = sock;
            (&B_0004F880_s)[1] = size;
            WaitSema(B_000508A8);
            sceSifCallRpc(&B_00050880, 2, 0, &B_0004F880_s, 8, &B_0004F880_s, rs, 0, 0);
            SignalSema(B_000508A8);
            r = B_0004F880_s;
            memcpy(buf, &B_0004F880_s + 1, size);
            n = r;
        }
        if (n < 0) {
            ret = n;
            goto out;
        }
        if (n == 0) {
            break;
        }
        remain -= n;
        buf += n;
    }
    ret = len - remain;
out:
    return ret;
}

int InitNet(void) {
    SemaParam sp;
    int mode;
    int j;
    int i;
    NetConn *p;

    mode = LoaderSysCheckCDBootMode();
    D_000407F0 = mode;
    switch (mode) {
    case 1:
        LoaderSysInitTCP();
        for (i = 0; i < 10; i++) {
            p = &B_000508B0[i];
            p->buf = 0;
            p->cid = -1;
        }
        break;
    case 2:
        break;
    case 0:
    default:
        sp.attr = 0;
        sp.initCount = 1;
        sp.maxCount = 1;
        B_000508A8 = CreateSema(&sp);
        sceSifInitRpc(0);
        iosLoadIopModule(RO_00042668, RO_00042690, 0, 0);
        while (1) {
            if (sceSifBindRpc(&B_00050880, 0x7FFFFFFE, 0) < 0) {
                while (1)
                    ;
            }
            if (B_00050880.serve != 0) {
                break;
            }
            {
                int k = -1;
                for (j = 0xFFFF; j != k; j -= 4)
                    ;
            }
        }
        break;
    }
    return 1;
}

int iosNetRecv(int id, void *buf, int len, int flags) {
    int r;
    if (D_000407F0) {
        int rr = 0;
        return sceInetRecv(B_000508B0[id].client, (int)B_000508B0[id].buf, B_000508B0[id].cid, buf,
                           len > 0x700 ? 0x700 : len, &rr, flags);
    }
    {
        int *b = B_0004F880;
        int *sem = &B_000508A8;
        int n = len > 0xF00 ? 0xF00 : len;
        int *q = b + 1;
        int n4 = n + 4;
        b[0] = id;
        *q = n;
        WaitSema(*sem);
        sceSifCallRpc(&B_00050880, 2, 0, b, 8, b, n4, 0, 0);
        SignalSema(*sem);
        r = *b;
        memcpy(buf, q, n);
        return r;
    }
}

int iosNetSend(int id, void *buf, int len, int flags) {
    if (D_000407F0) {
        int r = 0;
        return sceInetSend(B_000508B0[id].client, B_000508B0[id].buf, B_000508B0[id].cid, buf, len, &r, flags);
    }
    {
        int *b = B_0004F880;
        int *sem = &B_000508A8;
        int l8 = len + 8;
        b[0] = id;
        b[1] = len;
        memcpy(b + 2, buf, len);
        WaitSema(*sem);
        sceSifCallRpc(&B_00050880, 3, 0, b, l8, b, 4, 0, 0);
        SignalSema(*sem);
        return *b;
    }
}

int iosNetRecvMsgWithStateCallback(int sock, char *buf, int len, int timeout, void *ctx, void (*cb)(void *, int, int)) {
    int remain = len;

    while (remain > 0) {
        int n;
        int size;
        int rs;

        if (D_000407F0) {
            int flags;
            size = remain;
            if (remain > 0x700) {
                size = 0x700;
            }
            flags = 0;
            n = sceInetRecv(B_000508B0_slot[sock].data, B_000508B0_slot[sock].handle, B_000508B0_slot[sock].id, buf,
                            size, &flags, timeout);
        } else {
            size = remain;
            if (remain > 0xF00) {
                size = 0xF00;
            }
            rs = size + 4;
            B_0004F880_s = sock;
            (&B_0004F880_s)[1] = size;
            WaitSema(B_000508A8);
            sceSifCallRpc(&B_00050880, 2, 0, &B_0004F880_s, 8, &B_0004F880_s, rs, 0, 0);
            SignalSema(B_000508A8);
            __asm__ volatile("");
            n = B_0004F880_s;
            __asm__ volatile("");
            memcpy(buf, &B_0004F880_s + 1, size);
        }
        if (n < 0) {
            return n;
        }
        if (n == 0) {
            break;
        }
        remain -= n;
        buf += n;
        if (ctx != 0 && cb != 0) {
            cb(ctx, len - remain, len);
        }
    }
    return len - remain;
}

int iosNetClose(int handle) {
    int result;
    if (D_000407F0) {
        result = func_00004C30(handle, -1);
    } else {
        B_0004F880[0] = handle;
        WaitSema(B_000508A8);
        sceSifCallRpc(&B_00050880, 1, 0, B_0004F880, 4, B_0004F880, 4, 0, 0);
        SignalSema(B_000508A8);
        result = B_0004F880[0];
    }
    return result;
}

int iosNetOpen(const char *name) {
    int result;
    if (D_000407F0) {
        result = func_00004A20(name);
    } else {
        int length = strlen(name);
        B_0004F880[0] = length + 1;
        strncpy((char *)B_0004F880 + 4, name, length + 1);
        length += 5;
        WaitSema(B_000508A8);
        sceSifCallRpc(&B_00050880, 0, 0, B_0004F880, length, B_0004F880, 4, 0, 0);
        SignalSema(B_000508A8);
        result = B_0004F880[0];
    }
    return result;
}
