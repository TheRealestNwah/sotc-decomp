/* MANAGER ADPCM stream manager (func_000DB530 .. func_000DCCA8); its strings call it adpcmMgr. */
#include "port.h"
#include "manager/adpcm_manager.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* A menu drawn by createMenu, createParamMenu or createSheetMenu. */
typedef struct {
    int x00;
    int x04;
    void *data;
    int count;
} AdpcmMenu;

typedef struct {
    int x00[12];
    int x30;
} AdpcmParamMenu;

extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *, int, int);
extern int DldSysUndefSymbol;
extern AdpcmSheet SH_AdpcmFileDEFAULT;
extern AdpcmSheet SH_AdpcmSeqDEFAULT;
extern Ptn rootPtn;
extern AdpcmSlot B_0014E898[3];
extern unsigned int B_0014E890;
extern int B_0014F8B8;
extern int D_00139BE0;
extern int D_00139BE4;
extern int D_00139BE8;
extern float D_00139BF0;
extern int D_00139BF4;
extern int D_00139BF8;
extern int D_00139BFC;
extern AdpcmSeq *D_00139C00;
extern AdpcmParamMenu D_00139C68;
extern AdpcmMenu D_00139CA0;
extern int D_00139DD8[];
extern int D_00139E08;
extern AdpcmMenu D_00139E10;
extern void (*adpcmScriptTickProc)(int);
extern void *schedAdpcmFunc;
extern void *schedAdpcmTickProc;

extern int WaitSema(int);
extern int SignalSema(int);
extern int iosCreateSema(int, int, int);
extern void iosJumpRecoverPoint(const char *, ...);
extern int LoaderSysCheckCDBootMode(void);
extern int LoaderSysEntryExternalIopMemoryList(int);
extern void *sceSifAllocSysMemory(int, int, void *);
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosFree(void *);
extern void iosEE2IopRequest(void *, void *, int, int *);
extern int iosEE2IopEndChk(int);
extern int getSoundMode(void);
extern unsigned int soundGetTickProcCnt(void);
extern void sheetMgrAdpcmIntLoad(int, int, int, int, int, int, int *);
extern void sheetMgrNopSegmentIndex(int *);
extern void createMenu(void *, int);
extern void createParamMenu(void *, int);
extern void createSheetMenu(void *, int);
extern void Sg2ExStAdpcmInit(void);
extern void Sg2ExStAdpcmSlotReserv(int, int);
extern void Sg2ExStAdpcmSetSignal(void *);
extern void Sg2ExStAdpcmWorkClear(void *, int);
extern int Sg2ExStAdpcmOpen(void *, int, int, int, int, int);
extern void Sg2ExStAdpcmSetLsn(void *, int);
extern void Sg2ExStAdpcmSetUserParam(void *, void *);
extern AdpcmSlot *Sg2ExStAdpcmGetUserParam(int);
extern void Sg2ExStAdpcmPreLoad(void *);
extern void Sg2ExStAdpcmSetOutputMode(void *, int);
extern int Sg2ExStAdpcmPlay(void *);
extern void Sg2ExStAdpcmPause(void *);
extern void Sg2ExStAdpcmCont(void *);
extern void Sg2ExStAdpcmClose(void *);
extern void Sg2ExStAdpcmTickProc(void *);
extern void Sg2ExStAdpcmVolumePercent(void *, int);
extern void Sg2ExStAdpcmTrkVolumeDirect(void *, int, int, int);
extern void Sg2ExStAdpcmPitchPercent(void *, int);

static void func_000DB530(AdpcmSlot *o, int a1, int *out1, AdpcmFile **out2, int *out3);
static void func_000DB778(AdpcmSlot *o, int n, int arg);
static void func_000DBC88(void);
static void T_000DBFC0(void);
static void func_000DC448(void);
static int func_000DC8F8(int handle, int command, int arg, int value);
static void func_000DCCA8(unsigned int ch, int end, void *x04, int *seg, int user);

