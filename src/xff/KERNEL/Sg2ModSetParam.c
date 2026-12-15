typedef struct {
    char pad0[0xC];
    int pan;
    int mute;
    int vol;
    char pad18[0x24 - 0x18];
    int reverb;
    char pad28[0x44 - 0x28];
    short phase[2];
    char pad48[0x70 - 0x48];
} ModCh;

typedef struct {
    int vab;
    int slotClass;
    char pad8[0x14 - 0x8];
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
    char pad48[0x2B0 - 0x48];
    ModCh ch[16];
} Mod;

extern Mod B_000C5C18[];
extern int DIntr(void);
extern int EIntr(void);
extern int Sg2SlotFindSlotClass(int *out, int cls);
extern int Sg2SlotFindSlotClassCh(int *slots, int cls, int ch);
extern void Sg2SlotSetMasVol(int s, int l, int r);
extern void Sg2SlotSetSeMasVol(int s, int v);
extern void Sg2SlotSetMasPan(int s, int v);
extern void Sg2SlotSetMasTune(int s, int v);
extern void Sg2SlotSetVolPhase(int s, int a, int b);
extern void Sg2SlotSetReverbOnBit(int hi, int bit);
extern void Sg2SlotSetVol(int s, int v);
extern void Sg2SlotSetPan(int s, int v);
extern void all_soundmute(int port, int mute);
extern void all_soundoff(int port);
extern void all_keyoff(int port);
extern void all_soundpause(int port, int pause);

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
