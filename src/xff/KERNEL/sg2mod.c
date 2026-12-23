/* The KERNEL Sg2 module player and Ex ADPCM streams. */

#include "port.h"
#include "kernel/sg2mod.h"
#include "kernel/sg2ctrl.h"
#include "kernel/sg2remote.h"
#include "kernel/sg2vab.h"

extern volatile int B_000C5B38;
extern int B_000C5B3C;
extern int B_000C5B40[];
extern StreamSignal B_000C5C00;
extern unsigned int B_000C5C08;
extern unsigned char *B_000C5C0C;
extern Mod *B_000C5C10;
extern Mod B_000C5C18[];
/* Views of the first words of a Mod, used through their own labels inside B_000C5C18. */
extern ModWord B_000C5C1C[];
extern ModWord B_000C5C28[];
extern MidiOut B_000C5C7C[];
extern int B_000D9218;
extern char D_000410F8[];
extern EvEntry channel_ev[];
extern EvEntry systemcommon_ev[];
extern void (*control_change_ev[])(void);
extern int sg2NicoReverbMode;

extern int Sg2StAdpcmSetVolume(unsigned EE_LONG id, unsigned int l, int r);
extern int Sg2StAdpcmSetPitch(unsigned EE_LONG, int);
extern int Sg2StAdpcmPlay(EE_LONG);
extern int Sg2StAdpcmStop(unsigned EE_LONG);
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
extern int DIntr(void);
extern int EIntr(void);
extern void *memcpy(void *, const void *, unsigned int);
extern void *memset(void *p, int c, unsigned int n);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern int sprintf(char *, const char *, ...);
extern void Sg2SlotModKeyOff(int, int, int);
extern int Sg2SlotFindSlotClassChSsaBaseNote(int *out, int x, int ch, int ssa, int note);
/* Unprototyped on purpose: the float argument is promoted to double through the libcall, with the
   other two arguments loaded into saved registers first, as in the Original. */
extern void Sg2SlotSetPoltamentParam();
extern int Sg2SlotFreeSearch(int cls);
extern int Sg2SlotSearchParamOlder1(int cls, int type, int a, int b);
extern int Sg2SlotSearchTypeOlder(int cls, int type);
extern void Sg2SlotSetBasicParam(int a, int i, int b, int c, int d, int e);
extern void Sg2SlotSetLfoPitchTbl(int s, int table);
extern void Sg2SlotSetBendRange(int s, int r);
extern void Sg2SlotSetBendValue(int s, int v);
extern void Sg2SlotSetLfoPitchSpeed(int s, int v);
extern void Sg2SlotSetLfoPitchDepth(int s, int v);
extern void Sg2SlotSetLfoVolSpeed(int s, int v);
extern void Sg2SlotSetLfoVolDepth(int s, int v);
extern void Sg2SlotSetDumperOn(int s);
extern void Sg2SlotSetPitch(int s, int a, int b, int c, int d, int e);
extern void Sg2SlotSetBasePan(int s, int v);
extern void Sg2SlotSetBaseVol(int s, int v);
extern int Sg2SlotSetSsa(int s, int ssa);
extern void Sg2SlotSetKeyOnBit(int hi, int bit);
extern void Sg2SlotVabKeyOffGroup(int vab, int group);
extern void Sg2SlotVabKeyOff(int vab, int ch, int note);
extern int Sg2SlotSearchParamOlder0(int cls, int type, int a, int b, int c);
extern int Sg2SlotSearchPriority(int cls, int type, int prio);
extern void Sg2SlotSetGroup(int s, int g);
extern void Sg2SlotSetLoop(int s);
extern void Sg2SlotSetNoiseOnBit(int hi, int bit);
extern void Sg2SlotSetNoiseOffBit(int hi, int bit);
extern int Sg2DspEffectSetType(int i, int v);
extern short Sg2DspEffectSetDepth(int arg0, short arg1);
extern int Sg2DspEffectSetDelay(int i, int v);
extern int Sg2DspEffectSetFeedBack(int i, int v);
extern int Sg2DspEffectChange(int i);
extern int Sg2ModSetParam(int mod, int param, int a, int b);
extern void Sg2SlotSetDumperOff(int vab, int prog);
extern void (*control_change_ev[])(void);
extern void all_soundoff(int port);
extern void all_keyoff(int port);
extern int Sg2SlotFindVabChNote(int *buf, int vab, int ch, int note);
extern int Sg2SlotFindSlotClassChNote(int *buf, int cls, int ch, int note);
extern int Sg2SlotGetPan(int slot);
extern int Sg2SlotGetVol(int slot);
extern void Sg2SlotSetTimePanParam(int slot, float time, float target);
extern void Sg2SlotSetTimeVolParam(int slot, float time, float target);
extern void Sg2SlotSetTimePitchParam(int slot, float time, float target);
extern int Sg2ModClose(int id);

static inline unsigned EE_LONG channelMask(int channel) { return 1ULL << channel; }

static inline int coreForChannel(unsigned EE_LONG channel) { return !(channel < 24); }

static inline int bitForChannel(unsigned EE_LONG channel) {
    if (channel < 24)
        return 1 << (int)channel;
    return 1 << (int)(channel - 24);
}

int Sg2ExStAdpcmGetUserParam(Stream *stream) { return stream->userParam; }

/* Nested view of a Stream: the Original's addressing only comes out of these nested members. */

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
    return Sg2StAdpcmSetVolume(1ULL << channel, l, r);
}