/* Maps a read of a1 sectors at the stream position to a length, file and start address, crossing into the next
 * segment (the seek callback fills seq.seg) or past the loop end. */
static void func_000DB530(AdpcmSlot *o, int a1, int *out1, AdpcmFile **out2, int *out3)
{
    int base = o->pos;
    AdpcmSeekFn fn = o->seek;
    AdpcmFile *res = o->file;
    int pos = base + a1;
    AdpcmData *seg;
    int lo;

    if (fn != 0) {
        unsigned int index = (unsigned int)((char *)B_0014E898 - (char *)o) / sizeof(AdpcmSlot);
        int cur;

        seg = res->data;
        lo = seg->end;
        if (base < lo && !(pos < lo)) {
            AdpcmSheet *sheet;
            AdpcmFile *e;

            fn(index, lo, &o->seq, &cur, o->user);
            cur = o->cur + 1;
            while (1) {
                if (cur >= 12)
                    cur = 0;
                if (o->seq.seg[cur] != 0) {
                    o->cur = cur;
                    sheet = DldSysUndefSymbol == (int)&SH_AdpcmFileDEFAULT ? 0 : &SH_AdpcmFileDEFAULT;
                    e = sheet->data;
                    e += o->seq.seg[cur];
                    break;
                }
                cur++;
            }
            if (e == o->file) {
                *out3 = e->data->addr + (pos - lo);
                *out1 = pos - o->pos;
            } else {
                *out3 = e->data->addr;
                *out1 = lo - o->pos;
            }
            *out2 = e;
            return;
        }
    }
    seg = res->data;
    {
        int end = seg->end;
        if (base < end && !(pos < end)) {
            *out1 = pos - base;
            *out3 = seg->addr + (pos - end);
            *out2 = o->file;
            if (seg->preload == 0) {
                o->b40 = 1;
            }
        } else {
            *out1 = a1;
            *out2 = o->file;
            *out3 = o->pos + a1;
        }
    }
}

#ifdef TARGET_PC
#define ASSERT(c) do { if (!(c)) do { \
    __builtin_trap(); /* break 0 */ \
} while (0); } while (0)
#else
#define ASSERT(c) do { if (!(c)) __asm__ __volatile__("break 0"); } while (0)
#endif

/* Queues n sectors of reads into the IOP ring buffer. */
static void func_000DB778(AdpcmSlot *o, int n, int arg)
{
    int got, pos;
    AdpcmFile *res;

    o->b34 = 1;
    while (n > 0) {
        int remain;
        int addr;
        int base;
        AdpcmFile *cur;

        func_000DB530(o, n, &got, &res, &pos);
        addr = o->addr;
        cur = o->file;
        remain = got;
        base = o->pos;
        if (!(addr < o->iopEnd)) {
#ifdef TARGET_PC
            {
                __builtin_trap(); /* break 0 */
            }
#else
            __asm__ __volatile__("break 0");
#endif
        }
        while (remain > 0) {
            int chunk = (o->iopEnd - addr) / 2048;
            AdpcmBuf *t;

            if (remain < chunk) {
                chunk = remain;
            }
            t = o->tail;
            ASSERT(chunk > 0);
            if (t != 0 && t->file == cur && t->base + t->count == base && t->addr + (t->count << 11) == addr) {
                t->count += chunk;
            } else {
                AdpcmBuf *s = o->list;
                AdpcmBuf *prev = 0;
                AdpcmBuf *e;

                while (s != 0) {
                    AdpcmBuf *next = s->next;
                    if (s->count == 0 || (unsigned int)(s->tag - 0xDEAF) < 2) {
                        s->next = o->free;
                        o->free = s;
                        if (prev != 0) {
                            prev->next = next;
                        } else {
                            o->list = next;
                        }
                    } else {
                        prev = s;
                    }
                    s = next;
                }
                e = o->free;
                if (e != 0) {
                    o->free = e->next;
                    e->next = 0;
                }
                e->addr = addr;
                e->base = base;
                e->count = chunk;
                e->file = cur;
                e->next = 0;
                if (o->tail != 0) {
                    o->tail->next = e;
                } else {
                    o->queue = e;
                }
                o->tail = e;
            }
            o->addr += chunk << 11;
            o->pos += chunk;
            if (o->addr == o->iopEnd) {
                o->addr = o->iopBuf;
            }
            remain -= chunk;
            base = o->pos;
            addr = o->addr;
        }
        n -= got;
        o->file = res;
        o->pos = pos;
    }
}

