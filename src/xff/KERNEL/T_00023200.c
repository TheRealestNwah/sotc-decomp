typedef struct {
    int mod;
    char pad4[0xC - 4];
    int pan;
    int mute;
    int vol;
    int velo;
    int note;
    int expr;
    int reverb;
    char pad28[0x2C - 0x28];
    int tuneOn;
    int dumper;
    int bend;
    int porta;
    float portaTime;
    int prog;
    short vph0;
    short vph1;
    int x48;
    int lfoPitchSpeed;
    int lfoPitchDepth;
    int lfoVolSpeed;
    int lfoVolDepth;
    unsigned short ar;
    unsigned short dr;
    unsigned short sr;
    unsigned short rr;
    char pad64[0x68 - 0x64];
    unsigned char *progchunk;
    unsigned char *splitchunk;
} ModChannel;

typedef struct {
    int vab;
    int x4;
    int ssaShift;
    int ssaBase;
    char pad10[0x18 - 0x10];
    int slotClass;
    char pad1C[0x30 - 0x1C];
    int x30;
    int masVolL;
    int masVolR;
    int masPan;
    int x40;
    int masTune;
    char pad48[0x54 - 0x48];
    int lfoCount;
    int lfoBase;
    unsigned short *lfoTbl;
    char pad60[0x2B0 - 0x60];
    ModChannel ch[16];
} ModState;

typedef struct {
    char pad0[0x4C];
    int useVelTbl;
    unsigned char *velTbl;
    char pad54[0x9B0 - 0x54];
} SmfpState;

extern unsigned char *B_000C5C0C;
extern ModState *B_000C5C10;
extern int B_000C5C08;
extern SmfpState B_000C5C18[];

extern long fptodp(float);
extern void Sg2SlotModKeyOff(int, int, int);
extern int Sg2SlotFindSlotClassChSsaBaseNote(int *out, int x, int ch, int ssa, int note);
/* Unprototyped on purpose: the float argument is promoted to double through the
   libcall, with the other two arguments loaded into saved registers first, as in the
   Original. */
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
extern void Sg2SlotSetReverbOnBit(int hi, int bit);
extern void Sg2SlotSetReverbOffBit(int hi, int bit);
extern int Sg2SlotSetAdsr(int s, unsigned short a, unsigned short b);
extern void Sg2SlotSetMasTune(int s, int v);
extern void Sg2SlotSetPitch(int s, int a, int b, int c, int d, int e);
extern void Sg2SlotSetMasPan(int s, int v);
extern void Sg2SlotSetBasePan(int s, int v);
extern void Sg2SlotSetPan(int s, int v);
extern void Sg2SlotSetVolPhase(int s, int a, int b);
extern void Sg2SlotSetMasVol(int s, int l, int r);
extern void Sg2SlotSetBaseVol(int s, int v);
extern void Sg2SlotSetVol(int s, int v);
extern int Sg2SlotSetSsa(int s, int ssa);
extern void Sg2SlotSetKeyOnBit(int hi, int bit);

/* MIDI note on for a module player channel. */
/* MIDI note-on handler of the module player, reached through the event-handler table in
   .data. The normal and portamento branches each declare their own block locals. */
