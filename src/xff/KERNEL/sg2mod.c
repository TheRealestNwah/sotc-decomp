typedef struct {
    int command;
    int args[2];
} StreamCommand;

typedef struct {
    int left, right;
} VolumePercent;

/* An Sg2 Ex ADPCM stream: field names follow what the code does with each offset. */
typedef struct {
    int state; /* 0x00 */
    int unknown04;
    unsigned int flags; /* 0x08 */
    char unknown0C[0x20];
    int format;              /* 0x2C */
    int pitch;               /* 0x30 */
    int loop;                /* 0x34 */
    int loopSec;             /* 0x38 */
    int loopNum;             /* 0x3C */
    int left[8];             /* 0x40 */
    int right[8];            /* 0x60 */
    int dsp[8];              /* 0x80 */
    unsigned long channels;  /* 0xA0 */
    StreamCommand queue[32]; /* 0xA8 */
    int read;                /* 0x228 */
    int write;               /* 0x22C */
    int buffer;              /* 0x230 */
    int bufferSize;          /* 0x234 */
    int unknown238;
    int unknown23C;
    int start;                /* 0x240 */
    int end;                  /* 0x244 */
    int position;             /* 0x248 */
    VolumePercent percent[8]; /* 0x24C */
    VolumePercent backup[8];  /* 0x28C */
    int volume;               /* 0x2CC */
    int volume_backup;        /* 0x2D0 */
    int readAddress;          /* 0x2D4 */
    int unknown2D8;
    int userParam; /* 0x2DC */
} Stream;

typedef int (*StreamSignal)(Stream *, int, int, int);

/* Views of the first words of a Mod, used through their own labels inside B_000C5C18. */
typedef struct {
    int word;
    char pad[0x9AC];
} ModWord;

typedef struct {
    unsigned char buf[0x200];
    int wp;
    char pad[0x7AC];
} MidiOut;

typedef struct {
    unsigned char buf[0x200];
    int wp;
    int rp;
    unsigned char msg[0x40];
    int len;
} MidiIn;

typedef struct {
    int owner;
    int unk4;
    int unk8;
    int pan;
    int mute;
    int vol;
    char pad18[8];
    int unk20;
    int reverb;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    short phase[2];
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    short unk5C;
    short unk5E;
    short unk60;
    short unk62;
    char unk64;
    char unk65;
    char unk66;
    char unk67;
    int on;
    int unk6C;
} ModCh;

typedef struct {
    int vab;
    int slotClass;
    char info8[4];
    int infoC;
    int active;
    int type;
    int x18;
    int tgt0;
    int tgt1;
    int step0;
    int step1;
    int fading;
    int x30;
    int cur0;
    int cur1;
    int x3C;
    int x40;
    int x44;
    char pad48[4];
    int unk4C;
    int unk50;
    int unk54;
    void *unk58;
    void *unk5C;
    int unk60;
    MidiIn in;
    ModCh ch[16];
} Mod;

typedef struct {
    void (*func)(void);
    int len;
} EvEntry;

extern volatile int B_000C5B38;
extern int B_000C5B3C;
extern int B_000C5B40[];
extern StreamSignal B_000C5C00;
extern int B_000D9218;
extern char D_000410F8[];
extern Mod B_000C5C18[];
extern ModWord B_000C5C1C[];
extern ModWord B_000C5C28[];
extern MidiOut B_000C5C7C[];
extern EvEntry channel_ev[];
extern EvEntry systemcommon_ev[];
extern unsigned char *B_000C5C0C;
extern Mod *B_000C5C10;
extern unsigned int B_000C5C08;

extern int Sg2StAdpcmSetVolume(unsigned long id, unsigned int l, int r);
extern int Sg2StAdpcmSetPitch(unsigned long, int);
extern int Sg2StAdpcmPlay(long);
extern int Sg2StAdpcmStop(unsigned long);
extern int Sg2StAdpcmIopReadAdr(int);
extern int Sg2StAdpcmClose(int);
extern void Sg2SlotSetReverbOffBit(int, int);
extern void Sg2SlotSetReverbOnBit(int, int);
extern int Sg2SlotFindSlotClass(int *out, int cls);
extern int Sg2SlotFindSlotClassCh(int *slots, int cls, int ch);
extern int Sg2SlotCheckSlotClass(int);
extern int Sg2SlotGetSlotClassIdx(int);
extern int Sg2SlotSetOutputMode(int);
extern void Sg2SlotSetKeyOffBit(int, int);
extern void Sg2SlotSetAdsr(int, int, int);
extern void Sg2SlotSetPause(int slot, int pause);
extern void Sg2SlotSetMute(int slot, int mute);
extern void Sg2SlotSetMasVol(int s, int l, int r);
extern void Sg2SlotSetSeMasVol(int s, int v);
extern void Sg2SlotSetMasPan(int s, int v);
extern void Sg2SlotSetMasTune(int s, int v);
extern void Sg2SlotSetVolPhase(int s, int a, int b);
extern void Sg2SlotSetVol(int s, int v);
extern void Sg2SlotSetPan(int s, int v);
extern int Sg2CtrlEntryTickProcById(int id, void (*proc)(void));
extern int vab_check_alive(void);
extern void vab_get_info(int, void *, void *);
extern void *vab_get_lfotbl_param(int, int *, void **);
extern int vab_get_veltbl(int, int *);
extern int DIntr(void);
extern int EIntr(void);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *p, int c, unsigned int n);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int sprintf(char *, const char *, ...);