int _adpcmOpenReq(AdpcmSeq *seq, int start, AdpcmSeekFn seek, int user)
{
        AdpcmSheet *m = DldSysUndefSymbol == (int)&SH_AdpcmFileDEFAULT ? 0 : &SH_AdpcmFileDEFAULT;
    AdpcmFile *file = m->data;
    AdpcmSlot *e;
    int i;
    int r;

    file += seq->seg[0];
    for (i = 0; i < 3; i++) {
        e = &B_0014E898[i];
        if (e->active == 0)
            goto found;
    }
    return -1;
found:
    memcpy(&e->seq, seq, sizeof(AdpcmSeq));
    e->cur = 0;
    Sg2ExStAdpcmWorkClear(e->work, 0x3B);
    e->start = start & 1;
    e->playing = 0;
    e->loading = 1;
    e->b34 = 0;
    e->ready = 0;
    e->close = 0;
    e->b38 = 0;
    e->fade = 0;
    e->vol = 100.0f;
    e->volStep = 0.0f;
    e->lastMaster = -1.0f;
    e->volTarget = 100.0f;
    e->pitchStep = 100.0f;
    e->pitchTarget = 100.0f;
    e->pitch = 100.0f;
    e->pan = e->volStep;
    e->lastPan = e->volStep;
    e->tick = soundGetTickProcCnt();
    e->b40 = 0;
    e->active = 1;
    {
        int spu;

        e->seek = seek;
        e->user = user;
        e->paused = 0;
        e->file = file;
        e->pos = 0;
        e->addr = e->iopBuf;
        spu = e->spuAddr;
        r = Sg2ExStAdpcmOpen(e->work, (int)file->data, e->iopBuf, D_00139BE4, spu, 0x4000);
    }
    if (r != 0)
        iosJumpRecoverPoint("_adpcmOpenReq:Sg2ExStAdpcmOpen error %d\n", r);
    Sg2ExStAdpcmSetLsn(e->work, 0);
    Sg2ExStAdpcmSetUserParam(e->work, e);
    Sg2ExStAdpcmPreLoad(e->work);
    return i;
}

