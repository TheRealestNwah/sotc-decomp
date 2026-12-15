/* Display context (DC) functions: the GIF draw-environment packet builder, the DC object,
 * its viewport and clear parameters, and the DC stack. */
typedef unsigned long u64;
typedef unsigned long u_long;
typedef int s128 __attribute__((mode(TI)));

extern char B_00065008[];
extern int RO_00042F90[];

void iosScaleColorToONE(void *a0, void *a1) {
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf4, 0x0(%0)\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf5\n"
                         "sqc2 vf6, 0x0(%2)\n"
                         ".set reorder\n"
                         :
                         : "r"(a1), "r"(RO_00042F90), "r"(a0)
                         : "memory");
}

/* Static draw-environment packet builder called from iosSetDCParam and iosSetDCClearParam:
 * a GIF A+D packet with FRAME, ZBUF, XYOFFSET and SCISSOR for both contexts, DTHE and
 * PRMODECONT, plus an optional clear packet (TEST, PRIM, RGBAQ, two XYZ2, TEST).
 * The half sizes are divisions (w / 2 shares the zero-extended load with w - 1, like the
 * Original); each register pair is written addresses first, then one chained data
 * assignment, and the GIF tag fields after the registers: the stores schedule in source
 * order, so their order reads back the Original's. */
typedef struct {
    u64 NLOOP : 15;
    u64 EOP : 1;
    u64 pad16 : 16;
    u64 id : 14;
    u64 PRE : 1;
    u64 PRIM : 11;
    u64 FLG : 2;
    u64 NREG : 4;
    u64 REGS0 : 4;
    u64 REGS1 : 60;
} GifTag;
typedef struct {
    u64 data;
    u64 addr;
} AD;
typedef struct {
    u64 dmatag;
    unsigned int vif0;
    unsigned int vif1;
    union {
        s128 q;
        GifTag t;
    } tag;
    AD frame1;
    AD frame2;
    AD zbuf1;
    AD zbuf2;
    AD xyoffset1;
    AD xyoffset2;
    AD scissor1;
    AD scissor2;
    AD dthe;
    AD prmodecont;
    unsigned int end[4];
    u64 cdmatag;
    unsigned int cvif0;
    unsigned int cvif1;
    union {
        s128 q;
        GifTag t;
    } ctag;
    AD test1;
    AD prim;
    AD rgbaq;
    AD xyz2a;
    AD xyz2b;
    AD test2;
    unsigned int cend[4];
    int fbp;
    int zbp;
    unsigned short w;
    unsigned short h;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
    long flags;
} DC;
static void func_000122B8(DC *dc) {
    int hw;
    int hh;
    dc->tag.q = 0;
    dc->frame1.addr = 0x4C;
    dc->frame2.addr = 0x4D;
    dc->frame1.data = dc->frame2.data =
        ((((u64)dc->fbp) | (((u64)((dc->w >> 6) & 0x3F)) << 16)) | (((u64)0) << 24)) | (((u64)0) << 32);
    dc->zbuf1.addr = 0x4E;
    dc->zbuf2.addr = 0x4F;
    dc->zbuf1.data = dc->zbuf2.data = (((u64)dc->zbp) | (((u64)0x31) << 24)) | (((u64)0) << 32);
    hw = dc->w / 2;
    hh = dc->h / 2;
    dc->xyoffset1.addr = 0x18;
    dc->xyoffset2.addr = 0x19;
    dc->xyoffset1.data = dc->xyoffset2.data = (((u64)(0x800 - hw)) << 4) | (((u64)(0x800 - hh)) << 36);
    dc->scissor1.addr = 0x40;
    dc->scissor2.addr = 0x41;
    dc->scissor1.data = dc->scissor2.data =
        ((((u64)0) | (((u64)(dc->w - 1)) << 16)) | (((u64)0) << 32)) | (((u64)(dc->h - 1)) << 48);
    dc->dthe.addr = 0x45;
    dc->dthe.data = ((int)(dc->flags >> 1)) & 1;
    dc->prmodecont.addr = 0x1A;
    dc->prmodecont.data = 1;
    dc->tag.t.NLOOP = 10;
    dc->tag.t.EOP = 1;
    dc->tag.t.NREG = 1;
    dc->tag.t.REGS0 = 0xE;
    dc->dmatag = (((u64)dc->tag.t.NLOOP) + 1) | 0x60000000;
    dc->vif0 = 0x11000000;
    dc->vif1 = ((int)dc->tag.t.NLOOP + 1) | 0x50000000;
    dc->end[0] = 0;
    dc->end[1] = 0;
    dc->end[2] = 0;
    dc->end[3] = 0x11000000;
    if ((*((int *)(&dc->flags))) & 1) {
        dc->ctag.q = 0;
        dc->test1.addr = 0x47;
        dc->test1.data = 0x30000;
        dc->prim.addr = 0;
        dc->prim.data = 6;
        dc->rgbaq.addr = 1;
        dc->rgbaq.data = ((((u64)dc->r) | (((u64)dc->g) << 8)) | (((u64)dc->b) << 16)) | (((u64)dc->a) << 24);
        dc->xyz2a.addr = 4;
        dc->xyz2a.data = (((u64)(-hw)) << 4) | (((u64)(-hh)) << 20);
        dc->xyz2b.addr = 4;
        dc->xyz2b.data = (((u64)hw) << 4) | (((u64)hh) << 20);
        dc->test2.addr = 0x47;
        dc->test2.data = 0x5000D;
        dc->ctag.t.NLOOP = 6;
        dc->ctag.t.EOP = 1;
        dc->ctag.t.NREG = 1;
        dc->ctag.t.REGS0 = 0xE;
        dc->cdmatag = (((u64)dc->ctag.t.NLOOP) + 1) | 0x60000000;
        dc->cvif0 = 0;
        dc->cvif1 = ((int)dc->ctag.t.NLOOP + 1) | 0x50000000;
        dc->cend[0] = 0;
        dc->cend[1] = 0;
        dc->cend[2] = 0;
        dc->cend[3] = 0x11000000;
    }
}