static inline unsigned long channelMask(int channel) { return 1UL << channel; }

static inline int coreForChannel(unsigned long channel) { return !(channel < 24); }

static inline int bitForChannel(unsigned long channel) {
    if (channel < 24)
        return 1 << (int)channel;
    return 1 << (int)(channel - 24);
}

int Sg2ExStAdpcmGetUserParam(Stream *stream) { return stream->userParam; }

/* Nested view of a Stream: the Original's addressing only comes out of these nested members. */
typedef struct {
    char unknown00[0x1C];
    int format;
    char unknown20[0x10];
    int left[8];
    int right[8];
} Volume;

typedef struct {
    int unknown00;
    Volume volume;
    char unknown74[0x1CC];
    int percent[8][2];
} Track;

typedef struct {
    int state;
    char unknown04[8];
    Track track;
} StreamTrack;

static int func_000205D0(Stream *base, int channel, int index) {
    StreamTrack *stream = (StreamTrack *)base;
    int l = stream->track.volume.left[index] * stream->track.percent[index][0] / 100;
    int r = stream->track.volume.right[index] * stream->track.percent[index][1] / 100;

    if (l >= 0x4000)
        l = 0x3FFF;
    if (r >= 0x4000)
        r = 0x3FFF;
    if (B_000C5B38 == 0 || B_000C5B38 == 2) {
        if (r < l)
            r = l;
        else
            l = r;
        if ((B_000C5B38 & 2) && stream->track.volume.format == 0x20000) {
            l /= 2;
            r /= 2;
        }
    }
    return Sg2StAdpcmSetVolume(1UL << channel, l, r);
}

int Sg2ExStAdpcmVolumePercent(Stream *stream, int percent) {
    unsigned long i;
    int channel;
    int result = -1;
    VolumePercent *volume = stream->percent;
    for (i = 0; i < 8; ++i, ++volume) {
        volume->right = percent;
        volume->left = percent;
    }
    if (stream->state < 16)
        return -1;
    {
        i = 0;
        channel = 0;
        for (; i < 48; ++i) {
            if (stream->channels & channelMask((int)i)) {
                func_000205D0(stream, (int)i, channel++);
                result = 0;
            }
        }
    }
    return result;
}

typedef struct {
    char pad30[0x30];
    int maxL[8];
    int maxR[8];
} Sg2Max;

typedef struct {
    char pad240[0x240];
    VolumePercent vol[8];
} Sg2VolTab;

/* One float variable for both channels: reusing it keeps (float)r after the first store.
   The two stores spell the v + trk * 8 address differently so gcc keeps the Original's
   copy and the 0x240/0x244 offsets. */
int Sg2ExStAdpcmTrkVolumeDirect(Stream *st, int trk, int l, int r) {
    unsigned long i;
    int n;
    long bit;
    float f;
    Sg2Max *m;
    int o;
    Sg2VolTab *v = (Sg2VolTab *)((char *)st + 0xC);

    o = trk * 4;
    m = (Sg2Max *)((char *)st + 0x10);
    f = l;
    f = 8191.0f / *(int *)((char *)(o + (int)m) + 0x30) * f / 127.0f;
    v->vol[trk].left = f;
    f = r;
    f = 8191.0f / m->maxR[trk] * f / 127.0f;
    ((Sg2VolTab *)((char *)v + trk * 8))->vol[0].right = f;
    if (st->state < 0x10)
        return -1;
    n = trk;
    for (i = 0; i < 0x30; i++) {
        bit = 1L << i;
        if (st->channels & bit) {
            if (--trk < 0) {
                func_000205D0(st, i, n);
                return 0;
            }
        }
    }
    return -1;
}

int Sg2ExStAdpcmTrkVolumePercent(Stream *stream0, int trk, int left, int right) {
    register Stream *stream __asm__("$8") = stream0;
    unsigned long i;
    int n;

    {
        register int off __asm__("$2") = trk * 8;
        register char *base __asm__("$3") = (char *)stream + 0xC;
        register char *q __asm__("$4") = (char *)(off + (int)base);
        __asm__("" : "+r"(q));
        {
            register char *g __asm__("$2") = q;
            __asm__ volatile("" : "+r"(g));
            *(int *)(g + 0x240) = left;
        }
        *(int *)(q + 0x244) = right;
    }
    if (stream->state < 16)
        return -1;
    n = trk;
    __asm__("" : "+r"(trk));
    for (i = 0; i < 48; ++i) {
        if (stream->channels & channelMask((int)i)) {
            if (--trk < 0) {
                func_000205D0(stream, (int)i, n);
                return 0;
            }
        }
    }
    return -1;
}

