#include "port.h"
#include "manager/texture.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

typedef struct GEnv {
    VramPool *pool0;
    VramPool *pool1;
} GEnv;

/* Size of each pixel format: a texture takes w * h >> shift words. */
typedef struct TexFormat {
    int shift;
    int b;
    int c;
} TexFormat;

/* The GS packet that transfers one image to VRAM. */
typedef struct TransPkt {
    u64 tag;
    u32 vif[2];
    u64 giftag[2];
    u64 bitbltbuf;
    u64 bitbltbufAddr;
    u64 trxpos;
    u64 trxposAddr;
    u64 trxreg;
    u64 trxregAddr;
    u64 trxdir;
    u64 trxdirAddr;
    u64 tag1;
    u32 vif1[2];
    u64 imgtag[2];
    u64 ref;
    u32 vif2[2];
} TransPkt;

typedef struct TexInfo {
    char *data;
    void *clut;
    u32 psm;
    u32 cpsm;
    int shift;
    u32 mip;
    u32 w;
    u32 h;
    int cw;
    int ch;
    u32 tw;
    u32 th;
    u32 tbp[8];
    u32 tbw[8];
} TexInfo;

typedef struct TexTransWork {
    TexInfo info[2];
    u64 *dma;
    TexObj *obj[2];
    TexHdr *tex[2];
    int slot[2];
    int flags;
} TexTransWork;

typedef struct TexRect {
    int x0;
    int y0;
    int x1;
    int y1;
} __attribute__((aligned(16))) TexRect;

extern GEnv genv;
extern char rootPtn[];

/* Statics, under their placeholder names. */
extern int D_00136268;
extern float D_00136270;
extern TexNode *D_00136274;
extern TexFormat D_00136280[];
extern unsigned char D_0013653C[];
extern unsigned char B_00148A00[];
extern TexTransReq **B_00148A04; /* first request of each layer */
extern TexTransReq **B_00148A08; /* last request of each layer */
extern int B_00148A0C;           /* number of layers */

extern void *iosAllocPacketPtrPath1(int size);
extern void *iosMallocAlign(int heap, int size, int align);
extern void iosDlLockObj(TexObj *obj);
extern void iosDlChainTailCurrent(void *dma);
extern int iosDlGetLayer(void);
extern int iosDlGetWorkBufId(void);
extern float iosGetCosf(float angle);
extern float iosGetSinf(float angle);
extern void *iosgluGetCameraContext(void);
extern void isysObjWaitSema();
extern void isysObjSignalSema();
extern void isysInitGroup(void *group);
extern int isysAddGroupWithLinkParam(void *obj, void *group, int a2, int a3);
extern char *strchr(const char *s, int c);
extern void memprintf(const char *fmt, ...);
extern int strcmp(const char *a, const char *b);
extern void *memcpy(void *dst, void *src, int size);

static TexHdr *func_0002DBA8(TexObj *obj);
static void func_0002EC18(TexObj *obj, float speed);
static void func_00030388(void);

/* CLUT entries of each pixel format. */
static const int clutSize[60] = {
    [0x13] = 256, [0x14] = 16, [0x1B] = 256, [0x24] = 16, [0x2C] = 16,
};

/* A CLUT entry's place in the GS's CSM1 storage order: bits 3 and 4 swapped. */
static const unsigned char csm1Idx[256] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
    0x08, 0x09, 0x0A, 0x0B, 0x0C, 0x0D, 0x0E, 0x0F, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F,
    0x20, 0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
    0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F,
    0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57,
    0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x58, 0x59, 0x5A, 0x5B, 0x5C, 0x5D, 0x5E, 0x5F,
    0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x77,
    0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x78, 0x79, 0x7A, 0x7B, 0x7C, 0x7D, 0x7E, 0x7F,
    0x80, 0x81, 0x82, 0x83, 0x84, 0x85, 0x86, 0x87, 0x90, 0x91, 0x92, 0x93, 0x94, 0x95, 0x96, 0x97,
    0x88, 0x89, 0x8A, 0x8B, 0x8C, 0x8D, 0x8E, 0x8F, 0x98, 0x99, 0x9A, 0x9B, 0x9C, 0x9D, 0x9E, 0x9F,
    0xA0, 0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6, 0xA7, 0xB0, 0xB1, 0xB2, 0xB3, 0xB4, 0xB5, 0xB6, 0xB7,
    0xA8, 0xA9, 0xAA, 0xAB, 0xAC, 0xAD, 0xAE, 0xAF, 0xB8, 0xB9, 0xBA, 0xBB, 0xBC, 0xBD, 0xBE, 0xBF,
    0xC0, 0xC1, 0xC2, 0xC3, 0xC4, 0xC5, 0xC6, 0xC7, 0xD0, 0xD1, 0xD2, 0xD3, 0xD4, 0xD5, 0xD6, 0xD7,
    0xC8, 0xC9, 0xCA, 0xCB, 0xCC, 0xCD, 0xCE, 0xCF, 0xD8, 0xD9, 0xDA, 0xDB, 0xDC, 0xDD, 0xDE, 0xDF,
    0xE0, 0xE1, 0xE2, 0xE3, 0xE4, 0xE5, 0xE6, 0xE7, 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xF5, 0xF6, 0xF7,
    0xE8, 0xE9, 0xEA, 0xEB, 0xEC, 0xED, 0xEE, 0xEF, 0xF8, 0xF9, 0xFA, 0xFB, 0xFC, 0xFD, 0xFE, 0xFF,
};

