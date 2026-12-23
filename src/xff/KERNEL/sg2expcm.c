/* Sg2 extended PCM input/output streams (KERNEL): open/close/control,
 * volume/pan/auto filter, and the static per-channel mixers
 * func_0002DD90..func_0002ED18 that the tick runs.
 * One Original source file: the links inside are section-relative and none
 * cross to the VAB or IIR parts. */
#include "port.h"
#include "kernel/sg2expcm.h"
#include "kernel/ps2_v0.h"

extern void *memset(void *, int, unsigned int);
extern void *malloc(int size);
extern void free(void *);
extern int DIntr(void);
extern int EIntr(void);
extern void IirFilter(void *f, int n, float *buf);
extern void IirInit(void *);
extern void IirParam(void *, float, float, int);
#ifdef TARGET_PC
#define IirParam(a0, a1, a2, a3) ((void (*)(int, int, float, float))IirParam)(a0, a3, a1, a2)
#endif
extern int Sg2CtrlGetTickMode(void);
extern int Sg2StPcmSetVolume(int, int);
extern int Sg2StPcmSetEffect(int);
extern int Sg2StPcmStart(int, int);
extern int Sg2StPcmStop(void);
extern int Sg2StPcmInit(int);
extern int Sg2StPcmIopTransOffset(void);
extern void (*B_000E2C68)(int, short *, short *, int);
extern unsigned short pan_tbl[];

extern Output B_000E2360;
extern Dsp B_000E2368;
extern int B_000E2370;
extern int B_000E2378;
extern Chan B_000E237C[];
extern InputDsp B_000E251C[];
extern Input B_000E2518[];
extern char B_000E2530[];
extern char B_000E26C0[];
extern IntSlot B_000E26E8[];
extern IntSlot B_000E26D8[];
extern IntSlot B_000E26C4[];
extern IntSlot B_000E252C[];

static void func_0002DD90(Dsp *b, int count)
{
    memset(b->out, 0, count * 4);
}

/* Converts the float mix buffer to 16-bit samples at the output position,
 * clamped to the short range. */
static void func_0002DDB0(Dsp *b, int count)
{
    short *out = b->buf + b->pos;
    float *in = b->out;
    int i;

    for (i = 0; i < count; i++) {
        float f = *in++;

        if (f > 32767.0f)
            f = 32767.0f;
        if (f < -32768.0f)
            f = -32768.0f;
        *out++ = (int)f;
    }
}

/* Mono 16-bit PCM -> two float channels (blocks of 256), volumes in percent. */
static void func_0002DE30(Dsp *s, int n, int l, int r)
{
    int pos = s->pos;
    float *o = s->out;
    short *b = s->buf + pos;
    float *o2 = o + 256;
    int k;
    int c;
    for (k = 0; k < n;) {
        for (c = 255; c >= 0; c--) {
            int v = b[k];
            k++;
            *o++ = (float)(v * l / 100);
            *o2++ = (float)(v * r / 100);
        }
        o += 256;
        o2 += 256;
    }
    s->pos = pos + n;
    if (s->pos >= s->len)
        s->pos = 0;
}

/* Mono looping variant: pos wraps from hi back to lo. */
static void func_0002DEF0(Dsp *s, int n, int l, int r, int lo, int hi)
{
    float *o = s->out;
    float *o2 = o + 256;
    short *b = s->buf;
    int pos = s->pos;
    int k;
    int c;
    for (k = 0; k < n; k += 256) {
        for (c = 255; c >= 0; c--) {
            int v = b[pos];
            pos++;
            if (hi < pos)
                pos = lo;
            *o++ = (float)(v * l / 100);
            *o2++ = (float)(v * r / 100);
        }
        o += 256;
        o2 += 256;
    }
    s->pos = pos;
}