int Sg2ExStAdpcmTrkDspSw(Stream *stream, int track, int enabled) {
    unsigned long channels;
    unsigned long channel;
    if (stream->state < 16)
        return -1;
    channels = stream->channels;
    if (enabled == -1)
        enabled = stream->dsp[track];
    for (channel = 0; channel < 48; ++channel) {
        if (channels & channelMask((int)channel)) {
            if (--track >= 0)
                continue;
            switch (enabled) {
            case 0:
                Sg2SlotSetReverbOffBit(coreForChannel(channel), bitForChannel(channel));
                return 0;
            case 1:
                Sg2SlotSetReverbOnBit(coreForChannel(channel), bitForChannel(channel));
                return 0;
            }
            return 0;
        }
    }
    return -1;
}

static void ____VolReflection(Stream *stream) {
    unsigned long i;
    int channel;

    if (stream->state < 16)
        return;
    i = 0;
    channel = 0;
    for (; i < 48; ++i) {
        if (stream->channels & channelMask((int)i))
            func_000205D0(stream, (int)i, channel++);
    }
}

/* Copies 16 volume words between +0x24C and +0x28C: from +0x24C to +0x28C
   when restore is set, the other way otherwise. */
void ____VolPerBackup(Stream *stream, int restore) {
    char *st = (char *)stream;
    int *src;
    int *dst;
    int i;

    if (restore != 0) {
        src = (int *)(st + 0x24C);
        dst = (int *)(st + 0x28C);
    } else {
        src = (int *)(st + 0x28C);
        dst = (int *)(st + 0x24C);
    }
    for (i = 7; i >= 0; i--) {
        *dst++ = *src++;
        *dst++ = *src++;
    }
}

int Sg2ExStAdpcmPitchPercent(Stream *s, int pct) {
    s->volume = pct;
    if (s->state < 16)
        return -1;
    return Sg2StAdpcmSetPitch(s->channels, s->pitch * pct / 100);
}

int Sg2ExStAdpcmPlay(Stream *s) {
    int r;
    if (s->state == 8) {
        s->state = 0x10;
        r = Sg2StAdpcmPlay(s->channels);
        ____VolReflection(s);
        Sg2ExStAdpcmPitchPercent(s, s->volume);
    } else {
        s->flags |= 4;
    }
    return r;
}

int Sg2ExStAdpcmPause(Stream *p) {
    int s = p->state;
    if (s == 0x80)
        return -1;
    p->unknown04 = s;
    p->state = 0x80;
    return Sg2StAdpcmSetPitch(p->channels, 0);
}

int Sg2ExStAdpcmCont(Stream *p) {
    p->state = p->unknown04;
    return Sg2StAdpcmSetPitch(p->channels, p->pitch);
}

int Sg2ExStAdpcmStop(Stream *stream) {

    unsigned long channel;
    int *available;

    if (!B_000C5B3C) {
        available = B_000C5B40;
        for (channel = 0; channel < 48; ++channel, ++available) {
            if (stream->channels & channelMask((int)channel))
                *available = 1;
        }
    }
    if (stream->state < 16) {
        stream->state = 0;
        return -1;
    }
    stream->state = 0;
    return Sg2StAdpcmStop(stream->channels);
}

int Sg2ExStAdpcmIopReadAdr(Stream *stream, int track) {
    unsigned long channel;
    unsigned long channels = stream->channels;
    for (channel = 0; channel < 48; ++channel) {
        if (channels & channelMask((int)channel)) {
            if (--track < 0)
                return Sg2StAdpcmIopReadAdr((int)channel);
        }
    }
    return 0;
}

void Sg2ExStAdpcmSetOutputMode(Stream *st, int mode) {
    volatile int *p = &B_000C5B38;

    *p = mode;
    if (st != 0) {
        ____VolReflection(st);
    }
}

int Sg2ExStAdpcmLoopSecNum(Stream *stream, int *sec, int *num) {
    *sec = stream->loopSec;
    *num = stream->loopNum;
    return 0;
}

int Sg2ExStAdpcmGetBuffer(Stream *st, int *a, int *b, int *c, int *d) {
    *a = st->buffer;
    *b = st->bufferSize;
    *c = st->unknown238;
    *d = st->unknown23C;
    return 0;
}

void Sg2ExStAdpcmSetSignal(StreamSignal signal) { B_000C5C00 = signal; }

static void func_00020DE8(Stream *stream, int command, int arg0, int arg1) {
again:
    stream->queue[stream->write].command = command;
    stream->queue[stream->write].args[0] = arg0;
    arg0 = 0;
    stream->queue[stream->write++].args[1] = arg1;
    arg1 = 0;
    stream->write %= 32;
    if (command == 1 && (stream->flags & 8)) {
        command = 8;
        goto again;
    }
}

static inline void play(Stream *stream) { Sg2ExStAdpcmPlay(stream); }