#ifdef TARGET_PC
#define PREF(p) do { \
} while (0)
#else
#define PREF(p) __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(p))
#endif
#define GS_TEX0(tbp, tbw, psm, tw, th, tcc, tfx, cbp, cpsm, csm, csa, cld)              \
    ((u64)(tbp) | ((u64)(tbw) << 14) | ((u64)(psm) << 20) | ((u64)(tw) << 26) |         \
     ((u64)(th) << 30) | ((u64)(tcc) << 34) | ((u64)(tfx) << 35) | ((u64)(cbp) << 37) | \
     ((u64)(cpsm) << 51) | ((u64)(csm) << 55) | ((u64)(csa) << 56) | ((u64)(cld) << 61))
#define GS_TEX1(lcm, mxl, mmag, mmin, mtba, l, k)                               \
    ((u64)(lcm) | ((u64)(mxl) << 2) | ((u64)(mmag) << 5) | ((u64)(mmin) << 6) | \
     ((u64)(mtba) << 9) | ((u64)(l) << 19) | ((u64)(k) << 32))
#define GS_MIPTBP(tbp1, tbw1, tbp2, tbw2, tbp3, tbw3)                                \
    ((u64)(tbp1) | ((u64)(tbw1) << 14) | ((u64)(tbp2) << 20) | ((u64)(tbw2) << 34) | \
     ((u64)(tbp3) << 40) | ((u64)(tbw3) << 54))
#define GS_TEST(ate, atst, aref, afail, date, datm, zte, ztst)                     \
    ((u64)(ate) | ((u64)(atst) << 1) | ((u64)(aref) << 4) | ((u64)(afail) << 12) | \
     ((u64)(date) << 14) | ((u64)(datm) << 15) | ((u64)(zte) << 16) | ((u64)(ztst) << 17))
#define GS_BITBLTBUF(sbp, sbw, spsm, dbp, dbw, dpsm)                              \
    ((u64)(sbp) | ((u64)(sbw) << 16) | ((u64)(spsm) << 24) | ((u64)(dbp) << 32) | \
     ((u64)(dbw) << 48) | ((u64)(dpsm) << 56))

static inline int byteSize(int w, int h, int psm)
{
    return (w * h >> D_00136280[psm].shift) << 2;
}

static inline int tbpSize(int w, int h, int psm)
{
    int n = w * h >> (D_00136280[psm].shift + 6);

    return n < 1 ? 1 : n;
}

/* A texture's name follows its CLUT. */
static inline char *nameOf(TexHdr *tex)
{
    int off = 0;

    switch (tex->psm) {
    case 0x13:
    case 0x1B:
        off = 0x400;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        off = 0x40;
        break;
    }
    return (char *)tex + tex->clutOffset + off;
}

static inline TexObj *findByName(const char *name)
{
    TexNode *node = D_00136274;
    TexObj *result = 0;

    for (; node; node = node->next) {
        TexObj *obj = node->work->obj;

        if (strcmp(name, nameOf(obj->tex)) == 0) {
            result = obj;
            break;
        }
    }
    return result;
}

static inline void dmaTagSet(TexTransDma *dma)
{
    dma->dword[2] = 0x60000000;
    dma->dword[0] = 0x60000000;
}

static inline void dmaTagClearHigh(TexTransDma *dma, int i)
{
    dma->word[i + 1] = 0;
    dma->word[i] = 0;
}

static inline int texIsIdx(int psm)
{
    return psm == 19 || psm == 20;
}

static inline void texGetInfo(TexInfo *info, TexHdr *tex)
{
    int shift;
    TexWork *work = tex->work;

    info->data = (char *)tex + tex->dataOffset;
    info->clut = work->clut;
    info->psm = tex->psm;
    info->cpsm = tex->cpsm;
    info->tw = tex->tw;
    info->th = tex->th;
    info->w = 1 << tex->tw;
    info->h = 1 << tex->th;
    info->mip = tex->mip;
    shift = 6;
    switch (tex->psm) {
    case 2:
    case 10:
        shift = 7;
        info->cw = 0;
        info->ch = 0;
        break;
    case 19:
        shift = 8;
    case 27:
        info->ch = info->cw = 16;
        break;
    case 20:
        shift = 9;
    case 36:
    case 44:
        info->cw = 8;
        info->ch = 2;
        break;
    default:
        info->cw = 0;
        info->ch = 0;
        break;
    }
    info->shift = shift;
}

static inline int texVramAlloc(TexInfo *info, TexHdr *tex)
{
    TexWork *work = tex->work;

    switch (info->psm) {
    case 19:
    case 20:
    case 27:
    case 36:
    case 44:
        work->clutBlock = vramAlloc(genv.pool1, info->cpsm, info->cw, info->ch, 1);
        if (work->clutBlock == 0)
            return -1;
        work->texBlock = vramAlloc(genv.pool0, info->psm, info->w, info->h, info->mip);
        if (work->texBlock == 0)
            return -1;
        break;
    default:
        work->texBlock = vramAlloc(genv.pool0, info->psm, info->w, info->h, info->mip);
        if (work->texBlock == 0)
            return -1;
        break;
    }
    return 0;
}

