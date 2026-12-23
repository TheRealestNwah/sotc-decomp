/* KERNEL GS Source group: hardware status dumps, the GS screen setup and its
 * getters, DMA path sends and the CRTC. The GP thread that drives it is in iosgp.c
 * (its calls into this file are by name in the Original, so it was another file).
 *
 *   iosDumpDMAStatus .. iosDumpGIFStatus   print DMA channel, VIF1 and GIF registers
 *   iosSyncPath                            waits for (or polls) the GS paths, dumping state on timeout
 *   func_00014948, func_00014BD8           build the display registers / write them to the CRTC
 *   iosGsSetMode .. iosSetScreenEnv        screen mode, root draw contexts, frame buffer copy
 *   getDispScreenWidth .. getProgressiveMode  screen sizes, VRAM layout and mode getters
 *   iosResetGraph .. iosResetPath          GS reset and PATH1/2/3 DMA sends
 *   iosSyncV .. iosGsInitDC                V-sync, field, CRTC and background colour
 *   InitGp .. iosGsChangeScreenOffset      GP init, coprocessor waits, CRTC offsets, VRAM clear
 */
#include "port.h"
#include "common.h"
#ifdef TARGET_PC
/* The adapters' calls (port/sdk), declared here as Game code declares the SDK's. */
extern void sdk_gs_write_priv(unsigned int offset, unsigned EE_LONG value);
extern const unsigned char *sdk_gs_privregs(void);
typedef struct { unsigned int chcr; } PortDmaChan; /* sceDmaChan's first register */
extern PortDmaChan *sceDmaGetChan(int id);
extern int sceDmaSend(PortDmaChan *chan, unsigned int addr);
extern int sceDmaSendN(PortDmaChan *chan, unsigned int addr, unsigned int qwc);
int iosGetField(void);
#endif

typedef unsigned EE_LONG u_long;

/* A draw context, one per display buffer (0x190 bytes). */
typedef struct {
    char pad0[0x110];
    u_long clear;
    char pad118[0x16C - 0x118];
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    unsigned int flags;
    char pad174[0x190 - 0x174];
} DC;

typedef struct {
    char pad0[0x1C];
    DC *dc;
} DrawContextSet;

/* A 64-bit GS privileged register, word-aligned (copies of a DispEnv use
 * unaligned doubleword moves). EN1 and MMOD follow the interlace mode. */
typedef struct {
    union {
        unsigned int w;
        struct {
            unsigned int EN1 : 1;
            unsigned int EN2 : 1;
            unsigned int CRTMD : 3;
            unsigned int MMOD : 1;
            unsigned int rest : 26;
        } pmode;
    } lo;
    unsigned int hi;
} GsReg;

/* The display environments seen from 8 bytes before the first one, so each
 * buffer's PMODE word sits at +8 (the addressing iosGsSetDrawContext's loop uses). */
typedef struct {
    char pad0[8];
    unsigned int pmode;
    char padC[0x38 - 0xC];
} PmodeView;

/* The display registers for one buffer. */
typedef struct {
    GsReg pmode;
    GsReg smode2;
    GsReg dispfb2;
    GsReg display2;
    GsReg dispfb1;
    GsReg display1;
    GsReg bgcolor;
} DispEnv;

/* The GS screen state (B_00065550). */
typedef struct {
    int dispW; /* 0x00 */
    int dispH; /* 0x04 */
    int drawW; /* 0x08 */
    int drawH; /* 0x0C */
    char pad10[8];
    DispEnv env[2];    /* 0x18 */
    DC *dc;            /* 0x88: the root draw contexts, one per buffer */
    volatile int flip; /* 0x8C: display buffer index */
    char pad90[0xA0 - 0x90];
    int interlace;   /* 0xA0 */
    int progressive; /* 0xA4 */
    int padA8;
    int offsetX; /* 0xAC */
    int offsetY; /* 0xB0 */
} GsWork;

typedef struct {
    unsigned EE_LONG NLOOP : 15;
    unsigned EE_LONG EOP : 1;
    unsigned EE_LONG pad16 : 16;
    unsigned EE_LONG id : 14;
    unsigned EE_LONG PRE : 1;
    unsigned EE_LONG PRIM : 11;
    unsigned EE_LONG FLG : 2;
    unsigned EE_LONG NREG : 4;
    unsigned EE_LONG REGS0 : 4;
    unsigned EE_LONG REGS1 : 4;
    unsigned EE_LONG REGS2 : 4;
    unsigned EE_LONG REGS3 : 4;
    unsigned EE_LONG REGS4 : 4;
    unsigned EE_LONG REGS5 : 4;
    unsigned EE_LONG REGS6 : 4;
    unsigned EE_LONG REGS7 : 4;
    unsigned EE_LONG REGS8 : 4;
    unsigned EE_LONG REGS9 : 4;
    unsigned EE_LONG REGS10 : 4;
    unsigned EE_LONG REGS11 : 4;
    unsigned EE_LONG REGS12 : 4;
    unsigned EE_LONG REGS13 : 4;
    unsigned EE_LONG REGS14 : 4;
    unsigned EE_LONG REGS15 : 4;
} sceGifTag;

typedef union {
    u_long128 q[16];
    sceGifTag tag;
    u_long ad[32];
} CopyPacket;

typedef struct {
    u_long data[12];
} sceGsLoadImage;

typedef struct {
    char *s[2];
} Str2;
typedef struct {
    char *s[4];
} Str4;

