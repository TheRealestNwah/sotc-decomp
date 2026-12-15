/* Parked attempt: 98 differing words, try_compilers -O2 -G0.
 * Under the interrupt lock, collects the slots in the type's range whose alloc,
 * slotClass and ch match a, b and c, narrows them to those with note == d when any
 * exist, picks the one with the largest x18 (the last of equal ones), and resets it
 * with the Sg2SlotInit values. Shares its structure with Sg2SlotSearchParamOlder0.
 * Slot uses the nested layout found from the Original's addressing: lfoPitch/lfoVol
 * at 0x78/0x90, timeVol/timePan/timePitch at 0xA8/0xB4/0xC0, polta at 0xCC and
 * short volPhase[2] at 0x74. Sub-structs off a 16-byte boundary give the Original's
 * B+0x10/B+0x14 address pairs. The reset's statement order comes from a greedy move
 * search that keeps field and local dependencies. (193 -> 152)
 * ret and enabled are plain ints (gcc spills them to 0(sp)/4(sp) itself), which
 * matches the whole head. The reset is Sg2SlotInit's loop body in Init's own statement
 * order, with lfoVol.depth = 0 moved after lfoPitch.end (the Original's second store
 * to 0x94), followed by a Sg2SlotBlock-style tail with the chain
 * slotClass = ch = x18 = -1; the store order was decoded from the Original. (152 -> 98)
 * Left: spill-slot numbering, the order of the hoisted address precompute, and the
 * float-chain stores interleaved with the tail.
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
int Sg2SlotSearchParam(int type, int a, int b, int c, int d) {
    int found[0x30];
    int pick[0x30];
    float new_var;
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    int n;
    int m;
    int k;
    int *list;
    unsigned int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    n = 0;
    for (i = lo; i < hi; i++) {
        if (((B_000DE370[i].alloc == a) && (B_000DE370[i].slotClass == b)) && (B_000DE370[i].ch == c)) {
            found[n++] = i;
        }
    }

    if (n == 0) {
        return -1;
    }
    m = 0;
    for (k = 0; k < n; k++) {
        if (B_000DE370[found[k]].note == d) {
            pick[m++] = found[k];
        }
    }

    if (m > 0) {
        list = pick;
    } else {
        m = n;
        list = found;
    }
    best = 0;
    ret = -1;
    {
        int *p;
        p = list;
        for (k = 0; k < m; k++) {
            int j = *(p++);
            int v = B_000DE370[j].x18;
            if (v >= (int)best) {
                ret = j;
                best = v;
            }
        }
    }
    i = ret;
    if (i >= 0) {
        B_000DE370[i].flags = 0;
        B_000DE370[i].alloc = B_000DE370[i].serial = 0;
        B_000DE370[i].x20 = 0;
        B_000DE370[i].x18 = B_000DE370[i].group = -1;
        B_000DE370[i].mas2 = B_000DE370[i].mas3 = 127;
        B_000DE370[i].mix0 = B_000DE370[i].mix1 = 127;
        B_000DE370[i].mix3 = B_000DE370[i].basePan = 0x40;
        B_000DE370[i].mix2 = B_000DE370[i].pan = -1;
        B_000DE370[i].mas1 = B_000DE370[i].directPitch = 0x1000;
        B_000DE370[i].mas0 = 0;
        B_000DE370[i].x58 = 0;
        B_000DE370[i].bend = 0x40;
        B_000DE370[i].volPhase[0] = B_000DE370[i].volPhase[1] = 1;
        B_000DE370[i].lfoPitch.tbl = B_000DE370[i].lfoPitch.cur = D_000414A0;
        B_000DE370[i].lfoPitch.end = D_000414A0 + 0x3C;
        B_000DE370[i].lfoVol.depth = 0;
        B_000DE370[i].lfoPitch.speed = 0;
        B_000DE370[i].lfoVol.tbl = B_000DE370[i].lfoVol.cur = D_000414A0;
        B_000DE370[i].lfoVol.end = D_000414A0 + 0x3C;
        B_000DE370[i].lfoVol.speed = B_000DE370[i].lfoVol.depth = 0;
        B_000DE370[i].x68 = B_000DE370[i].x6C = -1;
        B_000DE370[i].polta.start = B_000DE370[i].polta.cur = B_000DE370[i].polta.target = -1;
        B_000DE370[i].timeVol.cur = B_000DE370[i].timePitch.cur = B_000DE370[i].timePan.cur = B_000DE370[i].polta.step =
            B_000DE370[i].polta.time = 0.0f;
        B_000DE370[i].flags = 0;
        B_000DE370[i].alloc = 5;
        B_000DE370[i].slotClass = B_000DE370[i].ch = B_000DE370[i].x18 = -1;
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}
#endif
