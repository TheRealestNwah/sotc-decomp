/* Builds the particle material packet: TEX1/CLAMP/ALPHA registers behind a DMA/VIF header. Per-file -fno-strict-aliasing. The register address is stored before its data everywhere, the header follows the ALPHA register and the 0x18 store comes last. The switch: b (64-bit, so cse does not share its 1 with the compare constant) and a get case 0's values before it, case 0 repeats them and default is empty. That repeat has to survive cse, which only happens when case 0's label does not follow a barrier; case 1's do/while(0) with a goto leaves a loop-end note there. The delay-slot pass then drops the repeat as redundant, which gives the Original's beqz/b pair. */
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
    long long b;
    u64 w;
    u64 x;
    q0[1] = 0x47;
    q0[0] = 0x51011;
    q1[1] = 8;
    w = 1;
    if (!(u <= 1.0f))
        w = 0;
    if (v <= 1.0f)
        x = w | 4;
    else
        x = w;
    q1[0] = x;
    b = 1;
    a = 0;
    switch (mode) {
    case 1:
        do {
            b = 2;
            goto out;
        } while (0);
    case 0:
        b = 1;
        a = 0;
        break;
    case 2:
        a = 2;
        b = 0;
        break;
    }
out:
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