#define R(a) (*(volatile u32 *)(a))
#define D1_CHCR (*(volatile int *)0x10009000)
#define D2_CHCR (*(volatile int *)0x1000A000)
#define VIF1_STAT (*(volatile int *)0x10003C00)
#define VIF1_ERR (*(volatile int *)0x10003C30)
#define GIF_STAT (*(volatile int *)0x10003020)
/* VU0 status register vi29; the same local receives every read. */
#define VU_STAT()                                                                                                      \
    ({                                                                                                                 \
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(vu));                                                              \
        vu;                                                                                                            \
    })

extern int LoaderSysPrintf(const char *fmt, ...);
extern void FlushCache(int mode);
extern void sceGsResetGraph(short mode, short inter, short omode, short ffmode);
extern void sceGsResetPath(void);
extern int sceGsSyncPath(int mode, unsigned short timeout);
extern int sceGsSetDefLoadImage(sceGsLoadImage *, short, short, short, short, short, short, short);
extern int sceGsExecLoadImage(sceGsLoadImage *, void *);
extern void *memset(void *, int, unsigned int);

extern char rootPtn[];
extern DrawContextSet *iosCreateDC(void *, int);
extern void iosSetDCParam(DC *dc, int fbp, int zbp, int w, int h);
extern void iosSetDCClearParam(DC *dc, int on, int r, int g, int b, int a);
extern void iosSetDCViewPort(DC *dc, int x, int y, int w, int h);
extern void iosResetDC(DC *);
extern void iosInitDC(void);
extern int iosDlGetWorkBufId(void);
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void waitVscheduler(void);

extern char *D_00040B78[];
extern char *D_00040B80[];
extern char *D_00040B90[];
extern char RO_00043058[], RO_00043098[], RO_000430C0[], RO_00043108[], RO_00043168[], RO_00043190[], RO_000431B0[],
    RO_000431D8[], RO_00043210[], RO_00043248[], RO_00043268[], RO_00043290[];
extern Str2 RO_000432F8, RO_00043370, RO_00043398, RO_000433C0;
extern Str4 RO_00043340;
extern char RO_000432B0[], RO_000433C8[], RO_000433E0[], RO_000433F8[], RO_00043410[], RO_00043428[], RO_00043440[],
    RO_00043458[], RO_00043470[], RO_00043488[], RO_000434A0[], RO_000434B8[], RO_000434D0[], RO_000434E8[],
    RO_00043508[], RO_00043528[], RO_00043540[], RO_000435A0[], RO_00043600[], RO_00043648[], RO_000436A8[];
extern Str2 RO_00043718, RO_00043740, RO_00043760, RO_00043768, RO_00043780, RO_000437C0;
extern Str4 RO_000437A0, RO_00043808;
extern char RO_00043818[], RO_00043850[], RO_00043868[], RO_00043880[], RO_00043898[], RO_000438B0[], RO_000438C8[],
    RO_000438E0[], RO_000438F8[], RO_00043910[], RO_00043928[], RO_00043940[], RO_00043958[], RO_00043978[],
    RO_00043998[], RO_000439D8[], RO_00043A20[];
extern char RO_00043A40[], RO_00043A78[], RO_00043AB0[], RO_00043AE0[], RO_00043B10[];

extern int D_00040B30; /* interlace, read as short */
extern int D_00040B34; /* output mode, read as short */
extern int D_00040B38; /* field/frame mode, read as short */
extern int D_00040B3C;
extern volatile int D_00040B40[4]; /* background colour */
extern s128 D_00040B50[2];
extern void (*D_00040B70)(int);
extern int D_00040B98; /* CRTC offset U */
extern int D_00040B9C; /* CRTC offset V */

extern CopyPacket B_00065450;
extern GsWork B_00065550;

/* Volatile local arrays reproduce the repeated reloads. */
#ifdef TARGET_PC
void iosDumpDMAStatus(int ch) { (void)ch; } /* the port has no DMA registers to dump */
#else
void iosDumpDMAStatus(int ch) {
    volatile unsigned int chcr[2] = {*(volatile unsigned int *)0x10009000, *(volatile unsigned int *)0x1000A000};
    volatile unsigned int madr[2] = {*(volatile unsigned int *)0x10009010, *(volatile unsigned int *)0x1000A010};
    volatile unsigned int tadr[2] = {*(volatile unsigned int *)0x10009030, *(volatile unsigned int *)0x1000A030};
    volatile unsigned int asr0[2] = {*(volatile unsigned int *)0x10009040, *(volatile unsigned int *)0x1000A040};
    volatile unsigned int asr1[2] = {*(volatile unsigned int *)0x10009050, *(volatile unsigned int *)0x1000A050};
    volatile unsigned int qwc[2] = {*(volatile unsigned int *)0x10009020, *(volatile unsigned int *)0x1000A020};

    LoaderSysPrintf(RO_00043058, ch + 1);
    LoaderSysPrintf(RO_00043098);
    LoaderSysPrintf(RO_000430C0, D_00040B78[chcr[ch] & 1], D_00040B80[(chcr[ch] >> 2) & 3], (chcr[ch] >> 4) & 3);
    LoaderSysPrintf(RO_00043108, D_00040B90[(chcr[ch] >> 6) & 1], D_00040B90[(chcr[ch] >> 7) & 1], (chcr[ch] >> 8) & 1,
                    chcr[ch] >> 16);
    LoaderSysPrintf(RO_00043168);
    LoaderSysPrintf(RO_00043190, madr[ch] & 0x7FFFFFFF);
    LoaderSysPrintf(RO_000431B0);
    LoaderSysPrintf(RO_00043190, tadr[ch] & 0x7FFFFFFF);
    if ((chcr[ch] >> 4) & 3) {
        LoaderSysPrintf(RO_000431D8);
        if (((chcr[ch] >> 4) & 3) == 2) {
            LoaderSysPrintf(RO_00043210, asr0[ch] & 0x7FFFFFFF, asr1[ch] & 0x7FFFFFFF);
        } else {
            LoaderSysPrintf(RO_00043248, asr0[ch] & 0x7FFFFFFF);
        }
    }
    LoaderSysPrintf(RO_00043268);
    LoaderSysPrintf(RO_00043290, qwc[ch], qwc[ch] * 16);
}
#endif