/* Ramps the streams' volume, pan and pitch, scaled by the master volume that fades out while paused. */
static void func_000DBC88(void)
{
    int i;
    AdpcmSlot *c;
    float step, pan, t, v, l, r, p, d;
    int done;
    int li, ri;
    float *mp;

    if (D_00139BE8) {
        mp = &D_00139BF0;
        *mp = (*mp < 0.53f) ? 0.5f : *mp - 0.03f;
    } else {
        mp = &D_00139BF0;
        *mp = (0.97f < *mp) ? 1.0f : *mp + 0.03f;
    }

    WaitSema(B_0014F8B8);
    for (i = 0; i < 3; i++) {
        c = &B_0014E898[i];
        if (c->active == 0) {
            continue;
        }
        if (!c->playing) {
            continue;
        }
        step = c->volStep;
        pan = c->pan;
        if (step == 0.0f && c->lastMaster == D_00139BF0 && pan == c->lastPan) {
            continue;
        }
        done = 0;
        t = c->volTarget;
        t = (t > 100.0f) ? 100.0f : ((t < 0.0f) ? 0.0f : t);
        c->volTarget = t;
        c->lastMaster = D_00139BF0;
        if (c->vol < t) {
            c->vol = c->vol + step;
            if (t <= c->vol) {
                done = 1;
            }
        } else if (t < c->vol) {
            c->vol = c->vol - step;
            if (c->vol <= t) {
                done = 1;
            }
        } else {
            done = 1;
        }
        if (done) {
            c->volStep = 0.0f;
            c->vol = c->volTarget;
        }
        c->lastPan = pan;
        v = c->vol * D_00139BF0;
        if (pan == 0.0f) {
            Sg2ExStAdpcmVolumePercent(c->work, (int)v);
        } else {
            v = v * 127.0f;
            l = v;
            r = v;
            if (0.0f < pan) {
                /* Keeps v in $f1 so left scales it rather than its copy in r. */
                ASM_BARRIER("" : "+f"(v));
                l = v * (1.0f - pan);
            }
            if (pan < 0.0f) {
                r = r * (pan + 1.0f);
            }
            li = (int)l;
            ri = (int)r;
            Sg2ExStAdpcmTrkVolumeDirect(c->work, 0, li, ri);
            Sg2ExStAdpcmTrkVolumeDirect(c->work, 1, li, ri);
        }
        p = c->pitch;
        if (p == c->pitchTarget) {
            continue;
        }
        d = c->pitchTarget - p;
        if (0.0f < d && c->pitchStep < d) {
            d = c->pitchStep;
        } else if (d < 0.0f && d < -c->pitchStep) {
            d = -c->pitchStep;
        }
        c->pitch = p + d;
        Sg2ExStAdpcmPitchPercent(c->work, (int)(p + d));
    }
    SignalSema(B_0014F8B8);
}

/* schedAdpcmFunc: starts, pauses, feeds and closes the streams. */
static inline AdpcmBuf *popQueue(AdpcmSlot *s)
{
    AdpcmBuf *b = s->queue;
    AdpcmBuf *r = 0;
    if (b) {
        if (!(s->queue = b->next))
            s->tail = 0;
        r = b;
    }
    return r;
}