int Sg2ExStAdpcmVolumePercent(Stream *stream, int percent) {
    unsigned EE_LONG i;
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

/* One float variable for both channels: reusing it keeps (float)r after the first store.
   The two stores spell the v + trk * 8 address differently so gcc keeps the Original's
   copy and the 0x240/0x244 offsets. */
int Sg2ExStAdpcmTrkVolumeDirect(Stream *st, int trk, int l, int r) {
    unsigned EE_LONG i;
    int n;
    EE_LONG bit;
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
        bit = 1LL << i;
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
    register Stream *stream REGPIN("$8") = stream0;
    unsigned EE_LONG i;
    int n;

    {
        register int off REGPIN("$2") = trk * 8;
        register char *base REGPIN("$3") = (char *)stream + 0xC;
        register char *q REGPIN("$4") = (char *)(off + (int)base);
        ASM_BARRIER("" : "+r"(q));
        {
            register char *g REGPIN("$2") = q;
            ASM_BARRIER_VOLATILE("" : "+r"(g));
            ((Sg2VolTab *)g)->vol[0].left = left;
        }
        ((Sg2VolTab *)q)->vol[0].right = right;
    }
    if (stream->state < 16)
        return -1;
    n = trk;
    ASM_BARRIER("" : "+r"(trk));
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
    unsigned EE_LONG channels;
    unsigned EE_LONG channel;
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
    unsigned EE_LONG i;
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
    int *src;
    int *dst;
    int i;

    if (restore != 0) {
        src = (int *)stream->percent;
        dst = (int *)stream->backup;
    } else {
        src = (int *)stream->backup;
        dst = (int *)stream->percent;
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

    unsigned EE_LONG channel;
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
    unsigned EE_LONG channel;
    unsigned EE_LONG channels = stream->channels;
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
                    register Stream *s REGPIN("$4") = stream;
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
    unsigned EE_LONG channel;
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
    register int one REGPIN("$5");
    register int two REGPIN("$6");
    int k;

    p->in.buf[0] = -0x80;
    p->type = k = 1;
    p->masVolR = 0x7F;
    p->masTune = 0x1000;
    p->x30 = 0;
    p->in.len = k;
    p->masVolL = 0x7F;
    p->fading = 0;
    p->step0 = 0;
    p->step1 = 0;
    p->tgt0 = 0;
    p->tgt1 = 0;
    p->noteShift = 0;
    p->x60 = 0;
    p->active = 0;
    p->masPan = one = 0x40;
    p->vab = two = -1;
    one = 1;
    two = 1;
    ASM_BARRIER("" : "+r"(two) : "r"(k));
    c = (ModCh *)p->ch;
    for (i = 0; i < 16; i++) {
        int drum;

        c->owner = n;
        c->x4 = 0;
        c->program = 0xFF;
        c->pan = 0x40;
        c->mute = 0;
        c->vol = 0x7F;
        c->expr = 0x7F;
        c->reverb = 0;
        c->dumper = 0;
        c->bend = 0x40;
        c->nrpn[0] = 0;
        c->nrpn[1] = 0;
        c->nrpn[2] = 0;
        c->x67 = 0;
        c->x48 = 0x1000;
        c->progchunk = 0;
        c->splitchunk = 0;
        c->ar = 0;
        c->dr = 0;
        c->sr = 0;
        c->rr = 0;
        c->lfoPitchSpeed = 0;
        c->lfoPitchDepth = 0;
        c->lfoVolSpeed = 0;
        c->lfoVolDepth = 0;
        c->porta = 0;
        c->portaTime = 0;
        c->phase[1] = two;
        c->phase[0] = two;
        drum = 0;
        if (i == 9) {
            drum = one;
        }
        c->drum = drum;
        c->tuneOn = one - drum;
        c++;
    }
}

/* The loop counts up so loop.c reverses the counter itself, after the hoisted constants. */
static void func_000215D8(int n) {
    Mod *p = &B_000C5C18[n];
    ModCh *c;
    int i;

    p->x30 = 0;
    p->masVolL = 0x7F;
    p->fading = 0;
    p->step0 = 0;
    p->step1 = 0;
    p->tgt0 = 0;
    p->tgt1 = 0;
    p->noteShift = 0;
    p->x60 = 0;
    p->active = 0;
    p->in.len = 1;
    p->in.buf[0] = -0x80;
    p->type = 2;
    p->masVolR = 0x7F;
    p->masPan = 0x40;
    p->vab = -1;
    p->masTune = 0x1000;
    c = p->ch;
    for (i = 0; i < 16; i++) {
        c->owner = n;
        c->x4 = 0;
        c->program = 0xFF;
        c->pan = 0x40;
        c->mute = 0;
        c->vol = 0x64;
        c->expr = 0x7F;
        c->reverb = 0;
        c->dumper = 0;
        c->bend = 0x40;
        c->nrpn[0] = 0;
        c->nrpn[1] = 0;
        c->nrpn[2] = 0;
        c->x67 = 0;
        c->x48 = 0x1000;
        c->progchunk = 0;
        c->splitchunk = 0;
        c->ar = 0;
        c->dr = 0;
        c->sr = 0;
        c->rr = 0;
        c->porta = 0;
        c->portaTime = 0;
        c->lfoPitchSpeed = 0;
        c->lfoPitchDepth = 0;
        c->lfoVolSpeed = 0;
        c->lfoVolDepth = 0;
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
            register int c0 REGPIN("$6") = f->masVolL;
            int c1 = f->masVolR;
            f->masVolL = c0 + f->step0;
            f->masVolR = c1 + f->step1;
            if (((d > 0) && (B_000C5C10->masVolL >= B_000C5C10->tgt0)) ||
                ((d < 0) && (B_000C5C10->masVolL <= B_000C5C10->tgt0))) {
                B_000C5C10->masVolL = B_000C5C10->tgt0;
            }
            if (((d > 0) && (B_000C5C10->masVolR >= B_000C5C10->tgt1)) ||
                ((d < 0) && (B_000C5C10->masVolR <= B_000C5C10->tgt1))) {
                B_000C5C10->masVolR = B_000C5C10->tgt1;
            }
            if ((B_000C5C10->masVolL == B_000C5C10->tgt0) && (B_000C5C10->masVolR == B_000C5C10->tgt1)) {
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

    if (vab_check_alive(vab) == 0) {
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
        B_000C5C18[idx].searchClass = arg;
        vab_get_info(vab, &B_000C5C18[idx].ssaBase, &B_000C5C18[idx].ssaShift);
        B_000C5C18[idx].vab = vab;
        B_000C5C18[idx].lfoTbl =
            (unsigned short *)vab_get_lfotbl_param(vab, &B_000C5C18[idx].lfoCount, &B_000C5C18[idx].lfoBase);
        if (B_000C5C18[idx].lfoCount < 0) {
            B_000C5C18[idx].lfoBase = (int)D_000410F8;
        }
        B_000C5C18[idx].velTbl = vab_get_veltbl(vab, &B_000C5C18[idx].velSize);
    }
    return idx;
}

int Sg2ModOpenSe(int vab, int arg) {
    int i, n, intr;
    int idx;

    if (vab_check_alive(vab) == 0) {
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
        B_000C5C18[idx].searchClass = arg;
        vab_get_info(vab, &B_000C5C18[idx].ssaBase, &B_000C5C18[idx].ssaShift);
        B_000C5C18[idx].vab = vab;
        B_000C5C18[idx].lfoTbl =
            (unsigned short *)vab_get_lfotbl_param(vab, &B_000C5C18[idx].lfoCount, &B_000C5C18[idx].lfoBase);
        if (B_000C5C18[idx].lfoCount < 0) {
            B_000C5C18[idx].lfoBase = (int)D_000410F8;
        }
        B_000C5C18[idx].velTbl = vab_get_veltbl(vab, &B_000C5C18[idx].velSize);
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
            B_000C5C18[port].masVolL = a;
            B_000C5C18[port].masVolR = a;
            B_000C5C18[port].fading = 0;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasVol(slots[i], a, a);
            }
            break;
        case 0x10000:
            B_000C5C18[port].masVolL = a;
            B_000C5C18[port].masVolR = b;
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
            B_000C5C18[port].masPan = a;
            n = Sg2SlotFindSlotClass(slots, B_000C5C18[port].slotClass);
            for (i = n - 1; i >= 0; i--) {
                Sg2SlotSetMasPan(slots[i], a);
            }
            break;
        case 8:
            if (B_000C5C18[port].type == 1) {
                B_000C5C18[port].noteShift = a - 0x40;
            }
            break;
        case 0x200:
            B_000C5C18[port].masTune = a;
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
                int c0 = B_000C5C18[port].masVolL;
                int c1 = B_000C5C18[port].masVolR;
                int s0 = b, s1 = b;
                if (c1 < c0) {
                    int t = a * c1 / c0;
                    s1 *= c1;
                    s1 /= c0;
                    B_000C5C18[port].tgt0 = a;
                    B_000C5C18[port].tgt1 = t;
                    if (a < B_000C5C18[port].masVolL) {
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
                    if (a < B_000C5C18[port].masVolR) {
                        s0 = -s0;
                        s1 = -s1;
                    }
                    B_000C5C18[port].step0 = s0;
                    B_000C5C18[port].step1 = s1;
                    B_000C5C18[port].fading = 1;
                } else {
                    B_000C5C18[port].tgt0 = a;
                    B_000C5C18[port].tgt1 = a;
                    if (a < B_000C5C18[port].masVolL) {
                        s1 = -s1;
                    }
                    B_000C5C18[port].step0 = s1;
                    B_000C5C18[port].step1 = s1;
                    B_000C5C18[port].fading = 1;
                }
            }
            break;
        case 0x800:
            B_000C5C18[port].searchClass = a;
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
        *a = B_000C5C18[port].masVolL;
        *b = B_000C5C18[port].masVolR;
        break;
    case 4:
        *a = B_000C5C18[port].masPan;
        break;
    case 8:
        *a = B_000C5C18[port].noteShift;
        break;
    }
    return 0;
}

int Sg2ModSetOutputMode(int mode) { return Sg2SlotSetOutputMode(mode); }

int Sg2ModInit(int reserved) {
    Mod *p = B_000C5C18;
    int i;

    for (i = 0; i < 0x20; i++) {
        memset(p, 0, sizeof(Mod));
        p++;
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
            if (m->ch[k].progchunk)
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
        sprintf(buf, "       MasVol_l:(%03d) Masvol_r:(%03d) MasPan :(%03d)\n", m->masVolL, m->masVolR, m->masPan);
        strcat(out, buf);
        sprintf(buf, "       NoteShift :(%03d) MasTune:(%04xH)\n", m->noteShift, m->masTune);
        strcat(out, buf);
        strcat(out, "[  Table  ]\n");
        if (m->velTbl == 0)
            sprintf(buf, "  Velocity Table:No");
        else
            sprintf(buf, "  Velocity Table:Have");
        strcat(out, buf);
        sprintf(buf, "  Velocity Table:Have");
        sprintf(buf, "  Lfo Wave Table:%d\n", m->lfoCount + 1);
        strcat(out, buf);
    }
}

static void func_000231C8(void) {
    unsigned char *ev = B_000C5C0C;
    Sg2SlotModKeyOff(B_000C5C10->slotClass, ev[0] & 0xF, ev[1]);
}

/* MIDI note-on handler of the module player, reached through the event-handler table in
   .data. The normal and portamento branches each declare their own block locals. */
static void T_00023200(void) {
    unsigned char *ev = B_000C5C0C;
    int ch = ev[0] & 0xF;
    Mod *m = B_000C5C10;
    ModCh *c = &m->ch[ch];
    int out[48];

    if (ev[2] != 0) {
        c->owner = B_000C5C08;
        c->note = ev[1];
        c->velo = ev[2];
        c->seProg = -1;
        if (m->ch[ch].porta == 0) {
            ModProg *pc;
            ModSplit *sp;
            int start, n, multi, note, tune, i, slot, lfo, v;
            unsigned short a1, a2;
            EE_LONG lv;
            unsigned EE_LONG ul;

            if (m->x30 != 0)
                return;
            if (m->masVolL == 0 && m->masVolR == 0)
                return;
            if (c->mute != 0)
                return;
            if (c->vol == 0)
                return;
            if (c->velo == 0)
                return;
            if (c->expr == 0)
                return;
            pc = c->progchunk;
            if (pc == 0)
                return;
            sp = c->splitchunk;
            if (sp == 0)
                return;
            if (c->tuneOn != 0) {
                note = c->note + m->noteShift;
                tune = m->noteShift;
            } else {
                note = c->note;
                tune = 0;
            }
            if (pc->baseNote - note > 0)
                return;
            multi = 0;
            if (pc->count == 0xFF) {
                n = note - pc->baseNote;
                start = n;
            } else {
                if (pc->count & 0x80) {
                    multi = 1;
                    n = pc->count - 0x80;
                } else {
                    n = pc->count;
                }
                start = 0;
            }
            for (sp += start, i = start; i <= n; i++, sp++) {
                if ((sp->x0 <= note && note <= sp->x1) || pc->count == 0xFF) {
                    if (sp->bendRange == 0xFF)
                        return;
                    {
                        int cls = B_000C5C10->searchClass;
                        slot = Sg2SlotFreeSearch(cls);
                        if (slot == -1) {
                            slot = Sg2SlotSearchParamOlder1(cls, 1, B_000C5C10->slotClass, ch);
                            if (slot == -1)
                                slot = Sg2SlotSearchTypeOlder(cls, 1);
                        }
                    }
                    Sg2SlotSetBasicParam(1, slot, B_000C5C10->slotClass, B_000C5C10->vab, ch, 0);
                    if ((sp->flags & 0x40) == 0)
                        lfo = sp->lfo;
                    else
                        lfo = pc->lfo;
                    if (B_000C5C10->lfoCount > 0)
                        Sg2SlotSetLfoPitchTbl(slot, B_000C5C10->lfoBase + B_000C5C10->lfoTbl[lfo]);
                    if (sp->flags & 0x10)
                        Sg2SlotSetBendRange(slot, pc->bendRange);
                    else
                        Sg2SlotSetBendRange(slot, sp->bendRange);
                    Sg2SlotSetBendValue(slot, c->bend);
                    {
                        register int f REGPIN("$3") = sp->flags & 0x20;
                        if (f || c->lfoPitchSpeed + c->lfoPitchDepth != 0) {
                            Sg2SlotSetLfoPitchSpeed(slot, c->lfoPitchSpeed);
                            Sg2SlotSetLfoPitchDepth(slot, c->lfoPitchDepth);
                        }
                    }
                    if (c->lfoVolSpeed + c->lfoVolDepth != 0) {
                        Sg2SlotSetLfoVolSpeed(slot, c->lfoVolSpeed);
                        Sg2SlotSetLfoVolDepth(slot, c->lfoVolDepth);
                    }
                    if (c->dumper != 0)
                        Sg2SlotSetDumperOn(slot);
                    if (c->reverb == 0x7F || (sp->flags & 0x80))
                        Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    else
                        Sg2SlotSetReverbOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    Sg2SlotSetMasTune(slot, B_000C5C10->masTune);
                    Sg2SlotSetPitch(slot, c->note, tune, sp->baseNote, sp->fine, c->x48);
                    Sg2SlotSetMasPan(slot, B_000C5C10->masPan);
                    v = c->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetBasePan(slot, v);
                    v = sp->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetPan(slot, v);
                    Sg2SlotSetVolPhase(slot, c->phase[0], c->phase[1]);
                    Sg2SlotSetMasVol(slot, B_000C5C10->masVolL, B_000C5C10->masVolR);
                    ul = c->vol;
                    ul *= c->expr;
                    ul *= c->progchunk->vol;
                    ul *= sp->vol;
                    Sg2SlotSetBaseVol(slot, ul / 0x1F417F);
                    if (B_000C5C18[c->owner].velSize == 0)
                        lv = c->velo;
                    else
                        lv = B_000C5C18[c->owner].velTbl[c->velo];
                    Sg2SlotSetVol(slot, lv);
                    {
                        unsigned int ssa = sp->ssa;
                        lv = (ssa << B_000C5C10->ssaShift) + B_000C5C10->ssaBase;
                    }
                    Sg2SlotSetSsa(slot, lv);
                    a1 = sp->adsr1;
                    if (c->ar != 0)
                        a1 = c->ar | (a1 & 0x80FF);
                    if (c->dr != 0)
                        a1 = c->dr | (a1 & 0xFF0F);
                    a2 = sp->adsr2;
                    if (c->sr != 0)
                        a2 = c->sr | (a2 & 0x803F);
                    if (c->rr != 0)
                        a2 = c->rr | (a2 & 0xFFE0);
                    Sg2SlotSetAdsr(slot, a1, a2);
                    Sg2SlotSetKeyOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    if (multi == 0)
                        return;
                }
            }
        } else {
            ModProg *pc;
            ModSplit *sp;
            int start, n2, multi2, note2, tune2, i, slot, lfo, v;
            unsigned short a1, a2;
            EE_LONG lv2;
            unsigned EE_LONG ul;

            Mod *m2 = B_000C5C10;
            c = &m2->ch[ch];
            if (m2->x30 != 0)
                return;
            if (m2->masVolL == 0 && m2->masVolR == 0)
                return;
            if (c->mute != 0)
                return;
            if (c->vol == 0)
                return;
            if (c->velo == 0)
                return;
            if (c->expr == 0)
                return;
            pc = c->progchunk;
            if (pc == 0)
                return;
            sp = c->splitchunk;
            if (sp == 0)
                return;
            if (c->tuneOn != 0) {
                note2 = c->note + B_000C5C10->noteShift;
                tune2 = B_000C5C10->noteShift;
            } else {
                note2 = c->note;
                tune2 = 0;
            }
            if (pc->baseNote - note2 > 0)
                return;
            multi2 = 0;
            if (pc->count == 0xFF) {
                n2 = note2 - pc->baseNote;
                start = n2;
            } else {
                if (pc->count & 0x80) {
                    multi2 = 1;
                    n2 = pc->count - 0x80;
                } else {
                    n2 = pc->count;
                }
                start = 0;
            }
            for (sp += start, i = start; i <= n2; i++, sp++) {
                if ((sp->x0 <= note2 && note2 <= sp->x1) || pc->count == 0xFF) {
                    if (sp->bendRange == 0xFF)
                        return;
                    {
                        unsigned int ssa = sp->ssa;
                        lv2 = (ssa << B_000C5C10->ssaShift) + B_000C5C10->ssaBase;
                    }
                    if (Sg2SlotFindSlotClassChSsaBaseNote(out, B_000C5C10->slotClass, ch, lv2, sp->baseNote) > 0) {
                        Sg2SlotSetPoltamentParam(out[0], c->note, c->portaTime);
                        continue;
                    }
                    {
                        int cls = B_000C5C10->searchClass;
                        slot = Sg2SlotFreeSearch(cls);
                        if (slot == -1) {
                            slot = Sg2SlotSearchParamOlder1(cls, 1, B_000C5C10->slotClass, ch);
                            if (slot == -1)
                                slot = Sg2SlotSearchTypeOlder(cls, 1);
                        }
                    }
                    Sg2SlotSetBasicParam(1, slot, B_000C5C10->slotClass, B_000C5C10->vab, ch, 0);
                    if ((sp->flags & 0x40) == 0)
                        lfo = sp->lfo;
                    else
                        lfo = pc->lfo;
                    if (B_000C5C10->lfoCount > 0)
                        Sg2SlotSetLfoPitchTbl(slot, B_000C5C10->lfoBase + B_000C5C10->lfoTbl[lfo]);
                    if (sp->flags & 0x10)
                        Sg2SlotSetBendRange(slot, pc->bendRange);
                    else
                        Sg2SlotSetBendRange(slot, sp->bendRange);
                    Sg2SlotSetBendValue(slot, c->bend);
                    {
                        register int f REGPIN("$3") = sp->flags & 0x20;
                        if (f || c->lfoPitchSpeed + c->lfoPitchDepth != 0) {
                            Sg2SlotSetLfoPitchSpeed(slot, c->lfoPitchSpeed);
                            Sg2SlotSetLfoPitchDepth(slot, c->lfoPitchDepth);
                        }
                    }
                    if (c->lfoVolSpeed + c->lfoVolDepth != 0) {
                        Sg2SlotSetLfoVolSpeed(slot, c->lfoVolSpeed);
                        Sg2SlotSetLfoVolDepth(slot, c->lfoVolDepth);
                    }
                    if (c->dumper != 0)
                        Sg2SlotSetDumperOn(slot);
                    if (c->reverb == 0x7F || (sp->flags & 0x80))
                        Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    else
                        Sg2SlotSetReverbOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    Sg2SlotSetMasTune(slot, B_000C5C10->masTune);
                    Sg2SlotSetPitch(slot, c->note, tune2, sp->baseNote, sp->fine, c->x48);
                    Sg2SlotSetMasPan(slot, B_000C5C10->masPan);
                    v = c->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetBasePan(slot, v);
                    v = sp->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetPan(slot, v);
                    Sg2SlotSetVolPhase(slot, c->phase[0], c->phase[1]);
                    Sg2SlotSetMasVol(slot, B_000C5C10->masVolL, B_000C5C10->masVolR);
                    ul = c->vol;
                    ul *= c->expr;
                    ul *= c->progchunk->vol;
                    ul *= sp->vol;
                    Sg2SlotSetBaseVol(slot, ul / 0x1F417F);
                    {
                        EE_LONG vv;
                        if (B_000C5C18[c->owner].velSize == 0)
                            vv = c->velo;
                        else
                            vv = B_000C5C18[c->owner].velTbl[c->velo];
                        Sg2SlotSetVol(slot, vv);
                    }
                    Sg2SlotSetSsa(slot, lv2);
                    a1 = sp->adsr1;
                    if (c->ar != 0)
                        a1 = c->ar | (a1 & 0x80FF);
                    if (c->dr != 0)
                        a1 = c->dr | (a1 & 0xFF0F);
                    a2 = sp->adsr2;
                    if (c->sr != 0)
                        a2 = c->sr | (a2 & 0x803F);
                    if (c->rr != 0)
                        a2 = c->rr | (a2 & 0xFFE0);
                    Sg2SlotSetAdsr(slot, a1, a2);
                    Sg2SlotSetKeyOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    if (multi2 == 0)
                        return;
                }
            }
        }
    } else {
        Sg2SlotModKeyOff(B_000C5C10->slotClass, B_000C5C0C[0] & 0xF, B_000C5C0C[1]);
    }
}

/* Velocity-table lookup: the table base is pinned to $a0 and kept away from CSE by an
   empty asm before the branch, so the else arm recomputes offset + base (in the bnel
   delay slot) as the Original does; the "+m" asm puts the velo load first. */
static void func_00023DD0(void)
{
    unsigned char *ev = B_000C5C0C;
    int ch = ev[0] & 0xF;
    ModCh *c;
    ModProg *pc;
    ModSplit *sp;
    int note;
    int group;
    int slot;
    int lo;
    int lfo;
    unsigned short a1, a2;
    int v;
    EE_LONG lv;
    unsigned EE_LONG ul;

    if (ev[2] != 0) {
        ModCh *c0 = &B_000C5C10->ch[ch];
        c0->owner = B_000C5C08;
        c0->note = ev[1];
        c0->velo = ev[2];
        c0->seProg = ev[3];
        c0->progchunk = (ModProg *)vab_get_seprogchunk(B_000C5C10->vab, ev[3]);
        c0->splitchunk = (ModSplit *)vab_get_splitchunk((char *)B_000C5C10->ch[ch].progchunk);
        c = &B_000C5C10->ch[0];
        if (B_000C5C10->x30 == 1)
            return;
        pc = c->progchunk;
        if (pc == 0)
            return;
        sp = c->splitchunk;
        if (sp == 0)
            return;
        note = c->note;
        if (pc->baseNote - note > 0)
            return;
        sp += note - pc->baseNote;
        c->splitchunk = sp;
        group = sp->x0;
        if (group != 0)
            Sg2SlotVabKeyOffGroup(B_000C5C10->vab, group);
        {
            int cls = B_000C5C10->searchClass;
            slot = Sg2SlotFreeSearch(cls);
            if (slot == -1) {
                slot = Sg2SlotSearchParamOlder0(cls, 2, B_000C5C10->slotClass, c->seProg, note);
                if (slot == -1)
                    slot = Sg2SlotSearchPriority(cls, 2, sp->x1);
            }
        }
        Sg2SlotSetBasicParam(2, slot, B_000C5C10->slotClass, B_000C5C10->vab, c->seProg, sp->x1);
        Sg2SlotSetGroup(slot, group);
        if ((unsigned char)(sp->flags & 1))
            Sg2SlotSetLoop(slot);
        if (!(sp->flags & 0x40))
            lfo = sp->lfo;
        else
            lfo = pc->lfo;
        if (B_000C5C10->lfoCount > 0)
            Sg2SlotSetLfoPitchTbl(slot, B_000C5C10->lfoBase + B_000C5C10->lfoTbl[lfo]);
        if (sp->flags & 0x10)
            Sg2SlotSetBendRange(slot, pc->bendRange);
        else
            Sg2SlotSetBendRange(slot, sp->bendRange);
        Sg2SlotSetBendValue(slot, c->bend);
        if (sp->flags & 0x20) {
            Sg2SlotSetLfoPitchSpeed(slot, 10);
            Sg2SlotSetLfoPitchDepth(slot, 0x7F);
        }
        
        if (sp->flags & 2) {
            Sg2SlotSetNoiseOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
            Sg2RemoteSend(5, 0, slot, sp->baseNote);
        } else {
            Sg2SlotSetNoiseOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
        }
        if (c->dumper != 0)
            Sg2SlotSetDumperOn(slot);
        if (c->reverb == 0x7F && sg2NicoReverbMode != 0)
            Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
        else if ((sp->flags & 0x80) && sg2NicoReverbMode != 0)
            Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
        else
            Sg2SlotSetReverbOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
        a1 = sp->adsr1;
        if (c->ar != 0)
            a1 = c->ar | (a1 & 0x80FF);
        if (c->dr != 0)
            a1 = c->dr | (a1 & 0xFF0F);
        a2 = sp->adsr2;
        if (c->sr != 0)
            a2 = c->sr | (a2 & 0x803F);
        if (c->rr != 0)
            a2 = c->rr | (a2 & 0xFFE0);
        Sg2SlotSetAdsr(slot, a1, a2);
        { register Mod *ms REGPIN("$2") = B_000C5C10; Sg2SlotSetMasTune(slot, ms->masTune); }
        {
            register Mod *ms REGPIN("$3") = B_000C5C10;
            Sg2SlotSetPitch(slot, c->note, ms->noteShift, sp->baseNote, sp->fine, c->x48);
        }
        Sg2SlotSetMasPan(slot, B_000C5C10->masPan);
        v = c->pan;
        if (v >= 0x80)
            v = 0x7F;
        if (v <= 0)
            v = 1;
        Sg2SlotSetBasePan(slot, v);
        v = sp->pan;
        if (v >= 0x80)
            v = 0x7F;
        if (v <= 0)
            v = 1;
        Sg2SlotSetPan(slot, v);
        Sg2SlotSetVolPhase(slot, c->phase[0], c->phase[1]);
        Sg2SlotSetMasVol(slot, B_000C5C10->masVolL, B_000C5C10->masVolR);
        ul = c->vol;
        ul *= c->expr;
        ul *= c->progchunk->vol;
        ul *= sp->vol;
        Sg2SlotSetBaseVol(slot, ul / 0x1F417F);
        Sg2SlotSetSeMasVol(slot, vab_get_semastervol(B_000C5C10->vab));
        {
            register Mod *tb REGPIN("$4");
            register int mi REGPIN("$5");
            int x;
            tb = B_000C5C18;
            mi = c->owner;
            x = tb[mi].velSize;
            ASM_BARRIER("" : "+r"(tb));
            if (x == 0)
                lv = c->velo;
            else {
                Mod *e = (Mod *)(mi * sizeof(Mod) + (int)tb);
                ASM_BARRIER("" : : "r"(tb));
                ASM_BARRIER("" : "+m"(e->velTbl));
                lv = e->velTbl[c->velo];
            }
        }
        Sg2SlotSetVol(slot, lv);
        { unsigned int ssa = sp->ssa; lv = (ssa << B_000C5C10->ssaShift) + B_000C5C10->ssaBase; }
        Sg2SlotSetSsa(slot, lv);
        Sg2SlotSetKeyOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
        return;
    }
    Sg2SlotVabKeyOff(B_000C5C10->vab, ev[3], ev[1]);
}

static void func_00024418(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].x4 = ev[2];
}

static void func_00024450(void)
{
    int slots[48];
    Mod *st;
    int ch;
    int i;

    st = B_000C5C10;
    ch = B_000C5C0C[0] & 0xF;
    st->ch[ch].lfoPitchDepth = B_000C5C0C[2];
    i = Sg2SlotFindSlotClassCh(slots, st->slotClass, ch) - 1;
    for (; i >= 0; i--) {
        Sg2SlotSetLfoPitchDepth(slots[i], B_000C5C0C[2]);
    }
}

static void func_000244F0(void)
{
    int slots[48];
    Mod *st;
    int ch;
    int i;

    st = B_000C5C10;
    ch = B_000C5C0C[0] & 0xF;
    st->ch[ch].lfoPitchSpeed = B_000C5C0C[2];
    i = Sg2SlotFindSlotClassCh(slots, st->slotClass, ch) - 1;
    for (; i >= 0; i--) {
        Sg2SlotSetLfoPitchSpeed(slots[i], B_000C5C0C[2]);
    }
}

static void func_00024590(void)
{
    int slots[48];
    Mod *st;
    int ch;
    int i;

    st = B_000C5C10;
    ch = B_000C5C0C[0] & 0xF;
    st->ch[ch].lfoVolDepth = B_000C5C0C[2];
    i = Sg2SlotFindSlotClassCh(slots, st->slotClass, ch) - 1;
    for (; i >= 0; i--) {
        Sg2SlotSetLfoVolDepth(slots[i], B_000C5C0C[2]);
    }
}

static void func_00024630(void)
{
    int slots[48];
    Mod *st;
    int ch;
    int i;

    st = B_000C5C10;
    ch = B_000C5C0C[0] & 0xF;
    st->ch[ch].lfoVolSpeed = B_000C5C0C[2];
    i = Sg2SlotFindSlotClassCh(slots, st->slotClass, ch) - 1;
    for (; i >= 0; i--) {
        Sg2SlotSetLfoVolSpeed(slots[i], B_000C5C0C[2]);
    }
}

static void func_000246D8(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].portaTime = ev[2] / 12.0;
}

static void func_00024748(void)
{
    unsigned char *ev = B_000C5C0C;
    Mod *st = B_000C5C10;
    int ch = ev[0] & 0xF;
    signed char *nrpn;

    st->ch[ch].nrpn[2] = ev[2];
    nrpn = st->ch[ch].nrpn;
    switch (nrpn[0]) {
    case 0:
        switch (nrpn[1]) {
        case 0:
            Sg2DspEffectSetType(0, nrpn[2]);
            break;
        case 1:
            Sg2DspEffectSetDepth(0, nrpn[2]);
            break;
        case 2:
            Sg2DspEffectSetDelay(0, nrpn[2]);
            break;
        case 3:
            Sg2DspEffectSetFeedBack(0, nrpn[2]);
            break;
        case 0x7F:
            Sg2DspEffectChange(0);
            break;
        }
        break;
    case 1:
        switch (nrpn[1]) {
        case 0:
            Sg2DspEffectSetType(1, nrpn[2]);
            break;
        case 1:
            Sg2DspEffectSetDepth(1, nrpn[2]);
            break;
        case 2:
            Sg2DspEffectSetDelay(1, nrpn[2]);
            break;
        case 3:
            Sg2DspEffectSetFeedBack(1, nrpn[2]);
            break;
        case 0x7F:
            Sg2DspEffectChange(1);
            break;
        }
        break;
    case 2:
        if (nrpn[1] == 0) {
            Sg2ModSetParam(B_000C5C08, 0x800, nrpn[2], 0);
        }
        break;
    }
}

static void func_00024948(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].vol = ev[2];
}

