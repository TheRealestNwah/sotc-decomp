typedef struct {
    unsigned int ctl;
    unsigned int depth;
    unsigned int count;
    unsigned char *tbl;
} Lfo;
typedef struct {
    int f90;
    int f94;
    int f98;
    void *f9C;
    void *fA0;
    void *fA4;
} LfoV;
typedef struct {
    float a;
    float b;
    float cur;
} STime;
typedef struct {
    int start;
    int cur;
    int target;
    float step;
    float time;
} SPolta;
typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    unsigned int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    Lfo lp;
    void *f88;
    void *f8C;
    LfoV lv;
    STime tv;
    STime tp;
    STime tq;
    SPolta po;
} Slot;

typedef struct {
    int f00;
    int f04;
    int f08;
    int f0C;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int f24;
    int f28;
    int f2C;
    int f30;
    int f34;
    int f38;
    int f3C;
    int f40;
    int f44;
    int f48;
    int f4C;
    int f50;
    int f54;
    int f58;
    int f5C;
    int f60;
    int f64;
    int f68;
    int f6C;
    int f70;
    short f74;
    short f76;
    int f78;
    int f7C;
    int f80;
    void *f84;
    void *f88;
    void *f8C;
    int f90;
    int f94;
    int f98;
    void *f9C;
    void *fA0;
    void *fA4;
    int fA8;
    int fAC;
    float fB0;
    int fB4;
    int fB8;
    float fBC;
    int fC0;
    int fC4;
    float fC8;
    int fCC;
    int fD0;
    int fD4;
    float fD8;
    float fDC;
} SlotInitView;

/* Sg2SlotTickProc and Sg2SlotInit each read the slots through their own layout (the
   nesting changes Sg2SlotTickProc's code), so Sg2SlotInit's view is a second
   declaration of the same symbol. */
extern Slot B_000DE370[];
extern SlotInitView slotInitView[] __asm__("B_000DE370");

extern int B_000DE330[2];
extern int B_000DE338[2];
extern int B_000DE340[2];
extern int B_000DE348[2];
extern int B_000DE350[2];
extern int B_000DE358[2];
extern int B_000DE368;
extern int B_000DE36C;
extern char D_000414A0[];
extern unsigned short pan_tbl[];
extern int DIntr(void);
extern int EIntr(void);
extern int Sg2RemoteSend(int, int, int, int);
extern int Sg2RemoteGetSlotReleaseLv(int);

typedef struct {
    int v;
} W;
static inline void calcVol(Slot *p, int *lp, int *rp) {
    int pan;
    int l;
    int r;

    if (B_000DE368 & 1) {
        pan = 0x40;
    } else {
        pan = p->f4C + p->f50 + p->f54 - 0x80;
        if (pan >= 0x80) {
            pan = 127;
        }
        if (pan <= 0) {
            pan = 1;
        }
    }
    pan = pan_tbl[pan];
    l = p->f38 * p->f44 * p->f48 / 16129;
    if (p->f04 == 2) {
        l = l * p->f40 / 127;
    }
    if (l < 0) {
        l = 0;
    }
    r = p->f3C * p->f44 * p->f48 / 16129;
    if (p->f04 == 2) {
        r = r * p->f40 / 127;
    }
    if (r < 0) {
        r = 0;
    }
    *lp = l * ((pan >> 8) & 0xFF) >> B_000DE36C;
    *rp = r * (pan & 0xFF) >> B_000DE36C;
    if (*lp >= 0x4000) {
        *lp = 0x3FFF;
    }
    if (*rp >= 0x4000) {
        *rp = 0x3FFF;
    }
    if (p->f74 == -1) {
        *lp = -*lp;
    }
    if (p->f76 == -1) {
        *rp = -*rp;
    }
}

