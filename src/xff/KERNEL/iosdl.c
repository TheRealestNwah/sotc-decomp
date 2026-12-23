/* Display list (DL) management: layers, packet pointer and chain nodes. */

#include "port.h"
#ifdef TARGET_PC
#include "port.h"
#endif

typedef unsigned long long u64;
typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    u64 qwc : 16;
    u64 pad : 10;
    u64 pce : 2;
    u64 id : 3;
    u64 irq : 1;
    u64 addr : 31;
    u64 spr : 1;
} DmaTag;

typedef struct {
    u64 tag;
    u64 w8;
    union {
        DmaTag next;
        struct {
            unsigned int nlo, nhi;
        } w;
    } u;
    u64 w18;
} Node;

/* Layer header as laid out in the DL buffer (0x30 bytes). */
typedef struct {
    DmaTag tag;
    u64 t2, t3, t4;
    unsigned int lo;
    Node *tail;
} ChainLayer;

/* Layer header as initialised by the DL reset. */
typedef struct {
    u64 tag;
    int w8, wC;
    u64 next;
    int w18, w1C;
    int head, tail;
    char pad28[8];
} Layer;

typedef struct {
    unsigned short nloop : 15, eop : 1;
    unsigned char pad2[5];
    unsigned char flg : 4, nreg : 4;
    unsigned char regs0 : 4, regs1 : 4;
    unsigned char pad9[7];
} GifTag;

typedef struct {
    GifTag tag;
    u64 data;
    u64 addr;
} Fin;

/* Display list state at B_00065018. */
typedef struct {
    int bufs[2];
    int adrs[2];
    int ptr;
    int max;
    int cur;
    int layer;
    int group[2];
    int count[2];
} DlState;

/* iosDlSwap's view of the state: the buffer flip and the object counts are volatile. */
typedef struct {
    char pad0[0x18];
    volatile int flip;
    char pad1C[4];
    int group[2];
    volatile int count[2];
} SwapView;

extern DlState B_00065018;
#define sw ((SwapView *)&B_00065018)
extern volatile Fin fin;
extern volatile int B_00065010;
extern int B_00065048[];
extern void *B_00064C04[];
extern int D_00040AE8;
extern void *D_00040AE0;
extern int D_00040AF0;
extern int D_00040AF4;
extern int D_00040AFC;
extern int D_00040B00;
extern char RO_00042FE0[];
extern char RO_00042FA0[];
extern char RO_00042FB8[];
extern char rootPtn[];

extern void LoaderSysPrintf(const char *, ...);
extern void *iosMallocAlign(void *, int, int);
extern void isysInitGroup(void *);
extern int iosCreateSema(int a, int b, int c);
extern void iosDmaSendSChainPath1(int adrs);
extern int WaitSema(int);
extern unsigned int SignalSema(int);
extern void isysObjWaitSema(void);
extern void isysObjSignalSema(void);
extern int *isysGroupForFirstForce(void *, int);
extern int *isysGroupForNextForce(int *, int);
extern void isysGroupForExit(void *, int);
extern void isysObjDeleteUnLock(int);
extern void isysObjDeleteLock(void);
extern void isysDeleteGroupAllObj(void *);
/* The wrapper tail-calls isysAddGroupWithLinkParam, so it passes that int
   result through. Declaring it void changes the registers used afterwards. */
extern int isysAddGroupWithLinkParamNoWait(void *, void *, int, int);
extern void iosFree(void *);

void iosDlChainTailCurrent(int tag);

#define dl (&(*(volatile DlState *)&B_00065018))
#define LT ((Layer *)(dl->adrs[dl->cur] + dl->max * 0x30))
#define LAYER(o) ((Layer *)((o) + dl->adrs[dl->cur]))

