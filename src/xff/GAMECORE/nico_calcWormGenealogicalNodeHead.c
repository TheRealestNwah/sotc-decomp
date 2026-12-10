typedef int s128 __attribute__((mode(TI)));

typedef struct {
    int chara;
    int unk4;
    char *geo;
    char *pos;
    int unk10;
    int index;
} HeadCtrl;

extern int D_0017B8C8;
extern s128 ZeroVector;
extern char B_001A5B50[];
extern char *GetSCRCharaAIWorkPtr(int);
extern void nico_calcWormGenealogicalNodeHeadBase(void *);
extern void func_001289B8(void *, void *, void *);

#ifdef NONMATCHING
/* Flag note: needs per-file -fno-strict-aliasing (48 diffs without at the old 29-diff state). */
/* Parked: 11 words differ (was 29). D_0017B8C8 read once into d, offset-first adds for the d and d*0x50 pointers, and the three flag stores go through copies of t0 kept apart by empty asm (the Original addresses them through three registers). Left: the ZeroVector lq and d*16 scheduling/registers, and beqz vs beql on the first test. */
void nico_calcWormGenealogicalNodeHead(HeadCtrl *ctrl)
{
    char *w = (char *)(((int)GetSCRCharaAIWorkPtr(ctrl->chara) + 0x41B3) & ~0xF);

    if (*(char *)(w + 0x1298) != 0) {
        nico_calcWormGenealogicalNodeHeadBase(ctrl);
        func_001289B8(w + 0x12A0, w + 0x60, B_001A5B50);
    } else {
        D_0017B8C8 = 0;
        *(s128 *)(w + 0x10) = *(s128 *)(ctrl->geo + ctrl->index * 0x40 + 0x30);
        *(s128 *)(w + D_0017B8C8 * 0x10 + 0xA20) = *(s128 *)(ctrl->pos + ctrl->index * 0x10);
    }
    if (*(char *)(w + 0x129B) != 0) {
        int d = D_0017B8C8;
        char *p = w + 0xF00;
        char *t0 = (char *)(d + (int)w);
        char *rec = (char *)(d * 0x50 + (int)w);
        int n = 0x1F;

        *(s128 *)(rec + 0x20) = ZeroVector;
        *(s128 *)(w + d * 0x10 + 0xC20) = *(s128 *)(rec + 0x10);
        { char *ta = t0; char *tb;
        __asm__("" : "+r"(ta));
        tb = ta;
        __asm__("" : "+r"(tb));
        *(char *)(ta + 0xEA0) = 0;
        *(char *)(tb + 0xEC0) = 0;
        *(char *)(t0 + 0xEE0) = 0; }
        do {
            n--;
            *(int *)(p + 8) = 0;
            *(int *)(p + 0xC) = 0;
            *(int *)(p + 0x10) = 0;
            *(int *)(p + 0x14) = 0;
            p += 0x1C;
        } while (n >= 0);
        *(char *)(w + 0x1299) = 0;
    }
    D_0017B8C8 += 1;
}
#else
void nico_calcWormGenealogicalNodeHead(HeadCtrl *ctrl);
#endif
