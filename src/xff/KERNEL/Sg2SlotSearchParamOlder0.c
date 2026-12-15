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
extern int DIntr(void);
extern int EIntr(void);
/* Sets the current value of all three time envelopes. */
static inline void setTimeCur(int arg0, float arg2) {
    B_000DE370[arg0].timeVol.cur = B_000DE370[arg0].timePitch.cur = B_000DE370[arg0].timePan.cur = arg2;
}

int Sg2SlotSearchParamOlder0(int type, int a, int b, int c, int d) {
    int found[0x30];
    int pick[0x30];
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    int n;
    int m;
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
    for (i = 0; i < n; i++) {
        if (B_000DE370[found[i]].note == d) {
            pick[m++] = found[i];
        }
    }

    if (m <= 0) {
        m = n;
        list = found;
    } else {
        list = pick;
    }
    best = B_000DE360;
    ret = -1;
    for (i = 0; i < m; i++) {
        unsigned int v = B_000DE370[list[i]].serial;
        if (v < best) {
            ret = list[i];
            best = v;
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
        B_000DE370[i].lfoPitch.speed = B_000DE370[i].lfoVol.depth = 0;
        B_000DE370[i].lfoVol.tbl = B_000DE370[i].lfoVol.cur = D_000414A0;
        B_000DE370[i].lfoVol.end = D_000414A0 + 0x3C;
        B_000DE370[i].lfoVol.speed = B_000DE370[i].lfoVol.depth = 0;
        B_000DE370[i].x68 = B_000DE370[i].x6C = -1;
        B_000DE370[i].polta.start = B_000DE370[i].polta.cur = B_000DE370[i].polta.target = -1;
        setTimeCur(i, B_000DE370[i].polta.step = (B_000DE370[i].polta.time = 0.0f));
        B_000DE370[i].flags = 0;
        B_000DE370[i].alloc = 5;
        B_000DE370[i].slotClass = B_000DE370[i].ch = B_000DE370[i].x18 = -1;
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}