/* Block-interleaved stereo (256 L then 256 R) -> float channels. */
static void func_0002DF98(Dsp *s, int n, int l, int r)
{
    int pos = s->pos;
    short *p = s->buf + pos;
    float *o = s->out;
    int k;
    int c;
    for (k = 0; k < n; k += 512) {
        for (c = 0; c < 256; c++)
            *o++ = (float)(*p++ * l / 100);
        for (c = 0; c < 256; c++)
            *o++ = (float)(*p++ * r / 100);
    }
    s->pos = pos + n;
    if (s->pos >= s->len)
        s->pos = 0;
}

/* Looping stereo PCM has 256 left samples followed by 256 right samples.
 * The saved position is in the left block. Check the loop end against the
 * right channel before skipping over the next right block. */
static void func_0002E068(Dsp *s, int n, int l, int r, int lo, int hi)
{
    float *left = s->out;
    short *buf = s->buf;
    float *right = left + 256;
    int pos = s->pos;
    int k, c;

    for (k = 0; k < n; k += 512) {
        for (c = 0; c < 256; c++) {
            int rightPos, nextRight;

            *left++ = (float)(buf[pos] * l / 100);
            rightPos = pos + 256;
            *right++ = (float)(buf[rightPos] * r / 100);

            pos++;
            nextRight = pos + 256;
            if (nextRight >= hi) {
                nextRight = lo + 256;
                pos = lo;
            }
            if (pos & 256) {
                nextRight += 256;
                pos += 256;
            }
        }
        left += 256;
        right += 256;
    }
    s->pos = pos;
}

/* Downmix: average the L and R blocks (256 floats each) into both. */
static void func_0002E150(Dsp *s, int n)
{
    float *o = s->out;
    int i;
    for (i = 0; i < n;) {
        float *l = (float *)(i * 4 + (int)o);
        float *r;
        float m;
        i++;
        r = l + 256;
        if (i & 0x100)
            i += 0x100;
        m = (*l + *r) * 0.5f;
        *r = m;
        *l = m;
    }
}

static void func_0002E1B0(Dsp *s, int n)
{
    struct { int x; volatile int m; } L;
    int i;
    L.m = n < 0 ? n + 511 : n;
    for (i = 0; i < 2; i++) {
        if (s->ch[i].active) {
            float *p;
            int k, j;
            int t = L.x;
            void *l, *r;
            if (!(i ^ 1))
                t = 0;
            { register int mm REGPIN("$6") = L.m; register int kk REGPIN("$5") = mm >> 9; ASM_BARRIER("" : "+r"(kk) : "r"(t)); k = kk; }
            L.x = t;
            l = s->ch[i].iir0;
            r = s->ch[i].iir1;
            p = s->out;
            for (j = 0; j < k; j++) {
                IirFilter(l, 256, p);
                p += 256;
                IirFilter(r, 256, p);
                p += 256;
            }
        }
    }
}

static void func_0002E2B8(Dsp *dst, Dsp *src, int n)
{
    float *d = dst->out;
    float *s = src->out;
    int i;

    for (i = 0; i < n; i++)
        *d++ += *s++;
}

static void func_0002E2F0(Input *v, int n)
{
    Dsp *d = &v->dsp;
    int len = d->len;
    int pos = d->pos;
    if (v->opt & 2) {
        if (pos + n >= len) {
            n = len - pos;
            v->flags = 2;
        }
    }
    switch (v->mode) {
    case 0:
        if (!v->c && !v->d)
            func_0002DE30(d, n / 2, v->outL, v->outR);
        else
            func_0002DEF0(d, n / 2, v->outL, v->outR, v->c, v->d);
        break;
    case 1:
        if (v->c || v->d)
            func_0002E068(d, n, v->outL, v->outR, v->c, v->d);
        else
            func_0002DF98(d, n, v->outL, v->outR);
        break;
    }
    if (v->mode == 1 && v->loop == 0)
        func_0002E150(d, n);
    func_0002E1B0(d, n);
    if (v->period) {
        if (v->mode == 0)
            n /= 2;
        v->phase += n;
        v->phase %= v->period / 2;
    }
}

