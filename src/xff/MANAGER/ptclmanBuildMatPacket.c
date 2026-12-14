#ifdef NONMATCHING
/* Parked: 50 diffs, same size. Per-file -fno-strict-aliasing makes the packet
 * stores alias the buffer count, so it is reloaded after them like the
 * Original. Separate case 0 and default bodies give the Original's switch
 * compares, and building the ALPHA word in steps keeps the FIX and D constants
 * apart. The store order is the permuter's (q[1] before q[0] at 0x20, 0x18
 * before q[1] at 0x40). Remaining: mode is copied to $a1 (the Original keeps it
 * in $a0), the hoisted case values differ, and register numbering around the
 * stores. */
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct {
    char *base;
    int count;
} PtclPacket;

extern PtclPacket B_001487A8;

void ptclmanBuildMatPacket(int mode, float u, float v)
{
    char *p = B_001487A8.base + B_001487A8.count * 16;
    u64 *q;
    unsigned int a;
    int b;

    q = (u64 *)(p + 0x20);
    q[1] = 0x47;
    q[0] = 0x51011;
    q = (u64 *)(p + 0x30);
    q[1] = 8;
    q[0] = (u64)(u <= 1.0f ? 1 : 0) | ((u64)(v <= 1.0f ? 1 : 0) << 2);
    switch (mode) {
    case 0:
        a = 0;
        b = 1;
        break;
    case 1:
        a = 0;
        b = 2;
        break;
    default:
        a = 0;
        b = 1;
        break;
    case 2:
        a = 2;
        b = 0;
        break;
    }
    q = (u64 *)(p + 0x40);
    { u64 t = (u64)a | ((u64)0x80 << 32); t |= (u64)b << 2; t |= (u64)1 << 6; q[0] = t; }
    *(u64 *)(p + 0x18) = 0xE;
    q[1] = 0x42;
    *(int *)(p + 0x0) = 0x10000004;
    *(int *)(p + 0x8) = 0x13000000;
    *(int *)(p + 0xC) = 0x50000004;
    *(u64 *)(p + 0x10) = ((u64)0x10000000 << 32) | 0x8003;
    *(int *)(p + 0x4) = 0;
    B_001487A8.count += 5;
}
#endif