static inline int texAlloc(TexTransWork *w, int i)
{
    TexHdr *tex = w->tex[i];
    int slot = w->slot[i];
    TexWork *work = tex->work;

    if (w->flags & 2) {
        work->pkt[1] = 0;
        work->pkt[0] = 0;
    }
    if (work->pkt[0] == 0 && work->pkt[1] == 0) {
        int r = texVramAlloc(&w->info[i], tex);
        return r == -1 ? 3 : 0;
    }
    return work->pkt[slot] == 0 ? 1 : 2;
}

static inline TexRect texMakeRect(int x0, int y0, int x1, int y1)
{
    TexRect r;

    r.x0 = x0;
    r.y0 = y0;
    r.x1 = x1;
    r.y1 = y1;
    return r;
}

static inline void texSetTrans(TransPkt *p, int tbp, int w, int h, int psm, char *addr)
{
    u32 direct = 0x50000000;
    int qwc = byteSize(w, h, psm) >> 4;

    p->tag = 0x10000005;
    p->vif[0] = 0x11000000;
    p->vif[1] = 0x50000005;
    p->giftag[0] = 0x1000000000008004;
    p->giftag[1] = 0xE;
    p->bitbltbuf = GS_BITBLTBUF(0, 0, 0, tbp, w >> 6, psm);
    p->bitbltbufAddr = 0x50;
    p->trxpos = 0;
    p->trxposAddr = 0x51;
    p->trxreg = w | ((u64)h << 32);
    p->trxregAddr = 0x52;
    p->trxdir = 0;
    p->trxdirAddr = 0x53;
    p->tag1 = 0x10000001;
    p->vif1[0] = 0;
    p->vif1[1] = 0x50000001;
    p->imgtag[0] = qwc | 0x8000 | 0x0800000000000000;
    p->imgtag[1] = 0;
    p->ref = (u64)(qwc | 0x30000000) | ((u64)(u32)addr << 32);
    p->vif2[0] = 0;
    p->vif2[1] = qwc | direct;
}

static inline void texTransBuild(TexTransWork *w, int i, int res, TexRect *rect, u32 id)
{
    TexHdr *tex = w->tex[i];
    int slot = w->slot[i];
    TexWork *work = tex->work;
    u64 *dma = w->dma;
    TexInfo *info = &w->info[i];

    dma += i * 2;
    switch (res) {
    case 0: {
        TransPkt *p;
        TransPkt *q;
        TexPkt *t;
        TexParam *prm;
        u32 lv;
        u32 tw;
        u32 th;
        u32 tbp;
        char *addr;
        u64 tex0;
        TexWork *tw2;
        TexWork *tw3;

        p = iosAllocPacketPtrPath1((tex->mip + texIsIdx(tex->psm)) * 0x90 + 0x100);
        PREF(p);
        q = p;
        tw2 = tex->work;
        if (tw2->clutBlock != 0) {
            texSetTrans(q++, tw2->clutBlock->span.info.attr.b.base, info->cw, info->ch, info->cpsm,
                        info->clut);
        }
        tbp = tw2->texBlock->span.info.attr.b.base;
        tw = info->w;
        th = info->h;
        addr = info->data;
        for (lv = 0; lv < info->mip; lv++) {
            int size = (tw * th >> (info->shift - 6)) * 4;

            if ((tex->flags >> lv) & 1) {
                switch (info->psm) {
                default:
                    texSetTrans(q++, tbp, tw, th, info->psm, addr);
                    break;
                case 19:
                    texSetTrans(q++, tbp, tw >> 1, th >> 1, 0, addr);
                    break;
                case 20:
                    texSetTrans(q++, tbp, tw >> 1, th >> 2, 0, addr);
                    break;
                }
            } else {
                texSetTrans(q++, tbp, tw, th, info->psm, addr);
            }
            info->tbp[lv] = tbp;
            info->tbw[lv] = (tw >> 6) ? (tw >> 6) : 1;
            tbp += tbpSize(tw, th, info->psm);
            addr += size;
            tw >>= 1;
            th >>= 1;
        }
        work->pkt[slot] = (TexPkt *)q;
        tw3 = tex->work;
        t = tw3->pkt[slot];
        t->tag = 0x6000000C;
        t->vif[0] = 0x10000000;
        t->vif[1] = 0;
        t->vif[2] = 0;
        t->vif[3] = 0x30000000;
        t->row[0] = rect->x0;
        t->row[1] = rect->y0;
        t->row[2] = rect->x1;
        t->row[3] = rect->y1;
        t->vif2[0] = 0;
        t->vif2[1] = 0x50000007;
        t->giftag[0] = 0x1000000000008006;
        t->giftag[1] = 0xE;
        t->texflush = 1;
        t->texflushAddr = 0x3F;
        t->tex0Addr = slot ? 7 : 6;
        prm = &tex->param;
        switch (tex->psm) {
        case 0:
        case 1:
        case 2:
        case 10:
            tex0 = GS_TEX0(info->tbp[0], info->tbw[0], info->psm, info->tw, info->th, 1, prm->tfx,
                           0, 0, 0, 0, 0);
            t->tex0b = tex0;
            t->tex0 = tex0;
            break;
        case 19:
        case 20:
        case 27:
        case 36:
        case 44:
            tex0 = GS_TEX0(info->tbp[0], info->tbw[0], info->psm, info->tw, info->th, 1, prm->tfx,
                           tw3->clutBlock->span.info.attr.b.base, 0, 0, 0, 1);
            t->tex0b = tex0;
            t->tex0 = tex0;
            break;
        }
        t->tex1Addr = slot ? 0x15 : 0x14;
        t->tex1 =
            GS_TEX1(0, info->mip - 1, prm->mmag, prm->mmin, 0, prm->l, (int)(prm->k * D_00136270));
        t->miptbp1Addr = slot ? 0x35 : 0x34;
        if (info->mip >= 2)
            t->miptbp1 = GS_MIPTBP(info->tbp[1], info->tbw[1], info->tbp[2], info->tbw[2],
                                   info->tbp[3], info->tbw[3]);
        else
            t->miptbp1 = 0;
        t->miptbp2Addr = slot ? 0x37 : 0x36;
        if (info->mip >= 5)
            t->miptbp2 = GS_MIPTBP(info->tbp[4], info->tbw[4], info->tbp[5], info->tbw[5],
                                   info->tbp[6], info->tbw[6]);
        else
            t->miptbp2 = 0;
        t->testAddr = slot ? 0x48 : 0x47;
        t->test = GS_TEST(1, prm->atst, prm->aref, prm->afail, 0, 0, 1, prm->ztst ? 1 : 2);
        t->vif3[0] = 0x01000101;
        t->vif3[1] = slot ? 0x6C0203F6 : 0x6C0203F4;
        t->giftag2[0] = 0x1000000000008001;
        t->giftag2[1] = 0xE;
        t->tex0bAddr = slot ? 7 : 6;
        t->pad[0] = 0;
        t->pad[1] = 0;
        *dma = ((u64)(u32)p << 32) | id;
        break;
    }
    case 1: {
        TexPkt *t = iosAllocPacketPtrPath1(sizeof(TexPkt));
        TexPkt *src = work->pkt[slot ? 0 : 1];

        PREF(t);
        *t = *src;
        t->tex0Addr = slot ? 7 : 6;
        t->tex1Addr = slot ? 0x15 : 0x14;
        t->miptbp1Addr = slot ? 0x35 : 0x34;
        t->miptbp2Addr = slot ? 0x37 : 0x36;
        t->testAddr = slot ? 0x48 : 0x47;
        t->vif3[1] = slot ? 0x6C0203F6 : 0x6C0203F4;
        t->tex0bAddr = slot ? 7 : 6;
        work->pkt[slot] = t;
        *dma = ((u64)(u32)t << 32) | id;
        break;
    }
    case 2:
        *dma = ((u64)(u32)work->pkt[slot] << 32) | id;
        break;
    }
    work->ref--;
}