static void func_00020E98(Stream *stream) {
    int ready;
    int status;

    switch (stream->state & ~0x8000) {
    case 0x10:
        break;
    case 0x40:
        Sg2ExStAdpcmStop(stream);
        if (!(stream->flags & 2)) {
            func_00020DE8(stream, 4, 0, 0);
            stream->flags |= 2;
        }
        break;
    case 0x20:
        stream->state = 0x10;
        stream->position = stream->start;
        break;
    case 2:
        status = stream->queue[stream->read].command;
        ready = 0;
        if (stream->flags & 0x10) {
            if (status == 0x10)
                ready = 1;
        } else if (stream->flags & 8) {
            if (status == 8)
                ready = 1;
        } else {
            ready = status == 1;
        }
        if (ready) {
            stream->state = 8;
            if (stream->flags & 4)
                play(stream);
        }
        break;
    }
}

/* Stream command queue pump. The first call's argument is a hard-register copy of
   stream set before the paused test, so the beqz delay slot is filled from before the
   branch as in the Original. */
static void func_00020FD0(Stream *stream) {
    int done = 0;
    int paused = stream->state & 0x8000;
    int ret;
    int state;

    do {
        if (stream->read != stream->write) {
            ret = B_000C5C00(stream, stream->queue[stream->read].command, stream->queue[stream->read].args[0],
                             stream->queue[stream->read].args[1]);
            if (ret >= 0) {
                switch (stream->queue[stream->read].command) {
                case 2:
                    ret = 0;
                    break;
                case 3:
                    ret = 1;
                    break;
                case 1:
                    stream->position += stream->queue[stream->read].args[1];
                    break;
                }
                {
                    register Stream *s __asm__("$4") = stream;
                    if (paused) {
                        unsigned int st = stream->state & ~0x8000;
                        ____VolPerBackup(s, 0);
                        ____VolReflection(stream);
                        Sg2ExStAdpcmPitchPercent(stream, stream->volume_backup);
                        stream->state = st;
                    }
                }
                func_00020E98(stream);
                stream->queue[stream->read].command = 0;
                stream->read = (stream->read + 1) % 32;
            } else {
                if (ret == -1 && !paused) {
                    ____VolPerBackup(stream, 1);
                    stream->volume_backup = stream->volume;
                    Sg2ExStAdpcmVolumePercent(stream, 0);
                    Sg2ExStAdpcmPitchPercent(stream, 0);
                    stream->state |= 0x8000;
                }
                done = 1;
            }
        } else {
            done = 1;
        }
    } while (!done);
}

static void func_00021198(Stream *stream) {
    int address;
    int size;
    int over;

    if (stream->state != 0x10)
        return;
    address = Sg2ExStAdpcmIopReadAdr(stream, 0);
    if (address == stream->readAddress)
        return;
    if (stream->readAddress < address)
        size = address - stream->readAddress;
    else
        size = stream->bufferSize - stream->readAddress;
    over = stream->position + size - stream->end;
    if (over >= 0)
        size = stream->end - stream->position;
    if (size > 0)
        func_00020DE8(stream, 1, stream->buffer + stream->readAddress, size);
    if (over >= 0) {
        if (stream->loop) {
            stream->state = 0x20;
            if (!(stream->flags & 1))
                func_00020DE8(stream, 2, stream->start, 0);
            func_00020DE8(stream, 1, stream->buffer + stream->readAddress + size, over);
        } else {
            stream->state = 0x40;
        }
    }
    stream->readAddress = stream->readAddress < address ? address : 0;
}

int Sg2ExStAdpcmPreLoad(Stream *stream) {
    if (stream->state != 1)
        return -1;
    stream->state = 2;
    if (!(stream->flags & 1))
        func_00020DE8(stream, 2, 0, 0);
    func_00020DE8(stream, 1, stream->buffer, stream->bufferSize);
    if (stream->flags & 0x10)
        func_00020DE8(stream, 16, 0, 0);
    return 0;
}

int Sg2ExStAdpcmClose(Stream *stream) {
    int result = -1;
    unsigned long channel;
    int *available;
    if (stream->state >= 16)
        Sg2ExStAdpcmStop(stream);
    stream->state = 0;
    available = B_000C5B40;
    for (channel = 0; channel < 48; ++channel, ++available) {
        if (stream->channels & channelMask((int)channel)) {
            result = 0;
            Sg2StAdpcmClose((int)channel);
            *available = 1;
        }
    }
    if (!(stream->flags & 2))
        B_000C5C00(stream, 4, 0, 0);
    return result;
}

void Sg2ExStAdpcmTickProc(Stream *stream) {
    int previous = stream->write;
    func_00020FD0(stream);
    func_00021198(stream);
    if (stream->write != previous)
        func_00020FD0(stream);
}

/* The stores before the loop keep source order (volatile). $5 and $6 hold
 * 0x40 and -1 for the last two, then the loop's two 1s; hiding their value
 * behind the hard registers makes jump emit movz instead of sltiu. The empty
 * asm keeps k ($7) live to the loop so the hoisted 9 lands in $14. */
