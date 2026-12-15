/* Parked attempt: 191 differing words (304/304), try_compilers -O2 -G0.
 * Under the interrupt lock, collects the slots in the type's range whose f04, f0C
 * and f14 match a, b and c, narrows them to those with f24 == d when any exist,
 * picks the one with the smallest f08 below B_000DE360 (unsigned), and resets it
 * with the Sg2SlotInit field values. The float temp in the reset's zero chain comes
 * from a permuter run (221 -> 212).
 * Left: register allocation and the store schedule of the slot reset (the Original
 * rematerializes address halves where this spills them).
 * The slot reset's statement order comes from a greedy move search that keeps field
 * and local dependencies (212 -> 191).
 */
#ifdef NONMATCHING


typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    int f78;
    int f7C;
    int f80;
    void *f84;
    void *f88;
    void *f8C;
    int f90;
    int f94;
    int f98;
    void *f9C;
    void *fA0;
    void *fA4;
    int fA8;
    int fAC;
    float fB0;
    int fB4;
    int fB8;
    float fBC;
    int fC0;
    int fC4;
    float fC8;
    int fCC;
    int fD0;
    int fD4;
    float fD8;
    float fDC;
} Slot;
extern Slot B_000DE370[];
extern unsigned int B_000DE360;
extern char D_000414A0[];
extern char D_000414DC[];
extern int DIntr(void);
extern int EIntr(void);
int Sg2SlotSearchParamOlder0(int type, int a, int b, int c, int d) {
    int found[0x30];
    int pick[0x30];
    float fz;
    volatile int ret;
    volatile int enabled;

    register float zf __asm__("$f0");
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
        if (((B_000DE370[i].f04 == a) && (B_000DE370[i].f0C == b)) && (B_000DE370[i].f14 == c)) {
            found[n++] = i;
        }
    }

    if (n == 0) {
        return -1;
    }
    m = 0;
    for (k = 0; k < n; k++) {
        if (B_000DE370[found[k]].f24 == d) {
            pick[m++] = found[k];
        }
    }

    if (m > 0) {
        list = pick;
    } else {
        m = n;
        list = found;
    }
    best = B_000DE360;
    ret = -1;
    {
        int *p;
        p = list;
        for (k = 0; k < m; k++) {
            int j = *(p++);
            unsigned int v = B_000DE370[j].f08;
            if (v < best) {
                ret = j;
                best = v;
            }
        }
    }
    i = ret;
    if (i >= 0) {
        zf = 0.0f;
        B_000DE370[i].f04 = (B_000DE370[i].f08 = 0);
        B_000DE370[i].f18 = (B_000DE370[i].f1C = -1);
        B_000DE370[i].f38 = (B_000DE370[i].f3C = 127);
        B_000DE370[i].f40 = (B_000DE370[i].f44 = 127);
        B_000DE370[i].fB0 = zf;
        B_000DE370[i].f4C = (B_000DE370[i].f50 = 0x40);
        B_000DE370[i].f34 = (B_000DE370[i].f70 = 0x1000);
        B_000DE370[i].f30 = 0;
        B_000DE370[i].f48 = (B_000DE370[i].f54 = -1);
        B_000DE370[i].f94 = 0;
        B_000DE370[i].f58 = 0;
        B_000DE370[i].f20 = 0;
        B_000DE370[i].f5C = 0x40;
        B_000DE370[i].f00 = 0;
        B_000DE370[i].f74 = (B_000DE370[i].f76 = 1);
        B_000DE370[i].f84 = (B_000DE370[i].f88 = D_000414A0);
        B_000DE370[i].f8C = D_000414A0 + 0x3C;
        B_000DE370[i].f78 = 0;
        B_000DE370[i].f9C = (B_000DE370[i].fA0 = D_000414A0);
        B_000DE370[i].fA4 = D_000414A0 + 0x3C;
        B_000DE370[i].f90 = (B_000DE370[i].f94 = 0);
        B_000DE370[i].f18 = -1;
        B_000DE370[i].f68 = (B_000DE370[i].f6C = -1);
        B_000DE370[i].fCC = (B_000DE370[i].fD0 = (B_000DE370[i].fD4 = -1));
        fz = (B_000DE370[i].fDC = zf);
        B_000DE370[i].fBC = (B_000DE370[i].fD8 = fz);
        B_000DE370[i].f00 = 0;
        B_000DE370[i].f04 = 5;
        B_000DE370[i].fC8 = zf;
        B_000DE370[i].f14 = -1;
        B_000DE370[i].f0C = -1;
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}
#endif