static inline void texFreeCheck(TexTransWork *w, int i)
{
    TexWork *work = w->tex[i]->work;

    if (work->ref == 0) {
        if (work->clutBlock != 0) {
            vramFree(work->clutBlock);
            work->clutBlock = 0;
        }
        if (work->texBlock != 0) {
            vramFree(work->texBlock);
            work->texBlock = 0;
        }
    }
}

typedef struct TexRes {
    int res[2];
} TexRes;

typedef union TexLocals {
    struct {
        TexRes res;
        TexRect rect;
        TexRect tmp;
    } m;
    struct {
        TexRect rect;
        TexRect tmp;
    } s;
} TexLocals;

static inline int texAllocRetry(TexTransWork *w, int i)
{
    int res;

    do {
        res = texAlloc(w, i);
        if (res == 3) {
            vramReset();
            func_00030388();
        }
    } while (res == 3);
    return res;
}

void texTransResolve(void)
{
    TexLocals lv;
    TexHdr *tex;
    TexTransReq *req;
    int layer;
    TexTransWork *w;

    if (0) /* compiled out, but the Original keeps the string */
        memprintf("_DEBUG_TEX_ not define");
    w = iosAllocPacketPtrPath1(0x100);
    isysObjWaitSema();
    for (layer = 0; layer < B_00148A0C; layer++) {
        for (req = B_00148A04[layer]; req != 0; req = req->next) {
            PREF(req);
            switch ((u32)req->type) {
            case 1:
                req->dma->dword[0] = 0x60000000;
                dmaTagClearHigh(req->dma, 2);
                req->dma->dword[2] = 0;
                dmaTagClearHigh(req->dma, 6);
                genv.pool0->used = req->arg;
                vramReset();
                func_00030388();
                break;
            case 0:
                if (req->obj[0] != 0 && req->obj[1] != 0) {
                    w->dma = (u64 *)req->dma;
                    w->obj[0] = req->obj[0];
                    w->obj[1] = req->obj[1];
                    w->tex[0] = req->obj[0]->tex;
                    w->tex[1] = req->obj[1]->tex;
                    w->slot[0] = 0;
                    w->slot[1] = 1;
                    w->flags = req->param;
                    lv.m.res = (TexRes){{3, 3}};
                    texGetInfo(&w->info[0], w->tex[0]);
                    texGetInfo(&w->info[1], w->tex[1]);
                    while (1) {
                        lv.m.res.res[0] = texAlloc(w, 0);
                        if (lv.m.res.res[0] != 3) {
                            lv.m.res.res[1] = texAlloc(w, 1);
                            if (lv.m.res.res[1] != 3)
                                break;
                        }
                        vramReset();
                        func_00030388();
                        continue;
                    }
                    {
                        TexWork *a = w->tex[0]->work;
                        TexWork *b = w->tex[1]->work;

                        lv.m.tmp.x0 = a->u;
                        lv.m.tmp.y0 = a->v;
                        lv.m.tmp.x1 = b->u;
                        lv.m.tmp.y1 = b->v;
                        lv.m.rect = lv.m.tmp;
                    }
                    texTransBuild(w, 0, lv.m.res.res[0], &lv.m.rect, 0x50000000);
                    texTransBuild(w, 1, lv.m.res.res[1], &lv.m.rect, 0x20000000);
                    texFreeCheck(w, 0);
                    texFreeCheck(w, 1);
                } else if (req->obj[0] != 0) {
                    w->dma = (u64 *)req->dma;
                    w->obj[0] = req->obj[0];
                    w->obj[1] = 0;
                    w->tex[0] = req->obj[0]->tex;
                    w->tex[1] = 0;
                    w->slot[0] = 0;
                    w->flags = req->param;
                    {
                        int res;
                        TexWork *work;

                        texGetInfo(&w->info[0], w->tex[0]);
                        res = texAllocRetry(w, 0);
                        tex = w->tex[0];
                        work = tex->work;
                        lv.s.tmp.x0 = work->u;
                        lv.s.tmp.y0 = work->v;
                        lv.s.tmp.x1 = 0;
                        lv.s.tmp.y1 = 0;
                        lv.s.rect = lv.s.tmp;
                        texTransBuild(w, 0, res, &lv.s.rect, 0x20000000);
                        texFreeCheck(w, 0);
                    }
                } else if (req->obj[1] != 0) {
                    w->dma = (u64 *)req->dma;
                    w->obj[0] = req->obj[1];
                    w->obj[1] = 0;
                    w->tex[0] = req->obj[1]->tex;
                    w->tex[1] = 0;
                    w->slot[0] = 1;
                    w->flags = req->param;
                    {
                        int res;
                        TexWork *work;

                        texGetInfo(&w->info[0], w->tex[0]);
                        res = texAllocRetry(w, 0);
                        tex = w->tex[0];
                        work = tex->work;
                        lv.s.tmp.x0 = work->u;
                        lv.s.tmp.y0 = work->v;
                        lv.s.tmp.x1 = 0;
                        lv.s.tmp.y1 = 0;
                        lv.s.rect = lv.s.tmp;
                        texTransBuild(w, 0, res, &lv.s.rect, 0x20000000);
                        texFreeCheck(w, 0);
                    }
                }
                break;
            case 2:
                break;
            }
        }
    }
    isysObjSignalSema();
}

