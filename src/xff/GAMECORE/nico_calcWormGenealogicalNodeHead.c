#include "common.h"

typedef struct {
    void *chara;
    int unk4;
    char *geo;
    char *pos;
    int unk10;
    int index;
} HeadCtrl;

typedef struct {
    s128 q0;
    s128 pos;
    s128 vel;
    char pad30[0x20];
} WormNode;

typedef struct {
    int x0;
    int x4;
    int x8;
    int xC;
    int x10;
    int x14;
    int x18;
} WormSeg;

typedef struct {
    WormNode node[32];
    char padA00[0x20];
    s128 quat[32];
    s128 hist[40];
    char a[0x20];
    char b[0x20];
    char c[0x20];
    WormSeg seg[32];
    char pad1280[0x1298 - 0x1280];
    signed char unk1298;
    signed char unk1299;
    signed char unk129A;
    signed char active;
    char pad129C[4];
    char history[1]; /* Start of the history block used by func_001289B8. */
} WormWork;

extern s128 ZeroVector;
extern int D_0017B8C8;
extern s128 B_001A5B50;
extern char *GetSCRCharaAIWorkPtr(void *obj);
extern void nico_calcWormGenealogicalNodeHeadBase(HeadCtrl *arg);
extern void func_001289B8(void *, void *, s128 *);

void nico_calcWormGenealogicalNodeHead(HeadCtrl *arg)
{
    register int scratch asm("$10");
    WormWork *w;
    int i;

    w = (WormWork *)(((int)GetSCRCharaAIWorkPtr(arg->chara) + 0x41B3) & ~0xF);

    /* Reserve t2 across the test on the call path. That makes ee-gcc
       annul the counter address load in the delay slot on that path.
       The empty constraints emit no code and no C value depends on t2. */
    __asm__ __volatile__("" : "=r"(scratch) : "r"(arg));
    if (w->unk1298 != 0) {
        __asm__ __volatile__("" : : "r"(scratch));
        nico_calcWormGenealogicalNodeHeadBase(arg);
        func_001289B8(w->history, &w->node[1].pos, &B_001A5B50);
    } else {
        D_0017B8C8 = 0;
        w->node[0].pos = *(s128 *)(arg->geo + arg->index * 0x40 + 0x30);
        w->quat[D_0017B8C8] = *(s128 *)(arg->pos + arg->index * 0x10);
    }

    if (w->active != 0) {
        WormNode *n;
        WormSeg *s;
        int j;

        i = D_0017B8C8;
        n = (WormNode *)(i * sizeof(WormNode) + (int)w);

        n->vel = ZeroVector;
        w->hist[i] = n->pos;
        w->a[i] = 0;
        w->b[i] = 0;
        w->c[i] = 0;
        s = w->seg;
        for (j = 0x1F; j >= 0; j--) {
            s->x8 = 0;
            s->xC = 0;
            s->x10 = 0;
            s->x14 = 0;
            s++;
        }
        w->unk1299 = 0;
    }
    D_0017B8C8++;
}