static void func_00021488(int n) {
    volatile Mod *p = &B_000C5C18[n];
    ModCh *c;
    int i;
    register int one asm("$5");
    register int two asm("$6");
    int k;

    p->in.buf[0] = -0x80;
    p->type = k = 1;
    p->cur1 = 0x7F;
    p->x44 = 0x1000;
    p->x30 = 0;
    p->in.len = k;
    p->cur0 = 0x7F;
    p->fading = 0;
    p->step0 = 0;
    p->step1 = 0;
    p->tgt0 = 0;
    p->tgt1 = 0;
    p->x40 = 0;
    p->unk60 = 0;
    p->active = 0;
    p->x3C = one = 0x40;
    p->vab = two = -1;
    one = 1;
    two = 1;
    asm("" : "+r"(two) : "r"(k));
    c = (ModCh *)p->ch;
    for (i = 0; i < 16; i++) {
        int drum;

        c->owner = n;
        c->unk4 = 0;
        c->unk8 = 0xFF;
        c->pan = 0x40;
        c->mute = 0;
        c->vol = 0x7F;
        c->unk20 = 0x7F;
        c->reverb = 0;
        c->unk30 = 0;
        c->unk34 = 0x40;
        c->unk64 = 0;
        c->unk65 = 0;
        c->unk66 = 0;
        c->unk67 = 0;
        c->unk48 = 0x1000;
        c->on = 0;
        c->unk6C = 0;
        c->unk5C = 0;
        c->unk5E = 0;
        c->unk60 = 0;
        c->unk62 = 0;
        c->unk4C = 0;
        c->unk50 = 0;
        c->unk54 = 0;
        c->unk58 = 0;
        c->unk38 = 0;
        c->unk3C = 0;
        c->phase[1] = two;
        c->phase[0] = two;
        drum = 0;
        if (i == 9) {
            drum = one;
        }
        c->unk28 = drum;
        c->unk2C = one - drum;
        c++;
    }
}

/* The loop counts up so loop.c reverses the counter itself, after the hoisted constants. */
static void func_000215D8(int n) {
    Mod *p = &B_000C5C18[n];
    ModCh *c;
    int i;

    p->x30 = 0;
    p->cur0 = 0x7F;
    p->fading = 0;
    p->step0 = 0;
    p->step1 = 0;
    p->tgt0 = 0;
    p->tgt1 = 0;
    p->x40 = 0;
    p->unk60 = 0;
    p->active = 0;
    p->in.len = 1;
    p->in.buf[0] = -0x80;
    p->type = 2;
    p->cur1 = 0x7F;
    p->x3C = 0x40;
    p->vab = -1;
    p->x44 = 0x1000;
    c = p->ch;
    for (i = 0; i < 16; i++) {
        c->owner = n;
        c->unk4 = 0;
        c->unk8 = 0xFF;
        c->pan = 0x40;
        c->mute = 0;
        c->vol = 0x64;
        c->unk20 = 0x7F;
        c->reverb = 0;
        c->unk30 = 0;
        c->unk34 = 0x40;
        c->unk64 = 0;
        c->unk65 = 0;
        c->unk66 = 0;
        c->unk67 = 0;
        c->unk48 = 0x1000;
        c->on = 0;
        c->unk6C = 0;
        c->unk5C = 0;
        c->unk5E = 0;
        c->unk60 = 0;
        c->unk62 = 0;
        c->unk38 = 0;
        c->unk3C = 0;
        c->unk4C = 0;
        c->unk50 = 0;
        c->unk54 = 0;
        c->unk58 = 0;
        c->phase[1] = 1;
        c->phase[0] = 1;
        c++;
    }
}

void all_keyoff(int port) {
    int slots[48];
    int i;

    i = Sg2SlotFindSlotClass(slots, B_000C5C1C[port].word) - 1;
    for (; i >= 0; i--) {
        int slot = slots[i];
        int low = slot < 24;

        Sg2SlotSetKeyOffBit(low ^ 1, low ? 1 << slot : 1 << (slot - 24));
    }
}

void all_soundoff(int port) {
    int slots[48];
    int i;

    i = Sg2SlotFindSlotClass(slots, B_000C5C1C[port].word) - 1;
    for (; i >= 0; i--) {
        int slot;
        int low;

        Sg2SlotSetAdsr(slots[i], 0, 8);
        slot = slots[i];
        low = slot < 24;
        Sg2SlotSetKeyOffBit(low ^ 1, low ? 1 << slot : 1 << (slot - 24));
    }
}

/* Pauses or resumes every slot of the module's slot class. */
void all_soundpause(int mod, int pause) {
    int list[48];
    int i;

    for (i = Sg2SlotFindSlotClass(list, B_000C5C1C[mod].word) - 1; i >= 0; i--) {
        Sg2SlotSetPause(list[i], pause);
    }
}

/* Mutes or unmutes every slot of the module's slot class. */
void all_soundmute(int mod, int mute) {
    int list[48];
    int i;

    for (i = Sg2SlotFindSlotClass(list, B_000C5C1C[mod].word) - 1; i >= 0; i--) {
        Sg2SlotSetMute(list[i], mute);
    }
}

void Sg2ModMidiout1(int port, unsigned char data) {
    int intr = DIntr();
    MidiOut *out = &B_000C5C7C[port];

    out->buf[out->wp] = data;
    out->wp = (out->wp + 1) & 0x1FF;
    if (intr) {
        EIntr();
    }
}

