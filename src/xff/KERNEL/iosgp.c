/* KERNEL GP thread Source group: the GP (graphics processing) thread, its
 * frame hooks and the now-loading indicator.
 *
 *   func_00016380, set_nowloadingflag      the now-loading ring of dots
 *   iosSyncGP .. iosGPFrameInit            GP start-up, display list swaps and transfers
 *   iosSetIStartFunc .. iosSetVSchedulerFunc  hook setters
 *   iosWaitGPFinish, func_00016E90         V-blank count and the GS interrupt handler
 *   iStart, iFinish, func_00016F78         interrupt hooks and the GP thread loop
 */
#include "port.h"
#include "common.h"
#ifdef TARGET_PC
#include "port.h"
#endif

typedef struct {
    float x, y;
    int z;
    float w;
} __attribute__((aligned(8))) LoadVec;

/* One dot of the now-loading ring. */
typedef struct {
    int x;
    int y;
    char pad8[8];
    int unk10;
    char pad14[0xC];
} LoadElem;

extern void FlushCache(int mode);
extern int sceGsGetIMR(void);
extern int sceGsPutIMR(int imr);
extern int isceGsPutIMR(int imr);
extern void gsRegBegin(void);
extern void gsReg(EE_LONG reg, EE_LONG data);
extern void gsRegEnd(void);

extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern float iosGetCosf(float);
extern float iosGetSinf(float);
extern EE_LONG iosGetTCount(void);
extern float iosGetSecondFromTCount(EE_LONG);
extern void iosAddIntcHandler(int, int (*)(void));
extern int iosCreateThread(void (*)(void), void *, int, int, int);
extern void iosStartThread(int, int);
extern void isysSleepSubThread(void);
extern void iosDebPcVsyncCounterCheck(void);
extern void iosPushVu0Registers(void);
extern void iosPopVu0Registers(void);
extern void waitVscheduler(void);
extern void InitDL(int, int);
extern void iosDlSwap(void);
extern void iosDlTrans(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);