/* The owner word is part of the same DC aggregate as its flag bits. */
typedef struct {
    char pad[0x170];
    unsigned long first : 1;
    unsigned long second : 1;
    unsigned long rest : 62;
    char pad178[0xC];
    int owner;
    char pad188[8];
} DCObj;
extern void *_isysCreateObj(void *, int, int, int, int, int);
static void func_00012AD0(void);
static void func_00012AD8(void);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void *iosMallocAlign(void *, int, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern char B_00065008[];
int *iosCreateDC(void *heap, int count) {
    int bytes = count * 400;
    int *obj = _isysCreateObj(heap, 31, 0x24, bytes + 0x33, (int)func_00012AD0, 16);
    DCObj *dc;
    isysSetObjImmediateDeleteFunc(obj, (int)func_00012AD8);
    obj[8] = count;
    dc = iosMallocAlign((void *)obj[0], bytes, 16);
    obj[7] = (int)dc;
    dc->owner = (int)obj;
    ((DCObj *)obj[7])->first = 0;
    ((DCObj *)obj[7])->second = 0;
    isysAddGroupWithLinkParam(obj, B_00065008, 0, 0);
    return obj;
}

extern void _isysDeleteGroup(void *, void *, int);
extern void isysRequestDeleteObj(void *);

void iosReleaseDC(void *dc) {
    if (dc != 0) {
        _isysDeleteGroup(dc, B_00065008, 0);
        isysRequestDeleteObj(dc);
    }
}

void iosSetDCParam(char *dc, int a, int b, int c, int d) {
    *(int *)(dc + 0x160) = a;
    *(int *)(dc + 0x164) = b;
    *(short *)(dc + 0x168) = c;
    *(short *)(dc + 0x16A) = d;
    func_000122B8(dc);
}

void iosSetDCClearParam(char *dc, int on, int r, int g, int b, int a) {
    *(long *)(dc + 0x170) = (*(long *)(dc + 0x170) & ~1L) | (on & 1);
    dc[0x16C] = r;
    dc[0x16D] = g;
    dc[0x16E] = b;
    dc[0x16F] = a;
    func_000122B8(dc);
}

typedef struct {
    char pad0[0x60];
    u_long xyoffset1;
    u_long xyoffset1addr;
    u_long xyoffset2;
    u_long xyoffset2addr;
    u_long scissor1;
    u_long scissor1addr;
    u_long scissor2;
    u_long scissor2addr;
    char padA0[0x174 - 0xA0];
    int x;
    int y;
    int w;
    int h;
} DispCtx;

#define SCE_GS_SET_XYOFFSET(ofx, ofy) ((u_long)(ofx) | ((u_long)(ofy) << 32))
#define SCE_GS_SET_SCISSOR(scax0, scax1, scay0, scay1)                                                                 \
    ((u_long)(scax0) | ((u_long)(scax1) << 16) | ((u_long)(scay0) << 32) | ((u_long)(scay1) << 48))

void iosSetDCViewPort(DispCtx *dc, int x, int y, int w, int h) {
    dc->x = x;
    dc->y = y;
    dc->w = w;
    dc->h = h;
    dc->xyoffset1addr = 0x18;
    dc->xyoffset2addr = 0x19;
    dc->xyoffset1 = dc->xyoffset2 = SCE_GS_SET_XYOFFSET((-x - w / 2 + 0x800) << 4, (-y - h / 2 + 0x800) << 4);
    dc->scissor1addr = 0x40;
    dc->scissor2addr = 0x41;
    dc->scissor1 = dc->scissor2 = SCE_GS_SET_SCISSOR(x, x + w - 1, y, y + h - 1);
}

void iosSetDCViewPortCenter(DispCtx *dc, int x, int y, int w, int h, int cx, int cy) {
    dc->x = x;
    dc->y = y;
    dc->w = w;
    dc->h = h;
    dc->xyoffset1addr = 0x18;
    dc->xyoffset2addr = 0x19;
    dc->xyoffset1 = dc->xyoffset2 = SCE_GS_SET_XYOFFSET((cx + 0x800) << 4, (cy + 0x800) << 4);
    dc->scissor1addr = 0x40;
    dc->scissor2addr = 0x41;
    dc->scissor1 = dc->scissor2 = SCE_GS_SET_SCISSOR(x, x + w - 1, y, y + h - 1);
}

extern void iosDlChainTailCurrent(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int D_00040AE8;
extern void *B_00064C04[];
extern char *B_00064C08[];
extern void *D_00040AE0;
extern void *D_00040AE4;

void iosSetDC(char *dc) {
    iosDlChainTailCurrent(dc);
    if (*(int *)(dc + 0x170) & 1)
        iosDlChainTailCurrent(dc + 0xD0);
}

void iosPushDC(void *dc) {
    int *p = &D_00040AE8;
    int n = *p;
    B_00064C04[n + 1] = dc;
    *p = n + 1;
    iosDlChainTailCurrent(dc);
    D_00040AE0 = dc;
}

void iosPopDC(void) {
    void *dc;
    D_00040AE8--;
    dc = B_00064C04[D_00040AE8];
    iosDlChainTailCurrent(dc);
    D_00040AE0 = dc;
}

int iosGetRootDC(void) { return (int)D_00040AE4; }

void iosSetRootDC(void) { iosDlChainTailCurrent(D_00040AE4); }

int iosGetCurrentDC(void) { return (int)D_00040AE0; }

void iosSetCurrentDC(void) { iosDlChainTailCurrent(D_00040AE0); }

static inline void pushDCInline(char *dc) {
    B_00064C08[D_00040AE8] = dc;
    D_00040AE8++;
    iosDlChainTailCurrent(dc);
}

void iosResetDC(char *dc) {
    D_00040AE4 = dc;
    D_00040AE8 = 0;
    iosDlPushLayer(0);
    if (*(int *)(dc + 0x170) & 1) {
        pushDCInline(dc);
        if (*(int *)(dc + 0x170) & 1)
            iosDlChainTailCurrent(dc + 0xD0);
    } else {
        pushDCInline(dc);
    }
    /* Written as a macro in the original. */
    do {
        D_00040AE0 = dc;
    } while (0);
    iosDlPopLayer();
}

void iosInitDC(void) { isysInitGroup(B_00065008); }

void *iosGetDCGroup(void) { return B_00065008; }
