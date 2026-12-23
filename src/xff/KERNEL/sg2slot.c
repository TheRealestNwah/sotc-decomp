/* KERNEL Sg2 sound slot setters and getters (Sg2SlotBlock ..
 * Sg2SlotGetVolShiftDownParam), in Original order. Some functions reach a slot
 * field through a label at its offset (B_000DE3D0 is B_000DE370 + 0x60):
 * the Original folds the field offset into the address there. */
#include "port.h"
#include "kernel/sg2slot.h"

/* One word of a slot, seen through a field-offset label. */
typedef struct {
    int v;
    char pad[0xDC];
} SlotWordView;

typedef struct {
    int a;
    unsigned short adsr1;
    unsigned short adsr2;
    char pad[0xD8];
} SlotAdsrView;

extern int B_000DE330[];
extern int B_000DE368;
extern int B_000DE36C;
extern int B_000DE338[2];
extern int B_000DE340[];
extern int B_000DE350[];
extern int B_000DE360;
extern SlotWordView B_000DE38C[]; /* .group */
extern SlotWordView B_000DE3B8[]; /* .mix.vol */
extern SlotWordView B_000DE3C4[]; /* .pan */
extern SlotWordView B_000DE3C8[]; /* .x58 */
extern SlotWordView B_000DE3D0[]; /* .ssa */
extern int Sg2RemoteSend(int, int, int, int);
extern int DIntr(void);
extern int EIntr(void);

void Sg2SlotSetReverbOffBit(int hi, int bit);
void Sg2SlotSetNoiseOffBit(int hi, int bit);

void Sg2SlotBlock(int owner, int slot)
{
    int seq = B_000DE360;

    B_000DE370[slot].flags = 0;
    B_000DE370[slot].alloc = owner;
    B_000DE370[slot].slotClass = B_000DE370[slot].ch = B_000DE370[slot].x18 = -1;
    B_000DE370[slot].serial = seq;
    B_000DE360 = seq + 1;
}

void Sg2SlotFree(int s)
{
    if (B_000DE370[s].alloc > 0)
        B_000DE370[s].alloc = 0;
}

int Sg2SlotCheckSlotClass(int cls)
{
    int r = 0;
    int i;
    Sg2Slot *s = B_000DE370;
    for (i = 0; i < 48; i++, s++) {
        if ((s->flags & 1) && s->slotClass == cls) {
            r = 1;
            break;
        }
    }
    return r;
}

int Sg2SlotFindLoop(int *out)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if (B_000DE370[i].flags & 4) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindVab(int *out, int v)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].vab == v) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindVabCh(int *out, int vab, int ch)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].vab == vab && B_000DE370[i].ch == ch) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindVabChNote(int *out, int cls, int ch, int note)
{
    int n = 0;
    int i;
    Sg2Slot *s = B_000DE370;
    for (i = 0; i < 48; i++, s++) {
        if ((s->flags & 1) && s->vab == cls && s->ch == ch && s->note == note) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindVabChSsaBaseNote(int *out, int x, int ch, int ssa, int note)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].vab == x && B_000DE370[i].ch == ch &&
            B_000DE370[i].ssa == ssa && B_000DE370[i].baseNote == note) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindSlotClass(int *out, int v)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].slotClass == v) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindSlotClassCh(int *out, int cls, int ch)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].slotClass == cls && B_000DE370[i].ch == ch) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindSlotClassChNote(int *out, int cls, int ch, int note)
{
    int n = 0;
    int i;
    Sg2Slot *s = B_000DE370;
    for (i = 0; i < 48; i++, s++) {
        if ((s->flags & 1) && s->slotClass == cls && s->ch == ch && s->note == note) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

int Sg2SlotFindSlotClassChSsaBaseNote(int *out, int x, int ch, int ssa, int note)
{
    int n = 0;
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].slotClass == x && B_000DE370[i].ch == ch &&
            B_000DE370[i].ssa == ssa && B_000DE370[i].baseNote == note) {
            *out++ = i;
            n++;
        }
    }
    return n;
}