void Sg2ModMidiout1Exclusive(int port, unsigned char *data) {
    int intr = DIntr();
    MidiOut *out = &B_000C5C7C[port];

    do {
        out->buf[out->wp] = *data;
        out->wp = (out->wp + 1) & 0x1FF;
    } while (*data++ != 0xF7);
    if (intr) {
        EIntr();
    }
}

void Sg2ModMidiout(int port, int size, unsigned char *data) {
    int intr = DIntr();
    MidiOut *out = &B_000C5C7C[port];
    int space = 0x200 - out->wp;
    int rest = space - size;

    if (rest >= 0) {
        memcpy(out->buf + out->wp, data, size);
        out->wp = (out->wp + size) & 0x1FF;
    } else {
        memcpy(out->buf + out->wp, data, space);
        memcpy(out->buf, data + space, -rest);
        out->wp = -rest;
    }
    if (intr) {
        EIntr();
    }
}

void Sg2ModTickProc(void) {
    int intr = DIntr();
    int k;
    for (B_000C5C08 = 0; B_000C5C08 < 32; B_000C5C08++) {
        Mod *m = &B_000C5C18[B_000C5C08];
        MidiIn *in = &m->in;
        B_000C5C0C = in->msg;
        B_000C5C10 = m;
        while (in->wp != in->rp) {
            unsigned char c = in->buf[in->rp];
            in->rp = (in->rp + 1) & 0x1FF;
            if (c < 0xF7) {
                if (((signed char)c) < 0) {
                    in->len = 0;
                }
                in->msg[in->len++] = c;
                if (in->msg[0] < 0xF0) {
                    k = *B_000C5C0C >> 4;
                    if (in->len >= channel_ev[k].len) {
                        channel_ev[k].func();
                        in->len = 1;
                    }
                } else if (in->len >= systemcommon_ev[(*B_000C5C0C) & 0xF].len) {
                    systemcommon_ev[(*B_000C5C0C) & 0xF].func();
                    in->len = 1;
                }
            } else if (c == 0xF7) {
                k = *B_000C5C0C & 0xF;
                systemcommon_ev[k].func();
                in->len = 1;
            } else {
                if (((signed char)c) < 0) {
                    in->len = 0;
                }
                in->msg[in->len++] = c;
                k = c & 0xF;
                if (in->len >= systemcommon_ev[k].len) {
                    systemcommon_ev[k].func();
                    in->len = 1;
                }
            }
        }

        if ((B_000C5C10->active != 0) && (Sg2SlotCheckSlotClass(B_000C5C10->slotClass) == 0)) {
            Mod *f = B_000C5C10;
            f->vab = -1;
            f->active = 0;
        }
        if (B_000C5C10->fading) {
            Mod *f = B_000C5C10;
            int s0 = f->step0;
            int d = (f->step1 < 0 ? -f->step1 : f->step1) < (s0 < 0 ? -s0 : s0) ? f->step0 : f->step1;
            register int c0 __asm__("$6") = f->cur0;
            int c1 = f->cur1;
            f->cur0 = c0 + f->step0;
            f->cur1 = c1 + f->step1;
            if (((d > 0) && (B_000C5C10->cur0 >= B_000C5C10->tgt0)) ||
                ((d < 0) && (B_000C5C10->cur0 <= B_000C5C10->tgt0))) {
                B_000C5C10->cur0 = B_000C5C10->tgt0;
            }
            if (((d > 0) && (B_000C5C10->cur1 >= B_000C5C10->tgt1)) ||
                ((d < 0) && (B_000C5C10->cur1 <= B_000C5C10->tgt1))) {
                B_000C5C10->cur1 = B_000C5C10->tgt1;
            }
            if ((B_000C5C10->cur0 == B_000C5C10->tgt0) && (B_000C5C10->cur1 == B_000C5C10->tgt1)) {
                B_000C5C10->fading = 0;
            }
        }
    }

    if (intr) {
        EIntr();
    }
}

int Sg2ModOpenBgm(int vab, int arg) {
    int i, n, intr;
    int idx;

    if (vab_check_alive() == 0) {
        return -1;
    }
    intr = DIntr();
    idx = -1;
    for (i = 0; i < 32; i++) {
        n = (B_000D9218 + i) % 32;
        if (B_000C5C18[n].vab == -1) {
            idx = n;
            B_000D9218++;
            B_000C5C18[n].slotClass = Sg2SlotGetSlotClassIdx(n);
            break;
        }
    }
    if (intr) {
        EIntr();
    }
    if (idx != -1) {
        func_00021488(idx);
        B_000C5C18[idx].x18 = arg;
        vab_get_info(vab, &B_000C5C18[idx].infoC, B_000C5C18[idx].info8);
        B_000C5C18[idx].vab = vab;
        B_000C5C18[idx].unk5C = vab_get_lfotbl_param(vab, &B_000C5C18[idx].unk54, &B_000C5C18[idx].unk58);
        if (B_000C5C18[idx].unk54 < 0) {
            B_000C5C18[idx].unk58 = D_000410F8;
        }
        B_000C5C18[idx].unk50 = vab_get_veltbl(vab, &B_000C5C18[idx].unk4C);
    }
    return idx;
}