static void func_00024980(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].pan = ev[2];
}

static void func_000249B8(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].expr = ev[2];
}

static void func_000249F0(void) {}

static void func_000249F8(void) {}

static void func_00024A00(void)
{
    unsigned char *ev = B_000C5C0C;
    int ch = ev[0] & 0xF;
    Mod *st;

    if (ev[2] < 0x7E) {
        st = B_000C5C10;
        st->ch[ch].dumper = 0;
        Sg2SlotSetDumperOff(st->slotClass, ch);
    } else {
        B_000C5C10->ch[ch].dumper = 1;
    }
}

static void func_00024A88(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].porta = ev[2];
}

static void func_00024AC0(void)
{
    unsigned char *ev = B_000C5C0C;
    int v = ev[2] * 2 - 0x80;
    if (v < 0) {
        v |= 0x100;
    }
    B_000C5C10->ch[ev[0] & 0xF].sr = (v << 6) & 0x7FC0;
}

static void func_00024B10(void)
{
    int ch = B_000C5C0C[0] & 0xF;
    if (B_000C5C0C[2] >= 0x10) {
        B_000C5C0C[2] = 0xF;
    }
    B_000C5C10->ch[ch].dr = (B_000C5C0C[2] << 1) & 0xF0;
}

static void func_00024B68(void)
{
    int ch = B_000C5C0C[0] & 0xF;
    if (B_000C5C0C[2] >= 0x20) {
        B_000C5C0C[2] = 0x1F;
    }
    B_000C5C10->ch[ch].rr = (B_000C5C0C[2] >> 2) & 0x1F;
}