#ifdef TARGET_PC
void iosDumpVIF1Status(void) {}
#else
void iosDumpVIF1Status(void) {
    Str2 yn;
    Str4 vps;
    Str2 a, b, c;
    u32 stat;
    int fqc;

    LoaderSysPrintf(RO_000432B0);
    stat = R(0x10003C00);
    yn = RO_000432F8;
    vps = RO_00043340;
    a = RO_00043370;
    b = RO_00043398;
    c = RO_000433C0;
    LoaderSysPrintf(RO_000433C8, vps.s[stat & 3]);
    LoaderSysPrintf(RO_000433E0, a.s[(stat >> 2) & 1]);
    LoaderSysPrintf(RO_000433F8, b.s[(stat >> 3) & 1]);
    LoaderSysPrintf(RO_00043410, yn.s[(stat >> 6) & 1]);
    LoaderSysPrintf(RO_00043428, (stat >> 7) & 1);
    LoaderSysPrintf(RO_00043440, yn.s[(stat >> 8) & 1]);
    LoaderSysPrintf(RO_00043458, yn.s[(stat >> 9) & 1]);
    LoaderSysPrintf(RO_00043470, yn.s[(stat >> 10) & 1]);
    LoaderSysPrintf(RO_00043488, yn.s[(stat >> 11) & 1]);
    LoaderSysPrintf(RO_000434A0, yn.s[(stat >> 12) & 1]);
    LoaderSysPrintf(RO_000434B8, yn.s[(stat >> 13) & 1]);
    LoaderSysPrintf(RO_000434D0, c.s[(stat >> 23) & 1]);
    fqc = (stat >> 24) & 0x1F;
    LoaderSysPrintf(RO_000434E8, fqc, fqc);
    LoaderSysPrintf(RO_00043508);
    LoaderSysPrintf(RO_00043528, R(0x10003C30));
    LoaderSysPrintf(RO_00043540, R(0x10003D00), R(0x10003D10), R(0x10003D20), R(0x10003D30));
    LoaderSysPrintf(RO_000435A0, R(0x10003D40), R(0x10003D50), R(0x10003D60), R(0x10003D70));
    LoaderSysPrintf(RO_00043600, R(0x10003C40), R(0x10003C70), R(0x10003C50));
    LoaderSysPrintf(RO_00043648, R(0x10003CD0), R(0x10003C90), R(0x10003CA0), R(0x10003CB0));
    LoaderSysPrintf(RO_000436A8, R(0x10003CE0), R(0x10003CC0), R(0x10003C60), R(0x10003C80));
}
#endif

#ifdef TARGET_PC
void iosDumpGIFStatus(void) {}
#else
void iosDumpGIFStatus(void) {
    Str2 t0, t1, t2, t3, t4;
    Str4 t5;
    Str2 t6;
    Str4 t7;
    volatile u32 *stp = (volatile u32 *)0x10003020;
    u32 stat;
    u32 m3r, m3p, imt, pse, ip3, p3q, p2q, p1q, oph, apath, dir, fqc;

    t0 = RO_00043718;
    t1 = RO_00043740;
    t2 = RO_00043760;
    t3 = RO_00043768;
    t4 = RO_00043780;
    t5 = RO_000437A0;
    t6 = RO_000437C0;
    t7 = RO_00043808;
    stat = *stp;
    LoaderSysPrintf(RO_00043818);
    m3r = stat & 1;
    m3p = (stat >> 1) & 1;
    imt = (stat >> 2) & 1;
    pse = (stat >> 3) & 1;
    ip3 = (stat >> 5) & 1;
    p3q = (stat >> 6) & 1;
    p2q = (stat >> 7) & 1;
    p1q = (stat >> 8) & 1;
    oph = (stat >> 9) & 1;
    apath = (stat >> 10) & 3;
    dir = (stat >> 12) & 1;
    fqc = (stat >> 24) & 0x1F;
    LoaderSysPrintf(RO_00043850, t0.s[m3r]);
    LoaderSysPrintf(RO_00043868, t0.s[m3p]);
    LoaderSysPrintf(RO_00043880, t1.s[imt]);
    LoaderSysPrintf(RO_00043898, t2.s[pse]);
    LoaderSysPrintf(RO_000438B0, t3.s[ip3]);
    LoaderSysPrintf(RO_000438C8, t3.s[p3q]);
    LoaderSysPrintf(RO_000438E0, t3.s[p2q]);
    LoaderSysPrintf(RO_000438F8, t3.s[p1q]);
    LoaderSysPrintf(RO_00043910, t4.s[oph]);
    LoaderSysPrintf(RO_00043928, t5.s[apath]);
    LoaderSysPrintf(RO_00043940, t6.s[dir]);
    LoaderSysPrintf(RO_00043958, fqc, fqc);
    LoaderSysPrintf(RO_00043508);
    LoaderSysPrintf(RO_00043978, R(0x10003070), R(0x10003060));
    LoaderSysPrintf(RO_00043998, R(0x10003040) & 0x7FFF, R(0x10003040) & 0x7FFF, (R(0x10003040) >> 15) & 1,
                    (R(0x10003050) >> 14) & 1, (R(0x10003050) >> 15) & 0x7FF, t7.s[(R(0x10003050) >> 26) & 3],
                    R(0x10003050) >> 28);
    LoaderSysPrintf(RO_000439D8, R(0x10003080) & 0x7FFF, (R(0x10003080) >> 16) & 0xF, (R(0x10003080) >> 20) & 0x3FF);
    LoaderSysPrintf(RO_00043A20, *stp);
}
#endif