static void func_00012C30(void) {
    int i;
    int off;

    for (i = 0; i < dl->max; i++) {
        off = i * 0x30;
        LAYER(off)->w8 = LAYER(off)->wC = LAYER(off)->w18 = LAYER(off)->w1C = 0;
        *(volatile u64 *)&LAYER(off)->tag = 0x10000000;
        {
            Layer *p = LAYER(off);
            *(volatile u64 *)&p->next = ((u64)(dl->adrs[dl->cur] + off + 0x30) << 32) | 0x20000000;
        }
        LAYER(off)->head = LAYER(off)->tail = dl->adrs[dl->cur] + off;
    }
    dl->ptr = dl->bufs[dl->cur];
    *(volatile u64 *)&LT->tag = LT->next = ((u64)(unsigned int)(Fin *)&fin << 32) | 2;
    LT->w8 = LT->w18 = 0;
    LT->wC = LT->w1C = 0x50000002;
    *(volatile u128 *)&fin.tag = 0;
    fin.tag.eop = 1;
    fin.tag.nreg = 1;
    fin.tag.regs0 = 0xE;
    fin.tag.nloop = 1;
    fin.data = 0;
    fin.addr = 0x61;
    LT->head = LT->tail = dl->adrs[dl->cur] + dl->max * 0x30;
}

int iosDlPopLayer(void) {
    int layer;

    if (--D_00040B00 < 0)
        LoaderSysPrintf(RO_00042FE0, B_00065018.layer, B_00065048[D_00040B00]);
    layer = B_00065048[D_00040B00];
    if (layer < 0)
        LoaderSysPrintf(RO_00042FA0);
    else if (layer >= dl->max)
        layer = dl->max - 1;
    B_00065018.layer = layer;
    return B_00065048[D_00040B00];
}

static void func_00013050(int size, int n) {
    int i;

    D_00040AFC = size;
    for (i = 0; i < 2; i++) {
        B_00065018.bufs[i] = (int)iosMallocAlign(rootPtn, D_00040AFC * 16, 0x10);
    }
    B_00065018.max = n;
    for (i = 0; i < 2; i++) {
        B_00065018.adrs[i] = (int)iosMallocAlign(rootPtn, B_00065018.max * 48 + 0x30, 0x10);
    }
    for (i = 0; i < 2; i++) {
        B_00065018.cur = i;
        func_00012C30();
    }
    B_00065018.cur = 0;
    B_00065018.layer = n - 1;
    for (i = 0; i < 2; i++) {
        isysInitGroup(&B_00065018.group[i]);
        B_00065018.count[i] = 0;
    }
}

float iosUsedPacketBufferSize(void) {
    return (float)(unsigned int)(B_00065018.ptr - B_00065018.bufs[B_00065018.cur]) / (float)(D_00040AFC * 16);
}

void iosCreateIVArbitrationSema(void) {
    int s = iosCreateSema(0, 1, 0);
    volatile int *p = &B_00065010;

    *p = s;
}

int iosDlGetTransAdrs(void) {
    volatile DlState *d = &B_00065018;

    return d->adrs[d->cur];
}

int iosGetPacketPtrPath1(void) {
    if (dl->ptr & 0xF)
        dl->ptr = dl->ptr - (dl->ptr & 0xF) + 0x10;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(dl->ptr));
#endif
    return dl->ptr;
}

void iosSetPacketPtrPath1(int p) {
    volatile DlState *d = &B_00065018;

    d->ptr = p;
}

int iosAllocPacketPtrPath1(int size) {
    int packet = dl->ptr;

    dl->ptr += size;
    /* noreorder keeps the prefetch out of the return's delay slot. */
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__(".set noreorder\n"
                         "pref 0, 0x40(%0)\n"
                         ".set reorder"
                         :
                         : "r"(packet));
#endif
    return packet;
}

void iosDlChainHead(int layer, int tag) {
    volatile DlState *d = &B_00065018;
    int off = layer * 0x30;
    volatile ChainLayer *base = (ChainLayer *)((char *)d->adrs[d->cur] + off);
    volatile char *node = (char *)d->ptr;

    d->ptr = d->ptr + 0x20;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(node));