static void func_0002E498(Output *o, int n)
{
    int i;
    if (o->mode & 4)
        return;
    func_0002DD90(&o->dsp, n);
    for (i = 0; i < 4; i++) {
        if (B_000E2518[i].flags & 1) {
            func_0002E2F0(&B_000E2518[i], n);
            func_0002E2B8(&o->dsp, &B_000E2518[i].dsp, n);
        }
    }
    func_0002E1B0(&o->dsp, n);
    if (o->outMode == 0)
        func_0002E150(&o->dsp, n);
    func_0002DDB0(&o->dsp, n);
}

static void func_0002E5A0(Output *s, int n)
{
    register void (*f)(int, short *, short *, int) REGPIN("$2") = B_000E2C68;

    f(0, s->dsp.buf + s->dsp.pos, s->buf2 + s->unk1AC, n * 2);
    s->dsp.pos += n;
    s->dsp.pos %= s->dsp.len;
    s->unk1AC += n;
    s->unk1AC %= s->size;
}

/* Resets auto filter idx in table and its two IIR filters. */
static void func_0002E640(Dsp *table, int idx)
{
    Chan *a = &table->ch[idx];
    float zero = 0.0f;
    int intr = DIntr();

    a->filter.b = -1;
    a->active = 0;
    a->type = 0;
    a->dy = zero;
    a->dx = zero;
    a->ty = zero;
    a->tx = zero;
    a->filter.a = 0;
    a->filter.node.p = 0;
    a->loop = 0;
    a->count = 0;
    IirInit(a->iir0);
    IirInit(a->iir1);
    IirParam(a->iir0, zero, zero, 1);
    IirParam(a->iir1, zero, zero, 1);
    if (intr)
        EIntr();
}

static void func_0002E728(Dsp *base, int i, int time, int cb, float x, float y)
{
    Chan *r = (Chan *)((char *)base + i * 0xC4 + 0x14);
    int intr = DIntr();
    float cx = r->cx;
    float cy = r->cy;
    float t = 1000.0f / Sg2CtrlGetTickMode();
    t = time / t;
    if (t < 1.0f)
        t = 1.0f;
    if (cb) {
        r->flags |= 4;
        r->type = cb;
    }
    if ((int)x != -1000.0f) {
        r->flags |= 1;
        r->tx = x;
        r->dx = (x - cx) / t;
    }
    if ((int)y != -1000.0f) {
        r->flags |= 2;
        r->ty = y;
        r->dy = (y - cy) / t;
    }
    if (r->flags)
        r->active = 1;
    if (intr)
        EIntr();
}

static void func_0002E8D8(Node *node, int ch, int a2, int a3)
{
    int intr = DIntr();
    Dsp *f;
    int sel;
    int type;
    int d;
    int time;
    float x, y;

    if (ch >= 4)
        f = &B_000E2368;
    else
        f = &B_000E251C[ch].dsp;
    type = node->type;
    sel = 0;
    switch (type) {
    case 12:
        f->ch[0].count = node->x4;
        node++;
        f->ch[0].loop = node;
        func_0002E8D8(node, ch, a2, a3);
        break;
    case 13:
        if (--f->ch[0].count == 0) {
            f->ch[0].loop = 0;
            node++;
            goto set;
        }
        if (f->ch[0].count < 0)
            f->ch[0].count = -1;
        func_0002E8D8(f->ch[0].loop, ch, a2, a3);
        break;
    default:
        if (type >= 6) {
            sel = 1;
            type -= 6;
        }
    set:
    {
    register Dsp *g REGPIN("$3") = f;
    register int dd REGPIN("$2");
    register int t0 REGPIN("$4");
        time = node->x4;
        g->ch[0].filter.b = a3;
        g->ch[0].filter.a = a2;
        t0 = node[0].time;
        g->ch[0].filter.node.p = node;
        x = node->x;
        y = node->y;
        if (t0 != 0x7FFFFFFF && (dd = node[1].time) != 0x7FFFFFFF)
            dd = dd - t0;
        else
            dd = 0x7FFFFFFF;
        g->ch[0].filter.left = dd;
        func_0002E728(g, sel, time, type, x, y);
    }
        break;
    }
    if (intr)
        EIntr();
}