static void func_00024BC0(void)
{
    int ch = B_000C5C0C[0] & 0xF;
    if ((signed char)B_000C5C0C[2] < 0) {
        B_000C5C0C[2] = 0x7F;
    }
    B_000C5C10->ch[ch].ar = (B_000C5C0C[2] << 8) & 0x7F00;
}

static void func_00024C18(void) {}

static void func_00024C20(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].reverb = ev[2];
}

static void func_00024C58(void)
{
    unsigned short v[2];
    unsigned int mode = B_000C5C0C[2];
    int ch = B_000C5C0C[0] & 0xF;

    if (mode >= 4) {
        v[1] = -1;
        v[0] = -1;
    } else if (mode == 2) {
        v[0] = 1;
        v[1] = -1;
    } else if (mode == 1) {
        v[1] = 1;
        v[0] = -1;
    } else {
        v[1] = 1;
        v[0] = 1;
    }
    {
        register char *base REGPIN("$3") = (char *)B_000C5C10;
        register int off REGPIN("$2") = ch * sizeof(ModCh);
        register char *q REGPIN("$4") = (char *)(off + (int)base);
        ASM_BARRIER("" : "+r"(q));
        ((Mod *)q)->ch[0].phase[0] = v[0];
        {
            register char *g REGPIN("$2") = q;
            ASM_BARRIER_VOLATILE("" : "+r"(g));
            ((Mod *)g)->ch[0].phase[1] = v[1];
        }
    }
}

