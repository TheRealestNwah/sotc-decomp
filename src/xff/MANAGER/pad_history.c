/* The pad samples read since the last frame: EntryPadHistory adds one, FlushPadHistory merges them. */
typedef struct PadData {
    unsigned int level;
    unsigned int last;
    unsigned int pressed;
    unsigned int released;
    unsigned int repeat;
    char pad14[0x40];
    unsigned char stick[4];
    char pad58[0x20];
} PadData;

/* sum merges the samples since the last flush. */
typedef struct PadPort {
    PadData sum;
    PadData hist[30];
    unsigned int hold[32]; /* samples each button has been down */
    unsigned int held[32]; /* and had been down when it was released */
    int still[4];          /* samples each stick axis has stayed put */
} PadPort;

typedef struct PadManager {
    PadPort port[2];
} PadManager;

extern PadManager padManagerData;
extern int D_00137728; /* next slot in hist */
extern int D_0013772C; /* samples not flushed yet */
extern int B_0014DC0C;
extern int WaitSema(int);
extern int SignalSema(int);
extern int iosCreateSema(int, int, int);
extern void iosPadRead(int port, PadData *out);

#define NB_SAMPLES 30
#define ABS(x) ((x) < 0 ? -(x) : (x))

void EntryPadHistory(void)
{
    int prev = D_00137728 - 1;
    int i;

    if (prev < 0)
        prev = NB_SAMPLES - 1;
    for (i = 0; i < 2; i++) {
        padManagerData.port[i].hist[D_00137728] = padManagerData.port[i].hist[prev];
        iosPadRead(i, &padManagerData.port[i].hist[D_00137728]);
    }
    WaitSema(B_0014DC0C);
    D_00137728++;
    D_0013772C++;
    if (D_00137728 >= NB_SAMPLES)
        D_00137728 = 0;
    if (D_0013772C >= NB_SAMPLES)
        D_0013772C = NB_SAMPLES - 1;
    SignalSema(B_0014DC0C);
}

/* How many samples back the stick axis has stayed where it is. */
static inline int stillTime(PadPort *p, int k)
{
    int v = p->sum.stick[k];
    int count = 0;
    int j;

    for (j = 1; j < NB_SAMPLES; j++) {
        int n = D_00137728 - j + NB_SAMPLES;

        if (n >= NB_SAMPLES)
            n -= NB_SAMPLES;
        if (ABS(p->hist[n].stick[k] - v) > 0x60)
            goto out;
        count++;
    }
    count = NB_SAMPLES;
out:
    return count;
}

/* Merges the pad samples read since the last flush into each port's summary. */
void FlushPadHistory(void)
{
    int i;
    int j;
    int k;

    WaitSema(B_0014DC0C);
    for (i = 0; i < 2; i++) {
        PadPort *p = &padManagerData.port[i];

        p->sum.pressed = 0;
        p->sum.released = 0;
        p->sum.repeat = 0;
    }
    if (D_0013772C != 0) {
        for (i = 0; i < 2; i++) {
            PadPort *p = &padManagerData.port[i];
            int m;
            int s;
            int first = D_00137728 - D_0013772C;

            if (first < 0)
                first += NB_SAMPLES;
            p->sum.level = 0;
            for (m = 0; m < 32; m++)
                p->held[m] = 0;
            for (j = 0; j < D_0013772C; j++) {
                int n = j + first;
                unsigned int now;
                unsigned int diff;
                unsigned int bits;

                if (n >= NB_SAMPLES)
                    n -= NB_SAMPLES;
                now = p->hist[n].level;
                diff = now ^ p->sum.last;
                bits = diff & now;
                p->sum.pressed |= bits;
                bits = diff & ~now;
                p->sum.released |= bits;
                p->sum.last = now;
                p->sum.level |= now;
                p->sum.repeat |= p->hist[n].repeat;
                for (k = 0; k < 4; k++)
                    p->sum.stick[k] = p->hist[n].stick[k];
                for (k = 0; k < 32; k++) {
                    if ((now >> k) & 1) {
                        p->hold[k]++;
                    } else {
                        p->held[k] = p->held[k] < p->hold[k] ? p->hold[k] : p->held[k];
                        p->hold[k] = 0;
                    }
                }
            }
            for (s = 0; s < 4; s++)
                p->still[s] = stillTime(p, s);
        }
        D_0013772C = 0;
    }
    SignalSema(B_0014DC0C);
}

void InitPadHistory(void) { B_0014DC0C = iosCreateSema(1, 1, 0); }