void Sg2SlotSetBasicParam(int a, int i, int b, int c, int d, int e)
{
    int serial = B_000DE360;
    B_000DE360 = serial + 1;
    { register int *fp REGPIN("$13") = &B_000DE370[i].flags; *fp = 1; }
    B_000DE370[i].alloc = a;
    B_000DE370[i].slotClass = b;
    B_000DE370[i].vab = c;
    B_000DE370[i].ch = d;
    B_000DE370[i].x18 = e;
    B_000DE370[i].serial = serial;
    Sg2SlotSetReverbOffBit(i >= 24, i < 24 ? 1 << i : 1 << (i - 24));
    Sg2SlotSetNoiseOffBit(i >= 24, i < 24 ? 1 << i : 1 << (i - 24));
}

int Sg2SlotSetSsa(int i, int ssa)
{
    B_000DE3D0[i].v = ssa;
    Sg2RemoteSend(3, i, ssa, 0);
}

void Sg2SlotSetGroup(int i, int v)
{
    B_000DE38C[i].v = v;
}

void Sg2SlotSetMute(int s, int on)
{
    if (on) {
        B_000DE370[s].flags |= 0x8000;
    } else {
        B_000DE370[s].flags &= ~0x8000;
    }
    B_000DE370[s].flags |= 0x1000;
}

void Sg2SlotSetMasVol(int s, int a, int b)
{
    B_000DE370[s].mas.cur = a;
    B_000DE370[s].mas.end = b;
    if (B_000DE370[s].x68 != -1 && B_000DE370[s].x6C != -1) {
        B_000DE370[s].flags |= 0x1000;
    }
}

void Sg2SlotSetSeMasVol(int s, int v)
{
    B_000DE370[s].mix.seMasVol = v;
    if (B_000DE370[s].x68 != -1 && B_000DE370[s].x6C != -1) {
        B_000DE370[s].flags |= 0x1000;
    }
}

void Sg2SlotSetBaseVol(int s, int v)
{
    B_000DE370[s].mix.baseVol = v;
    if (B_000DE370[s].x68 != -1 && B_000DE370[s].x6C != -1) {
        B_000DE370[s].flags |= 0x1000;
    }
}

void Sg2SlotSetVol(int s, int v)
{
    B_000DE370[s].mix.vol = v;
    B_000DE370[s].flags |= 0x1000;
}

void Sg2SlotSetMasPan(int s, int v)
{
    B_000DE370[s].mix.masPan = v;
    if (B_000DE370[s].x68 != -1 && B_000DE370[s].x6C != -1) {
        B_000DE370[s].flags |= 0x2000;
    }
}

void Sg2SlotSetBasePan(int s, int v)
{
    B_000DE370[s].basePan = v;
    if (B_000DE370[s].x68 != -1 && B_000DE370[s].x6C != -1) {
        B_000DE370[s].flags |= 0x2000;
    }
}

void Sg2SlotSetPan(int s, int v)
{
    B_000DE370[s].pan = v;
    B_000DE370[s].flags |= 0x2000;
}

void Sg2SlotSetBendRange(int i, int v)
{
    B_000DE3C8[i].v = v;
}

void Sg2SlotSetBendValue(int s, int v)
{
    B_000DE370[s].bend = v;
    B_000DE370[s].flags |= 0x80;
}

void Sg2SlotSetPitch(int s, int a, int b, int c, int d, int e)
{
    /* Dead octave/key arithmetic: the Original keeps its constants and one divide-by-zero trap. */
    int n = 3;
    int q, r;

    B_000DE370[s].note = a;
    B_000DE370[s].x2C = b;
    B_000DE370[s].baseNote = c;
    B_000DE370[s].mas.a = d;
    B_000DE370[s].directPitch = e;
    q = n / 12;
    r = n % 12;
    q = q / 3;
    B_000DE370[s].flags |= 0x80;
}

void Sg2SlotSetPause(int i, int on)
{
    if (on != 0)
        B_000DE370[i].flags |= 0x4000;
    else
        B_000DE370[i].flags &= ~0x4000;
    B_000DE370[i].flags |= 0x80;
}

void Sg2SlotSetDirectPitch(int s, int v)
{
    B_000DE370[s].directPitch = v;
    B_000DE370[s].flags |= 0x80;
}

void Sg2SlotSetMasTune(int s, int v)
{
    B_000DE370[s].mas.b = v;
    B_000DE370[s].flags |= 0x80;
}

