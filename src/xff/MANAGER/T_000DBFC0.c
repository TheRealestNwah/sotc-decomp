/* Parked attempt: 13 differing words, try_compilers -O2 -G0 -fno-strict-aliasing (192 without).
 * schedAdpcmFunc (set by adpcmMgrInit): under B_0014F8B8, steps the three ADPCM stream
 * slots in B_0014E898 (play, pause, mode change, close, buffer queues), then runs
 * Sg2ExStAdpcmTickProc on each active slot.
 * The flags word at 0x3C is unsigned int bitfields in an 8-byte aligned struct (ld/sd
 * 0x38 like the Original), and the mask operations are bitfield stores and tests
 * (146 -> 45). The final tick loop is a for loop over n < 3, which gcc turns into the
 * Original's countdown (45 -> 24). WaitSema, SignalSema and Sg2ExStAdpcmPlay return int;
 * the dead return value in $v0 moves the following lui and ld into $v1 as in the
 * Original (24 -> 13).
 * Left: the loop setup builds B in $v0 and copies it to $s2 (likely a loop
 * strength-reduction giv the C doesn't reproduce), and the order of the mode-bits stack
 * reload and the mask constant in the mode-change store.
 */
#ifdef NONMATCHING
typedef struct AdpcmBuf {
    unsigned int pos;
    int unk4;
    int unk8;
    int unkC;
    int seg;
    struct AdpcmBuf *next;
} AdpcmBuf;

#define F_START (1UL << 32)
#define F_PLAYING (1UL << 33)
#define F_B34 (1UL << 34)
#define F_LOADING (1UL << 35)
#define F_READY (1UL << 36)
#define F_CLOSE (1UL << 37)
#define F_FADE (1UL << 39)
#define F_MODE (3UL << 46)

typedef struct {
    int active;
    int pad4;
    int unk8;
    int slots[12];
    unsigned int start : 1;
    unsigned int playing : 1;
    unsigned int b34 : 1;
    unsigned int loading : 1;
    unsigned int ready : 1;
    unsigned int close : 1;
    unsigned int b38 : 1;
    unsigned int fade : 1;
    unsigned int loop : 1;
    unsigned int cur : 5;
    unsigned int mode : 2;
    unsigned int rest : 16;
    int paused;
    int *done;
    unsigned int tick;
    int pad4C;
    float vol;
    char pad54[0x264 - 0x54];
    AdpcmBuf *free;
    AdpcmBuf *queue;
    AdpcmBuf *tail;
    AdpcmBuf *list;
    char pad274[0x280 - 0x274];
    char work[0x560 - 0x280];
} __attribute__((aligned(8))) AdpcmSlot;

typedef struct { char pad0[0x10]; unsigned int base; } AdpcmFile;

extern void *DldSysUndefSymbol;
extern AdpcmFile SH_AdpcmFileDEFAULT;
extern char RO_0011B1F0[];
extern int getSoundMode(void);
extern int WaitSema(int);
extern int SignalSema(int);
extern void (*adpcmScriptTickProc)(int);
extern AdpcmSlot B_0014E898[3];
extern int B_0014F8B8;
extern unsigned int B_0014E890;
extern int D_00139BE0;
extern int D_00139BE4;
extern int D_00139BE8;
extern void Sg2ExStAdpcmSetOutputMode(void *, int);
extern int Sg2ExStAdpcmPlay(void *);
extern void Sg2ExStAdpcmPause(void *);
extern void Sg2ExStAdpcmCont(void *);
extern void Sg2ExStAdpcmClose(void *);
extern void Sg2ExStAdpcmTickProc(void *);
extern unsigned int soundGetTickProcCnt(void);
extern void iosJumpRecoverPoint(char *);
extern void sheetMgrAdpcmIntLoad(int, int, int, int, int, int, int *);
extern void sheetMgrNopSegmentIndex(int *);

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
    slot = B_0014E898;
    work = B_0014E898[0].work;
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
            if (slot->unk8 & 1) {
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
                if (b->unk8) {
                    AdpcmFile *sh = DldSysUndefSymbol == &SH_AdpcmFileDEFAULT ? 0 : &SH_AdpcmFileDEFAULT;
                    unsigned int idx;
                    if (!sh)
                        iosJumpRecoverPoint(RO_0011B1F0);
                    idx = (b->pos - sh->base) / 20;
                    if (!D_00139BE0)
                        sheetMgrAdpcmIntLoad(i, idx, b->unk4, b->unk8, b->unkC, D_00139BE4, &b->seg);
                    else
                        sheetMgrNopSegmentIndex(&b->seg);
                }
            }
        }
        if (!slot->close) {
        } else if (!slot->fade || slot->vol == 0.0f) {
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
                if (!c->unk8 || (unsigned int)(c->seg - 0xDEAF) < 2) {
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
#endif