/* Like libgraph sceGsSyncPath: mode != 0 returns a busy bitmask, mode 0 waits
 * for each path in turn and dumps the hardware state on timeout.
 * msg is pinned to $a0 so the shared printf receives its argument directly. */
#ifdef TARGET_PC
int iosSyncPath(int mode, unsigned short timeout)
{
    return 0;
}
#else
int iosSyncPath(int mode, unsigned short timeout) {
    int cnt;
    int limit;
    int vu;
    register char *msg REGPIN("$4");

    limit = timeout ? timeout : 0x2000000;
    cnt = 0;
    if (mode == 0)
        goto wait;
    {
        int r1, r2, r3, r4, d1, d2, vif;
        VU_STAT();
        d1 = D1_CHCR;
        d2 = D2_CHCR;
        vif = VIF1_STAT;
        r1 = (d1 & 0x100) ? 1 : 0;
        r2 = (d2 & 0x100) ? r1 | 2 : r1;
        r3 = (vif & 0x1F000003) ? r2 | 4 : r2;
        r4 = (vu & 0x100) ? r3 | 8 : r3;
        return (GIF_STAT & 0xC00) ? r4 | 0x10 : r4;
    }
err1:
    iosDumpDMAStatus(0);
    iosDumpVIF1Status();
    iosDumpGIFStatus();
    msg = RO_00043A40;
    goto reset;
err2:
    iosDumpDMAStatus(1);
    LoaderSysPrintf(RO_00043A78);
    goto fail;
err3:
    iosDumpDMAStatus(0);
    iosDumpVIF1Status();
    iosDumpGIFStatus();
    msg = RO_00043AB0;
    goto reset;
err4:
    iosDumpDMAStatus(0);
    iosDumpVIF1Status();
    msg = RO_00043AE0;
    goto reset;
err5:
    iosDumpDMAStatus(0);
    iosDumpDMAStatus(1);
    iosDumpVIF1Status();
    iosDumpGIFStatus();
    msg = RO_00043B10;
reset:
    LoaderSysPrintf(msg);
    D_00040B70(VIF1_ERR);
fail:
    return -1;
wait:
    if (D1_CHCR & 0x100)
        do {
            if (++cnt > limit)
                goto err1;
        } while (D1_CHCR & 0x100);
    if (D2_CHCR & 0x100)
        do {
            if (++cnt > limit)
                goto err2;
        } while (D2_CHCR & 0x100);
    if (VIF1_STAT & 0x1F000003)
        do {
            if (++cnt > limit)
                goto err3;
        } while (VIF1_STAT & 0x1F000003);
    if (VU_STAT() & 0x100)
        do {
            if (++cnt > limit)
                goto err4;
        } while (VU_STAT() & 0x100);
    if (GIF_STAT & 0xC00)
        do {
            if (++cnt > limit)
                goto err5;
        } while (GIF_STAT & 0xC00);
    return 0;
}
#endif

static void func_00014948(void) {
    GsWork *d = &B_00065550;
    DispEnv *e = &d->env[0];
    int w = d->dispW;
    int h = d->dispH;
    u64 dx, dy;
    s64 magh;
    s64 dw;
    u64 dh;
    u64 fb;
    u64 base;
    u64 b2;
    u64 b1;
    u64 sm;

    if (d->progressive) {
        sm = 2;
        dx = (D_00040B98 - w + d->offsetX + 0x3B4) & 0xFFF;
        dy = (D_00040B9C + d->offsetY + 0x34) & 0x7FF;
        dw = (s64)w * 2 - 1;
        dh = h - 1;
        *(u64 *)&e->pmode = 0xFF22;
        *(u64 *)&e->smode2 = sm;
        b1 = dx | ((u64)dh << 44) | 0x800000;
        *(u64 *)&e->display1 = *(u64 *)&e->display2 = b1 | ((dy << 12) | ((u64)dw << 32));
    } else {
        magh = (w + 0x9FF) / w - 1;
        dx = (D_00040B98 + 0x27C + d->offsetX * (magh + 1)) & 0xFFF;
        dy = (D_00040B9C + d->offsetY + 0x32) & 0x7FF;
        dw = w * (magh + 1) - 1;
        dh = h - 1;
        if (d->interlace) {
            *(u64 *)&e->pmode = 0x8023;
            *(u64 *)&e->smode2 = 1;
            base = dx | ((u64)dh << 44) | ((u64)magh << 23);
            *(u64 *)&e->display2 = base | ((dy << 12) | ((u64)dw << 32));
            *(u64 *)&e->display1 = base | (((dy + 1) << 12) | ((u64)dw << 32));
        } else {
            *(u64 *)&e->pmode = 0xFF22;
            *(u64 *)&e->smode2 = 3;
            b2 = dx | ((u64)dh << 44) | ((u64)magh << 23);
            *(u64 *)&e->display1 = *(u64 *)&e->display2 = b2 | ((dy << 12) | ((u64)dw << 32));
        }
    }
    *(u64 *)&e->bgcolor = 0;
    fb = ((u64)(w / 64) << 9) | 0x8000;
    *(u64 *)&e->dispfb2 = fb;
    *(u64 *)&e->dispfb1 = fb;
    {
        DispEnv *e1 = &B_00065550.env[1];
        *e1 = *e;
        e = e1;
    }
    *(u64 *)&e->dispfb2 = fb;
    *(u64 *)&e->dispfb1 = fb;
}