int Sg2SlotSetAdsr(int i, unsigned short a1, unsigned short a2)
{
    SlotAdsrView *s = (SlotAdsrView *)&B_000DE3D0[i];
    s->adsr1 = a1;
    s->adsr2 = a2;
    return Sg2RemoteSend(2, i, a1, a2);
}

void Sg2SlotSetVolPhase(int s, int a, int b)
{
    B_000DE370[s].volPhase[0] = a;
    B_000DE370[s].volPhase[1] = b;
    B_000DE370[s].flags |= 0x100;
}

void Sg2SlotSetLoop(int slot)
{
    B_000DE370[slot].flags |= 4;
}

void Sg2SlotSetDumperOn(int slot)
{
    B_000DE370[slot].flags |= 8;
}

static inline void setTable(Sg2Slot *slot, int table)
{
    slot->lfoPitchTbl = table;
}

void Sg2SlotSetLfoPitchTbl(int slot, int table)
{
    if (table != 0) {
        setTable(&B_000DE370[slot], table);
        B_000DE370[slot].lfoPitchCur = table;
        B_000DE370[slot].lfoPitchEnd = table + 0x3C;
    }
}

void Sg2SlotSetLfoPitchSpeed(int slot, int speed)
{
    if (speed != 0) {
        speed = 0xF0 / (0x3C - speed * 58 / 127);
    }
    B_000DE370[slot].lfoPitch.speed = speed;
    B_000DE370[slot].lfoPitch.count = 0;
    if (speed != 0 && B_000DE370[slot].lfoPitch.depth != 0) {
        B_000DE370[slot].flags |= 0x400;
    } else {
        B_000DE370[slot].flags &= ~0x400;
    }
}

void Sg2SlotSetLfoPitchDepth(int slot, int depth)
{
    int adjusted;
    if (depth != 0) {
        adjusted = depth;
        if (B_000DE370[slot].alloc == 1)
            adjusted = depth * 2;
    } else {
        adjusted = 0;
    }
    B_000DE370[slot].lfoPitch.depth = adjusted;
    if (depth != 0 && B_000DE370[slot].lfoPitch.speed != 0)
        B_000DE370[slot].flags |= 0x400;
    else
        B_000DE370[slot].flags &= ~0x400;
}

void Sg2SlotSetLfoVolTbl(int s, int t)
{
    if (t != 0) {
        B_000DE370[s].lfoVolTbl = t;
        B_000DE370[s].lfoVol.cur = t;
        B_000DE370[s].lfoVol.end = t + 0x3C;
    }
}

void Sg2SlotSetLfoVolSpeed(int slot, int val)
{
    float f;
    if (val != 0) {
        f = val;
        f = f / 6.35f;
    } else
        f = 0.0f;
    B_000DE370[slot].lfoVolSpeed = f;
    if (f != 0.0 && (float)B_000DE370[slot].lfoVolDepth != 0.0f)
        B_000DE370[slot].flags |= 0x800;
    else
        B_000DE370[slot].flags &= ~0x800;
}

void Sg2SlotSetLfoVolDepth(int slot, int val)
{
    float f;
    if (val != 0) {
        f = val;
        f = f / 127.0f;
    } else
        f = 0.0f;
    B_000DE370[slot].lfoVolDepth = f;
    if (f != 0.0 && (float)B_000DE370[slot].lfoVolSpeed != 0.0f)
        B_000DE370[slot].flags |= 0x800;
    else
        B_000DE370[slot].flags &= ~0x800;
}

void Sg2SlotSetTimeVolParam(int s, float a, float b)
{
    B_000DE370[s].flags |= 0x20;
    B_000DE370[s].lfoVol.tC = a;
    B_000DE370[s].lfoVol.t8 = b;
}

void Sg2SlotSetTimePitchParam(int s, float a, float b)
{
    B_000DE370[s].flags |= 0x10;
    B_000DE370[s].timePitch.p1 = a;
    B_000DE370[s].timePitch.p0 = b;
}

void Sg2SlotSetTimePanParam(int s, float a, float b)
{
    B_000DE370[s].flags |= 0x40;
    B_000DE370[s].timePan.t8 = a;
    B_000DE370[s].timePan.t4 = b;
}