/* Allocates a texture's work block and its CLUT copies, and drops the extension from its name. */
static TexHdr *func_0002DBA8(TexObj *obj)
{
    TexHdr *tex = obj->tex;
    TexWork *work;
    int i;

    if (strchr(nameOf(obj->tex), '.') != 0)
        *strchr(nameOf(obj->tex), '.') = 0;
    work = iosMallocAlign(obj->heap, sizeof(TexWork), 0x10);
    work->obj = obj;
    work->pkt[1] = 0;
    work->pkt[0] = 0;
    work->clutBlock = 0;
    work->texBlock = 0;
    work->pad20 = 0;
    work->ref = 0;
    work->v = 0;
    work->u = 0;
    work->dv = 0;
    work->du = 0;
    work->clutScroll = 0;
    work->clutTimer = 0;
    switch (tex->psm) {
    case 0x13:
    case 0x1B:
        work->clutSrc = iosMallocAlign(obj->heap, 0x400, 0x10);
        memcpy(work->clutSrc, (char *)tex + tex->clutOffset, 0x400);
        for (i = 0; i < 2; i++) {
            Rgba *clut = iosMallocAlign(obj->heap, 0x400, 0x10);

            work->clutBuf[i] = clut;
            memcpy(clut, (char *)tex + tex->clutOffset, 0x400);
        }
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        work->clutSrc = iosMallocAlign(obj->heap, 0x40, 0x10);
        memcpy(work->clutSrc, (char *)tex + tex->clutOffset, 0x40);
        for (i = 0; i < 2; i++) {
            Rgba *clut = iosMallocAlign(obj->heap, 0x40, 0x10);

            work->clutBuf[i] = clut;
            memcpy(clut, (char *)tex + tex->clutOffset, 0x40);
        }
        break;
    default:
        for (i = 0; i < 2; i++)
            work->clutBuf[i] = 0;
        break;
    }
    work->clut = work->clutSrc;
    tex->work = work;
    return tex;
}