static void T_000DBFC0(void)
{
    AdpcmSlot *slot;
    AdpcmBuf *b;
    int i;
    char *work;
    int mode = getSoundMode() != 0 ? 2 : 1;

    WaitSema(B_0014F8B8);
    if (adpcmScriptTickProc)
        adpcmScriptTickProc(0);
    {
        /* Block-local copies give the Original's B -> $v0 -> $s2 copy before the loop. */
        AdpcmSlot *s0 = B_0014E898;
        char *w0 = B_0014E898[0].work;
        slot = s0;
        work = w0;
    }
    for (i = 0; i < 3; i++, slot++, work += sizeof(AdpcmSlot)) {
        unsigned int t;
        int wait;

        if (!slot->active)
            continue;
        if (!slot->playing) {
            if (slot->start && slot->ready) {
                int m = getSoundMode() != 0 ? 2 : 1;
                Sg2ExStAdpcmSetOutputMode(work, m);
                Sg2ExStAdpcmPlay(work);
                slot->playing = 1;
                slot->mode = m;
            }
        } else {
            if (mode != slot->mode) {
                Sg2ExStAdpcmSetOutputMode(work, mode);
                slot->mode = mode;
            }
            if (slot->seq.x04 & 1) {
                if (D_00139BE8) {
                    if (!slot->paused) {
                        Sg2ExStAdpcmPause(work);
                        slot->paused = 1;
                    }
                } else if (slot->paused) {
                    Sg2ExStAdpcmCont(work);
                    slot->paused = 0;
                }
            }
        }
        t = soundGetTickProcCnt();
        wait = 0;
        if (!slot->loading)
            wait = t - slot->tick < B_0014E890;
        if (!wait) {
            slot->tick = t;
            while ((b = popQueue(slot)) != 0) {
                b->next = slot->list;
                slot->list = b;
                if (b->count) {
                    AdpcmSheet *sh = DldSysUndefSymbol == (int)&SH_AdpcmFileDEFAULT ? 0 : &SH_AdpcmFileDEFAULT;
                    unsigned int idx;
                    if (!sh)
                        iosJumpRecoverPoint("adpcmMgr:segHeader not resolve\n");
                    idx = ((unsigned int)b->file - (unsigned int)sh->data) / sizeof(AdpcmFile);
                    if (!D_00139BE0)
                        sheetMgrAdpcmIntLoad(i, idx, b->base, b->count, b->addr, D_00139BE4, &b->tag);
                    else
                        sheetMgrNopSegmentIndex(&b->tag);
                }
            }
        }
        if (!slot->close) {
        } else if (!slot->fade || slot->volStep == 0.0f) {
            {
                slot->close = 0;
                slot->fade = 0;
                Sg2ExStAdpcmClose(work);
                if (slot->done)
                    *slot->done = 1;
                slot->active = 0;
            }
        }
        if (slot->b34 && slot->loading) {
            int cnt = 0;
            AdpcmBuf *prev = 0;
            AdpcmBuf *next;
            AdpcmBuf *c;
            for (c = slot->list; c; c = next) {
                next = c->next;
                if (!c->count || (unsigned int)(c->tag - 0xDEAF) < 2) {
                    c->next = slot->free;
                    slot->free = c;
                    if (prev)
                        prev->next = next;
                    else
                        slot->list = next;
                } else {
                    cnt++;
                    prev = c;
                }
            }
            if (!cnt)
                slot->loading = 0;
        }
    }
    SignalSema(B_0014F8B8);
    {
        AdpcmSlot *p;
        int n;
        for (n = 0; n < 3; n++) {
            p = &B_0014E898[n];
            if (p->active)
                Sg2ExStAdpcmTickProc(p->work);
        }
    }
}

/* Clears the slots and gives each its IOP buffer, SPU address and free buffer list. */
static void func_000DC448(void)
{
    int i;
    int j;
    int spu;
    AdpcmSlot *s;
    void *tmp;
    void *buf;
    int id;

    memset(B_0014E898, 0, sizeof(B_0014E898));
    spu = 0x1E0000;
    for (i = 0; i < 3; i++) {
        s = &B_0014E898[i];
        Sg2ExStAdpcmWorkClear(s->work, 0);
        s->iopBuf = (int)sceSifAllocSysMemory(0, D_00139BE4, 0);
        if (s->iopBuf == 0)
            iosJumpRecoverPoint("adpcmFileInit: iop buf not allocate\n");
        buf = (void *)s->iopBuf;
        s->spuAddr = spu;
        s->iopEnd = (int)((char *)buf + D_00139BE4);
        LoaderSysEntryExternalIopMemoryList(s->iopBuf);
        s->free = s->bufs;
        s->tail = 0;
        s->queue = 0;
        s->list = 0;
        for (j = 0; j < 19; j++)
            s->bufs[j].next = &s->bufs[j + 1];
        s->bufs[j].next = 0;
        if (D_00139BE0 != 0) {
            tmp = iosMallocAlign(&rootPtn, D_00139BE4, 16);
            memset(tmp, 0, D_00139BE4);
            iosEE2IopRequest(tmp, (void *)s->iopBuf, D_00139BE4, &id);
            while (iosEE2IopEndChk(id) == 0)
                ;
            iosFree(tmp);
        }
        spu += 0x8000;
    }
}

#ifndef TARGET_PC
__asm__(".align 3"); /* issue 5935: ee-as mis-encodes the indexed load's lui */
#endif

int adpcmOpenChkComplete(int ch)
{
    return B_0014E898[ch].ready;
}

