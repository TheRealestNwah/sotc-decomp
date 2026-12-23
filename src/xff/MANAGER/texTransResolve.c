/* Resolves the pending texture requests of every layer: allocates VRAM for each texture, builds the
 * GS packets that transfer and select it, and frees the VRAM once nothing refers to it. When VRAM
 * runs out it is reset and the allocation is tried again. */
typedef unsigned long u64;
typedef unsigned int u32;

typedef struct VramBlock {
    struct VramBlock *prev;
    struct VramBlock *next;
    int state;
    unsigned int flag : 1;
    unsigned int size : 15;
    unsigned int base : 15;
    unsigned int top : 1;
} VramBlock;

typedef struct VramPool {
    char pad0[0x4C];
    int used;
} VramPool;

typedef struct GEnv {
    VramPool *pool0;
    VramPool *pool1;
} GEnv;

extern GEnv genv;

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

typedef struct TexPkt {
    u64 tag;
    u32 vif[4];
    u32 row[4];
    u32 vif2[2];
    u64 giftag[2];
    u64 texflush;
    u64 texflushAddr;
    u64 tex0;
    u64 tex0Addr;
    u64 tex1;
    u64 tex1Addr;
    u64 miptbp1;
    u64 miptbp1Addr;
    u64 miptbp2;
    u64 miptbp2Addr;
    u64 test;
    u64 testAddr;
    u32 vif3[2];
    u64 giftag2[2];
    u64 tex0b;
    u64 tex0bAddr;
    u32 pad[2];
} TexPkt;

typedef struct TexWork {
    unsigned short u;
    unsigned short du;
    unsigned short v;
    unsigned short dv;
    short offset;
    unsigned short timer;
    void *clut;
    TexPkt *pkt[2];
    VramBlock *texBlock;
    VramBlock *clutBlock;
    int pad20;
    int ref;
} TexWork;

typedef struct TexParam {
    char pad0[0x54];
    int mmag;
    int mmin;
    unsigned int tfx;
    unsigned int atst;
    unsigned int aref;
    unsigned int afail;
    int ztst;
    int k;
    int l;
} TexParam;

typedef struct TexHdr {
    int magic;
    int pad4;
    int pad8;
    TexWork *work;
    int pad10;
    int dataOffset;
    int clutOffset;
    unsigned int psm : 6;
    unsigned int cpsm : 6;
    unsigned int mip : 4;
    unsigned int tw : 4;
    unsigned int th : 4;
    unsigned int flags : 8;
    TexParam param;
} TexHdr;

typedef struct TexTransObj {
    char pad0[0x20];
    TexHdr *tex;
} TexTransObj;

typedef union TexTransDma {
    long dword[4];
    int word[8];
} TexTransDma;

typedef struct TexTransReq {
    int type;
    int arg;
    int param;
    int padC;
    TexTransObj *obj[2];
    TexTransDma *dma;
    struct TexTransReq *next;
} TexTransReq;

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
    TexTransObj *obj[2];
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

typedef struct {
    int shift;
    int b, c;
} TF;
extern TF D_00136280[];
extern float D_00136270;
extern TexTransReq **B_00148A04;
extern int B_00148A0C;

extern void *iosAllocPacketPtrPath1(int);
extern void isysObjWaitSema();
extern void isysObjSignalSema();
extern VramBlock *vramAlloc(VramPool *pool, int format, int width, int height, int levels);
extern void vramFree(VramBlock *block);
extern void vramReset(void);
extern void func_00030388(void);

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

extern void memprintf(const char *fmt, ...);

#define PREF(p) __asm__ __volatile__("pref 0, 0x40(%0)" : : "r"(p))

static inline int texByteSize(int w, int h, int psm)
{
    return (w * h >> D_00136280[psm].shift) << 2;
}

static inline int texTbpSize(int w, int h, int psm)
{
    int n = w * h >> (D_00136280[psm].shift + 6);
    return n < 1 ? 1 : n;
}

static inline int texIsIdx(int psm)
{
    return psm == 19 || psm == 20;
}

static inline void texTransClear(TexTransDma *dma, int i)
{
    dma->word[i + 1] = 0;
    dma->word[i] = 0;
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
    int qwc = texByteSize(w, h, psm) >> 4;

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
            texSetTrans(q++, tw2->clutBlock->base, info->cw, info->ch, info->cpsm, info->clut);
        }
        tbp = tw2->texBlock->base;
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
            tbp += texTbpSize(tw, th, info->psm);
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
                           tw3->clutBlock->base, 0, 0, 0, 1);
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
                texTransClear(req->dma, 2);
                req->dma->dword[2] = 0;
                texTransClear(req->dma, 6);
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
