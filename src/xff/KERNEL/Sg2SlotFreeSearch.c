/* Parked attempt: 140 differing words, try_compilers -O2 -G0.
 * Under the interrupt lock, walks the type's slot range from a start index derived
 * from B_000DE360, takes the first free slot (alloc == 0) and resets it with the
 * Sg2SlotInit values.
 * Slot uses the nested layout found from the Original's addressing: lfoPitch/lfoVol
 * at 0x78/0x90, timeVol/timePan/timePitch at 0xA8/0xB4/0xC0, polta at 0xCC and
 * short volPhase[2] at 0x74. Sub-structs off a 16-byte boundary give the Original's
 * B+0x10/B+0x14 address pairs. The reset's statement order comes from a greedy move
 * search that keeps field and local dependencies. (208 -> 140)
 * Left: register allocation and some store scheduling in the reset.
 */
#ifdef NONMATCHING
typedef struct {
    int speed;
    int depth;
    int count;
    void *tbl;
    void *cur;
    void *end;
} SlotLfo6;

typedef struct {
    float a;
    float b;
    float cur;
} SlotTime;

typedef struct {
    int start;
    int cur;
    int target;
    float step;
    float time;
} SlotPolta;

typedef struct {
    int flags;
    int alloc;
    int serial;
    int slotClass;
    int vab;
    int ch;
    int x18;
    int group;
    int x20;
    int note;
    int baseNote;
    int x2C;
    int mas0;
    int mas1;
    int mas2;
    int mas3;
    int mix0;
    int mix1;
    int mix2;
    int mix3;
    int basePan;
    int pan;
    int x58;
    int bend;
    int ssa;
    int x64;
    int x68;
    int x6C;
    int directPitch;
    short volPhase[2];
    SlotLfo6 lfoPitch;
    SlotLfo6 lfoVol;
    SlotTime timeVol;
    SlotTime timePan;
    SlotTime timePitch;
    SlotPolta polta;
} Slot;

extern Slot B_000DE370[];
extern unsigned int B_000DE360;
extern char D_000414A0[];
extern char D_000414DC[];
extern int DIntr(void);

extern int EIntr(void);

/* Slot reset shared with Sg2SlotInit's loop body (same store sequence). */

int Sg2SlotFreeSearch(int type) {
    volatile int ret;
    volatile int enabled;
    register float zf __asm__("$f0");
    int lo, hi, i, n, idx;
    Slot *s;

    ret = -1;
    switch (type) {
    case 2:
        idx = B_000DE360 % 0x30;
        lo = 0;
        hi = 0x30;
        break;
    case 0:
        idx = B_000DE360 % 0x18;
        lo = 0;
        hi = 0x18;
        break;
    case 1:
        idx = B_000DE360 % 0x18 + 0x18;
        lo = 0x18;
        hi = 0x30;
        break;
    }
    enabled = DIntr();
    i = idx;
    for (n = lo; n < hi; n++) {
        if (B_000DE370[i].alloc == 0) {
            zf = 0;
            B_000DE370[i].flags = 0;
            B_000DE370[i].alloc = B_000DE370[i].serial = 0;
            B_000DE370[i].bend = 0x40;
            B_000DE370[i].x20 = 0;
            B_000DE370[i].x18 = B_000DE370[i].group = -1;
            B_000DE370[i].mas2 = B_000DE370[i].mas3 = 127;
            B_000DE370[i].mix3 = B_000DE370[i].basePan = 0x40;
            B_000DE370[i].mix2 = B_000DE370[i].pan = -1;
            B_000DE370[i].volPhase[0] = B_000DE370[i].volPhase[1] = 1;
            ret = i;
            B_000DE370[i].mix0 = B_000DE370[i].mix1 = 127;
            B_000DE370[i].mas1 = B_000DE370[i].directPitch = 0x1000;
            B_000DE370[i].mas0 = 0;
            B_000DE370[i].x58 = 0;
            B_000DE370[i].lfoPitch.tbl = B_000DE370[i].lfoPitch.cur = D_000414A0;
            B_000DE370[i].lfoPitch.end = D_000414A0 + 0x3C;
            B_000DE370[i].lfoPitch.speed = 0;
            B_000DE370[i].lfoVol.tbl = B_000DE370[i].lfoVol.cur = D_000414A0;
            B_000DE370[i].lfoVol.end = D_000414A0 + 0x3C;
            B_000DE370[i].lfoVol.speed = B_000DE370[i].lfoVol.depth = 0;
            B_000DE370[i].x68 = B_000DE370[i].x6C = -1;
            B_000DE370[i].polta.start = B_000DE370[i].polta.cur = B_000DE370[i].polta.target = -1;
            B_000DE370[i].timePan.cur = B_000DE370[i].polta.step = B_000DE370[i].polta.time = (0.0f);
            B_000DE370[i].flags = 0;
            B_000DE370[i].alloc = 5;
            B_000DE370[i].x18 = -1;
            B_000DE370[i].timePitch.cur = zf;
            B_000DE370[i].timeVol.cur = zf;
            B_000DE370[i].slotClass = -1;
            B_000DE370[i].ch = -1;
            break;
        }
        i++;
        if (i >= hi)
            i = lo;
    }
    if (enabled)
        EIntr();
    return ret;
}
#endif