/* Moves the CLUT by its scroll speed. Returns 1 when a one-shot scroll has reached its end. */
static inline int clutScroll(TexHdr *tex, TexParam *prm, TexWork *work, int speed, int once)
{
    Rgba *dest;
    Rgba *src;
    int lo;
    int hi;
    int range;
    float t;
    int i;

    if (clutSize[tex->psm] == 0 || prm->clut.step == 0 || speed == 0) {
        return 0;
    }
    dest = work->clutBuf[iosDlGetWorkBufId()];
    src = work->clutSrc;
    if (prm->clut.start >= clutSize[tex->psm]) {
        prm->clut.start = clutSize[tex->psm] - 1;
    }
    if (prm->clut.end >= clutSize[tex->psm]) {
        prm->clut.end = clutSize[tex->psm] - 1;
    }
    if (prm->clut.end < prm->clut.start) {
        lo = prm->clut.end;
        hi = prm->clut.start;
    } else {
        lo = prm->clut.start;
        hi = prm->clut.end;
    }
    range = hi - lo + 1;
    work->clutTimer += speed;
    if (prm->clut.period == 0 || prm->clut.period < work->clutTimer) {
        work->clutTimer -= prm->clut.period;
        t = 0.0f;
        work->clutScroll += prm->clut.step;
        if (once) {
            if (work->clutScroll < 0 || work->clutScroll >= range) {
                return 1;
            }
        }
    } else {
        t = (float)work->clutTimer / (float)prm->clut.period;
    }
    for (i = 0; i < clutSize[tex->psm]; i++) {
        if (lo <= i && i <= hi) {
            if (prm->clut.interpolate) {
                int a = i + work->clutScroll;
                int b = a + prm->clut.step;
                Rgba *s0;
                Rgba *s1;
                Rgba *d;

                while (a < lo) {
                    a += range;
                }
                while (hi < a) {
                    a -= range;
                }
                while (b < lo) {
                    b += range;
                }
                while (hi < b) {
                    b -= range;
                }
                if ((tex->psm) == 0x13 || (tex->psm) == 0x1B) {
                    s0 = &src[csm1Idx[a]];
                    s1 = &src[csm1Idx[b]];
                    d = &dest[csm1Idx[i]];
                } else {
                    s0 = &src[a];
                    s1 = &src[b];
                    d = &dest[i];
                }
                d->r = s0->r + (int)((s1->r - s0->r) * t);
                d->g = s0->g + (int)((s1->g - s0->g) * t);
                d->b = s0->b + (int)((s1->b - s0->b) * t);
                d->a = s0->a + (int)((s1->a - s0->a) * t);
            } else {
                int a = i + work->clutScroll;
                Rgba *s0;
                Rgba *d;

                while (a < lo) {
                    a += range;
                }
                while (hi < a) {
                    a -= range;
                }
                if ((tex->psm) == 0x13 || (tex->psm) == 0x1B) {
                    d = &dest[csm1Idx[i]];
                    s0 = &src[csm1Idx[a]];
                } else {
                    d = &dest[i];
                    s0 = &src[a];
                }
                *d = *s0;
            }
        } else {
            *(int *)&dest[i] = *(int *)&src[i];
        }
    }
    while (work->clutScroll < 0) {
        work->clutScroll += range;
    }
    while (work->clutScroll >= range) {
        work->clutScroll -= range;
    }
    work->clut = dest;
    return 0;
}

int texClutScrollOne(void *unused, TexHdr *tex, TexParam *prm, TexWork *work, int speed, int once)
{
    return clutScroll(tex, prm, work, speed, once);
}

/* Sets the UV offsets for a time in the texture's animation. */
static inline void scrollUV(TexParam *prm, TexWork *work, float phase)
{
    float theta;
    float period;

    theta = 2.0f * phase * 3.14159251f;
    if (prm->uBase) {
        unsigned short base = prm->uBase;
        if (prm->uAmp && prm->uAmpPeriod != 0.0f) {
            base += (unsigned int)(prm->uAmp * iosGetCosf(theta / (prm->uAmpPeriod * 30.0f)));
        }
        period = prm->uPeriod * 30.0f;
        if (prm->uPeriodAmp != 0.0f && prm->uPeriodPeriod != 0.0f) {
            period += prm->uPeriodAmp * iosGetCosf(theta / (prm->uPeriodPeriod * 30.0f));
        }
        work->u = (unsigned int)(iosGetCosf(theta / period) * base + base) & 0xFFF;
    } else {
        work->u = 0;
    }
    if (prm->vBase) {
        unsigned short base = prm->vBase;
        if (prm->vAmp && prm->vAmpPeriod != 0.0f) {
            base += (unsigned int)(prm->vAmp * iosGetSinf(theta / (prm->vAmpPeriod * 30.0f)));
        }
        period = prm->vPeriod * 30.0f;
        if (prm->vPeriodAmp != 0.0f && prm->vPeriodPeriod != 0.0f) {
            period += prm->vPeriodAmp * iosGetSinf(theta / (prm->vPeriodPeriod * 30.0f));
        }
        work->v = (unsigned int)(iosGetSinf(theta / period) * base + base) & 0xFFF;
    } else {
        work->v = 0;
    }
    if (prm->uSpeed) {
        work->du = (unsigned int)(prm->uSpeed * phase) & 0xFFF;
        work->u = (work->u + work->du) & 0xFFF;
    }
    if (prm->vSpeed) {
        work->dv = (unsigned int)(prm->vSpeed * phase) & 0xFFF;
        work->v = (work->v + work->dv) & 0xFFF;
    }
}

/* Animates a texture from the given frame, and returns the new frame. */
float texAnimationOne(TexObj *obj, float frame, float speed)
{
    if (speed != 0.0f) {
        int prev = frame;
        TexHdr *tex = obj->tex;
        TexParam *prm = &tex->param;
        TexWork *work = tex->work;
        float phase;
        int steps;

        frame += speed * 30.0f;
        phase = (frame + prm->start) * prm->rate;
        steps = (int)frame - prev;
        scrollUV(prm, work, phase);
        clutScroll(tex, prm, work, steps, 0);
    }
    return frame;
}

