/* The KERNEL GS packet builder Source group (gsRegBegin .. gsBoxLine). */

#include "port.h"
#include "kernel/gspacket.h"

extern GsPacket *D_00040BF4;
extern int D_00040BF8; /* draw sprites in strips of 64 pixels */
extern Tail48 D_00040C00;
extern u64 *iosGetPacketPtrPath1(void);
extern void iosSetPacketPtrPath1(u64 *);
extern void iosDlChainTailCurrent(void *);
extern void iosFTOI4Vector(int *out, float *in);
/* Original reloads D_00040BF4 after every store: needs -fno-strict-aliasing (config/ee_cflags.json) */

static __inline__ void GSREG(EE_LONG reg, EE_LONG data)
{
    if (D_00040BF4->err == 0) {
        *D_00040BF4->cur++ = data;
        *D_00040BF4->cur++ = reg;
    }
}
#define RGBAQ(c) ((EE_LONG)(c)[0] | ((EE_LONG)(c)[1] << 8) | ((EE_LONG)(c)[2] << 16) | ((EE_LONG)(c)[3] << 24) | ((EE_LONG)0x3F800000 << 32))
#define XYZ(x, y) (((x) + 0x8000) | ((EE_LONG)((y) + 0x8000) << 16) | ((EE_LONG)-1 << 32))

u64 *gsRegBegin(void)
{
    D_00040BF4->err = 0;
    D_00040BF4->cur = iosGetPacketPtrPath1();
    if (D_00040BF4->cur == 0) {
        D_00040BF4->err = 1;
    } else {
        D_00040BF4->tag = D_00040BF4->cur;
        D_00040BF4->cur++;
    }
    if (D_00040BF4->err == 0) {
        D_00040BF4->head = D_00040BF4->cur;
        *D_00040BF4->cur++ = 0;
        if ((int)D_00040BF4->cur & 3)
            *D_00040BF4->cur++ = 0;
        D_00040BF4->data = D_00040BF4->cur;
        D_00040BF4->cur += 2;
    }
    return D_00040BF4->cur;
}