#endif
    *(volatile int *)(node + 0x1C) = 0;
    *(volatile u64 *)node = ((u64)tag << 32) | 0x50000000;
    *(volatile int *)(node + 0x18) = 0;
    *(volatile int *)(node + 0xC) = 0;
    *(volatile int *)(node + 8) = 0;
    *(volatile u64 *)(node + 0x10) = ((u64)((ChainLayer *)base)->lo << 32) | 0x20000000;
    *(volatile int *)((char *)base + 0x20) = (int)node;
    ((ChainLayer *)base)->tag.addr = (unsigned int)node;
    ((ChainLayer *)base)->tag.id = 5;
}

void iosDlChainTail(int layer, int tag) {
    volatile DlState *d = &B_00065018;
    int off = layer * 0x30;
    ChainLayer *base = (ChainLayer *)((char *)d->adrs[d->cur] + off);
    volatile char *node = (char *)d->ptr;

    d->ptr = d->ptr + 0x20;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(node));
#endif
    *(volatile int *)(node + 0x1C) = 0;
    *(volatile u64 *)node = ((u64)tag << 32) | 0x50000000;
    *(volatile int *)(node + 0x18) = 0;
    *(volatile int *)(node + 0xC) = 0;
    *(volatile int *)(node + 8) = 0;
    {
        int a = (*(Node *volatile *)&base->tail)->u.next.addr;
        ASM_BARRIER("" : "+r"(a));
        *(volatile u64 *)(node + 0x10) = ((u64)a << 32) | 0x20000000;
    }
    (*(Node *volatile *)&base->tail)->u.next.addr = (int)node;
    *(int *)&base->tail = (int)node;
}

void iosDlChainHeadCurrent(int tag) {
    volatile DlState *d = &B_00065018;
    int off = d->layer * 0x30;
    volatile ChainLayer *base = (ChainLayer *)((char *)d->adrs[d->cur] + off);
    volatile char *node = (char *)d->ptr;

    d->ptr = d->ptr + 0x20;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(node));
#endif
    *(volatile int *)(node + 0x1C) = 0;
    *(volatile u64 *)node = ((u64)tag << 32) | 0x50000000;
    *(volatile int *)(node + 0x18) = 0;
    *(volatile int *)(node + 0xC) = 0;
    *(volatile int *)(node + 8) = 0;
    *(volatile u64 *)(node + 0x10) = ((u64)((ChainLayer *)base)->lo << 32) | 0x20000000;
    *(volatile int *)((char *)base + 0x20) = (int)node;
    ((ChainLayer *)base)->tag.addr = (unsigned int)node;
    ((ChainLayer *)base)->tag.id = 5;
}

void iosDlChainTailCurrent(int tag) {
    volatile DlState *d = &B_00065018;
    int off = d->layer * 0x30;
    ChainLayer *base = (ChainLayer *)((char *)d->adrs[d->cur] + off);
    volatile char *node = (char *)d->ptr;

    d->ptr = d->ptr + 0x20;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(node));
#endif
    *(volatile int *)(node + 0x1C) = 0;
    *(volatile u64 *)node = ((u64)tag << 32) | 0x50000000;
    *(volatile int *)(node + 0x18) = 0;
    *(volatile int *)(node + 0xC) = 0;
    *(volatile int *)(node + 8) = 0;
    {
        int a = (*(Node *volatile *)&base->tail)->u.next.addr;
        ASM_BARRIER("" : "+r"(a));
        *(volatile u64 *)(node + 0x10) = ((u64)a << 32) | 0x20000000;
    }
    (*(Node *volatile *)&base->tail)->u.next.addr = (int)node;
    *(int *)&base->tail = (int)node;
}

void iosDlSwap(void) {
    int last = 0;
    int idx;
    int *grp;
    int *it;

    WaitSema(B_00065010);
    sw->flip ^= 1;
    idx = sw->flip;
    grp = &sw->group[idx];
    isysObjWaitSema();
    for (it = isysGroupForFirstForce(grp, 0); it; it = isysGroupForNextForce(it, 0)) {
        last = *it;
        isysObjDeleteUnLock(last);
        sw->count[idx]--;
    }
    if (last)
        isysGroupForExit((void *)last, 0);
    isysDeleteGroupAllObj(grp);
    isysObjSignalSema();
    func_00012C30();
    SignalSema(B_00065010);
}