/* iosgraph.c */
extern int iosSyncPath(int mode, unsigned short timeout);
extern void iosSetScreenEnv(void);
extern void iosCopyFrameBuffer(void);
extern int getDispScreenWidth(void);
extern int getDispScreenHeight(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern int iosSyncV(int n);
extern void iosGsResetCRTC(void);
extern int iosCheckDrawFinish(void);
extern void iosGsInitDC(void);

extern volatile int gpMainCallCounter;

extern volatile int D_00040BA0;
extern volatile int D_00040BA4;
extern volatile EE_LONG D_00040BA8;
extern volatile int D_00040BB0;
extern void (*D_00040BB4)(void);
extern void (*D_00040BB8)(void);
extern void (*D_00040BBC)(void);
extern void (*D_00040BC0)(void);
extern void (*D_00040BC4)(void);
extern void (*D_00040BC8)(void);
extern LoadElem *D_00040BCC;
extern int D_00040BD0;
extern int D_00040BD4;
extern float D_00040BD8;
extern EE_LONG D_00040BE0;
extern int D_00040BE8;
extern int D_00040BEC;

extern volatile EE_LONG B_00065610;
extern int B_00065618;
extern char B_00065620[];

static int func_00016E90(void);
static void func_00016F78(void);

/* Loading indicator: fades the ring of 16 dots in or out and advances the lit
   dot with the frame time, then draws the dots as GS sprites. The original
   reloads the globals after every element store, which only
   -fno-strict-aliasing reproduces (config/ee_cflags.json). */
static void func_00016380(void) {
    float dt;
    int i;
    int j;
    int k;

    dt = iosGetSecondFromTCount(iosGetTCount() - D_00040BE0) * 30.0f;
    if (dt > 3.0f || dt < 0.0f) {
        dt = 0.0f;
    }
    D_00040BE0 = iosGetTCount();
    if (D_00040BD0 >= 2 && D_00040BCC != 0) {
        D_00040BD4 -= 4;
        if (D_00040BD4 <= 0) {
            D_00040BD4 = 0;
            D_00040BD0 = 0;
            return;
        }
    } else if (D_00040BD0 != 0) {
        D_00040BD4 += 4;
        if (D_00040BD4 >= 0x80) {
            D_00040BD4 = 0x80;
        }
    }
    if (D_00040BD0 != 0) {
        i = (int)D_00040BD8 + 1;
        D_00040BD8 += dt;
        for (; (int)D_00040BD8 >= i; i++) {
            k = i;
            for (j = 0; j < 16; j++) {
                D_00040BCC[j].unk10 -= 16;
                if (D_00040BCC[j].unk10 <= 0) {
                    D_00040BCC[j].unk10 = 0;
                }
            }
            while (k >= 16) {
                k -= 16;
            }
            D_00040BCC[k].unk10 = 0xFF;
        }
        while (D_00040BD8 >= 16.0f) {
            D_00040BD8 -= 16.0f;
        }
    }
    iosDlPushLayer(0x1F);
    gsRegBegin();
    gsReg(0x42, 0x8000000044);
    gsReg(0x47, 0x31001);
    gsReg(0x4A, 0);
    gsReg(0, 0x49);
    for (i = 0; i < 16; i++) {
        EE_LONG c = D_00040BCC[i].unk10;
        gsReg(1, c | c << 8 | c << 16 | (EE_LONG)D_00040BD4 << 24 | 0x3F80000000000000);
        gsReg(5, (D_00040BCC[i].x + 0x7FF0) | (EE_LONG)(D_00040BCC[i].y + 0x8000) << 16 | 0xFFFFFF00000000);
        gsReg(5, (D_00040BCC[i].x + 0x8010) | (EE_LONG)(D_00040BCC[i].y + 0x8000) << 16 | 0xFFFFFF00000000);
        gsReg(5, (D_00040BCC[i].x + 0x8000) | (EE_LONG)(D_00040BCC[i].y + 0x7FF0) << 16 | 0xFFFFFF00000000);
        gsReg(5, (D_00040BCC[i].x + 0x8000) | (EE_LONG)(D_00040BCC[i].y + 0x8010) << 16 | 0xFFFFFF00000000);
    }
    gsReg(0x47, 0x5164D);
    gsRegEnd();
    iosDlPopLayer();
}

void set_nowloadingflag(int flag) {
    int i;
    float a;
    union {
        LoadVec v;
        int i[4];
    } t;
    LoadVec v;
    float fi;
    int sw;

    if (D_00040BD0 != 1 && flag != 0) {
        if (D_00040BCC == 0) {
            D_00040BCC = iosMallocAlign(rootPtn, 0x200, 0x10);
        }
        if (D_00040BD0 == 0) {
            for (i = 0; i < 16; i++) {
                fi = (float)i;
                sw = getDrawScreenWidth();
                a = 2.0f * (fi * 3.1415927f) * 0.0625f;
                v.x = (float)(sw / 2 - 36) +
                      iosGetCosf(a) * 20.0f * (float)getDrawScreenWidth() / (float)getDispScreenWidth();
                v.y = (float)(getDrawScreenHeight() / 2 - 36) +
                      iosGetSinf(a) * 20.0f * (float)getDrawScreenHeight() / (float)getDispScreenHeight();
                v.z = 0;
                v.w = 1.0f;
                t.v = v;
                ((int *)&D_00040BCC[i])[0] = (int)(t.v.x * 16.0f);
                ((int *)&D_00040BCC[i])[1] = (int)(t.v.y * 16.0f);
                ((int *)&D_00040BCC[i])[4] = 0;
            }
            D_00040BD8 = 0.0f;
        }
        D_00040BD0 = flag;
    } else if (D_00040BD0 != 0) {
        if (flag == 0) {
            D_00040BD0++;
        } else if (flag == -1) {
            D_00040BD0 = 0;
        }
    }
}

static inline void swap_buffers(void) {
    if (D_00040BC0 != 0) {
        D_00040BC0();
    }
    iosGsResetCRTC();
    D_00040BB0 = 1;
    sceGsPutIMR(sceGsGetIMR() & ~0x200);
    iosDlSwap();
    iosDlTrans();
}

void iosSyncGP(void) {
    FlushCache(0);
    iosGsInitDC();
    if (D_00040BE8 != 0) {
        D_00040BE8 = 0;
        swap_buffers();
    } else {
        iosCopyFrameBuffer();
        swap_buffers();
        if (D_00040BD0 != 0) {
            func_00016380();
        }
    }
    FlushCache(0);
    swap_buffers();
    iosSyncPath(0, 0);
    iosSyncV(1);
}

void bootGPThread(void (*arg)(void)) {
    InitDL(0x7C80, 0x20);
    B_00065610 = iosGetTCount();
#ifndef TARGET_PC
    *(volatile EE_LONG *)0x12001000 |= 2;
#endif
    sceGsPutIMR(sceGsGetIMR() & ~0x200);
    iosAddIntcHandler(0, func_00016E90);
    iosSetScreenEnv();
    D_00040BC8 = arg;
    B_00065618 = iosCreateThread(func_00016F78, B_00065620, 0x8000, 0x2A, 0);
    iosStartThread(B_00065618, 0);
    set_nowloadingflag(1);
    iosSyncV(0);
}

void iosTransGP(void) {
    if (D_00040BC0 != 0) {
        D_00040BC0();
    }
    iosGsResetCRTC();
    D_00040BB0 = 1;
    sceGsPutIMR(sceGsGetIMR() & ~0x200);
    iosDlSwap();
    iosDlTrans();
}

#ifdef TARGET_PC
int iosChkGpDlTransExec(void)
{
    return 0;
}
#else
int iosChkGpDlTransExec(void) {
    int r = 0;
    if ((*(volatile int *)0x10009000 & 0x100) || (*(volatile int *)0x1000A000 & 0x100))
        r = 1;
    return r;
}
#endif

void iosGPFrameInit(void) {
    iosGsInitDC();
    if (D_00040BE8) {
        void (*fn)(void) = D_00040BC0;
        D_00040BE8 = 0;
        if (fn) {
            fn();
        }
        iosGsResetCRTC();
        D_00040BB0 = 1;
        sceGsPutIMR(sceGsGetIMR() & ~0x200);
        iosDlSwap();
        iosDlTrans();
    } else {
        iosCopyFrameBuffer();
        if (D_00040BC0) {
            D_00040BC0();
        }
        iosGsResetCRTC();
        D_00040BB0 = 1;
        sceGsPutIMR(sceGsGetIMR() & ~0x200);
        iosDlSwap();
        iosDlTrans();
        if (D_00040BD0) {
            func_00016380();
            ASM_BARRIER_VOLATILE(""); /* the original does not tail-call here */
        }
    }
}

int iosSetIStartFunc(void (*arg0)(void)) {
    D_00040BB4 = arg0;
    return 1;
}

int iosSetGpFinishFunc(void (*arg0)(void)) {
    D_00040BBC = arg0;
    return 1;
}

int iosSetIFinishFunc(void (*arg0)(void)) {
    D_00040BB8 = arg0;
    return 1;
}

EE_LONG getIntrGpCount(void) { return D_00040BA8; }

int iosSetDlTransFunc(void (*arg0)(void)) {
    D_00040BC0 = arg0;
    return 1;
}

int iosSetVSchedulerFunc(void (*arg0)(void)) {
    D_00040BC4 = arg0;
    return 1;
}

void iosWaitGPFinish(int unused, int frames) {
    EE_LONG start = D_00040BA8;

    if (D_00040BA8 < start + frames) {
        do {
            isysSleepSubThread();
        } while (D_00040BA8 < start + frames);
    }
}

static int func_00016E90(void) {
    int imr;

    imr = isceGsPutIMR(0xFF00);
    D_00040BA8++;
    if (D_00040BBC != 0) {
        D_00040BBC();
    }
#ifndef TARGET_PC
    *(volatile EE_LONG *)0x12001000 |= 2;
#endif
    isceGsPutIMR(imr);
#ifdef TARGET_PC
    /* sync; ei: nothing to do on the port */
#else
    __asm__ volatile("sync\n\tei");
#endif
    return 0;
}

void iStart(void) {
    if (D_00040BB4 != 0) {
        D_00040BB4();
    }
}

void iFinish(void) {
    if (D_00040BB8 != 0)
        D_00040BB8();
    D_00040BA0 = 1;
}

static void func_00016F78(void) {
    for (;;) {
        iosDebPcVsyncCounterCheck();
        waitVscheduler();
        iosPushVu0Registers();
        gpMainCallCounter++;
        if (D_00040BC4 != 0) {
            D_00040BC4();
        }
        D_00040BA4 = iosCheckDrawFinish();
        if (D_00040BA4 != 0) {
            if (D_00040BA0 != 0) {
                D_00040BA0 = 0;
                D_00040BEC = D_00040BA0;
            }
            if (D_00040BC8 != 0) {
                D_00040BC8();
            }
            D_00040BB0 = 0;
        } else {
            if (++D_00040BEC > 0x78) {
                iosSyncPath(0, 0);
            }
        }
        iosPopVu0Registers();
    }
}