void adpcmPlay(int channel, float volume)
{
    AdpcmSlot *work = &B_0014E898[channel];
    int mode = 2;
    if (getSoundMode() == 0)
        mode = 1;
    Sg2ExStAdpcmSetOutputMode(work->work, mode);
    Sg2ExStAdpcmPlay(work->work);
    work->playing = 1;
    work->vol = volume;
    work->mode = mode;
}

void adpcmCloseReq(int ch, int *done)
{
    AdpcmSlot *c = &B_0014E898[ch];

    c->done = done;
    if (done != 0) {
        *done = 0;
    }
    c->close = 1;
}

void adpcmCloseFadeReq(int ch, int *done, float step)
{
    AdpcmSlot *c = &B_0014E898[ch];

    c->volStep = step;
    c->volTarget = 0;
    c->fade = 1;
    c->done = done;
    if (done != 0) {
        *done = 0;
    }
    c->close = 1;
}

void adpcmCloseFadeSetVol(int ch, float step)
{
    AdpcmSlot *c = &B_0014E898[ch];

    if (c->vol != 0.0f) {
        c->volStep = step;
    }
}

int adpcmCloseChkComplete(int arg0)
{
    return arg0 == 1;
}

void adpcmDeleteAdpcmSeq(int i)
{
    AdpcmSlot *s = &B_0014E898[i];

    s->b38 = 1;
}

void adpcmSetVol(int channel, float volume, float step)
{
    AdpcmSlot *work = &B_0014E898[channel];
    if (!work->fade) {
        *(volatile float *)&work->volTarget = volume;
        *(volatile float *)&work->volStep = step;
    }
}

void adpcmSetPitch(int channel, float pitch, float step)
{
    AdpcmSlot *work = &B_0014E898[channel];
    work->pitchTarget = pitch;
    work->pitchStep = step;
}

void adpcmSetPan(int i, float f)
{
    B_0014E898[i].pan = f;
}

void adpcmMgrInit(void)
{
    int *p;
    int mode = LoaderSysCheckCDBootMode();

    p = &B_0014E890;

    if (mode == 1) {
        D_00139BE0 = mode;
        D_00139BE4 = 0x20000;
    }
    *p = LoaderSysCheckCDBootMode() == 1 ? 0xB4 : 0x168;
    B_0014F8B8 = iosCreateSema(1, 1, 0);
    Sg2ExStAdpcmInit();
    Sg2ExStAdpcmSlotReserv(0, 6);
    func_000DC448();
    schedAdpcmFunc = T_000DBFC0;
    schedAdpcmTickProc = func_000DBC88;
    Sg2ExStAdpcmSetSignal(func_000DC8F8);
}

void adpcmGamePause(int arg0)
{
    D_00139BE8 = arg0;
}

/* The test menus' strings (their tables are still in .data as assembly). */
static const char RO_0011B238[] __attribute__((aligned(8))) = "\310\364\244\323\300\350";
static const char RO_0011B240[] __attribute__((aligned(8))) =
    "\245\307\245\320\245\303\245\260" "\245\321\245\351\245\341\241\274\245\277";
static const char RO_0011B258[] __attribute__((aligned(8))) = "debugparam";
static const char RO_0011B268[] __attribute__((aligned(8))) = "ADPCMJUMP\245\267\241\274\245\261\245\363\245\271";
static const char RO_0011B280[] __attribute__((aligned(8))) = "JUMP";
static const char RO_0011B288[] __attribute__((aligned(8))) = "NEXT";
static const char RO_0011B290[] __attribute__((aligned(8))) = "LOOP";
static const char RO_0011B298[] __attribute__((aligned(8))) = "PLAY\245\341\245\313\245\345\241\274";
static const char RO_0011B2A8[] __attribute__((aligned(8))) = "ADPCMPLAYMENU";
static const char RO_0011B2B8[] __attribute__((aligned(8))) = "ADPCM\245\267\241\274\245\261\245\363\245\271";

