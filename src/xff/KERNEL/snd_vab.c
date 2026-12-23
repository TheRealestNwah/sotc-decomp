/* KERNEL sound banks: headers and the samples in sound memory. */
#include "kernel/snd_vab.h"

extern char RO_00044940[];
extern Vab B_000C3718[NB_VAB];
extern int Sg2VabHdOpen(int);
extern int Sg2VabClose(int);
extern int iosAllocIopHeap(int);
extern void iosFreeIopHeap(int);
extern void iosJumpRecoverPoint(void *);
extern void iosEE2IopRequest(int, int, int, void *);
extern int iosEE2IopEndChk(int);
extern void iosWaitIdleThread(void);
extern int Sg2DmaTransVoice(int, int, int);
extern int Sg2DmaTransStatus(int);
extern void Sg2VabBdOpen(int, int);

Vab *sndVabCreate(void)
{
    Vab *vab;
    int i;

    for (i = 0; i < NB_VAB; i++) {
        if (!(B_000C3718[i].flags & 1))
            goto found;
    }
    return 0;
found:
    vab = &B_000C3718[i];
    vab->flags |= 1;
    B_000C3718[i].id = -1;
    B_000C3718[i].spu = 0;
    return vab;
}

void sndVabDelete(Vab *vab)
{
    vab->flags &= ~1;
}

void sndVabHDOpen(Vab *vab, int header, int unk8)
{
    int spu;
    int id;

    vab->unk8 = unk8;
    vab->header = header;
    id = Sg2VabHdOpen(header);
    vab->id = id;
    if (id >= 0) {
        spu = vab->spu;
        if (spu != 0)
            Sg2VabBdOpen(id, spu);
    }
}

int sndVabHDClose(Vab *vab)
{
    return Sg2VabClose(vab->id);
}

/* Sends the samples to sound memory: read fills the buffer at req, size bytes at most, until it returns 0. */
void sndBDOpen(Vab *vab, int (*read)(void), int req, int size, void (*idle)(void))
{
    int id[4];
    int offset = 0;
    int buf = iosAllocIopHeap(size);
    int n;

    if (buf == 0) {
        iosJumpRecoverPoint(RO_00044940);
    }
    while ((n = read()) != 0) {
        int dma;

        iosEE2IopRequest(req, buf, n, id);
        while (iosEE2IopEndChk(id[0]) == 0) {
            if (idle != 0) {
                idle();
            }
        }
        dma = Sg2DmaTransVoice(buf, vab->spu + offset, n);
        while (Sg2DmaTransStatus(dma) != 0) {
            if (idle == 0) {
                iosWaitIdleThread();
            } else {
                idle();
            }
        }
        offset += n;
    }
    if (vab->id >= 0 && vab->spu != 0) {
        Sg2VabBdOpen(vab->id, vab->spu);
    }
    iosFreeIopHeap(buf);
}

void sndBDClose(void)
{
}

void sndVabInit(void)
{
    int i;

    for (i = 0; i < NB_VAB; i++)
        B_000C3718[i].flags &= ~1;
}