/* Writes the current display environment to the GS privileged registers and flips the buffer index. */
#ifdef TARGET_PC
static void func_00014BD8(void)
{
    int flip = B_00065550.flip;
    int i = flip & 1;

    sdk_gs_write_priv(0x00, *(unsigned EE_LONG *)&B_00065550.env[i].pmode);
    sdk_gs_write_priv(0x20, *(unsigned EE_LONG *)&B_00065550.env[i].smode2);
    sdk_gs_write_priv(0x90, *(unsigned EE_LONG *)&B_00065550.env[i].dispfb2);
    sdk_gs_write_priv(0x70, *(unsigned EE_LONG *)&B_00065550.env[i].dispfb1);
    sdk_gs_write_priv(0xA0, *(unsigned EE_LONG *)&B_00065550.env[i].display2);
    sdk_gs_write_priv(0x80, *(unsigned EE_LONG *)&B_00065550.env[i].display1);
    sdk_gs_write_priv(0xE0, *(unsigned EE_LONG *)&B_00065550.env[i].bgcolor);
    B_00065550.flip = flip ^ 1;
}
#else
static void func_00014BD8(void) {
    int flip = B_00065550.flip;
    int i = flip & 1;

    *(volatile u64 *)0x12000000 = *(u64 *)&B_00065550.env[i].pmode;
    *(volatile u64 *)0x12000020 = *(u64 *)&B_00065550.env[i].smode2;
    *(volatile u64 *)0x12000090 = *(u64 *)&B_00065550.env[i].dispfb2;
    *(volatile u64 *)0x12000070 = *(u64 *)&B_00065550.env[i].dispfb1;
    *(volatile u64 *)0x120000A0 = *(u64 *)&B_00065550.env[i].display2;
    *(volatile u64 *)0x12000080 = *(u64 *)&B_00065550.env[i].display1;
    *(volatile u64 *)0x120000E0 = *(u64 *)&B_00065550.env[i].bgcolor;
    B_00065550.flip = flip ^ 1;
}
#endif

void iosGsSetMode(void) {
    if (B_00065550.progressive != 0) {
        B_00065550.interlace = 0;
        B_00065550.drawW = 0x200;
        B_00065550.drawH = 0x1A0;
        B_00065550.dispW = 0x280;
        B_00065550.dispH = 0x1C0;
        D_00040B30 = 0;
        D_00040B34 = 0x50;
        D_00040B38 = 1;
    } else {
        B_00065550.interlace = 1;
        B_00065550.drawW = 0x200;
        B_00065550.dispW = 0x200;
        B_00065550.drawH = 0x1C0;
        B_00065550.dispH = 0x1C0;
        D_00040B30 = 1;
        D_00040B34 = 2;
        D_00040B38 = 0;
    }
}

void iosSetRootContext(void) {
    DC *root;
    DC *dc;
    int i;

    root = iosCreateDC(rootPtn, 2)->dc;
    dc = root;
    for (i = 1; i >= 0; i--) {
        iosSetDCParam(dc, ((B_00065550.dispW * B_00065550.dispH) >> 11) + ((B_00065550.drawW * B_00065550.drawH) >> 11),
                      (B_00065550.dispW * B_00065550.dispH) >> 11, B_00065550.drawW, B_00065550.drawH);
        iosSetDCClearParam(dc, 1, 0, 0, 0, 0x80);
        iosSetDCViewPort(dc, 0, 0, B_00065550.drawW, B_00065550.drawH);
        dc++;
    }
    B_00065550.dc = root;
}

void iosGsResizeRootDC(void) {
    GsWork *root = &B_00065550;
    volatile int *clear = D_00040B40;
    int off = 0;
    int i;

    for (i = 1; i >= 0; i--) {
        int x = root->dispW * root->dispH >> 11;

        iosSetDCParam((DC *)((char *)root->dc + off), x + (root->drawW * root->drawH >> 11), x, root->drawW,
                      root->drawH);
        iosSetDCClearParam((DC *)((char *)root->dc + off), 1, clear[0], clear[1], clear[2], clear[3]);
        iosSetDCViewPort((DC *)((char *)root->dc + off), 0, 0, root->drawW, root->drawH);
        off += 0x190;
    }
}

#ifdef TARGET_PC
static inline void send_path3(EE_LONG addr, EE_LONG qwc)
{
    sceDmaSendN(sceDmaGetChan(2 /* GIF */), addr & 0x0FFFFFFF, qwc);
}
#else
static inline void send_path3(EE_LONG addr, EE_LONG qwc) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x1000A020 = qwc;
    *(volatile int *)0x1000A010 = addr & 0x0FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x1000A000 = 0x141;
}
#endif

void iosGsSetDrawContext(void) {
    GsWork *gp = &B_00065550;
    PmodeView *c = (PmodeView *)gp->pad10;
    int i;
    DC *p;
    EE_LONG *tag;

    for (i = 0; i < 2; i++, c++) {
        c->pmode = (c->pmode & ~1) | (gp->interlace & 1);
        c->pmode = (c->pmode & ~0x20) | ((gp->interlace & 1) << 5);
    }
    func_00014BD8();
    p = B_00065550.dc;
    if (iosDlGetWorkBufId() == 0) {
        p++;
    }
    tag = (EE_LONG *)((char *)p + 0x10);
    send_path3((unsigned int)tag, (int)(*tag & 0x7FFF) + 1);
}

static inline int log2i(int n) {
    int i;

    for (i = 0; i < 11; i++) {
        if (n <= (1 << i)) {
            return i;
        }
    }
    return -1;
}

/* Builds a GS packet that draws one textured sprite between the texture area and the frame buffer, and sends it on
 * PATH3. */
