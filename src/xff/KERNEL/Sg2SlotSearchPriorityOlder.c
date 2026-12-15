/* Parked attempt: 171 differing words (257/257), try_compilers -O2 -G0.
 * Under the interrupt lock, scans the type's slot range (0: 0-23, 1: 24-47, 2: all)
 * for slots with f04 == kind and f18 <= pri, picks the one with the smallest f08
 * below B_000DE360 (unsigned), and resets it with the Sg2SlotInit field values.
 * The volatile store through &ret keeps it inside the search loop as in the
 * Original. The shared -1 local and the read of ret through a volatile pointer come
 * from a permuter run (203 -> 197).
 * Left: register allocation and the store schedule of the slot reset (the Original
 * rematerializes address halves where this spills them).
 * The slot reset's statement order comes from a greedy move search that keeps field
 * and local dependencies (197 -> 171).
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
int Sg2SlotSearchPriorityOlder(int type, int kind, int pri) {
    volatile int ret;
    int m1;
    volatile int enabled;
    volatile int *retp;

    register float zf __asm__("$f0");
    int lo;
    int hi;
    int i;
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
    retp = &ret;
    best = B_000DE360;
    ret = -1;
    for (i = lo; i < hi; i++) {
        if ((B_000DE370[i].f04 == kind) && (B_000DE370[i].f18 <= pri)) {
            unsigned int v = B_000DE370[i].f08;
            if (v < best) {
                *((volatile int *)(&ret)) = i;
                best = v;
            }
        }
    }

    i = *retp;
    if (i >= 0) {
        zf = 0.0f;
        B_000DE370[i].f18 = (B_000DE370[i].f1C = -1);
        B_000DE370[i].f04 = (B_000DE370[i].f08 = 0);
        B_000DE370[i].f38 = (B_000DE370[i].f3C = 127);
        B_000DE370[i].f40 = (B_000DE370[i].f44 = 127);
        B_000DE370[i].f4C = ((&B_000DE370[i])->f50 = 0x40);
        B_000DE370[i].f48 = (B_000DE370[i].f54 = -1);
        B_000DE370[i].f30 = 0;
        B_000DE370[i].f34 = (B_000DE370[i].f70 = 0x1000);
        B_000DE370[i].f94 = 0;
        B_000DE370[i].f78 = 0;
        B_000DE370[i].f20 = 0;
        B_000DE370[i].f58 = 0;
        m1 = -1;
        B_000DE370[i].f74 = (B_000DE370[i].f76 = 1);
        B_000DE370[i].f8C = D_000414A0 + 0x3C;
        B_000DE370[i].fA4 = D_000414A0 + 0x3C;
        B_000DE370[i].f90 = (B_000DE370[i].f94 = 0);
        B_000DE370[i].f5C = 0x40;
        B_000DE370[i].f68 = (B_000DE370[i].f6C = m1);
        B_000DE370[i].f9C = (B_000DE370[i].fA0 = D_000414A0);
        B_000DE370[i].fCC = (B_000DE370[i].fD0 = (B_000DE370[i].fD4 = m1));
        B_000DE370[i].f00 = 0;
        B_000DE370[i].fBC = (B_000DE370[i].fD8 = (B_000DE370[i].fDC = zf));
        B_000DE370[i].f00 = 0;
        B_000DE370[i].f04 = 5;
        B_000DE370[i].f18 = m1;
        B_000DE370[i].fC8 = zf;
        B_000DE370[i].f84 = (B_000DE370[i].f88 = D_000414A0);
        B_000DE370[i].fB0 = zf;
        B_000DE370[i].f14 = m1;
        B_000DE370[i].f0C = m1;
    }
    if (enabled) {
        EIntr();
    }
    return *retp;
}
#endif
