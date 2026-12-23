#ifndef MANAGER_NICOSYSD_H
#define MANAGER_NICOSYSD_H

/* MANAGER nicosysd link (src/xff/MANAGER/nicosysd.c). Names of fields and types are descriptive. */

typedef struct Ptn Ptn;

/* A packet being built: 12 header bytes (id, x4, pos), then buf's pos bytes are sent. */
typedef struct {
    int id;
    int x4;
    int pos;
    char *buf;
    int max;
} NicoPacket;

typedef struct {
    int id;
    int x4;
    int size;
} NicoReply;

typedef void (*NicoReadFunc)(int fd, NicoReply *reply);

void nicosysdRebootRequest(void);
void nicosysdSendDataStart(NicoPacket *b, int id, Ptn *ptn, int size);
void nicosysdSendDataWrite(NicoPacket *b, const void *src, int n);
int nicosysdRecvDataRead(int fd, void *buffer, int size);
void nicosysdExec(NicoPacket *send, int *reply, NicoReadFunc read);
void nicosysdDummyReadCallBack(int reader, NicoReply *packet);
void nicosysdEchoReadCallBack(int reader, NicoReply *packet);
void nicosysdForceEchoReadCallBack(int reader, NicoReply *packet);
void nicosysdEchoDdebugPrintReadCallBack(int reader, NicoReply *packet);
int nicosysdInit(void);

#endif
