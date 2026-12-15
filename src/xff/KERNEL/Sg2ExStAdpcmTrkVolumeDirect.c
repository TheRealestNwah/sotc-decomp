typedef struct {
    int l, r;
} Sg2Vol;

typedef struct {
    char pad00[0x30];
    int maxL[8];
    int maxR[8];
} Sg2Max;

typedef struct {
    char pad00[0x240];
    Sg2Vol vol[8];
} Sg2VolTab;

typedef struct {
    int state;
    char pad04[0x9C];
    long mask;
} Sg2ExSt;

extern void func_000205D0(Sg2ExSt *, int, int);

/* One float variable for both channels: reusing it keeps (float)r after the first store.
   The two stores spell the v + trk * 8 address differently so gcc keeps the Original's
   copy and the 0x240/0x244 offsets. */
int Sg2ExStAdpcmTrkVolumeDirect(Sg2ExSt *st, int trk, int l, int r) {
    unsigned long i;
    int n;
    long bit;
    float f;
    Sg2Max *m;
    int o;
    Sg2VolTab *v = (Sg2VolTab *)((char *)st + 0xC);

    o = trk * 4;
    m = (Sg2Max *)((char *)st + 0x10);
    f = l;
    f = 8191.0f / *(int *)((char *)(o + (int)m) + 0x30) * f / 127.0f;
    v->vol[trk].l = f;
    f = r;
    f = 8191.0f / m->maxR[trk] * f / 127.0f;
    ((Sg2VolTab *)((char *)v + trk * 8))->vol[0].r = f;
    if (st->state < 0x10)
        return -1;
    n = trk;
    for (i = 0; i < 0x30; i++) {
        bit = 1L << i;
        if (st->mask & bit) {
            if (--trk < 0) {
                func_000205D0(st, i, n);
                return 0;
            }
        }
    }
    return -1;
}
