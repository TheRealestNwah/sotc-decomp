/* Sg2 VAB bank table: header relocation and the bank getters and setters,
 * get_vabid through Sg2VabInit (one Original source file, by the
 * section-relative call to func_0002D5A8 and the shared bank table). */

#include "kernel/sg2vab.h"

extern int DIntr(void);
extern int EIntr(void);
extern void Sg2SepVabStopSndOff(int);
extern void Sg2SmfpVabStopSndOff(int);

int get_vabid(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        if (B_000E2200[i].alive == 0)
            return i;
    }
    return -1;
}

#define RELOCATE(hd, n) \
    if ((hd)->offset[n] != -1) \
        (hd)->chunk[n] = (hd)->offset[n] + (int)(hd); \
    else \
        (hd)->chunk[n] = 0

static int func_0002D5A8(Vab *vab, VabHeader *hd)
{
    if (hd->magic != 0x64685353)
        return -1;
    if (vab->alive == 0) {
        if (hd->unknown7C == -1)
            vab->alive = 3;
        else
            vab->alive = 4;
        vab->hd = (int)hd;
        RELOCATE(hd, 0);
        RELOCATE(hd, 1);
        RELOCATE(hd, 2);
        RELOCATE(hd, 3);
        RELOCATE(hd, 4);
        RELOCATE(hd, 5);
        vab->header = hd;
        if (hd->chunk[1] != 0) {
            vab->progCount = *(unsigned short *)hd->chunk[1];
            vab->progTable = (unsigned short *)hd->chunk[1] + 1;
        } else {
            vab->progCount = -1;
            vab->progTable = 0;
        }
        if (hd->chunk[2] != 0) {
            vab->splitCount = *(unsigned short *)hd->chunk[2];
            vab->splitChunk = (unsigned short *)hd->chunk[2];
            vab->splitTable = (unsigned short *)hd->chunk[2] + 1;
        } else {
            vab->splitCount = -1;
            vab->splitTable = 0;
        }
        vab->unknown10 = 0x7F;
        return 0;
    }
    return -1;
}

/* Entry i of the header's program table: a 16-bit offset from the start of the table. */
static char *func_0002D720(Vab *vab, int i)
{
    unsigned short *chunk = (unsigned short *)vab->header->chunk[0];

    return (char *)chunk + chunk[i + 1];
}

int vab_check_alive(int i)
{
    if (i < 0)
        return 0;
    if (i >= 8)
        return 0;
    return B_000E2200[i].alive != 0;
}

int vab_get_info(int i, int *info, int *alive)
{
    *info = B_000E2200[i].info;
    *alive = B_000E2200[i].alive;
    return 0;
}

void *vab_get_seseq(int bank, unsigned int program, unsigned int sequence)
{
    Vab *vab = &B_000E2200[bank];
    unsigned short *chunk;
    unsigned int offset;
    if (!vab_check_alive(bank))
        return 0;
    if (vab->header == 0)
        return 0;
    chunk = (unsigned short *)vab->header->chunk[3];
    if (chunk == 0)
        return 0;
    if (chunk[0] < program)
        return 0;
    offset = chunk[program + 1] >> 1;
    if (chunk[offset] < sequence)
        return 0;
    return (char *)chunk + chunk[offset + sequence + 1];
}

void *vab_get_seprogchunk(int i, unsigned int prog)
{
    Vab *vab = &B_000E2200[i];
    unsigned short *chunk;

    if (!vab_check_alive(i)) {
        return 0;
    }
    if (vab->header == 0) {
        return 0;
    }
    chunk = (unsigned short *)vab->header->chunk[5];
    if (chunk == 0) {
        return 0;
    }
    if ((int)chunk & 1) {
        return 0;
    }
    if (chunk[0] < prog) {
        return 0;
    }
    return (char *)chunk + chunk[prog + 1];
}

void *vab_get_progchunk(int i, unsigned int prog)
{
    Vab *vab = &B_000E2200[i];
    unsigned short *chunk;

    if (!vab_check_alive(i)) {
        return 0;
    }
    if (vab->header == 0) {
        return 0;
    }
    chunk = (unsigned short *)vab->header->chunk[0];
    if (chunk == 0) {
        return 0;
    }
    if ((int)chunk & 1) {
        return 0;
    }
    if (chunk[0] < prog) {
        return 0;
    }
    if (chunk[prog + 1] == 0xFFFF) {
        return 0;
    }
    return (char *)chunk + chunk[prog + 1];
}

char *vab_get_splitchunk(char *p)
{
    if (p != 0) {
        return p + 8;
    }
    return 0;
}

unsigned char *vab_get_veltbl(int i, int *size)
{
    *size = vabTbl[i].vel.size;
    return vabTbl[i].vel.table;
}

int vab_get_lfotbl_param(int i, int *rate, int *depth)
{
    int d = vabTbl[i].lfo.depth;
    int r = vabTbl[i].lfo.rate;

    *depth = d;
    *rate = r;
    return vabTbl[i].lfo.table;
}

int vab_set_semastervol(int arg0, int arg1)
{
    int *temp_v1;
    int temp_v0;

    temp_v1 = (int *)(B_000E2210 + (arg0 * 0x2C));
    temp_v0 = *temp_v1;
    *temp_v1 = arg1;
    return temp_v0;
}

int vab_get_semastervol(int id)
{
    return *(int *)(B_000E2210 + id * 0x2C);
}

int Sg2VabHdOpen(void *hd)
{
    int intr = DIntr();
    int id = get_vabid();
    int r = func_0002D5A8(&B_000E2200[id], hd) != -1 ? id : -1;

    if (intr != 0) {
        EIntr();
    }
    return r;
}

int Sg2VabGetBdSize(int id)
{
    Vab *v = &B_000E2200[id];

    int r;
    if (vab_check_alive(id) == 0) {
        return -1;
    }
    r = v->alive;
    if (r != 0) {
        r = B_000E2200[id].header->bdSize;
    } else {
        r = -1;
    }
    return r;
}

int Sg2VabBdOpen(int id, int bd)
{
    Vab *v = &B_000E2200[id];

    if (vab_check_alive(id) == 0) {
        return -1;
    }
    v->info = bd;
    return 0;
}

int Sg2VabClose(int arg0)
{
    if (vab_check_alive(arg0) == 0) {
        return -1;
    }
    Sg2SmfpVabStopSndOff(arg0);
    Sg2SepVabStopSndOff(arg0);
    return Sg2VabHdClose(arg0);
}

int Sg2VabHdClose(int id)
{
    if (vab_check_alive(id) == 0) {
        return -1;
    }
    vabClear[id].f0 = 0;
    vabClear[id].f4 = 0;
    vabClear[id].f8 = 0;
    vabClear[id].fC = 0;
    vabClear[id].f10 = 0;
    vabClear[id].f14 = 0;
    vabClear[id].f18 = 0;
    vabClear[id].f1C = 0;
    vabClear[id].f20 = 0;
    vabClear[id].f24 = 0;
    vabClear[id].f28 = 0;
    return 0;
}

int Sg2VabInit(int reserved)
{
    int i;
    for (i = 0; i < 8; i++)
        Sg2VabHdClose(i);
    return 0;
}