/* Per-tick update of the 48 sound slots. The slot struct nests its LFO, time and
   portamento parts (0x78-0xDC), which gives the Original's separate induction variable
   for the reset stores. The volume save goes through the W wrapper, a different alias
   set, so gcse keeps the helper's own reload of f48; the Original's form is unknown. */
void Sg2SlotTickProc(void) {
    int di;
    int i;
    Slot *p;
    int changed;
    int send;
    int hi;
    int fine;
    int a3;
    int t4;

    di = DIntr();
    p = B_000DE370;
    for (i = 0; i < 48; i++, p++) {
        if (!(p->f00 & 1)) {
            continue;
        }
        p->f20++;
        if (p->f04 > 0 && p->f20 >= 3 && Sg2RemoteGetSlotReleaseLv(i) < 2) {
            B_000DE370[i].f00 = 0;
            B_000DE370[i].f04 = B_000DE370[i].f08 = 0;
            B_000DE370[i].f20 = 0;
            B_000DE370[i].f18 = B_000DE370[i].f1C = -1;
            B_000DE370[i].f38 = B_000DE370[i].f3C = 127;
            B_000DE370[i].f40 = B_000DE370[i].f44 = 127;
            B_000DE370[i].f4C = B_000DE370[i].f50 = 0x40;
            B_000DE370[i].f48 = B_000DE370[i].f54 = -1;
            B_000DE370[i].f34 = B_000DE370[i].f70 = 0x1000;
            B_000DE370[i].f30 = 0;
            B_000DE370[i].lv.f94 = 0;
            B_000DE370[i].f58 = 0;
            B_000DE370[i].f5C = 0x40;
            B_000DE370[i].f74 = B_000DE370[i].f76 = 1;
            B_000DE370[i].lp.tbl = (unsigned char *)(B_000DE370[i].f88 = D_000414A0);
            B_000DE370[i].f8C = D_000414A0 + 0x3C;
            B_000DE370[i].lp.ctl = 0;
            B_000DE370[i].lv.f9C = B_000DE370[i].lv.fA0 = D_000414A0;
            B_000DE370[i].lv.fA4 = D_000414A0 + 0x3C;
            B_000DE370[i].lv.f90 = B_000DE370[i].lv.f94 = 0;
            B_000DE370[i].f68 = B_000DE370[i].f6C = -1;
            B_000DE370[i].po.start = B_000DE370[i].po.cur = B_000DE370[i].po.target = -1;
            B_000DE370[i].tv.cur = B_000DE370[i].tq.cur = B_000DE370[i].tp.cur = B_000DE370[i].po.step =
                B_000DE370[i].po.time = 0.0f;
            continue;
        }
        if (p->f00 == 0) {
            continue;
        }
        changed = 0;
        if (p->f00 & 0x20) {
            float acc = p->tv.cur;
            float step = p->tv.b;
            float nacc = acc + step;
            int old = (int)acc;
            int n = (int)nacc;
            p->tv.cur = nacc;
            if (n != old) {
                p->f48 += n;
                p->tv.cur = nacc - (float)n;
                if ((step > 0.0f && p->f48 >= (int)p->tv.a) || (step < 0.0f && p->f48 <= (int)p->tv.a)) {
                    p->f48 = (int)p->tv.a;
                    p->tv.b = 0.0f;
                    p->f00 &= ~0x20;
                }
                changed = 1;
            }
        }
        if (p->f00 & 0x40) {
            float acc = p->tp.cur;
            float step = p->tp.b;
            float nacc = acc + step;
            int old = (int)acc;
            int n = (int)nacc;
            p->tp.cur = nacc;
            if (n != old) {
                p->f54 += n;
                p->tp.cur = nacc - (float)n;
                if ((step > 0.0f && p->f54 >= p->tp.a) || (step < 0.0f && p->f54 <= p->tp.a)) {
                    p->f54 = (int)p->tp.a;
                    p->tp.b = 0.0f;
                    p->f00 &= ~0x40;
                }
                changed = 1;
            }
        }
        if (p->f00 & 0x100) {
            changed = 1;
            p->f00 &= ~0x100;
        }
        if (p->f00 & 0x1000) {
            changed = 1;
            p->f00 &= ~0x1000;
        }
        if (p->f00 & 0x2000) {
            changed = 1;
            p->f00 &= ~0x2000;
        }
        if (changed) {
            W vol = *(W *)&p->f48;
            int l;
            int r;
            calcVol(p, &l, &r);
            if (p->f68 != l) {
                p->f68 = l;
            }
            if (p->f6C != r) {
                p->f6C = r;
            }
            *(W *)&p->f48 = vol;
            if (!(p->f00 & 0x8000)) {
                Sg2RemoteSend(1, i, p->f68, p->f6C);
            } else {
                Sg2RemoteSend(1, i, 0, 0);
            }
        }
        send = 0;
        hi = 0;
        fine = 0;
        a3 = p->f58;
        t4 = p->f5C;
        if (!(p->f00 & 0x4000)) {
            if (p->f00 & 0x10) {
                int v;
                p->tq.cur += p->tq.b;
                if ((p->tq.b > 0.0f && p->tq.cur >= p->tq.a) || (p->tq.b < 0.0f && p->tq.cur <= p->tq.a)) {
                    p->tq.cur = p->tq.a;
                    p->tq.b = 0.0f;
                    p->f00 &= ~0x10;
                }
                v = (int)p->tq.cur;
                send = 1;
                hi = v / 12;
                fine = v % 12 * 4 / 3;
            }
            if (p->f00 & 0x200) {
                if (p->po.target != p->po.cur) {
                    int v;
                    int q;
                    int r;
                    p->po.time += p->po.step;
                    if (p->po.time > 480.0f) {
                        p->po.time = 480.0f;
                    }
                    if (p->po.time < -480.0f) {
                        p->po.time = -480.0f;
                    }
                    v = (int)p->po.time;
                    send = 1;
                    q = v / 12;
                    r = v % 12 * 4 / 3;
                    p->po.cur = p->po.start + q;
                    hi += q;
                    if (p->po.target != p->po.cur) {
                        fine += r;
                    }
                } else {
                    p->f24 = p->po.target;
                    p->f00 &= ~0x200;
                }
            }
            if (p->f00 & 0x400) {
                Lfo *q = &p->lp;
                if (q->ctl & 0xF000) {
                    q->ctl = (q->ctl & 0xFFF) | ((((q->ctl >> 12) + 0xFFFF) & 0xFFFF) << 12);
                    q->count += q->ctl & 0xFFF;
                } else {
                    q->ctl |= 0x6000;
                }
                if (q->count >= 0xF0) {
                    q->count = (q->ctl & 0xFFF) >> 1;
                }
                send = 1;
                t4 = q->tbl[q->count >> 2] * q->depth / 255 - ((q->depth + 1) >> 1) + 0x40;
            }
        }
        if (p->f00 & 0x80) {
            send = 1;
            p->f00 &= ~0x80;
        }
        if (send) {
            int w;
            if (p->f04 == 1) {
                if (p->f5C >= 0x40) {
                    unsigned int v = (p->f5C - 0x40) * p->f58;
                    hi += v >> 6;
                    fine += (v >> 2) & 0xF;
                } else {
                    unsigned int v = (0x40 - p->f5C) * p->f58;
                    hi -= v >> 6;
                    fine -= (v >> 2) & 0xF;
                }
                a3 = 1;
                t4 = 0x40;
            }
            hi += p->f2C;
            hi += p->f24;
            fine += p->f30;
            w = p->f28 << 24;
            w |= (hi << 16) & 0xFF0000;
            w |= (fine << 8) & 0xFF00;
            w |= t4;
            a3 <<= 24;
            if (!(p->f00 & 0x4000)) {
                a3 |= p->f70 + p->f34 - 0x1000;
            }
            Sg2RemoteSend(4, i, w, a3);
        }
    }
    if (B_000DE358[0] != B_000DE350[0] || B_000DE358[1] != B_000DE350[1]) {
        Sg2RemoteSend(9, 0, B_000DE350[0], B_000DE350[1]);
        B_000DE358[0] = B_000DE350[0];
        B_000DE358[1] = B_000DE350[1];
    }
    if (B_000DE348[0] != B_000DE340[0] || B_000DE348[1] != B_000DE340[1]) {
        Sg2RemoteSend(10, 0, B_000DE340[0], B_000DE340[1]);
        B_000DE348[0] = B_000DE340[0];
        B_000DE348[1] = B_000DE340[1];
    }
    if (B_000DE330[0] + B_000DE330[1] != 0) {
        Sg2RemoteSend(7, 0, B_000DE330[0], B_000DE330[1]);
        B_000DE330[0] = B_000DE330[1] = 0;
    }
    if (B_000DE338[0] + B_000DE338[1] != 0) {
        Sg2RemoteSend(8, 0, B_000DE338[0], B_000DE338[1]);
        B_000DE338[0] = B_000DE338[1] = 0;
    }
    if (di) {
        EIntr();
    }
}