void gsRegEnd(void)
{
    if (D_00040BF4->err == 0) {
        D_00040BF4->size = ((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->data) >> 4;
        D_00040BF4->nloop = D_00040BF4->size - 1;
        if (D_00040BF4->nloop > 0) {
            *(s128 *)D_00040BF4->data = 0;
            ((GifTag *)D_00040BF4->data)->FLG = 0;
            ((GifTag *)D_00040BF4->data)->PRE = 0;
            ((GifTag *)D_00040BF4->data)->EOP = 1;
            ((GifTag *)D_00040BF4->data)->NREG = 1;
            ((GifTag *)D_00040BF4->data)->REGS0 = 0xE;
            ((GifTag *)D_00040BF4->data)->NLOOP = D_00040BF4->nloop;
            ((int *)D_00040BF4->data)[-1] = D_00040BF4->size | 0x50000000;
            ((int *)D_00040BF4->data)[-2] = 0x10000000;
        } else {
            D_00040BF4->cur = D_00040BF4->head;
        }
    }
    if (D_00040BF4->err != 0) {
        D_00040BF4->cur = 0;
        return;
    }
    D_00040BF4->qwc = (((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->tag) >> 4) - 1;
    if (D_00040BF4->qwc > 1) {
        *D_00040BF4->tag = D_00040BF4->qwc | 0x60000000;
        iosSetPacketPtrPath1(D_00040BF4->cur);
        iosDlChainTailCurrent(D_00040BF4->tag);
        D_00040BF4->cur = 0;
        return;
    }
    D_00040BF4->cur = 0;
}

u64 *gsRegEndWithPtr(void)
{
    if (D_00040BF4->err == 0) {
        D_00040BF4->size = ((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->data) >> 4;
        D_00040BF4->nloop = D_00040BF4->size - 1;
        if (D_00040BF4->nloop > 0) {
            *(s128 *)D_00040BF4->data = 0;
            ((GifTag *)D_00040BF4->data)->FLG = 0;
            ((GifTag *)D_00040BF4->data)->PRE = 0;
            ((GifTag *)D_00040BF4->data)->EOP = 1;
            ((GifTag *)D_00040BF4->data)->NREG = 1;
            ((GifTag *)D_00040BF4->data)->REGS0 = 0xE;
            ((GifTag *)D_00040BF4->data)->NLOOP = D_00040BF4->nloop;
            ((int *)D_00040BF4->data)[-1] = D_00040BF4->size | 0x50000000;
            ((int *)D_00040BF4->data)[-2] = 0x10000000;
        } else {
            D_00040BF4->cur = D_00040BF4->head;
        }
    }
    if (D_00040BF4->err != 0) {
        D_00040BF4->cur = 0;
        return 0;
    }
    D_00040BF4->qwc = (((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->tag) >> 4) - 1;
    if (D_00040BF4->qwc > 1) {
        *D_00040BF4->tag = D_00040BF4->qwc | 0x60000000;
        iosSetPacketPtrPath1(D_00040BF4->cur);
        iosDlChainTailCurrent(D_00040BF4->tag);
        D_00040BF4->cur = 0;
        return D_00040BF4->tag;
    }
    D_00040BF4->cur = 0;
    return 0;
}

void gsReglistBegin(void)
{
    D_00040BF4->err = 0;
    D_00040BF4->cur = iosGetPacketPtrPath1();
    if (D_00040BF4->cur == 0) {
        D_00040BF4->err = 1;
    } else {
        D_00040BF4->tag = D_00040BF4->cur;
        D_00040BF4->cur++;
    }
    if (D_00040BF4->err == 0) {
        D_00040BF4->head = D_00040BF4->cur;
        *D_00040BF4->cur++ = 0;
        if ((int)D_00040BF4->cur & 3)
            *D_00040BF4->cur++ = 0;
        D_00040BF4->data = D_00040BF4->cur;
        D_00040BF4->cur += 2;
    }
}

void gsReglistEnd(int prim)
{
    if (D_00040BF4->err == 0) {
        D_00040BF4->size = ((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->data) >> 4;
        D_00040BF4->nloop = (D_00040BF4->size - 1) / 3;
        if (D_00040BF4->nloop > 0) {
            *(s128 *)D_00040BF4->data = 0;
            ((GifTag *)D_00040BF4->data)->FLG = 0;
            ((GifTag *)D_00040BF4->data)->PRE = 1;
            ((GifTag *)D_00040BF4->data)->EOP = 1;
            ((GifTag *)D_00040BF4->data)->NREG = 3;
            ((GifTag *)D_00040BF4->data)->REGS0 = 2;
            ((GifTag *)D_00040BF4->data)->REGS1 = 1;
            ((GifTag *)D_00040BF4->data)->REGS2 = 4;
            ((GifTag *)D_00040BF4->data)->NLOOP = D_00040BF4->nloop * 3;
            ((GifTag *)D_00040BF4->data)->PRIM = prim;
        } else {
            D_00040BF4->cur = D_00040BF4->head;
        }
    }
    if (D_00040BF4->err != 0) {
        D_00040BF4->cur = 0;
        return;
    }
    D_00040BF4->qwc = (((unsigned int)D_00040BF4->cur - (unsigned int)D_00040BF4->tag) >> 4) - 1;
    if (D_00040BF4->qwc > 1) {
        *D_00040BF4->tag = D_00040BF4->qwc | 0x60000000;
        iosSetPacketPtrPath1(D_00040BF4->cur);
        iosDlChainTailCurrent(D_00040BF4->tag);
        D_00040BF4->cur = 0;
        return;
    }
    D_00040BF4->cur = 0;
}

void gsBox(float *rect, int *fill, int *line)
{
    union { int i[4]; EE_LONG l[2]; } v;

    gsRegBegin();
    iosFTOI4Vector(v.i, rect);
    GSREG(0, 0x4E);
    GSREG(1, RGBAQ(fill));
    GSREG(4, XYZ(v.i[0], v.i[1]));
    GSREG(4, XYZ(v.i[2], v.i[3]));
    GSREG(0, ((line[3] ^ 0x80) == 0) ? 0xCA : 0x4A);
    GSREG(1, RGBAQ(line));
    GSREG(4, XYZ(v.i[0], v.i[1]));
    GSREG(4, XYZ(v.i[0], v.i[3]));
    GSREG(4, XYZ(v.i[2], v.i[3]));
    GSREG(4, XYZ(v.i[2], v.i[1]));
    GSREG(4, XYZ(v.i[0], v.i[1]));
    gsRegEnd();
}

void gsBox2(float *rect, int *fill, int *line, int w)
{
    union { int i[4]; EE_LONG l[2]; } v;

    gsRegBegin();
    iosFTOI4Vector(v.i, rect);
    GSREG(0, 0x4E);
    GSREG(1, RGBAQ(fill));
    GSREG(4, XYZ(v.i[0], v.i[1]));
    GSREG(4, XYZ(v.i[2], v.i[3]));
    GSREG(0, ((line[3] ^ 0x80) == 0) ? 0xC9 : 0x49);
    GSREG(1, RGBAQ(line));
    GSREG(4, XYZ(v.i[0], v.i[1] - w));
    GSREG(4, XYZ(v.i[0], v.i[3] + w));
    GSREG(4, XYZ(v.i[0] - w, v.i[3]));
    GSREG(4, XYZ(v.i[2] + w, v.i[3]));
    GSREG(4, XYZ(v.i[2], v.i[3] + w));
    GSREG(4, XYZ(v.i[2], v.i[1] - w));
    GSREG(4, XYZ(v.i[2] + w, v.i[1]));
    GSREG(4, XYZ(v.i[0] - w, v.i[1]));
    gsRegEnd();
}

void gsBoxLine(float *rect, int *color, int w)
{
    union { int i[4]; EE_LONG l[2]; } v;
    EE_LONG prim, p2;
    register GsPacket *c REGPIN("$5");

    gsRegBegin();
    iosFTOI4Vector(v.i, rect);
    c = D_00040BF4;
    if (c->err == 0) {
        do { *c->cur++ = ((EE_LONG)0x80 << 32) | 0x44; } while (0);
        {
            EE_LONG r = 0x42;
            ASM_BARRIER("" : "+r"(r));
            *D_00040BF4->cur++ = r;
        }
        GSREG(0x47, 0x31001);
    }
    prim = (color[3] ^ 0x80) ? 0x49 : 9;
    if (color[3] == 0x80) {
        p2 = prim | 0x80;
    } else {
        p2 = prim;
    }
    GSREG(0, p2);
    GSREG(1, RGBAQ(color));
    GSREG(4, XYZ(v.i[0], v.i[1] - w));
    GSREG(4, XYZ(v.i[0], v.i[3] + w));
    GSREG(4, XYZ(v.i[0] - w, v.i[3]));
    GSREG(4, XYZ(v.i[2] + w, v.i[3]));
    GSREG(4, XYZ(v.i[2], v.i[3] + w));
    GSREG(4, XYZ(v.i[2], v.i[1] - w));
    GSREG(4, XYZ(v.i[2] + w, v.i[1]));
    GSREG(4, XYZ(v.i[0] - w, v.i[1]));
    GSREG(0x47, 0x5164D);
    gsRegEnd();
}

#define SPRITE_XYZ(x, y, z) (((x) + 0x8000) | ((u64)((y) + 0x8000) << 16) | ((u64)(z) << 32))

#define SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))

#define UV(u, v) (((u) + 8) | ((u64)((v) + 8) << 16))

void spriteNoTexFast(int x, int y, int w, int h, unsigned int z, int *rgba, int abe)
{
    int pw, ph, n, i, stripWidth, partialStrip;

    if (D_00040BF8 == 0) {
        GSREG(0, (abe << 6) | 6);
        GSREG(1, RGBAQ(rgba));
        GSREG(4, SPRITE_XYZ(x, y, z));
        GSREG(4, SPRITE_XYZ(x + w, y + h, z));
    } else {
        stripWidth = 64;
        pw = w >> 4;
        ph = h >> 4;
        partialStrip = (pw % stripWidth) != 0;
        GSREG(1, RGBAQ(rgba));
        GSREG(0, (abe << 6) | 6);
        n = (w >> 10) + partialStrip;
        for (i = 0; i < n; i++) {
            GSREG(0x40, SCISSOR(i * stripWidth, (i + 1) * stripWidth - 1, 0, ph - 1));
            GSREG(4, SPRITE_XYZ(x, y, z));
            GSREG(4, SPRITE_XYZ(x + w, y + h, z));
        }
        GSREG(0x40, SCISSOR(0, pw - 1, 0, ph - 1));
    }
}

/* The single-sprite block is written twice, for D_00040BF8 == 0 and for a sprite no
   wider than one strip; gcc cross-jumps the copies into one after register
   allocation, and the extra copy shapes the register priorities like the Original. */
void spriteTexFast(int x, int y, int w, int h, unsigned int z, SpriteUV *uv, int *rgba, int abe)
{
    int pw, ph, i, partialStrip, stripWidth;
    if (D_00040BF8 == 0) {
        GSREG(0, (abe << 6) | 0x116);
        GSREG(1, RGBAQ(rgba));
        GSREG(3, UV(uv->rect.u, uv->rect.v));
        GSREG(4, SPRITE_XYZ(x, y, z));
        GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
        GSREG(4, SPRITE_XYZ(x + w, y + h, z));
    } else {
        stripWidth = 64;
        pw = w >> 4;
        ph = h >> 4;
        partialStrip = (pw % stripWidth) != 0;
        if (pw <= stripWidth) {
            GSREG(0, (abe << 6) | 0x116);
            GSREG(1, RGBAQ(rgba));
            GSREG(3, UV(uv->rect.u, uv->rect.v));
            GSREG(4, SPRITE_XYZ(x, y, z));
            GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
            GSREG(4, SPRITE_XYZ(x + w, y + h, z));
        } else {
            GSREG(1, RGBAQ(rgba));
            GSREG(0, (abe << 6) | 0x116);
            for (i = 0; i < (w >> 10) + partialStrip; i++) {
                GSREG(0x40, SCISSOR(i * stripWidth, (i + 1) * stripWidth - 1, 0, ph - 1));
                GSREG(3, UV(uv->rect.u, uv->rect.v));
                GSREG(4, SPRITE_XYZ(x, y, z));
                GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
                GSREG(4, SPRITE_XYZ(x + w, y + h, z));
            }
            GSREG(0x40, SCISSOR(0, pw - 1, 0, ph - 1));
        }
    }
}

/* Appends a GS register write in A+D form (data, then register address). */
void gsReg(EE_LONG reg, EE_LONG data)
{
    GSREG(reg, data);
}

void *getSpriteDrawFirst(void)
{
    return &D_00040BF8;
}

void gsReglist(void)
{
}

void iosTransTex(void *src, int dbp, int w, int h, int psm)
{
    u64 *p;
    char *q;
    int qwc;
    u64 n;

    q = (char *)iosGetPacketPtrPath1();
    if (q == 0) {
        return;
    }
    p = (u64 *)q;
    ((GifTagQ *)&p[2])->q = 0;
    ((GifTagQ *)&p[2])->b.EOP = 1;
    ((GifTagQ *)&p[2])->b.NREG = 1;
    ((GifTagQ *)&p[2])->b.NLOOP = 4;
    ((GifTagQ *)&p[2])->b.REGS0 = 0xE;
    p[4] = ((u64)dbp << 32) | ((u64)(w >> 6) << 48) | ((u64)psm << 56);
    p[5] = 0x50;
    p[6] = 0;
    p[7] = 0x51;
    p[8] = (u64)w | ((u64)h << 32);
    p[9] = 0x52;
    p[10] = 0;
    p[11] = 0x53;
    n = ((GifTagQ *)&p[2])->b.NLOOP;
    p[0] = (n + 1) | 0x10000000;
    ((int *)p)[2] = 0;
    ((int *)p)[3] = ((int)n + 1) | 0x50000000;
    q += 0x60;

    switch (psm) {
    case 0:
        qwc = w * h * 4;
        break;
    case 1:
        qwc = w * h * 3;
        break;
    case 2:
    case 10:
        qwc = w * h * 2;
        break;
    case 0x13:
    case 0x1B:
        qwc = w * h;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        qwc = (w * h) >> 1;
        break;
    default:
        qwc = -1;
        break;
    }
    qwc >>= 4;

    *(u64 *)q = 0x10000001;
    q += 8;
    *(unsigned int *)q = 0x11000000;
    q += 4;
    *(unsigned int *)q = 0x50000001;
    q += 4;
    *(u64 *)q = (u64)qwc | 0x8000 | ((u64)2 << 58);
    q += 8;
    *(u64 *)q = 0;
    q += 8;
    *(u64 *)q = (qwc | 0x30000000) | ((u64)(unsigned int)src << 32);
    q += 8;
    *(unsigned int *)q = 0;
    q += 4;
    *(unsigned int *)q = qwc | 0x50000000;
    q += 4;
    *(Tail48 *)q = D_00040C00;
    iosSetPacketPtrPath1((u64 *)(q + 0x30));
    iosDlChainTailCurrent(p);
}

int getTWH(int n)
{
    int r = -1;
    int i;

    for (i = 0; i < 11; i++) {
        if (n <= 1 << i) {
            r = i;
            break;
        }
    }
    if (r <= 0) {
        r = 1;
    }
    return r;
}