/* Sends the display list that is not being built, under the DL semaphore. */
void iosDlTrans(void) {
    volatile int *sema = &B_00065010;
    volatile DlState *d;
    volatile int *count;
    int s;

    WaitSema(*sema);
    d = &B_00065018;
    iosDmaSendSChainPath1(d->adrs[d->cur == 0]);
    count = &D_00040AF4;
    s = *sema;
    (*count)++;
    SignalSema(s);
}

void iosDlLockObj(unsigned char *obj) {
#ifdef TARGET_PC
    /* The Original leaves obj in $a0 for it. */
    ((void (*)(unsigned char *))isysObjDeleteLock)(obj);
#else
    isysObjDeleteLock();
#endif
    isysAddGroupWithLinkParamNoWait(obj, &B_00065018.group[B_00065018.cur], 0, 0);
    B_00065018.count[B_00065018.cur]++;
}

int iosDlGetWorkBufId(void) {
    volatile DlState *d = &B_00065018;

    return d->cur;
}

int iosDlGetTransBufId(void) {
    volatile DlState *d = &B_00065018;

    return d->cur == 0;
}

int iosDlGetEndAdrs(void) {
    volatile DlState *d = &B_00065018;

    return d->bufs[d->cur] + D_00040AFC * 16 - 0x1000;
}

int iosDlGetLayer(void) {
    volatile DlState *d = &B_00065018;

    return d->layer;
}

void iosDlSetLayer(int l) {
    if (l < 0)
        LoaderSysPrintf(RO_00042FA0);
    else if (l >= dl->max)
        l = dl->max - 1;
    dl->layer = l;
}

void iosDlPushLayer(int layer) {
    int l;
    int i;
    int n;
    int v;

    /* Separate copy: the printf below takes layer from $a0, the rest uses $s0. */
    ASM_COPY(l, layer);
    i = D_00040B00;
    v = B_00065018.layer;
    B_00065048[i] = v;
    n = i + 1;
    D_00040B00 = n;
    if (n >= 0x100)
        LoaderSysPrintf(RO_00042FB8, ((volatile DlState *)&B_00065018)->layer, layer);
    if (l < 0)
        LoaderSysPrintf(RO_00042FA0);
    else if (l >= dl->max)
        l = dl->max - 1;
    B_00065018.layer = l;
}

int iosDlGetLayerNum(void) {
    volatile DlState *d = &B_00065018;

    return d->max;
}

void iosDlRelease(void) {
    int index;
    for (index = 0; index < 2; index++) {
        if (dl->adrs[index])
            iosFree((void *)dl->adrs[index]);
        if (dl->bufs[index])
            iosFree((void *)dl->bufs[index]);
    }
}

void InitDL(int size, int n) {
    volatile int *sema;
    volatile int *ready;

    func_00013050(size, n);
    sema = &B_00065010;
    SignalSema(*sema);
    ready = &D_00040AF0;
    *ready = 1;
}

int iosDlCheckAdrs(unsigned int adrs)
{
    return adrs < B_00065018.bufs[B_00065018.cur] + D_00040AFC * 16 - 0x1000;
}

/* The state as the functions below read it: every access goes to memory. */
#define vdl ((volatile DlState *)&B_00065018)

int iosDlCheckSize(void)
{
    int end = vdl->bufs[vdl->cur] + D_00040AFC * 16 - 0x1000;

    if (vdl->ptr & 0xF)
        vdl->ptr = vdl->ptr - (vdl->ptr & 0xF) + 16;
#ifdef TARGET_PC
    /* prefetch */
#else
    __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(vdl->ptr));
#endif
    return end - vdl->ptr;
}

int iosDlGetCreateAdrs(void)
{
    volatile DlState *state = vdl;

    return state->adrs[state->cur == 0];
}

int iosAllocPacketPtrPath1UnCachedA(int size)
{
    int packet = vdl->ptr;

    vdl->ptr += size;
    return packet | 0x30000000;
}

void iosDlTransNow(void)
{
    WaitSema(B_00065010);
    iosDmaSendSChainPath1(vdl->adrs[vdl->cur == 0]);
    SignalSema(B_00065010);
}
