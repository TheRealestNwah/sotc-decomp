/* Parked: 67 of 141 words differ, with -fno-strict-aliasing (set for this
 * file in config/ee_cflags.json); same length. Builds the particle vertex
 * packets: per batch of up to 30 vertex triples, a DMA/VIF header, the GIF
 * tag for B_001487A8.type's primitive, and an end tag. The TME bit takes the
 * Original's shape: tme is 1 in $a0 through an empty asm, each table arm
 * shifts it by 32 and the join shifts back by 28; case 8 clears it, the
 * out-of-range default loads the constant and case 6 falls into the join
 * last. 0x20 stays in its own register the same way. Remaining: register
 * choice for the arm values (t3/a3/a2/t7 for a3/t4/a2/t7) and the order of
 * the packet stores after the switch. */
#ifdef NONMATCHING
typedef unsigned long long u64;
typedef struct PacketBuf {
    char *base;
    int count;
    int type;
} PacketBuf;
extern PacketBuf B_001487A8;
void ptclmanBuildVtxPacket(void *dl, unsigned int n)
{
    char *base = B_001487A8.base + B_001487A8.count * 16;
    int i = 0;
    while (n != 0) {
        char *p = base + i * 16;
        char *q;
        unsigned int m;
        u64 tme;
        int nloop = 0;
        int prim = 0;
        int nreg = 0;
        u64 regs = 0;
        int prim2;
        unsigned int m3;
        i += 4;
        *(int *)(p + 0x0) = 0x10000002;
        *(int *)(p + 0x8) = 0x01000101;
        *(int *)(p + 0xC) = 0x6C028000;
        *(int *)(p + 0x4) = 0;
        { register u64 t asm("$4") = 1; __asm__("" : "+r"(t)); tme = t; }
        m = n < 31 ? n : 30;
        m3 = m * 3;
        switch (B_001487A8.type) {
        case 0:
            tme <<= 32;
            nloop = 2;
            prim = 0x7E;
            nreg = 3;
            regs = 0x412;
            break;
        case 1:
        case 2:
        case 3:
        case 7:
            tme <<= 32;
            nloop = 4;
            prim = 0x7C;
            nreg = 3;
            regs = 0x412;
            break;
        case 4:
        case 5:
            tme <<= 32;
            nloop = 6;
            prim = 0x7D;
            nreg = 3;
            regs = 0x412;
            break;
        case 8:
            nloop = 4;
            prim = 0x6C;
            nreg = 3;
            regs = 0x412;
            tme = 0;
            break;
        default:
            tme = (u64)1 << 32;
            break;
        case 6:
            tme <<= 32;
            break;
        }
        prim2 = (tme >> 28) | 0x4D;
        { register int abe asm("$3") = 0x20; __asm__("" : "+r"(abe)); prim2 |= abe; }
        *(int *)(p + 0x3C) = (m3 << 16) | 0x6C008002;
        *(u64 *)(p + 0x10) = (u64)nloop | ((u64)1 << 15) | ((u64)nreg << 60) | ((u64)prim << 47) | ((u64)1 << 46);
        *(u64 *)(p + 0x20) = ((u64)1 << 15) | ((u64)1 << 46) | ((u64)prim2 << 47) | ((u64)3 << 60);
        *(u64 *)(p + 0x28) = 0x412;
        *(int *)(p + 0x30) = m3 | 0x30000000;
        *(int *)(p + 0x34) = (unsigned int)dl & 0x0FFFFFFF;
        *(int *)(p + 0x38) = 0x01000101;
        *(int *)(p + 0x1C) = m;
        *(u64 *)(p + 0x18) = regs;
        q = base + i * 16;
        i++;
        *(int *)(q + 0xC) = 0x17000000;
        *(int *)(q + 0x0) = 0x10000000;
        *(int *)(q + 0x4) = 0;
        *(int *)(q + 0x8) = 0;
        dl = (char *)dl + m * 3 * 16;
        n -= m;
    }
    B_001487A8.count += i;
}
#endif