int Sg2ModOpenSe(int vab, int arg) {
    int i, n, intr;
    int idx;

    if (vab_check_alive() == 0) {
        return -1;
    }
    intr = DIntr();
    idx = -1;
    for (i = 0; i < 32; i++) {
        n = (B_000D9218 + i) % 32;
        if (B_000C5C18[n].vab == -1) {
            idx = n;
            B_000D9218++;
            B_000C5C18[n].slotClass = Sg2SlotGetSlotClassIdx(n);
            break;
        }
    }
    if (intr) {
        EIntr();
    }
    if (idx != -1) {
        func_000215D8(idx);
        B_000C5C18[idx].x18 = arg;
        vab_get_info(vab, &B_000C5C18[idx].infoC, B_000C5C18[idx].info8);
        B_000C5C18[idx].vab = vab;
        B_000C5C18[idx].unk5C = vab_get_lfotbl_param(vab, &B_000C5C18[idx].unk54, &B_000C5C18[idx].unk58);
        if (B_000C5C18[idx].unk54 < 0) {
            B_000C5C18[idx].unk58 = D_000410F8;
        }
        B_000C5C18[idx].unk50 = vab_get_veltbl(vab, &B_000C5C18[idx].unk4C);
    }
    return idx;
}

int Sg2ModCheckSndOn(int i) {
    if (i >= 0)
        return B_000C5C18[i].vab != -1;
    return 0;
}

int Sg2ModClose(int id) {
    if (id >= 0) {
        B_000C5C28[id].word = 1;
    }
    return 0;
}

/* Sets one parameter of a module player with interrupts off. The switch on the sparse
   power-of-two ids compiles to a compare tree, with the case bodies in source order. */
int Sg2ModSetParam(int port, int type, int a, int b) {
    int slots[48];
    int bits[2];
    int n, i, j, intr;

    if (port >= 0) {
        intr = DIntr();
        switch (type) {
        case 1:
            B_000C5C18[port].cur0 = a;
            B_000C5C18[port].cur1 = a;
            B_000C5C18[port].fading = 0;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasVol(slots[i], a, a);
            }
            break;
        case 0x10000:
            B_000C5C18[port].cur0 = a;
            B_000C5C18[port].cur1 = b;
            B_000C5C18[port].fading = 0;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasVol(slots[i], a, b);
            }
            break;
        case 2:
            if (B_000C5C18[port].type == 2) {
                n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
                for (i = n - 1; i >= 0; i--) {
                    Sg2SlotSetSeMasVol(slots[i], a);
                }
            }
            break;
        case 4:
            B_000C5C18[port].x3C = a;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasPan(slots[i], a);
            }
            break;
        case 8:
            if (B_000C5C18[port].type == 1) {
                B_000C5C18[port].x40 = a - 0x40;
            }
            break;
        case 0x200:
            B_000C5C18[port].x44 = a;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasTune(slots[i], a);
            }
            break;
        case 0x10:
            B_000C5C18[port].x30 = a;
            all_soundmute(port, a);
            break;
        case 0x20:
            B_000C5C18[port].x30 = a;
            if (a) {
                all_soundoff(port);
            }
            break;
        case 0x40:
            B_000C5C18[port].x30 = a;
            if (a) {
                all_keyoff(port);
            }
            break;
        case 0x80:
            all_soundpause(port, a);
            break;
        case 0x400:
            if (a * a == 1 && b * b == 1) {
                for (j = 0; j < 16; j++) {
                    B_000C5C18[port].ch[j].phase[0] = a;
                    B_000C5C18[port].ch[j].phase[1] = b;
                }
                n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
                for (i = n - 1; i >= 0; i--) {
                    Sg2SlotSetVolPhase(slots[i], a, b);
                }
            }
            break;
        case 0x100:
            if (b != 0) {
                int c0 = B_000C5C18[port].cur0;
                int c1 = B_000C5C18[port].cur1;
                int s0 = b, s1 = b;
                if (c1 < c0) {
                    int t = a * c1 / c0;
                    s1 *= c1;
                    s1 /= c0;
                    B_000C5C18[port].tgt0 = a;
                    B_000C5C18[port].tgt1 = t;
                    if (a < B_000C5C18[port].cur0) {
                        s0 = -s0;
                        s1 = -s1;
                    }
                    B_000C5C18[port].step0 = s0;
                    B_000C5C18[port].step1 = s1;
                    B_000C5C18[port].fading = 1;
                } else if (c0 < c1) {
                    int t = a * c0 / c1;
                    s0 *= c0;
                    s0 /= c1;
                    B_000C5C18[port].tgt0 = t;
                    B_000C5C18[port].tgt1 = a;
                    if (a < B_000C5C18[port].cur1) {
                        s0 = -s0;
                        s1 = -s1;
                    }
                    B_000C5C18[port].step0 = s0;
                    B_000C5C18[port].step1 = s1;
                    B_000C5C18[port].fading = 1;
                } else {
                    B_000C5C18[port].tgt0 = a;
                    B_000C5C18[port].tgt1 = a;
                    if (a < B_000C5C18[port].cur0) {
                        s1 = -s1;
                    }
                    B_000C5C18[port].step0 = s1;
                    B_000C5C18[port].step1 = s1;
                    B_000C5C18[port].fading = 1;
                }
            }
            break;
        case 0x800:
            B_000C5C18[port].x18 = a;
            break;
        case 0x1000:
            if (a > 0) {
                bits[1] = 0;
                bits[0] = 0;
                n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
                a = 0x7F;
                for (i = n - 1; i >= 0; i--) {
                    int s = slots[i];
                    bits[s < 24 ? 0 : 1] |= s < 24 ? 1 << s : 1 << (s - 24);
                }
                if (bits[0]) {
                    Sg2SlotSetReverbOnBit(0, bits[0]);
                }
                if (bits[1]) {
                    Sg2SlotSetReverbOnBit(1, bits[1]);
                }
            } else {
                a = 0;
            }
            for (j = 0; j < 16; j++) {
                B_000C5C18[port].ch[j].reverb = a;
            }
            break;
        case 0x2000:
            B_000C5C18[port].ch[a].vol = b;
            n = Sg2SlotFindSlotClassCh(slots, B_000C5C18[port].slotClass, a);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetVol(slots[i], b);
            }
            break;
        case 0x4000:
            B_000C5C18[port].ch[a].pan = b;
            n = Sg2SlotFindSlotClassCh(slots, B_000C5C18[port].slotClass, a);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetPan(slots[i], b);
            }
            break;
        case 0x8000:
            B_000C5C18[port].ch[a].mute = b;
            i = Sg2SlotFindSlotClassCh(slots, B_000C5C18[port].slotClass, a);
            if (b) {
                for (i--; i >= 0; i--) {
                    Sg2SlotSetVol(slots[i], 0);
                }
            } else {
                a = B_000C5C18[port].ch[a].vol;
                for (i--; i >= 0; i--) {
                    Sg2SlotSetVol(slots[i], a);
                }
            }
            break;
        }
        if (intr) {
            EIntr();
        }
    }
    return 0;
}