static void func_00024CF8(void) {}

static void func_00024D00(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].nrpn[1] = ev[2];
}

static void func_00024D38(void)
{
    unsigned char *ev = B_000C5C0C;
    B_000C5C10->ch[ev[0] & 0xF].nrpn[0] = ev[2];
}

static void func_00024D70(void)
{
    int slots[48];
    int i;
    int slot;

    i = Sg2SlotFindSlotClassCh(slots, B_000C5C10->slotClass, B_000C5C0C[0] & 0xF) - 1;
    for (; i >= 0; i--) {
        Sg2SlotSetAdsr(slots[i], 0, 8);
        slot = slots[i];
        Sg2SlotSetKeyOffBit(slot >= 24, slot < 24 ? 1 << slot : 1 << (slot - 24));
    }
}

static void func_00024E18(void)
{
    int slots[48];
    int i;
    int slot;

    i = Sg2SlotFindSlotClassCh(slots, B_000C5C10->slotClass, B_000C5C0C[0] & 0xF) - 1;
    for (; i >= 0; i--) {
        slot = slots[i];
        Sg2SlotSetKeyOffBit(slot >= 24, slot < 24 ? 1 << slot : 1 << (slot - 24));
    }
}

static void func_00024EB0(void) {}

static void func_00024EB8(void)
{
    control_change_ev[B_000C5C0C[1]]();
}

