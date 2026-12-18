#ifndef KERNEL_SG2REMOTE_H
#define KERNEL_SG2REMOTE_H

typedef struct {
    int command;
    int arg1;
    int arg2;
    int arg3;
} RemoteCommand;

typedef struct {
    RemoteCommand cmd;
    int state;
} RemoteRequest;

typedef struct {
    char pad0[0x184];
    int busy;
    char pad188[8];
} RemoteResult;

typedef struct {
    char pad0[0x24];
    void *serve;
} SifClientData;

typedef struct { int v; char pad[0x10]; } RemoteDmaStatus;

typedef struct {
    int status;
    int previous;
    int serial;
    int vab;
    int mod;
    int seq;
    int flags;
    int pad1C;
    double tick;
    double time;
    double count;
    int unk38;
    int data;
    int *head;
    char pad44[0xC];
} Sep;

typedef struct {
    char pad0[0x8];
    unsigned int val;
    int a;
    int pad10;
    int b;
    int c;
    char pad1C[0x50 - 0x1C];
} SepEntry;

typedef struct {
    int idx;
    unsigned int val;
} Cand;

typedef struct { int mod; char pad[0x4C]; } Sg2Sep;

int Sg2RemoteSend(int command, int arg1, int arg2, int arg3);
int Sg2RemoteSendDmaCom(int command, int arg1, int arg2, int arg3);
int Sg2RemoteDmaTransStatus(int i);
int Sg2RemoteGetAdpStmAdr(int i);
int Sg2RemoteGetPcmStmTransOffset(void);
int Sg2RemoteGetSlotReleaseLv(int i);
int Sg2RemoteGetDspChangeStatus(int i);
int Sg2RemoteSyncStatus(void);
void Sg2RemoteTickProc(void);
int Sg2RemoteInit(void);
int Sg2SepPlay(int a, int b, int c, int d);
int Sg2SepPlaySelectCore(int vab, int seq, int flags, int limit, int mode);
int Sg2SepStop(unsigned int id);
int Sg2SepStopSndOff(unsigned int id);
int Sg2SepPause(unsigned int id, int mode);
int Sg2SepCont(unsigned int id);
int Sg2SepVabStopSndOff(int vab);
int Sg2SepAllStopSndOff(void);
int Sg2SepStatus(unsigned int id);
int Sg2SepCheckSndOn(unsigned int i);
int Sg2SepSetParam(unsigned int id, int selector, int value, int extra);

#endif /* KERNEL_SG2REMOTE_H */