/* The Sg2ExStAdpcm signal callback. */
static int func_000DC8F8(int handle, int command, int arg, int value)
{
    AdpcmSlot *user = Sg2ExStAdpcmGetUserParam(handle);
    int ret = 0;

    switch (command) {
    case 1:
        func_000DB778(user, value / 2048, arg);
        ret = 0;
        break;
    case 16:
        user->ready = 1;
        ret = 0;
        break;
    case 2: case 3: case 4: case 5: case 6: case 7:
        break;
    case 8:
        ret = user->loading ? -1 : 0;
        break;
    case 9: case 10: case 11: case 12: case 13: case 14: case 15:
        break;
    }
    return ret;
}

int adpcmLoadStsFile(SheetEvent *event, int unused, int size)
{
    void *b = iosMallocAlign(&rootPtn, size, 16);
    AdpcmSheet *sheet = (AdpcmSheet *)sheetFileGetDataAdrs(event);
    sheetFileRead(event, b, size);
    sheet->data = b;
    return 0;
}

static void func_000DCA30(void)
{
    D_00139BF8 = 1;
}

static void func_000DCA40(void)
{
    D_00139BF8 = 0;
}

static void func_000DCA50(void)
{
    D_00139BF8 = 2;
}

static int *func_000DCA60(void)
{
    return &D_00139BFC;
}

static void func_000DCA70(void *a0, void *a1, int *idx)
{
    AdpcmSheet *t;

    if (D_00139C68.x30 == 0) {
        t = &SH_AdpcmSeqDEFAULT != (AdpcmSheet *)DldSysUndefSymbol ? &SH_AdpcmSeqDEFAULT : 0;
        D_00139C00 = t->data;
        D_00139C00 += *idx;
        createParamMenu(&D_00139C68, 0);
    }
}

static void func_000DCAF0(void)
{
    AdpcmSheet *s;

    D_00139BF4 = 1;
    s = (AdpcmSheet *)DldSysUndefSymbol != &SH_AdpcmSeqDEFAULT ? &SH_AdpcmSeqDEFAULT : 0;
    D_00139CA0.data = s->data;
    D_00139CA0.count = s->count;
    createSheetMenu(&D_00139CA0, 0);
}

static void T_000DCB48(void *a, void *b, int *sel)
{
    AdpcmSheet *m = DldSysUndefSymbol == (int)&SH_AdpcmSeqDEFAULT ? 0 : &SH_AdpcmSeqDEFAULT;
    AdpcmSeq *seq = (AdpcmSeq *)m->data + *sel;
    int cur = D_00139E08;

    if (cur >= 0) {
        AdpcmSlot *e;

        D_00139E08 = -1;
        e = &B_0014E898[cur];
        e->close = 1;
        e->done = 0;
    }
    D_00139E08 = _adpcmOpenReq(seq, 1, func_000DCCA8, 0);
    createMenu(D_00139DD8, 0);
}

static void T_000DCC00(void)
{
    int i = D_00139E08;

    if (i >= 0) {
        AdpcmSlot *s = &B_0014E898[i];
        D_00139E08 = -1;
        s->close = 1;
        s->done = 0;
    }
    D_00139BF4 = 0;
}

void createAdpcmTest(void)
{
    AdpcmSheet *s;

    D_00139BF4 = 1;
    s = (AdpcmSheet *)DldSysUndefSymbol != &SH_AdpcmSeqDEFAULT ? &SH_AdpcmSeqDEFAULT : 0;
    D_00139E10.data = s->data;
    D_00139E10.count = s->count;
    createSheetMenu(&D_00139E10, 0);
}

/* The test menu's seek callback. */
static void func_000DCCA8(unsigned int ch, int end, void *x04, int *seg, int user)
{
    AdpcmSeq *v;

    switch (D_00139BF8) {
    case 0:
        *seg = -2;
        return;
    case 1:
        break;
    default:
        v = D_00139C00;
        D_00139C00 = 0;
        if (v) {
            *seg = D_00139BFC;
            return;
        }
        break;
    }
    *seg = -1;
}