void Sg2SlotSetPoltamentParam(int slot, int target, float step)
{
    Sg2Slot *s = &B_000DE370[slot];
    int flags = s->flags;

    if (!(flags & 0x200)) {
        int note = s->note;
        s->flags = flags | 0x200;
        s->poltaTime = 0;
        s->poltaStart = note;
        s->poltaCur = note;
    }
    s->poltaTarget = target;
    if (target < s->poltaCur) {
        step = -step;
    }
    s->poltaStep = step;
}

int Sg2SlotGetVol(int i)
{
    return B_000DE3B8[i].v;
}

int Sg2SlotGetPan(int i)
{
    return B_000DE3C4[i].v;
}

void Sg2SlotSetDumperOff(int vab, int prog)
{
    int intr = DIntr();
    int i;

    for (i = 0; i < 48; i++) {
        if (B_000DE370[i].flags & 1) {
            if ((B_000DE370[i].flags & 8) && B_000DE370[i].slotClass == vab && B_000DE370[i].ch == prog) {
                int low;

                B_000DE370[i].flags &= ~8;
                low = i < 24;
                B_000DE338[low ? 0 : 1] |= low ? 1 << i : 1 << (i - 24);
            }
        }
    }
    if (intr) {
        EIntr();
    }
}

void Sg2SlotModKeyOff(int mod, int ch, int note)
{
    int intr = DIntr();
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].slotClass == mod && B_000DE370[i].ch == ch &&
            B_000DE370[i].note == note) {
            int low;
            B_000DE370[i].flags &= ~8;
            low = i < 24;
            B_000DE338[low ? 0 : 1] |= low ? 1 << i : 1 << (i - 24);
        }
    }
    if (intr)
        EIntr();
}

void Sg2SlotVabKeyOff(int vab, int ch, int note)
{
    int intr = DIntr();
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].vab == vab && B_000DE370[i].ch == ch &&
            B_000DE370[i].note == note) {
            int low;
            B_000DE370[i].flags &= ~8;
            low = i < 24;
            B_000DE338[low ? 0 : 1] |= low ? 1 << i : 1 << (i - 24);
        }
    }
    if (intr)
        EIntr();
}

void Sg2SlotVabKeyOffGroup(int vab, int group)
{
    int interrupt = DIntr();
    int i;
    for (i = 0; i < 48; i++) {
        if ((B_000DE370[i].flags & 1) && B_000DE370[i].vab == vab && B_000DE370[i].group == group) {
            int low;
            Sg2SlotSetAdsr(i, 0, 8);
            low = i < 24;
            B_000DE338[low ? 0 : 1] |= low ? 1 << i : 1 << (i - 24);
            B_000DE370[i].group = -1;
        }
    }
    if (interrupt)
        EIntr();
}

void Sg2SlotSetKeyOnBit(int i, int bits)
{
    int s = DIntr();
    B_000DE330[i] |= bits;
    if (s)
        EIntr();
}

void Sg2SlotSetKeyOffBit(int i, int bits)
{
    int s = DIntr();
    B_000DE338[i] |= bits;
    if (s)
        EIntr();
}

void Sg2SlotSetReverbOnBit(int i, int bits)
{
    int s = DIntr();
    B_000DE350[i] |= bits;
    if (s)
        EIntr();
}

void Sg2SlotSetReverbOffBit(int i, int bits)
{
    int s = DIntr();
    B_000DE350[i] &= ~bits;
    if (s)
        EIntr();
}

void Sg2SlotSetNoiseOnBit(int i, int bits)
{
    int s = DIntr();
    B_000DE340[i] |= bits;
    if (s)
        EIntr();
}

void Sg2SlotSetNoiseOffBit(int i, int bits)
{
    int s = DIntr();
    B_000DE340[i] &= ~bits;
    if (s)
        EIntr();
}

int Sg2SlotSetOutputMode(int mode)
{
    int old = B_000DE368;

    B_000DE368 = mode;
    return old;
}

int Sg2SlotSetVolShiftDownParam(int shift)
{
    int old = B_000DE36C;

    B_000DE36C = shift;
    return old;
}

int Sg2SlotGetVolShiftDownParam(void)
{
    return B_000DE36C;
}