int Sg2ModGetParam(int port, int type, int *a, int *b) {
    switch (type) {
    case 1:
        *a = B_000C5C18[port].cur0;
        *b = B_000C5C18[port].cur1;
        break;
    case 4:
        *a = B_000C5C18[port].x3C;
        break;
    case 8:
        *a = B_000C5C18[port].x40;
        break;
    }
    return 0;
}

int Sg2ModSetOutputMode(int mode) { return Sg2SlotSetOutputMode(mode); }

int Sg2ModInit(int reserved) {
    char *p = (char *)B_000C5C18;
    int i;

    for (i = 0; i < 0x20; i++) {
        memset(p, 0, 0x9B0);
        p += 0x9B0;
        func_00021488(i);
    }
    B_000D9218 = 1;
    Sg2CtrlEntryTickProcById(2, Sg2ModTickProc);
    return 0;
}

void debug_mod_config(int i, char *out, int sel) {
    char mark[2][2] = {"#", "-"};
    char buf[0x80];
    Mod *m = &B_000C5C18[i];
    int k;

    if (i >= 0) {
        strcpy(out, "");
        strcpy(buf, "");
        sprintf(buf, "[ Midi Ch ] 0123456789ABCDEF(Hex)\n");
        strcat(buf, "            ");
        for (k = 0; k < 16; k++) {
            if (m->ch[k].on)
                strcat(buf, mark[sel % 2]);
            else
                strcat(buf, "_");
        }
        strcat(buf, "\n");
        strcat(out, buf);
        sprintf(buf, "[ SlClsid ] %08x\n", m->slotClass);
        strcat(out, buf);
        if (m->type == 1)
            strcat(out, "[  Mode   ] Bgm Play Module\n");
        else if (m->type == 2)
            strcat(out, "[  Mode   ] Se Play Module\n");
        else if (m->type == 3)
            strcat(out, "[  Mode   ] Adpcm Stream Module\n");
        else
            strcat(out, "[  Mode   ] Unknown\n");
        sprintf(buf, "[ MidiBuf ] Size:%04d Rd:%04d Wr:%04d\n", 0x200, m->in.rp, m->in.wp);
        strcat(out, buf);
        strcat(out, "[  Param  ]\n");
        sprintf(buf, "       MasVol_l:(%03d) Masvol_r:(%03d) MasPan :(%03d)\n", m->cur0, m->cur1, m->x3C);
        strcat(out, buf);
        sprintf(buf, "       NoteShift :(%03d) MasTune:(%04xH)\n", m->x40, m->x44);
        strcat(out, buf);
        strcat(out, "[  Table  ]\n");
        if (m->unk50 == 0)
            sprintf(buf, "  Velocity Table:No");
        else
            sprintf(buf, "  Velocity Table:Have");
        strcat(out, buf);
        sprintf(buf, "  Velocity Table:Have");
        sprintf(buf, "  Lfo Wave Table:%d\n", m->unk54 + 1);
        strcat(out, buf);
    }
}