void iosCopyFrameBuffer(void) {
    int th;
    int tw;

    B_00065450.q[0] = 0;
    B_00065450.tag.NLOOP = 15;
    B_00065450.tag.EOP = 1;
    B_00065450.tag.NREG = 1;
    B_00065450.tag.REGS0 = 0xE;
    B_00065450.ad[2] = (u64)((B_00065550.dispW >> 6) & 0x3F) << 16 | (u64)1 << 24;
    B_00065450.ad[3] = 0x4C; /* FRAME_1 */
    B_00065450.ad[4] = (u64)(B_00065550.dispW * B_00065550.dispH >> 11) | (u64)0x31 << 24 | (u64)1 << 32;
    B_00065450.ad[5] = 0x4E; /* ZBUF_1 */
    B_00065450.ad[6] = 0x30000;
    B_00065450.ad[7] = 0x47; /* TEST_1 */
    B_00065450.ad[8] = 0;
    B_00065450.ad[9] = 8; /* CLAMP_1 */
    B_00065450.ad[10] = (u64)(B_00065550.dispW - 1) << 16 | (u64)(B_00065550.dispH - 1) << 48;
    B_00065450.ad[11] = 0x40; /* SCISSOR_1 */
    B_00065450.ad[12] = (u64)((0x800 - B_00065550.dispW / 2) << 4) | (u64)((0x800 - B_00065550.dispH / 2) << 4) << 32;
    B_00065450.ad[13] = 0x18; /* XYOFFSET_1 */
    B_00065450.ad[14] = 1;
    B_00065450.ad[15] = 0x3F; /* TEXFLUSH */
    th = log2i(B_00065550.drawH);
    tw = log2i(B_00065550.drawW);
    B_00065450.ad[16] = (u64)((B_00065550.dispW * B_00065550.dispH >> 6) + (B_00065550.drawW * B_00065550.drawH >> 6)) |
                        (u64)(B_00065550.drawW >> 6) << 14 | (u64)1 << 20 | (u64)tw << 26 | (u64)th << 30;
    B_00065450.ad[17] = 6; /* TEX0_1 */
    if (B_00065550.dispW == B_00065550.drawW && B_00065550.dispH == B_00065550.drawH) {
        B_00065450.ad[18] = 0;
    } else {
        B_00065450.ad[18] = 0x60;
    }
    B_00065450.ad[19] = 0x14; /* TEX1_1 */
    B_00065450.ad[20] = 0x3F80000080808080;
    B_00065450.ad[21] = 1; /* RGBAQ */
    B_00065450.ad[22] = 0x116;
    B_00065450.ad[23] = 0; /* PRIM */
    if (B_00065550.dispW == B_00065550.drawW && B_00065550.dispH == B_00065550.drawH) {
        B_00065450.ad[24] = 0;
        B_00065450.ad[25] = 3;
        B_00065450.ad[26] = (u64)((0x800 - (B_00065550.dispW >> 1)) << 4) |
                            (u64)((0x800 - (B_00065550.dispH >> 1)) << 4) << 16 | (u64)0xFFFFFFFF << 32;
        B_00065450.ad[27] = 4;
        B_00065450.ad[28] = (u64)(B_00065550.dispW << 4) | (u64)(B_00065550.dispH << 4) << 16;
        B_00065450.ad[29] = 3;
        B_00065450.ad[30] = (u64)((0x800 + (B_00065550.dispW >> 1)) << 4) |
                            (u64)((0x800 + (B_00065550.dispH >> 1)) << 4) << 16 | (u64)0xFFFFFFFF << 32;
        B_00065450.ad[31] = 4;
    } else {
        B_00065450.ad[24] = 0x80008;
        B_00065450.ad[25] = 3;
        B_00065450.ad[26] = (u64)(((0x800 - (B_00065550.dispW >> 1)) << 4) - 8) |
                            (u64)(((0x800 - (B_00065550.dispH >> 1)) << 4) - 8) << 16 | (u64)0xFFFFFFFF << 32;
        B_00065450.ad[27] = 4;
        B_00065450.ad[28] = (u64)((B_00065550.drawW << 4) - 0x18) | (u64)((B_00065550.drawH << 4) - 0x18) << 16;
        B_00065450.ad[29] = 3;
        B_00065450.ad[30] = (u64)(((0x800 + (B_00065550.dispW >> 1)) << 4) - 8) |
                            (u64)(((0x800 + (B_00065550.dispH >> 1)) << 4) - 8) << 16 | (u64)0xFFFFFFFF << 32;
        B_00065450.ad[31] = 4;
    }
    send_path3((unsigned int)&B_00065450, (int)(B_00065450.ad[0] & 0x7FFF) + 1);
}

void iosSetScreenEnv(void) {
    int stat;
    volatile u64 *csr;
    u64 tmp;
    int i;
    short inter, omode, ffmode;
    GsWork *e;

    D_00040B40[2] = 0;
    D_00040B40[1] = D_00040B40[2];
    D_00040B40[0] = D_00040B40[1];
    D_00040B40[3] = 0x80;
#ifndef TARGET_PC
    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
#endif
    waitVscheduler();
    csr = (volatile u64 *)0x12001000;
#ifndef TARGET_PC
    tmp = *csr;
#endif
    iosGsSetMode();
    inter = D_00040B30;
    omode = D_00040B34;
    ffmode = D_00040B38;
#ifndef TARGET_PC
    *csr = 0x200;
#endif
    sceGsResetGraph(0, inter & 1, omode, ffmode & 1);
    func_00014948();
    iosSetRootContext();
    e = &B_00065550;
    for (i = 0; i < 2; i++) {
        e->env[i].pmode.lo.pmode.EN1 = e->interlace;
        e->env[i].pmode.lo.pmode.MMOD = e->interlace;
    }
    func_00014BD8();
}