static int func_0002EA68(unsigned char *p)
{
    if (p[0] != 'E' || p[1] != 'Q' || p[2] != 'A' || p[3] != 'T')
        return -1;
    return *(int *)(p + 4);
}

static char *func_0002EAB8(char *p, int i)
{
    return p + (((int *)(p + 8))[i] / 4) * 4;
}

static void func_0002EAE0(void)
{
    int ch;
    int i;
    Chan *r;
    int type;
    float cx, cy;

    for (ch = 0; ch < 5; ch++) {
        Dsp *base;
        if (ch >= 4) base = &B_000E2368;
        else base = &B_000E251C[ch].dsp;
        r = base->ch;
        for (i = 0; i < 2; i++, r++) {
            if (r->active && r->flags) {
                type = r->iir0[0];
                if (r->flags & 4) {
                    r->flags &= ~4;
                    type = r->type;
                }
                cx = r->cx;
                if (r->flags & 1) {
                    float d = r->dx;
                    cx += d;
                    if ((d > 0.0f && r->tx < cx) || (d < 0.0f && cx < r->tx)) {
                        cx = r->tx;
                        r->flags &= ~1;
                    }
                }
                cy = r->cy;
                if (r->flags & 2) {
                    float d = r->dy;
                    cy += d;
                    if ((d >= 0.0f && r->ty <= cy) || (d < 0.0f && cy < r->ty)) {
                        cy = r->ty;
                        r->flags &= ~2;
                    }
                }
                IirParam(r->iir0, cx, cy, type);
                IirParam(r->iir1, cx, cy, type);
            }
            if (i == 0 && r->filter.node.p) {
                if (r->filter.left != 0x7FFFFFFF) {
                    r->filter.left -= 1000 / Sg2CtrlGetTickMode();
                    if (r->filter.left < 0) {
                        r->filter.node.p++;
                        func_0002E8D8(r->filter.node.p, ch, r->filter.a, r->filter.b);
                    }
                } else {
                    r->filter.node.p = 0;
                }
            }
        }
    }
}

static int func_0002ED18(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (B_000E2518[i].dsp.buf == 0)
            return i;
    }
    return -1;
}

/* Opens a free input stream on a sample buffer. Returns its number, -1 if none is free, -2 without memory. */
static int func_0002ED60(int buf, int len, int count, int vol, int opt, int c, int d, int period)
{
    int ch = func_0002ED18();
    Input *in;
    float *out;
    int s;

    if (ch == -1)
        return -1;
    in = &B_000E2518[ch];
    out = malloc(count * 4);
    in->dsp.out = out;
    if (out == 0)
        return -2;
    s = DIntr();
    in->flags = 2;
    in->opt = opt;
    in->c = c;
    in->d = d;
    in->period = period;
    in->mode = vol;
    in->loop = vol;
    Sg2ExPcmInputSetVol(ch, 100);
    Sg2ExPcmInputSetPan(ch, 0x40);
    Sg2ExPcmInputSetPhase(ch, 1, 1);
    in->dsp.buf = (short *)buf;
    in->dsp.len = len;
    in->dsp.pad = count;
    in->dsp.pos = 0;
    in->phase = 0;
    Sg2ExPcmInputAutoFilterInit(ch, 0);
    Sg2ExPcmInputAutoFilterInit(ch, 1);
    if (s)
        EIntr();
    return ch;
}

