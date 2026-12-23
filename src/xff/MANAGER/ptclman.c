/* MANAGER ptclman.c: the particle packet buffer. ptclmanBegin opens a packet, the build functions
 * append the environment, material and vertex parts, and ptclmanEnd chains it to the display list.
 * ptclmanFrameInit saves the frame's camera for the particle microprogram. */
#include "manager/ptclman.h"

extern char *iosGetPacketPtrPath1(void);
extern void iosSetPacketPtrPath1(void *);
extern char *iosDlGetEndAdrs(void);
extern void iosDlChainTailCurrent(void *);
extern char *iosgluGetCameraContext(void);
extern void iosCopyMatrix(void *, void *);
extern float getFogFactor0(void);
extern float getFogFactor1(void);

static float D_001360D0[4] __attribute__((aligned(16))) = {1.0f, 1.0f, 1.0f, 1.0f};
static PacketBuf B_001487A8;
static ParticleCamera B_001487C0[2];
static int D_001360E0 = 0; /* the camera copy in use */
static ParticleCamera *D_001360E4 = B_001487C0;

#define GS_PRIM(p, iip, tme, fge, abe) \
    ((u64)(p) | ((u64)(iip) << 3) | ((u64)(tme) << 4) | ((u64)(fge) << 5) | ((u64)(abe) << 6))
#define GIF_TAG(nloop, eop, pre, prim, flg, nreg)                                   \
    ((u64)(nloop) | ((u64)(eop) << 15) | ((u64)(pre) << 46) | ((u64)(prim) << 47) | \
     ((u64)(flg) << 58) | ((u64)(nreg) << 60))

/* Builds the material packet: the TEX1, CLAMP and ALPHA registers behind a DMA/VIF header.
 * The switch: b (64-bit, so cse does not share its 1 with the compare constant) and a get case 0's
 * values before it and case 0 repeats them. The repeat has to survive cse, which only happens when
 * case 0's label does not follow a barrier; case 1's do/while (0) with a goto leaves a loop-end
 * note there. */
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
    u64 t;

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
    t = (u64)a | ((u64)0x80 << 32);
    t |= (u64)b << 2;
    t |= (u64)1 << 6;
    q2[0] = t;
    *(int *)(p + 0x0) = 0x10000004;
    *(int *)(p + 0x4) = 0;
    *(int *)(p + 0x8) = 0x13000000;
    *(int *)(p + 0xC) = 0x50000004;
    *(u64 *)(p + 0x10) = ((u64)0x10000000 << 32) | 0x8003;
    *(u64 *)(p + 0x18) = 0xE;
    B_001487A8.count += 5;
}

/* Builds the packets that draw a list of particle vertices: per batch of up to 30, a GIF tag for
 * the particle type's primitive, the tag its environment uses, and a call to the vertex data. */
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

void ptclDisplayListPut(int n)
{
    char *p = iosGetPacketPtrPath1();
    p += n * 48;
    iosSetPacketPtrPath1(p);
    p = 0;
}

/* Room for `n` vertices in the current display list, or 0. */
char *ptclDisplayListGet(int n)
{
    char *p = iosGetPacketPtrPath1();
    if (iosDlGetEndAdrs() < p + n * 48)
        return 0;
    return p;
}

void ptclmanBegin(void)
{
    B_001487A8.base = iosGetPacketPtrPath1();
    B_001487A8.count = 0;
}

void ptclmanEnd(void)
{
    int *p = ptclmanGet();
    p[0] = 0x60000000;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0x13000000;
    ptclmanPut(1);
    iosSetPacketPtrPath1(ptclmanGet());
    iosDlChainTailCurrent(B_001487A8.base);
}

/* Builds the environment packet: the frame's camera, the particle matrix, fog and colours. */
void ptclmanBuildEnvPacket(s128 *a, int type, void *matrix, s128 *b, s128 *c)
{
    char *head = B_001487A8.base + B_001487A8.count * 16;
    char *p = head + 0x20;

    B_001487A8.type = type;
    *(int *)(head + 0) = 0x30000012;
    *(int *)(head + 4) = (int)D_001360E4 & 0x0FFFFFFF;
    *(int *)(head + 8) = 0x13000000;
    *(int *)(head + 0xC) = 0x6C120000;
    *(int *)(head + 0x10) = 0x1000000B;
    *(int *)(head + 0x14) = 0;
    *(int *)(head + 0x18) = 0;
    *(int *)(head + 0x1C) = 0x6C0A0012;
    iosCopyMatrix(p, matrix);
    *(s128 *)(p + 0x50) = *(s128 *)D_001360D0;
    *(s128 *)(p + 0x60) = *a;
    *(float *)(p + 0x70) = getFogFactor0();
    *(float *)(p + 0x7C) = getFogFactor1();
    *(int *)(p + 0x40) = type;
    if (b != 0)
        *(s128 *)(p + 0x80) = *b;
    if (c != 0)
        *(s128 *)(p + 0x90) = *c;
    *(int *)(p + 0xA0) = 0x15000000;
    *(int *)(p + 0xA4) = 0x03000028;
    *(int *)(p + 0xA8) = 0x0200018C;
    *(int *)(p + 0xAC) = 0x01000101;
    B_001487A8.count = B_001487A8.count + 0xD;
}

int *ptclmanGet(void) { return (int *)(B_001487A8.base + B_001487A8.count * 0x10); }

void ptclmanPut(int n) { B_001487A8.count += n; }

void ptclmanFrameInit(void)
{
    char *camera = iosgluGetCameraContext();
    void *view = camera + 0x1A0;
    int n = D_001360E0 ^ 1;
    ParticleCamera *p;

    D_001360E0 = n;
    p = &B_001487C0[n];
    D_001360E4 = p;
    iosCopyMatrix(p, view);
    iosCopyMatrix(D_001360E4->m40, camera + 0x4A0);
    iosCopyMatrix(D_001360E4->m80, camera + 0x660);
    iosCopyMatrix(D_001360E4->mC0, camera + 0x5A0);
    *(s128 *)D_001360E4->pos = *(s128 *)(camera + 0x140);
    *(s128 *)D_001360E4->dir = *(s128 *)(camera + 0x150);
}

void ptclCounterInit(void) {}

int ptclCounterGet(void) { return 0; }