int getDispScreenWidth(void) { return B_00065550.dispW; }

int getDispScreenHeight(void) { return B_00065550.dispH; }

int getDrawScreenWidth(void) { return B_00065550.drawW; }

int getDrawScreenHeight(void) { return B_00065550.drawH; }

int getFrameBufferSize(void) { return B_00065550.dispW * B_00065550.dispH + B_00065550.drawW * B_00065550.drawH * 2; }

int getFrameBufferSizeFBP(void) {
    return (B_00065550.dispW * B_00065550.dispH + B_00065550.drawW * B_00065550.drawH * 2) >> 11;
}

int getFrameBufferSizeTBP(void) {
    return (B_00065550.dispW * B_00065550.dispH + B_00065550.drawW * B_00065550.drawH * 2) >> 6;
}

int getDispBufferAddressTBP(void) { return 0; }

int getDispBufferAddressFBP(void) { return 0; }

int getDrawBufferAddressTBP(void) {
    return (B_00065550.dispW * B_00065550.dispH >> 6) + (B_00065550.drawW * B_00065550.drawH >> 6);
}

int getDrawBufferAddressFBP(void) {
    return (B_00065550.dispW * B_00065550.dispH >> 11) + (B_00065550.drawW * B_00065550.drawH >> 11);
}

int getZBufferAddressTBP(void) { return B_00065550.dispW * B_00065550.dispH >> 6; }

int getZBufferAddressFBP(void) { return B_00065550.dispW * B_00065550.dispH >> 11; }

int getTextureAreaAddressTBP(void) {
    GsWork *p = &B_00065550;
    int a = p->dispW * p->dispH >> 6;
    int b = p->drawW * p->drawH >> 6;
    return a + b + b;
}

int getTextureAreaAddressFBP(void) {
    GsWork *p = &B_00065550;
    int a = p->dispW * p->dispH >> 11;
    int b = p->drawW * p->drawH >> 11;
    return a + b + b;
}

void *getScreenOffsetX(void) { return &B_00065550.offsetX; }

void *getScreenOffsetY(void) { return &B_00065550.offsetY; }

void *getAntiAlias(void) { return &B_00065550.interlace; }

void *getProgressiveMode(void) { return &B_00065550.progressive; }

void iosResetGraph(short mode, short inter, short omode, short ffmode) {
    if (mode != 0) {
#ifndef TARGET_PC
        *(volatile unsigned EE_LONG *)0x12001000 = 0x100;
#endif
        return;
    }
#ifndef TARGET_PC
    *(volatile unsigned EE_LONG *)0x12001000 = 0x200;
#endif
    sceGsResetGraph(0, inter & 1, omode, ffmode & 1);
}

#ifdef TARGET_PC
void iosDmaSendPath1(EE_LONG addr, EE_LONG qwc)
{
    sceDmaSendN(sceDmaGetChan(1 /* VIF1 */), addr & 0x0FFFFFFF, qwc);
}
#else
void iosDmaSendPath1(EE_LONG addr, EE_LONG qwc) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x10009020 = qwc;
    *(volatile int *)0x10009010 = addr & 0x0FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x10009000 = 0x101;
}
#endif

#ifdef TARGET_PC
void iosDmaSendPath2(EE_LONG addr, EE_LONG qwc)
{
    sceDmaSendN(sceDmaGetChan(1 /* VIF1 */), addr & 0x0FFFFFFF, qwc);
}
#else
void iosDmaSendPath2(EE_LONG addr, EE_LONG qwc) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x10009020 = qwc;
    *(volatile int *)0x10009010 = addr & 0x0FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x10009000 = 0x101;
}
#endif

#ifdef TARGET_PC
void iosDmaSendPath3(EE_LONG addr, EE_LONG qwc)
{
    sceDmaSendN(sceDmaGetChan(2 /* GIF */), addr & 0x0FFFFFFF, qwc);
}
#else
void iosDmaSendPath3(EE_LONG addr, EE_LONG qwc) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x1000A020 = qwc;
    *(volatile int *)0x1000A010 = addr & 0x0FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x1000A000 = 0x141;
}
#endif

#ifdef TARGET_PC
void iosDmaSendSChainPath1(void *tag)
{
    sceDmaGetChan(1 /* VIF1 */)->chcr |= 0x40 /* TTE */;
    sceDmaSend(sceDmaGetChan(1 /* VIF1 */), (int)tag & 0x7FFFFFFF);
}
#else
void iosDmaSendSChainPath1(void *tag) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x10009020 = 0;
    *(volatile int *)0x10009030 = (int)tag & 0x7FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x10009000 = 0x145;
}
#endif

#ifdef TARGET_PC
void iosDmaSendSChainPath2(void *tag)
{
    sceDmaGetChan(1 /* VIF1 */)->chcr |= 0x40 /* TTE */;
    sceDmaSend(sceDmaGetChan(1 /* VIF1 */), (int)tag & 0x7FFFFFFF);
}
#else
void iosDmaSendSChainPath2(void *tag) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x10009020 = 0;
    *(volatile int *)0x10009030 = (int)tag & 0x7FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x10009000 = 0x145;
}
#endif

#ifdef TARGET_PC
void iosDmaSendSChainPath3(void *tag)
{
    sceDmaSend(sceDmaGetChan(2 /* GIF */), (int)tag & 0x7FFFFFFF);
}
#else
void iosDmaSendSChainPath3(void *tag) {
    int stat;

    do {
        __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    } while ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
             (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00));
    *(volatile int *)0x1000A020 = 0;
    *(volatile int *)0x1000A030 = (int)tag & 0x7FFFFFFF;
    FlushCache(0);
    *(volatile int *)0x1000A000 = 0x105;
}
#endif