int Sg2ExPcmInputOpenDoubleBuffer(int a, int size, int c)
{
    return func_0002ED60(a, size, size / 2, c, 1, 0, 0, 0);
}

int Sg2ExPcmInputOpen(int channel, PcmInputConfig *config)
{
    int inputHalf = B_000E2370 / 2;
    int configHalf = config->size / 2;
    int width = (config->format || config->flags) ? 4 : 2;
    return func_0002ED60(channel, configHalf, inputHalf,
                        config->option, width, config->format, config->flags,
                        config->size);
}

void Sg2ExPcmInputClose(unsigned int ch)
{
    int s;
    if (ch < 4) {
        s = DIntr();
        Sg2ExPcmInputCtrl(ch, 2);
        free(B_000E2518[ch].dsp.out);
        B_000E2518[ch].dsp.buf = 0;
        B_000E2518[ch].dsp.out = 0;
        if (s) {
            EIntr();
            s = 0;
        }
    }
}

void Sg2ExPcmInputCtrl(unsigned int ch, unsigned int mode)
{
    int s;
    if (ch < 4 && (mode & 3) != 3) {
        s = DIntr();
        if (mode & 1) {
            B_000E2518[ch].dsp.pos = 0;
            B_000E2518[ch].phase = 0;
        }
        B_000E2518[ch].flags = mode;
        if (s) {
            EIntr();
            s = 0;
        }
    }
}

int Sg2ExPcmInputGetLipFrame(unsigned int ch)
{
    if (ch >= 4) {
        return -1;
    }
    return B_000E252C[ch].v;
}

int Sg2ExPcmInputGetRealPlayFrameCount(unsigned int ch)
{
    if (ch >= 4) {
        return -1;
    }
    return B_000E26E8[ch].v;
}

static void func_0002F0D8(unsigned int port)
{
    Input *p;
    int v, l, pan;
    unsigned short t;

    if (port < 4) {
        p = &B_000E2518[port];
        v = p->vol;
        l = v * p->volL;
        pan = p->pan;
        v = v * p->volR;
        t = pan_tbl[pan];
        p->outL = l * (t >> 8) / 127;
        p->outR = v * (t & 0xFF) / 127;
    }
}

void Sg2ExPcmInputSetVol(unsigned int i, int v)
{
    if (i < 4) {
        B_000E26C4[i].v = v;
        func_0002F0D8(i);
    }
}

void Sg2ExPcmInputSetPan(unsigned int i, int v)
{
    if (i < 4) {
        B_000E26D8[i].v = v;
        func_0002F0D8(i);
    }
}

void Sg2ExPcmInputSetPhase(unsigned int i, int a, int b)
{
    if (i < 4) {
        Input *p = &B_000E2518[i];
        p->volL = a;
        p->volR = b;
        func_0002F0D8(i);
    }
}

void Sg2ExPcmInputSetOutputMode(unsigned int ch, int mode)
{
    if (ch < 4) {
        *(int *)(B_000E26C0 + ch * 0x1D4) = mode;
    }
}

void Sg2ExPcmInputAutoFilterInit(unsigned int i, int filter)
{
    if (i < 4)
        func_0002E640(&B_000E251C[i].dsp, filter);
}

/* This function only matches through its own view of the table: the filter
 * block seen from the start of the DSP block, 0x30 into each channel. */
typedef struct {
    char pad0[0x30];
    Filter filter;
    char pad40[0xC4 - 0x40];
} FilterChan;

typedef struct {
    FilterChan ch[2];
    char pad188[0x1D4 - 0x188];
} FilterInput;

extern FilterInput B_000E251C_filterView[] asm("B_000E251C");

