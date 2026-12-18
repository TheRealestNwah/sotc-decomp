#ifdef NONMATCHING
/* Parked: 16 diffs, same size (50 before). Per-file -fno-strict-aliasing. The
 * register address is stored before its data everywhere, the header follows
 * the ALPHA register and the 0x18 store comes last; that order gives the
 * Original's tail. Remaining, all in the switch: the Original sets b = 1 and
 * a = 0 before the first compare and keeps a separate `beqz mode` / `b` pair
 * for case 0 and default, with the compare constant 1 in its own register;
 * here gcc's if-conversion hoists case 1's body instead. Defaults before the
 * switch give the pair (22 diffs) but share b's register with the constant. */
typedef unsigned int u64 __attribute__((mode(DI)));

typedef struct {
    char *base;
    int count;
} PtclPacket;

extern PtclPacket B_001487A8;

void ptclmanBuildMatPacket(int mode, float u, float v)
{
    char *p = B_001487A8.base + B_001487A8.count * 16;
    u64 *q0 = (u64 *)(p + 0x20);
    u64 *q1 = (u64 *)(p + 0x30);
    u64 *q2;
    unsigned int a;
    int b;
    u64 w;
    q0[1] = 0x47;
    q0[0] = 0x51011;
    q1[1] = 8;
    w = 1;
    if (!(u <= 1.0f))
        w = 0;
    if (v <= 1.0f)
        w |= 4;
    q1[0] = w;
    switch (mode) {
    default:
        b = 1;
        a = 0;
        break;
    case 0:
        b = 1;
        a = 0;
        break;
    case 1:
        b = 2;
        a = 0;
        break;
    case 2:
        b = 0;
        a = 2;
        break;
    }
    q2 = (u64 *)(p + 0x40);
    q2[1] = 0x42;
    { u64 t = (u64)a | ((u64)0x80 << 32); t |= (u64)b << 2; t |= (u64)1 << 6; q2[0] = t; }
    *(int *)(p + 0x0) = 0x10000004;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x8) = 0x13000000;
    *(int *)(p + 0xC) = 0x50000004;
    *(u64 *)(p + 0x10) = ((u64)0x10000000 << 32) | 0x8003;
    *(u64 *)(p + 0x18) = 0xE;
    B_001487A8.count += 5;
}
#endif