static void func_00024EF0(void)
{
    unsigned char *ev = B_000C5C0C;
    Mod *st = B_000C5C10;
    int ch = ev[0] & 0xF;
    void *prog;

    st->ch[ch].program = ev[1];
    prog = vab_get_progchunk(st->vab, ev[1]);
    B_000C5C10->ch[ch].progchunk = prog;
    B_000C5C10->ch[ch].splitchunk = (ModSplit *)vab_get_splitchunk(prog);
}

static void func_00024F78(void) {}

static void func_00024F80(void)
{
    int slots[48];
    unsigned char *ev = B_000C5C0C;
    int ch = ev[0] & 0xF;
    int bend = ev[1] + (ev[2] << 7);
    Mod *p = B_000C5C10;
    int i;

    bend >>= 7;
    p->ch[ch].bend = bend;
    for (i = Sg2SlotFindSlotClassCh(slots, p->slotClass, ch) - 1; i >= 0; i--) {
        Sg2SlotSetBendValue(slots[i], bend);
    }
}

/* The type variable is reused for th * 4 once the switch has read it, which
   keeps the divisor in $s2 in all three cases like the Original. */
static void func_00025028(void)
{
    int buf[48];
    int i;

    switch (B_000C5C0C[1]) {
    case 0x7E:
        break;
    case 0:
        switch (B_000C5C0C[2]) {
        case 0x71:
            Sg2ModSetParam(B_000C5C08, 1, B_000C5C0C[3], 0);
            break;
        case 0x72:
            Sg2ModSetParam(B_000C5C08, 0x100, B_000C5C0C[3], B_000C5C0C[4]);
            break;
        case 0x73:
            Sg2ModSetParam(B_000C5C08, 4, B_000C5C0C[3], 0);
            break;
        case 0x74:
            Sg2ModSetParam(B_000C5C08, 8, B_000C5C0C[3], 0);
            break;
        case 0x76: {
            unsigned char *ev = B_000C5C0C;
            Sg2ModSetParam(B_000C5C08, 0x200,
                           ((ev[3] << 12) & 0xF000) | (ev[4] << 8 & 0xF00) | (ev[5] << 4 & 0xF0) | (ev[6] & 0xF), 0);
            break;
        }
        case 0x78:
            Sg2ModSetParam(B_000C5C08, 0x800, B_000C5C0C[3], 0);
            break;
        case 0x7C:
            all_soundoff(B_000C5C08);
            break;
        case 0x7D:
            all_keyoff(B_000C5C08);
            break;
        case 0x7E: {
            unsigned char *ev = B_000C5C0C;
            int type = ev[3];
            unsigned char th = ev[4];
            unsigned char tl = ev[5];
            unsigned char vh = ev[6];
            unsigned char vl = ev[7];
            unsigned char ch = ev[8];
            unsigned char note = ev[9];
            float t = 60.0 / (unsigned int)Sg2CtrlGetTickMode();
            th <<= 4;
            vh <<= 4;
            th |= tl;
            vh |= vl;

            switch (type) {
            case 0:
                i = Sg2SlotFindVabChNote(buf, B_000C5C10->vab, ch, note) - 1;
                for (; i >= 0; i--)
                    Sg2SlotSetTimePanParam(buf[i], (vh - Sg2SlotGetPan(buf[i])) * t / (type = th * 4), vh);
                break;
            case 1:
                i = Sg2SlotFindVabChNote(buf, B_000C5C10->vab, ch, note) - 1;
                for (; i >= 0; i--)
                    Sg2SlotSetTimeVolParam(buf[i], (vh - Sg2SlotGetVol(buf[i])) * t / (type = th * 4), vh);
                break;
            case 2: {
                float p, d;
                i = Sg2SlotFindVabChNote(buf, B_000C5C10->vab, ch, note) - 1;
                if (i >= 0) {
                    p = (signed char)vh;
                    p *= 1.19999993f;
                    type = th * 4;
                    d = p / type;
                    for (; i >= 0; i--)
                        Sg2SlotSetTimePitchParam(buf[i], d, p);
                }
                break;
            }
            }
            break;
        }
        case 0x7F: {
            unsigned char *ev = B_000C5C0C;
            unsigned char v;
            int a, b;
            int type = ev[3];
            v = ev[4];
            a = ev[5];
            b = ev[6];
            switch (type) {
            case 1:
                i = Sg2SlotFindSlotClassChNote(buf, B_000C5C10->slotClass, a, b) - 1;
                for (; i >= 0; i--)
                    Sg2SlotSetLfoPitchDepth(buf[i], v);
                break;
            case 2:
                i = Sg2SlotFindSlotClassChNote(buf, B_000C5C10->slotClass, a, b) - 1;
                for (; i >= 0; i--)
                    Sg2SlotSetLfoPitchSpeed(buf[i], v);
                break;
            }
            break;
        }
        }
        break;
    case 0x7F: {
        unsigned char *ev = B_000C5C0C;
        if (ev[2] == 0x7D && ev[3] == 4) {
            switch (ev[4]) {
            case 1:
                Sg2ModSetParam(B_000C5C08, 1, ev[6], 0);
                break;
            case 2:
                Sg2ModSetParam(B_000C5C08, 4, ev[6], 0);
                break;
            }
        }
        break;
    }
    }
}

static void func_000255A8(void) {}

static void func_000255B0(void) {}

static void func_000255B8(void) {}

static void func_000255C0(void) {}

/* all_soundoff under another name: with its definition visible, gcc fills one branch's delay slot from the other side. */
extern void soundoffExt(int port) __asm__("all_soundoff");

static void func_000255C8(void)
{
    switch (B_000C5C0C[1]) {
    case 0x2F:
        all_keyoff(B_000C5C08);
        break;
    case 0x3F:
        Sg2ModClose(B_000C5C08);
        break;
    case 0x40:
        all_keyoff(B_000C5C08);
        Sg2ModClose(B_000C5C08);
        break;
    case 0x41:
        soundoffExt(B_000C5C08);
        Sg2ModClose(B_000C5C08);
        break;
    }
}

static void T_000256A8(void) {}