void Sg2ExPcmInputSetAutoFilterDirect(unsigned int port, int ch, int arg1, int arg2, float f0, float f1)
{
    FilterInput *in;
    int intr;

    if (port >= 4) {
        return;
    }
    in = &B_000E251C_filterView[port];
    intr = DIntr();
    (in->ch + ch)->filter.a = 0;
    /* The nested assignment gives the Original's order of the two address adds. */
    in->ch[ch].filter.node.i = (in->ch[ch].filter.b = -1) + 1;
    func_0002E728((Dsp *)in->ch, ch, arg1, arg2 != -1000 ? arg2 : 0, f0, f1);
    if (intr) {
        EIntr();
    }
}

int Sg2ExPcmInputSetAutoFilter(unsigned int channel, int filter, int index)
{
    int count;

    if (channel >= 4)
        return -2;
    count = func_0002EA68((unsigned char *)filter);
    if (count == -1)
        return count;
    if (!(index < count))
        return -2;
    func_0002E8D8((Node *)func_0002EAB8((char *)filter, index), channel, filter, index);
    return 0;
}

void Sg2ExPcmInputAutoFilterCtrl(unsigned int ch, int band, int on)
{
    if (ch < 4) {
        *(int *)(B_000E2530 + (band * 0xC4 + ch * 0x1D4)) = on;
    }
}

int Sg2ExPcmOutputOpen(int arg0, int arg1, int size)
{
    Output *p = &B_000E2360;
    int intr;

    if (p->dsp.out != 0) {
        return -1;
    }
    p->dsp.out = malloc(size / 2 * 4);
    if (p->dsp.out == 0) {
        return -2;
    }
    intr = DIntr();
    p->size = size;
    p->buf2 = (short *)arg0;
    p->dsp.buf = (short *)arg1;
    p->halfIndex = 0;
    p->dsp.len = size;
    p->dsp.pad = size;
    p->dsp.pos = 0;
    Sg2ExPcmOutputBufferClear();
    p->dsp.pos = 0;
    p->unk1AC = 0;
    Sg2ExPcmOutputAutoFilterInit(0);
    Sg2ExPcmOutputAutoFilterInit(1);
    p->outMode = 1;
    if (intr) {
        EIntr();
    }
    return 0;
}

int Sg2ExPcmOutputClose(void)
{
    void *p;
    int s = DIntr();
    Sg2ExPcmOutputCtrl(2);
    p = B_000E2360.dsp.out;
    B_000E2360.dsp.out = 0;
    if (s)
        EIntr();
    free(p);
    return 0;
}

int Sg2ExPcmOutputBufferClear(void)
{
    Output *p = &B_000E2360;
    int s;
    if (p->dsp.out != 0)
        return -1;
    s = DIntr();
    func_0002E498(p, p->dsp.len);
    if (s)
        EIntr();
    func_0002E5A0(p, p->dsp.len);
    p->dsp.pos = 0;
    return 0;
}

int Sg2ExPcmOutputSetVol(int channel, int volume)
{
    return Sg2StPcmSetVolume(channel, volume);
}

int Sg2ExPcmOutputSetEffect(int effect)
{
    return Sg2StPcmSetEffect(effect);
}

void Sg2ExPcmOutputSetOutputMode(int arg0)
{
    B_000E2360.outMode = arg0;
}

void Sg2ExPcmOutputCtrl(int mode)
{
    if ((mode & 3) == 3)
        return;
    if (mode & 1) {
        if (!(B_000E2360.mode & 1)) {
            B_000E2360.dsp.pos = 0;
            if (B_000E2360.buf2 != 0 && B_000E2360.dsp.out != 0)
                Sg2StPcmStart((int)B_000E2360.buf2, B_000E2360.size * 2);
        }
    }
    if (mode & 2)
        Sg2StPcmStop();
    B_000E2360.mode = mode;
}

int Sg2ExPcmOutputGetLipFrame(void)
{
    return B_000E2378;
}

void Sg2ExPcmOutputAutoFilterInit(int a)
{
    func_0002E640(&B_000E2368, a);
}

