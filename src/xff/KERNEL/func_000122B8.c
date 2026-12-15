/* Parked attempt: 90 differing words (195/195), -O2 -G0. Static draw-environment
 * packet builder called from iosSetDCParam and iosSetDCClearParam: a GIF A+D packet
 * with FRAME, ZBUF, XYOFFSET and SCISSOR for both contexts, DTHE and PRMODECONT, plus
 * an optional clear packet (TEST, PRIM, RGBAQ, two XYZ2, TEST).
 * The VIF DIRECT words are computed in int ((int)NLOOP + 1 | 0x50000000), which gives
 * the Original's andi/dsll32/dsra32 shape, while the DMA tags stay u64. With that, the
 * constant registers depend on live-range order: cdmatag late and cvif1 last in the
 * clear part give 0x60000000 the fp register, and computing hh before hw swaps their
 * registers to the Original's. Statement order from a dependency-keeping move search
 * (124 -> 90). The prologue and the constant registers s0-s7, fp, t8, t9 match.
 * Left: scheduling and allocation of temporaries in the first part (the Original loads
 * 0x8000 into t0 early, keeps xyoffset/scissor/dthe in a0/a1/t2) and the ctx2 store order.
 */
#ifdef NONMATCHING
typedef unsigned long u64;
typedef int s128 __attribute__((mode(TI)));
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
    u64 frame;
    u64 zbuf;
    u64 scissor;
    u64 xyoffset;
    int hw;
    int hh;
    dc->tag.q = 0;
    dc->tag.t.NLOOP = 10;
    dc->tag.t.EOP = 1;
    dc->tag.t.NREG = 1;
    dc->tag.t.REGS0 = 0xE;
    zbuf = (((u64)dc->zbp) | (((u64)0x31) << 24)) | (((u64)0) << 32);
    dc->dthe.data = ((int)(dc->flags >> 1)) & 1;
    dc->frame1.addr = 0x4C;
    frame = ((((u64)dc->fbp) | (((u64)((dc->w >> 6) & 0x3F)) << 16)) | (((u64)0) << 24)) | (((u64)0) << 32);
    dc->vif0 = 0x11000000;
    scissor = ((((u64)0) | (((u64)(dc->w - 1)) << 16)) | (((u64)0) << 32)) | (((u64)(dc->h - 1)) << 48);
    hh = dc->h >> 1;
    hw = dc->w >> 1;
    dc->zbuf1.addr = 0x4E;
    xyoffset = (((u64)(0x800 - hw)) << 4) | (((u64)(0x800 - hh)) << 36);
    dc->dmatag = (((u64)dc->tag.t.NLOOP) + 1) | 0x60000000;
    dc->zbuf2.data = zbuf;
    dc->frame2.addr = 0x4D;
    dc->zbuf2.addr = 0x4F;
    dc->xyoffset2.data = xyoffset;
    dc->frame1.data = frame;
    dc->prmodecont.data = 1;
    dc->zbuf1.data = zbuf;
    dc->xyoffset1.addr = 0x18;
    dc->xyoffset2.addr = 0x19;
    dc->scissor1.addr = 0x40;
    dc->scissor2.addr = 0x41;
    dc->scissor2.data = scissor;
    dc->dthe.addr = 0x45;
    dc->vif1 = ((int)dc->tag.t.NLOOP + 1) | 0x50000000;
    dc->prmodecont.addr = 0x1A;
    dc->end[0] = 0;
    dc->frame2.data = frame;
    dc->xyoffset1.data = xyoffset;
    dc->end[1] = 0;
    dc->scissor1.data = scissor;
    dc->end[2] = 0;
    dc->end[3] = 0x11000000;
    if ((*((int *)(&dc->flags))) & 1) {
        dc->test1.data = 0x30000;
        dc->prim.addr = 0;
        dc->ctag.q = 0;
        dc->test2.addr = 0x47;

        dc->ctag.t.NLOOP = 6;
        dc->ctag.t.EOP = 1;
        dc->rgbaq.data = ((((u64)dc->r) | (((u64)dc->g) << 8)) | (((u64)dc->b) << 16)) | (((u64)dc->a) << 24);
        dc->xyz2a.addr = 4;
        dc->test1.addr = 0x47;
        dc->xyz2a.data = (((u64)(-hw)) << 4) | (((u64)(-hh)) << 20);
        dc->rgbaq.addr = 1;
        dc->prim.data = 6;
        dc->ctag.t.NREG = 1;
        dc->cvif0 = 0;
        dc->ctag.t.REGS0 = 0xE;
        dc->cend[0] = 0;
        dc->test2.data = 0x5000D;
        dc->xyz2b.data = (((u64)hw) << 4) | (((u64)hh) << 20);
        dc->cdmatag = (((u64)dc->ctag.t.NLOOP) + 1) | 0x60000000;
        dc->cend[1] = 0;
        dc->cend[2] = 0;
        dc->cvif1 = ((int)dc->ctag.t.NLOOP + 1) | 0x50000000;
        dc->xyz2b.addr = 4;
        dc->cend[3] = 0x11000000;
    }
}
#endif