#ifdef TARGET_PC
void iosResetPath(void)
{
    /* VIF1, GIF and VU0 resets: the port has none of them. */
}
#else
void iosResetPath(void) {
    /* The register pins reproduce the original's separate loads of the constant 1. */
    register int v REGPIN("$3") = 0;

    {
        register int one0 REGPIN("$4") = 1;
        *(volatile int *)0x10003C10 = one0;
    }
    __asm__ __volatile__("cfc2.ni %0, $vi28\n"
                         "\tori %0, %0, 0x200\n"
                         "\tctc2.ni %0, $vi28\n"
                         "\tsync.p"
                         : "+r"(v));
    *(volatile s128 *)0x10005000 = D_00040B50[0];
    *(volatile s128 *)0x10005000 = D_00040B50[1];
    *(volatile int *)0x10003000 = 1;
}
#endif

#ifdef TARGET_PC
int iosSyncV(int n)
{
    int i;

    for (i = 0; i < n + 1; i++)
        waitVscheduler();
    return iosGetField();
}
#else
int iosSyncV(int n) {
    int i;
    for (i = 0; i < n + 1; i++)
        waitVscheduler();
    return (*(volatile unsigned EE_LONG *)0x12001000 >> 13) & 1;
}
#endif

#ifdef TARGET_PC
int iosGetField(void)
{
    unsigned EE_LONG csr;

    __builtin_memcpy(&csr, sdk_gs_privregs() + 0x1000, 8);
    return (csr >> 13) & 1;
}
#else
int iosGetField(void) { return (*(volatile unsigned EE_LONG *)0x12001000 >> 13) & 1; }
#endif

void iosGsChangeMode(void) {
    short inter = D_00040B30;
    short mode = D_00040B34;
    short ffmd = D_00040B38;
#ifndef TARGET_PC
    *(volatile EE_LONG *)0x12001000 = 0x200;
#endif
    sceGsResetGraph(0, inter & 1, mode, ffmd & 1);
    func_00014948();
}

void iosSetBGColor(int r, int g, int b) {
    DC *d;
    unsigned EE_LONG alpha;
    int id = iosDlGetWorkBufId();

    d = &B_00065550.dc[id];
    D_00040B40[0] = r;
    D_00040B40[1] = g;
    D_00040B40[2] = b;
    if (d->flags & 1) {
        alpha = (unsigned EE_LONG)0x80 << 24;
        d->r = D_00040B40[0];
        d->g = D_00040B40[1];
        d->b = D_00040B40[2];
        d->a = 0x80;
        d->clear = (unsigned EE_LONG)d->r | ((unsigned EE_LONG)d->g << 8) | ((unsigned EE_LONG)d->b << 16) | alpha |
                   ((unsigned EE_LONG)0x3F800000 << 32);
    }
}

void iosGsResetCRTC(void) {
    int i;

    for (i = 0; i < 2; i++) {
        B_00065550.env[i].pmode.lo.pmode.EN1 = B_00065550.interlace;
        B_00065550.env[i].pmode.lo.pmode.MMOD = B_00065550.interlace;
    }
    func_00014BD8();
}

int iosSetSyncNoReturnFunc(void (*arg0)(int)) {
    D_00040B70 = arg0;
    return 1;
}

#ifdef TARGET_PC
int iosCheckDrawFinish(void)
{
    D_00040B3C++;
    return 1;
}
#else
int iosCheckDrawFinish(void) {
    int stat;

    D_00040B3C++;
    __asm__ volatile("cfc2.ni %0, $vi29" : "=r"(stat));
    if ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100) ||
        (*(volatile int *)0x10003C00 & 0x1F000003) || (stat & 0x100) || (*(volatile int *)0x10003020 & 0xC00))
        return 0;
    return 1;
}
#endif

void iosGsInitDC(void) { iosResetDC(&B_00065550.dc[iosDlGetWorkBufId()]); }

void InitGp(void) {
    sceGsResetPath();
    sceGsSyncPath(0, 0);
    iosInitDC();
    B_00065550.interlace = 1;
    B_00065550.progressive = 0;
}

/* Coprocessor-condition waits retain the original pipeline spacing. */
#ifdef TARGET_PC
int iosWaitDMA(void)
{
    return 0;
}
#else
int iosWaitDMA(void) {
    __asm__ __volatile__(".set noreorder\n"
                         "1:\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "bc0f 1b\n"
                         "nop\n"
                         "nop\n"
                         ".set reorder\n");
    return 0;
}
#endif

#ifdef TARGET_PC
int iosWaitVU1(void)
{
    return 0;
}
#else
int iosWaitVU1(void) {
    __asm__ __volatile__(".set noreorder\n"
                         "1:\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "nop\n"
                         "bc2t 1b\n"
                         "nop\n"
                         "nop\n"
                         ".set reorder\n");
    return 0;
}
#endif

void *getCRTCoffsetU(void) { return &D_00040B98; }

void *getCRTCoffsetV(void) { return &D_00040B9C; }

void ClearVRAM(void) {
    sceGsLoadImage load;
    void *image;
    int i;
    int dbp;

    image = iosMallocAlign(rootPtn, 0x40000, 0x10);
    dbp = 0;
    memset(image, 0, 4);
    for (i = 0; i < 16; i++) {
        sceGsSetDefLoadImage(&load, dbp, 4, 0, 0, 0, 0x100, 0x100);
        dbp += 0x400;
        FlushCache(0);
        sceGsExecLoadImage(&load, image);
        sceGsSyncPath(0, 0);
    }
    iosFree(image);
}

void iosGsChangeScreenOffset(void) { func_00014948(); }