/* The same, from the frame kept in the texture. */
static void func_0002EC18(TexObj *obj, float speed)
{
    if (speed != 0.0f) {
        TexHdr *tex = obj->tex;
        TexParam *prm = &tex->param;
        TexWork *work = tex->work;
        float prev = prm->frame;
        float frame = prev + speed * 30.0f;
        float phase;
        int steps;

        prm->frame = frame;
        phase = (frame + prm->start) * prm->rate;
        steps = (int)frame - (int)prev;
        scrollUV(prm, work, phase);
        clutScroll(tex, prm, work, steps, 0);
    }
}

void texInit(int layers)
{
    char *camera;
    int i;
    TexNode *node;

    B_00148A0C = layers;
    isysInitGroup(B_00148A00);
    B_00148A04 = iosMallocAlign((int)rootPtn, B_00148A0C * 4, 0x10);
    B_00148A08 = iosMallocAlign((int)rootPtn, B_00148A0C * 4, 0x10);
    camera = iosgluGetCameraContext();
    if (camera)
        D_00136270 = *(float *)(camera + 0xC) / 500.0f;
    for (i = 0; i < B_00148A0C; ++i)
        B_00148A04[i] = B_00148A08[i] = 0;
    vramReset();
    for (node = D_00136274; node; node = node->next) {
        TexWork *work = node->work->obj->tex->work;

        work->pkt[1] = 0;
        work->pkt[0] = 0;
        work->clutBlock = 0;
        work->texBlock = 0;
    }
    D_00136268 = 1;
}

static inline void scaleClutAlpha(TexObj *obj, float scale)
{
    TexHdr *tex = obj->tex;
    int count = 0;
    Rgba *dest = tex->work->clutSrc;
    Rgba *src = (Rgba *)((char *)tex + tex->clutOffset);
    int i;

    switch (tex->psm) {
    case 0x13:
    case 0x1B:
        count = 0x100;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        count = 0x10;
        break;
    }
    if (count) {
        for (i = 0; i < count; i++) {
            int alpha = src[i].a * scale;

            dest[i].a = alpha >= 0x100 ? 0xFF : (alpha < 0 ? 0 : alpha);
        }
    }
}

void texScaleClutAlphaByName(const char *name, float scale)
{
    TexObj *obj = findByName(name);

    if (obj)
        scaleClutAlpha(obj, scale);
}

typedef struct IColor {
    int r, g, b, a;
} IColor __attribute__((aligned(8)));

static inline IColor scaleColor(Rgba *c, float *s)
{
    IColor r;
    /* Pinning the source pointer to $a0 gives the Original's register allocation. */
    register Rgba *cc REGPIN("$4") = c;

    r.r = cc->r * s[0];
    r.g = cc->g * s[1];
    r.b = cc->b * s[2];
    r.a = cc->a * s[3];
    return r;
}

#define CLAMP(x) ((x) < 0x100 ? ((x) < 0 ? 0 : (x)) : 0xFF)

void texScaleClut(TexObj *obj, float *scale)
{
    TexHdr *tex = obj->tex;
    int count = 0;
    Rgba *dest = tex->work->clutSrc;
    Rgba *src = (Rgba *)((char *)tex + tex->clutOffset);
    int i;

    switch (tex->psm) {
    case 0x13:
    case 0x1B:
        count = 0x100;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        count = 0x10;
        break;
    }
    if (count) {
        for (i = 0; i < count; i++) {
            IColor c = scaleColor(&src[i], scale);

            dest[i].r = CLAMP(c.r);
            dest[i].g = CLAMP(c.g);
            dest[i].b = CLAMP(c.b);
            dest[i].a = CLAMP(c.a);
        }
    }
}

char *texName(TexObj *obj)
{
    return nameOf(obj->tex);
}

char *texNameRes(TexHdr *tex)
{
    return nameOf(tex);
}

/* Index of a CLUT entry in the GS's CSM1 storage order. */
int texGetCSM1Idx(int index)
{
    return csm1Idx[index];
}

int texGetTexByteSize(int width, int height, int psm)
{
    return byteSize(width, height, psm);
}

int texGetTexTBPSize(int width, int height, int psm)
{
    return tbpSize(width, height, psm);
}

void texGetSize(TexObj *obj, int *width, int *height)
{
    TexHdr *tex = obj->tex;

    if (tex != NULL) {
        if (tex->magic == 0x324F544E) { /* "NTO2" */
            *width = 1 << tex->tw;
            *height = 1 << tex->th;
        }
    } else {
        *height = 0;
        *width = 0;
    }
}

static inline void allocDma(TexTransReq *req)
{
    req->dma = iosAllocPacketPtrPath1(sizeof(TexTransDma));
    PREF(req->dma);
    dmaTagSet(req->dma);
    dmaTagClearHigh(req->dma, 2);
    dmaTagClearHigh(req->dma, 6);
}

/* Adds a request to the current layer's list. */
static inline void appendReq(TexTransReq *req)
{
    int layer = iosDlGetLayer();

    req->next = 0;
    if (B_00148A04[layer] == 0)
        B_00148A04[layer] = req;
    if (B_00148A08[layer] != 0)
        B_00148A08[layer]->next = req;
    B_00148A08[layer] = req;
}