/*
 * The inline's parameter copy is pinned to $a0 and the filter pointer to $a1,
 * reproducing the original's `daddu $a0, $a1` copy.
 */
static inline void filterReset(Filter *f)
{
    register Filter *g REGPIN("$4") = f;
    ASM_BARRIER("" : "+r"(g));
    f->b = -1;
    g->node.p = 0;
}

/*
 * The empty "+r" asm on base after DIntr makes CSE forget that base is a symbol
 * constant, so base + foff keeps base first like the Original; the filter.a store is
 * then written offset-first. Its unused input t = ch * 3 (the first step of the multiply) delays the
 * asm by one tick so it doesn't push the -1 constant down in sched2.
 */
void Sg2ExPcmOutputSetAutoFilterDirect(int ch, int arg1, int arg2, float f0, float f1)
{
    Dsp *base = &B_000E2368;
    int intr = DIntr();

    {
        int t = ch * 3; int off; register int foff REGPIN("$4"); register Filter *fp REGPIN("$5");
        ASM_BARRIER("" : "+r"(base) : "r"(t)); off = ch * sizeof(Chan);
        foff = off + 0x30;
        fp = (Filter *)((char *)base + foff);
        ((Chan *)(off + (int)base + 0x14))->filter.a = 0;
        filterReset(fp);
    }
    if (intr) {
        EIntr();
    }
    func_0002E728(base, ch, arg1, arg2 != -1000 ? arg2 : 0, f0, f1);
}

int Sg2ExPcmOutputSetAutoFilter(int a, int b)
{
    int n = func_0002EA68((unsigned char *)a);
    if (n == -1)
        return n;
    if (!(b < n))
        return -2;
    func_0002E8D8((Node *)func_0002EAB8((char *)a, b), 5, a, b);
    return 0;
}

void Sg2ExPcmOutputAutoFilterCtrl(int ch, int on)
{
    B_000E237C[ch].active = on;
}

#ifdef TARGET_PC
int Sg2ExPcmCheckAutoFilterSeq(unsigned char *p)
#else
void Sg2ExPcmCheckAutoFilterSeq(void)
#endif
{
#ifdef TARGET_PC
    return ((int (*)(unsigned char *))func_0002EA68)(p);
#else
    ((void (*)())func_0002EA68)();
#endif
}

void Sg2ExPcmTickProc(void)
{
    int offset;
    int half;
    func_0002EAE0();
    if (!(B_000E2360.mode & 2)) {
        offset = Sg2StPcmIopTransOffset();
        half = B_000E2360.size / 2;
        if ((offset / 2) / half != B_000E2360.halfIndex) {
            func_0002E498(&B_000E2360, half);
            func_0002E5A0(&B_000E2360, half);
            B_000E2360.halfIndex = (B_000E2360.halfIndex + 1) % 2;
        }
    }
}

void Sg2ExPcmSetSignal(int arg0)
{
    B_000E2C68 = (void (*)(int, short *, short *, int))arg0;
}

int Sg2ExPcmInit(int reserved)
{
    Input *input;
    int i;

    Sg2StPcmInit(0);
    memset(&B_000E2360, 0, sizeof(Output));
    input = B_000E2518;
    for (i = 0; i < 4; ++i, input++) {
        input->flags = 2;
        input->opt = 0;
        input->dsp.ch[0].active = 0;
        input->dsp.ch[0].flags = 0;
        input->dsp.ch[0].filter.a = 0;
        input->dsp.ch[0].filter.node.p = 0;
        input->dsp.ch[1].active = 0;
        input->dsp.ch[1].flags = 0;
        input->dsp.ch[1].filter.a = 0;
        input->dsp.ch[1].filter.node.p = 0;
        input->dsp.buf = 0;
        input->dsp.len = 0;
        input->dsp.pos = 0;
    }
    Sg2ExPcmOutputCtrl(2);
    return 0;
}