extern int B_000DE360;
extern int B_000DE364;
extern int Sg2CtrlEntryTickProcById(int, void (*)(void));

/* Sg2SlotInit: clears the slot globals and the 48 voice slots, then
 * registers Sg2SlotTickProc as tick handler 3. */
int Sg2SlotInit(void) {
    int i;

    B_000DE360 = 0;
    B_000DE364 = 0;
    B_000DE368 = 2;
    B_000DE36C = 1;
    B_000DE350[0] = B_000DE350[1] = 0;
    B_000DE340[0] = B_000DE340[1] = 0;
    B_000DE358[0] = B_000DE358[1] = -1;
    B_000DE348[0] = B_000DE348[1] = -1;
    B_000DE330[0] = B_000DE330[1] = 0;
    B_000DE338[0] = B_000DE338[1] = 0xFFFFFF;
    for (i = 0; i < 48; i++) {
        slotInitView[i].f00 = 0;
        slotInitView[i].f04 = slotInitView[i].f08 = 0;
        slotInitView[i].f20 = 0;
        slotInitView[i].f18 = slotInitView[i].f1C = -1;
        slotInitView[i].f38 = slotInitView[i].f3C = 127;
        slotInitView[i].f40 = slotInitView[i].f44 = 127;
        slotInitView[i].f4C = slotInitView[i].f50 = 0x40;
        slotInitView[i].f48 = slotInitView[i].f54 = -1;
        slotInitView[i].f34 = slotInitView[i].f70 = 0x1000;
        slotInitView[i].f30 = 0;
        slotInitView[i].f94 = 0;
        slotInitView[i].f58 = 0;
        slotInitView[i].f5C = 0x40;
        slotInitView[i].f74 = slotInitView[i].f76 = 1;
        slotInitView[i].f84 = slotInitView[i].f88 = D_000414A0;
        slotInitView[i].f8C = D_000414A0 + 0x3C;
        slotInitView[i].f78 = 0;
        slotInitView[i].f9C = slotInitView[i].fA0 = D_000414A0;
        slotInitView[i].fA4 = D_000414A0 + 0x3C;
        slotInitView[i].f90 = slotInitView[i].f94 = 0;
        slotInitView[i].f68 = slotInitView[i].f6C = -1;
        slotInitView[i].fCC = slotInitView[i].fD0 = slotInitView[i].fD4 = -1;
        slotInitView[i].fB0 = slotInitView[i].fC8 = slotInitView[i].fBC = slotInitView[i].fD8 = slotInitView[i].fDC =
            0.0f;
    }
    Sg2CtrlEntryTickProcById(3, Sg2SlotTickProc);
    return 0;
}