void texTransRequest(TexObj *obj, int param, int slot)
{
    TexTransReq *req;

    iosDlLockObj(obj);
    req = iosAllocPacketPtrPath1(sizeof(TexTransReq));
    PREF(req);
    req->type = TEX_REQ_TRANS;
    req->arg = 0;
    req->obj[slot] = obj;
    req->obj[slot ? 0 : 1] = 0;
    allocDma(req);
    req->param = param;
    iosDlChainTailCurrent(req->dma);
    obj->tex->work->ref++;
    appendReq(req);
}

void texTransRequestMulti(TexObj *obj0, TexObj *obj1, int param)
{
    TexTransReq *req;

    if (obj0 == 0 || obj1 == 0)
        return;
    iosDlLockObj(obj0);
    iosDlLockObj(obj1);
    req = iosAllocPacketPtrPath1(sizeof(TexTransReq));
    PREF(req);
    req->type = TEX_REQ_TRANS;
    req->arg = 0;
    req->obj[0] = obj0;
    req->obj[1] = obj1;
    allocDma(req);
    req->param = param;
    iosDlChainTailCurrent(req->dma);
    obj0->tex->work->ref++;
    obj1->tex->work->ref++;
    appendReq(req);
}

void texResetVRAMRequest(int arg)
{
    TexTransReq *req;

    req = iosAllocPacketPtrPath1(sizeof(TexTransReq));
    PREF(req);
    req->type = TEX_REQ_RESET_VRAM;
    req->arg = arg;
    req->obj[0] = req->obj[1] = 0;
    allocDma(req);
    iosDlChainTailCurrent(req->dma);
    appendReq(req);
}

void *texGetTextureModuleGroup(void)
{
    return B_00148A00;
}

/* Heap space a texture needs for its work block and CLUT copies. */
int texGetWorkSize(TexHdr *tex)
{
    int size;

    if (tex == 0)
        return 0;
    switch (tex->psm) {
    case 0x13:
    case 0x1B:
        size = 0x400;
        break;
    case 0x14:
    case 0x24:
    case 0x2C:
        size = 0x40;
        break;
    case 0x15 ... 0x1A:
    case 0x1C ... 0x23:
    case 0x25 ... 0x2B:
        size = 0;
        break;
    default:
        size = 0;
        break;
    }
    return size * 3 + 0x118;
}

void texInitialize(TexObj *obj, TexLoadReq *req)
{
    TexWork *work;
    TexNode *node;
    TexNode *next;

    func_0002DBA8(obj);
    work = obj->tex->work;
    work->node.work = work;
    node = &work->node;
    next = D_00136274;
    node->used = 1;
    node->prev = 0;
    node->next = next;
    if (next)
        next->prev = node;
    D_00136274 = node;
    isysAddGroupWithLinkParam(obj, B_00148A00, 0, 0);
    if (req) {
        req->obj = obj;
        ++req->count;
    }
}

void texDelete(TexObj *obj)
{
    TexNode *node;

    if (obj == 0)
        return;
    node = &obj->tex->work->node;
    if (D_00136274 == node) {
        if (node->next != 0)
            node->next->prev = node->prev;
        D_00136274 = node->next;
    } else {
        if (node->next != 0)
            node->next->prev = node->prev;
        if (node->prev != 0)
            node->prev->next = node->next;
    }
    node->used = 0;
}

void texClutReset(TexObj *obj)
{
    TexHdr *tex = obj->tex;
    TexWork *work = tex->work;
    int *clut = (int *)work->clutSrc;
    int i;

    for (i = 0; i < 2; i++) {
        int *dest = (int *)work->clutBuf[i];
        int j;

        for (j = 0; j < clutSize[tex->psm]; j++)
            dest[j] = clut[j];
    }
}

void texReset(int animate, float speed)
{
    char *camera = iosgluGetCameraContext();
    int i;
    TexNode *node;

    if (camera)
        D_00136270 = *(float *)(camera + 0xC) / 500.0f;
    for (i = 0; i < B_00148A0C; ++i)
        B_00148A04[i] = B_00148A08[i] = 0;
    vramReset();
    for (node = D_00136274; node; node = node->next) {
        TexObj *obj = node->work->obj;
        TexWork *work = obj->tex->work;

        work->pkt[1] = 0;
        work->pkt[0] = 0;
        work->clutBlock = 0;
        work->texBlock = 0;
        if (animate)
            func_0002EC18(obj, speed);
    }
}

TexObj *texSearchMopByName(const char *name)
{
    return findByName(name);
}

void texScaleClutAlpha(TexObj *obj, float scale)
{
    scaleClutAlpha(obj, scale);
}

void texScaleClutByName(const char *name, float *scale)
{
    TexObj *obj = findByName(name);

    if (obj)
        texScaleClut(obj, scale);
}

/* After a VRAM reset: forgets the blocks of the textures still waiting for a transfer. */
static void func_00030388(void)
{
    TexNode *node;

    for (node = D_00136274; node != 0; node = node->next) {
        TexWork *work = node->work;

        if (work->ref != 0) {
            work->pkt[1] = 0;
            work->pkt[0] = 0;
            work->clutBlock = 0;
            work->texBlock = 0;
        }
    }
}

char *texNameResErrorCheck(TexHdr *tex)
{
    return nameOf(tex);
}

void *getTexTransEnableFlag(void)
{
    return D_0013653C;
}
