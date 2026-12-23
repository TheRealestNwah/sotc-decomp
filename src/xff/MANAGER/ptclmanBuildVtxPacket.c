/* Builds the packets that draw a list of particle vertices: per batch of up to 30, a GIF tag for
 * the particle type's primitive, the tag its environment uses, and a call to the vertex data. */
#include "manager/ptclman.h"

typedef unsigned long long u64;

#define GS_PRIM(p, iip, tme, fge, abe) \
    ((u64)(p) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6))
#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                                   \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | \
     ((u64)(flg) << 58) | ((u64)(nreg) << 60))

void ptclmanBuildVtxPacket(void *dl, unsigned int n)
{
    char *base = B_001487A8.base + B_001487A8.count * 16;
    int i = 0;

    while (n != 0) {
        char *p = base + i * 16;
        char *q;
        unsigned int m;
        unsigned int m3;
        unsigned int tme;
        int nloop;
        int prim;
        u64 regs;
        int nreg;
        unsigned int fge = 1;
        u64 fogless;

        i += 4;
        ((int *)p)[0] = 0x10000002;
        ((int *)p)[1] = 0;
        ((int *)p)[2] = 0x01000101;
        ((int *)p)[3] = 0x6C028000;
        nloop = 0;
        tme = 1;
        m = n < 31 ? n : 30;
        m3 = m * 3;
        prim = 0;
        nreg = 0;
        regs = 0;
        switch (B_001487A8.type) {
        case 0:
            nloop = 2;
            prim = GS_PRIM(6, 1, tme, fge, 1);
            nreg = 3;
            regs = 0x412;
            break;
        case 1:
        case 2:
        case 3:
        case 7:
            nloop = 4;
            prim = GS_PRIM(4, 1, tme, fge, 1);
            nreg = 3;
            regs = 0x412;
            break;
        case 4:
        case 5:
            nloop = 6;
            prim = GS_PRIM(5, 1, tme, fge, 1);
            nreg = 3;
            regs = 0x412;
            break;
        case 6:
            break;
        case 8:
            tme = 0;
            nloop = 4;
            prim = GS_PRIM(4, 1, tme, fge, 1);
            nreg = 3;
            regs = 0x412;
            break;
        }
        ((u64 *)p)[3] = regs;
        ((u64 *)p)[2] = GIF_TAG(nloop, 1, 1, prim, 0, nreg);
        fogless = GS_PRIM(5, 1, tme, 0, 1);
        prim = fogless | ((u64)fge << 5);
        ((u64 *)p)[4] = GIF_TAG(0, 1, 1, prim, 0, 3);
        ((u64 *)p)[5] = 0x412;
        ((int *)p)[12] = m3 | 0x30000000;
        ((int *)p)[13] = (unsigned int)dl & 0x0FFFFFFF;
        ((int *)p)[14] = 0x01000101;
        ((int *)p)[7] = m;
        ((int *)p)[15] = (m3 << 16) | 0x6C008002;
        q = (char *)(i * 16 + (int)base);
        i++;
        ((int *)q)[0] = 0x10000000;
        ((int *)q)[1] = 0;
        ((int *)q)[2] = 0;
        ((int *)q)[3] = 0x17000000;
        n -= m;
        dl = (char *)dl + m * 3 * 16;
    }
    B_001487A8.count += i;
}
