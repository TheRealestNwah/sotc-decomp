/* The KERNEL Sg2 external stream ADPCM open Source group (Sg2ExStAdpcmWorkClear .. Sg2ExStAdpcmOpen). */

#include "port.h"
#include "kernel/sg2exstadpcm_open.h"

extern void *memset(void *, int, unsigned int);

void Sg2ExStAdpcmWorkClear(int *p, int a)
{
    memset(p, 0, 0x2E0);
    p[0] = 0;
    p[2] = a;
    p[3] = a;
}

extern int B_000C5B40[];
extern int Sg2StAdpcmOpen(ExStVoice *);
extern void Sg2SlotSetReverbOnBit(int, int);
extern void Sg2SlotSetReverbOffBit(int, int);

static int func_000200F0(ExSt *st)
{
    ExStRevHdr *hdr = (ExStRevHdr *)&st->hdr;
    unsigned EE_LONG on[2];
    unsigned EE_LONG off[2];
    unsigned EE_LONG *p;
    unsigned EE_LONG slot;
    int chunk;
    int n;
    int i;
    int j;
    int end;
    int start;
    int a3;

    n = ((short *)hdr)[3];
    chunk = 0x800 / n;
    on[1] = 0;
    on[0] = 0;
    off[1] = 0;
    off[0] = 0;
    for (i = 0; i < n; i++) {
        a3 = st->unk23C;
        st->voice.buffer = st->buffer + i * chunk;
        st->voice.bufferSize = st->bufferSize;
        st->voice.x10 = st->unk238 + a3 * i;
        st->voice.x14 = a3;
        if (st->flags & 0x40) {
            start = 0x18;
            end = 0x30;
        } else {
            start = 0;
            end = 0x18;
        }
        for (j = start; j < end; j++) {
            if (B_000C5B40[j] == 1) {
                slot = j;
                B_000C5B40[j] = 2;
                break;
            }
        }
        if (j == end)
            return -1;
        st->voice.slot = slot;
        st->voice.info = hdr->info;
        if (hdr->rev[i] != 0)
            on[slot / 24] |= 1 << (slot % 24);
        else
            off[slot / 24] |= 1 << (slot % 24);
        Sg2StAdpcmOpen(&st->voice);
        st->channels |= (unsigned EE_LONG)1 << (int)slot;
    }
    for (i = 0; i < 2; i++) {
        if (on[i] != 0)
            Sg2SlotSetReverbOnBit(i, on[i]);
        if (off[i] != 0)
            Sg2SlotSetReverbOffBit(i, off[i]);
    }
    st->state = 1;
    return 0;
}

int Sg2ExStAdpcmOpenFake(ExSt *st)
{
    int *magic = (int *)&st->hdr;
    if (st->state != 0)
        return -3;
    if (*magic != 0x54535845)
        return -1;
    st->readAddress = 0;
    st->position = 0;
    st->channels = 0;
    st->read = 0;
    st->write = 0;
    memset(st->queue, 0, 0x180);
    st->flags = st->openFlags;
    if (func_000200F0(st))
        return -2;
    return 0;
}

int Sg2ExStAdpcmOpen(ExSt *st, ExStHdr *hdr, int a2, int a3, int a4, int a5)
{
    int i;
    int *v;

    st->hdr = *hdr;
    st->buffer = a2;
    st->bufferSize = a3;
    st->unk238 = a4;
    st->unk23C = a5;
    st++;
    st--;
    st->fd = 0;
    st->userParam = 0;
    st->start = hdr->w[4] << 11;
    st->end = hdr->w[5] << 11;
    v = &st->vol[0].b;
    for (i = 0; i < 8; i++) {
        v[-1] = 100;
        v[0] = 100;
        v += 2;
    }
    st->volume = 100;
    return Sg2ExStAdpcmOpenFake(st);
}

/* A stream reads from a file descriptor or a disc sector (lsn), kept in the same field. */
int Sg2ExStAdpcmSetFd(ExSt *st, int fd)
{
    st->fd = fd;
    return 0;
}

int Sg2ExStAdpcmGetFd(ExSt *st)
{
    return st->fd;
}

int Sg2ExStAdpcmSetLsn(ExSt *st, int lsn)
{
    st->fd = lsn;
    return 0;
}

int Sg2ExStAdpcmGetLsn(ExSt *st)
{
    return st->fd;
}

int Sg2ExStAdpcmGetTargetLsn(ExSt *st)
{
    return st->fd + (st->position >> 11);
}

int Sg2ExStAdpcmSetUserParam(ExSt *st, int param)
{
    st->userParam = param;
    return 0;
}
