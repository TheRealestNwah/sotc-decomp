#ifndef KERNEL_IOSNET_H
#define KERNEL_IOSNET_H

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

int iosSendMsg(MsgQueue *q, int msg, int wait);
int iosRecvMsg(MsgQueue *q, int *msg, int wait);
void iosInitMessageSystem(void);
void iosCreateMsgQueue(MsgQueue *q, void *buf, int n);
int iosNetRecvMsg(int sock, char *buf, int len, int timeout);
int InitNet(void);
int iosNetRecv(int id, void *buf, int len, int flags);
int iosNetSend(int id, void *buf, int len, int flags);
int iosNetRecvMsgWithStateCallback(int sock, char *buf, int len, int timeout, void *ctx, void (*cb)(void *, int, int));
int iosNetClose(int handle);
int iosNetOpen(const char *name);

#endif /* KERNEL_IOSNET_H */