static void T_00023200(void) {
    unsigned char *ev = B_000C5C0C;
    int ch = ev[0] & 0xF;
    ModState *m = B_000C5C10;
    ModChannel *c = &m->ch[ch];
    int out[48];

    if (ev[2] != 0) {
        c->mod = B_000C5C08;
        c->note = ev[1];
        c->velo = ev[2];
        c->prog = -1;
        if (m->ch[ch].porta == 0) {
            unsigned char *pc;
            unsigned char *sp;
            int start, n, multi, note, tune, i, slot, lfo, v;
            unsigned short a1, a2;
            long lv;
            unsigned long ul;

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
                note = c->note + m->x40;
                tune = m->x40;
            } else {
                note = c->note;
                tune = 0;
            }
            if (pc[6] - note > 0)
                return;
            multi = 0;
            if (pc[0] == 0xFF) {
                n = note - pc[6];
                start = n;
            } else {
                if (pc[0] & 0x80) {
                    multi = 1;
                    n = pc[0] - 0x80;
                } else {
                    n = pc[0];
                }
                start = 0;
            }
            for (sp += start * 16, i = start; i <= n; i++, sp += 16) {
                if ((sp[0] <= note && note <= sp[1]) || pc[0] == 0xFF) {
                    if (sp[0xD] == 0xFF)
                        return;
                    {
                        int cls = B_000C5C10->slotClass;
                        slot = Sg2SlotFreeSearch(cls);
                        if (slot == -1) {
                            slot = Sg2SlotSearchParamOlder1(cls, 1, B_000C5C10->x4, ch);
                            if (slot == -1)
                                slot = Sg2SlotSearchTypeOlder(cls, 1);
                        }
                    }
                    Sg2SlotSetBasicParam(1, slot, B_000C5C10->x4, B_000C5C10->vab, ch, 0);
                    if ((sp[0xF] & 0x40) == 0)
                        lfo = sp[0xE];
                    else
                        lfo = pc[5];
                    if (B_000C5C10->lfoCount > 0)
                        Sg2SlotSetLfoPitchTbl(slot, B_000C5C10->lfoBase + B_000C5C10->lfoTbl[lfo]);
                    if (sp[0xF] & 0x10)
                        Sg2SlotSetBendRange(slot, pc[4]);
                    else
                        Sg2SlotSetBendRange(slot, sp[0xD]);
                    Sg2SlotSetBendValue(slot, c->bend);
                    {
                        register int f __asm__("$3") = sp[0xF] & 0x20;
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
                    if (c->reverb == 0x7F || (sp[0xF] & 0x80))
                        Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    else
                        Sg2SlotSetReverbOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    Sg2SlotSetMasTune(slot, B_000C5C10->masTune);
                    Sg2SlotSetPitch(slot, c->note, tune, sp[2], (signed char)sp[3], c->x48);
                    Sg2SlotSetMasPan(slot, B_000C5C10->masPan);
                    v = c->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetBasePan(slot, v);
                    v = sp[0xC];
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetPan(slot, v);
                    Sg2SlotSetVolPhase(slot, c->vph0, c->vph1);
                    Sg2SlotSetMasVol(slot, B_000C5C10->masVolL, B_000C5C10->masVolR);
                    ul = c->vol;
                    ul *= c->expr;
                    ul *= c->progchunk[1];
                    ul *= sp[0xB];
                    Sg2SlotSetBaseVol(slot, ul / 0x1F417F);
                    if (B_000C5C18[c->mod].useVelTbl == 0)
                        lv = c->velo;
                    else
                        lv = B_000C5C18[c->mod].velTbl[c->velo];
                    Sg2SlotSetVol(slot, lv);
                    {
                        unsigned int ssa = *(unsigned short *)(sp + 4);
                        lv = (ssa << B_000C5C10->ssaShift) + B_000C5C10->ssaBase;
                    }
                    Sg2SlotSetSsa(slot, lv);
                    a1 = *(unsigned short *)(sp + 6);
                    if (c->ar != 0)
                        a1 = c->ar | (a1 & 0x80FF);
                    if (c->dr != 0)
                        a1 = c->dr | (a1 & 0xFF0F);
                    a2 = *(unsigned short *)(sp + 8);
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
            unsigned char *pc;
            unsigned char *sp;
            int start, n2, multi2, note2, tune2, i, slot, lfo, v;
            unsigned short a1, a2;
            long lv2;
            unsigned long ul;

            ModState *m2 = B_000C5C10;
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
                note2 = c->note + B_000C5C10->x40;
                tune2 = B_000C5C10->x40;
            } else {
                note2 = c->note;
                tune2 = 0;
            }
            if (pc[6] - note2 > 0)
                return;
            multi2 = 0;
            if (pc[0] == 0xFF) {
                n2 = note2 - pc[6];
                start = n2;
            } else {
                if (pc[0] & 0x80) {
                    multi2 = 1;
                    n2 = pc[0] - 0x80;
                } else {
                    n2 = pc[0];
                }
                start = 0;
            }
            for (sp += start * 16, i = start; i <= n2; i++, sp += 16) {
                if ((sp[0] <= note2 && note2 <= sp[1]) || pc[0] == 0xFF) {
                    if (sp[0xD] == 0xFF)
                        return;
                    {
                        unsigned int ssa = *(unsigned short *)(sp + 4);
                        lv2 = (ssa << B_000C5C10->ssaShift) + B_000C5C10->ssaBase;
                    }
                    if (Sg2SlotFindSlotClassChSsaBaseNote(out, B_000C5C10->x4, ch, lv2, sp[2]) > 0) {
                        Sg2SlotSetPoltamentParam(out[0], c->note, c->portaTime);
                        continue;
                    }
                    {
                        int cls = B_000C5C10->slotClass;
                        slot = Sg2SlotFreeSearch(cls);
                        if (slot == -1) {
                            slot = Sg2SlotSearchParamOlder1(cls, 1, B_000C5C10->x4, ch);
                            if (slot == -1)
                                slot = Sg2SlotSearchTypeOlder(cls, 1);
                        }
                    }
                    Sg2SlotSetBasicParam(1, slot, B_000C5C10->x4, B_000C5C10->vab, ch, 0);
                    if ((sp[0xF] & 0x40) == 0)
                        lfo = sp[0xE];
                    else
                        lfo = pc[5];
                    if (B_000C5C10->lfoCount > 0)
                        Sg2SlotSetLfoPitchTbl(slot, B_000C5C10->lfoBase + B_000C5C10->lfoTbl[lfo]);
                    if (sp[0xF] & 0x10)
                        Sg2SlotSetBendRange(slot, pc[4]);
                    else
                        Sg2SlotSetBendRange(slot, sp[0xD]);
                    Sg2SlotSetBendValue(slot, c->bend);
                    {
                        register int f __asm__("$3") = sp[0xF] & 0x20;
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
                    if (c->reverb == 0x7F || (sp[0xF] & 0x80))
                        Sg2SlotSetReverbOnBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    else
                        Sg2SlotSetReverbOffBit(slot >= 0x18, slot < 0x18 ? 1 << slot : 1 << (slot - 0x18));
                    Sg2SlotSetMasTune(slot, B_000C5C10->masTune);
                    Sg2SlotSetPitch(slot, c->note, tune2, sp[2], (signed char)sp[3], c->x48);
                    Sg2SlotSetMasPan(slot, B_000C5C10->masPan);
                    v = c->pan;
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetBasePan(slot, v);
                    v = sp[0xC];
                    if (v >= 0x80)
                        v = 0x7F;
                    if (v <= 0)
                        v = 1;
                    Sg2SlotSetPan(slot, v);
                    Sg2SlotSetVolPhase(slot, c->vph0, c->vph1);
                    Sg2SlotSetMasVol(slot, B_000C5C10->masVolL, B_000C5C10->masVolR);
                    ul = c->vol;
                    ul *= c->expr;
                    ul *= c->progchunk[1];
                    ul *= sp[0xB];
                    Sg2SlotSetBaseVol(slot, ul / 0x1F417F);
                    {
                        long vv;
                        if (B_000C5C18[c->mod].useVelTbl == 0)
                            vv = c->velo;
                        else
                            vv = B_000C5C18[c->mod].velTbl[c->velo];
                        Sg2SlotSetVol(slot, vv);
                    }
                    Sg2SlotSetSsa(slot, lv2);
                    a1 = *(unsigned short *)(sp + 6);
                    if (c->ar != 0)
                        a1 = c->ar | (a1 & 0x80FF);
                    if (c->dr != 0)
                        a1 = c->dr | (a1 & 0xFF0F);
                    a2 = *(unsigned short *)(sp + 8);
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
        Sg2SlotModKeyOff(B_000C5C10->x4, B_000C5C0C[0] & 0xF, B_000C5C0C[1]);
    }
}
