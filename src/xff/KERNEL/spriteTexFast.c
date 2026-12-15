typedef unsigned int u32;
typedef unsigned long u64;

typedef struct {
    char pad[0xC];
    long *p;
    char pad2[0xC];
    int busy;
} GsCtx;

extern GsCtx *D_00040BF4;
extern int D_00040BF8;

static __inline__ void GSREG(long reg, long data) {
    if (D_00040BF4->busy == 0) {
        *D_00040BF4->p++ = data;
        *D_00040BF4->p++ = reg;
    }
}
#define RGBAQ(c)                                                                                                       \
    ((long)(c)[0] | ((long)(c)[1] << 8) | ((long)(c)[2] << 16) | ((long)(c)[3] << 24) | ((long)0x3F800000 << 32))
#define XYZ(x, y, z) (((x) + 0x8000) | ((u64)((y) + 0x8000) << 16) | ((u64)(z) << 32))
#define SCISSOR(x0, x1, y0, y1) ((u64)(x0) | ((u64)(x1) << 16) | ((u64)(y0) << 32) | ((u64)(y1) << 48))
#define UV(u, v) (((u) + 8) | ((u64)((v) + 8) << 16))

typedef union {
    struct {
        int u, v, w, h;
    } rect;
    long words[2];
} SpriteUV;
/* The single-sprite block is written twice, for D_00040BF8 == 0 and for a sprite no
   wider than one strip; gcc cross-jumps the copies into one after register
   allocation, and the extra copy shapes the register priorities like the Original. */
void spriteTexFast(int x, int y, int w, int h, u32 z, SpriteUV *uv, int *rgba, int abe) {
    int pw, ph, i, partialStrip, stripWidth;
    if (D_00040BF8 == 0) {
        GSREG(0, (abe << 6) | 0x116);
        GSREG(1, RGBAQ(rgba));
        GSREG(3, UV(uv->rect.u, uv->rect.v));
        GSREG(4, XYZ(x, y, z));
        GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
        GSREG(4, XYZ(x + w, y + h, z));
    } else {
        stripWidth = 64;
        pw = w >> 4;
        ph = h >> 4;
        partialStrip = (pw % stripWidth) != 0;
        if (pw <= stripWidth) {
            GSREG(0, (abe << 6) | 0x116);
            GSREG(1, RGBAQ(rgba));
            GSREG(3, UV(uv->rect.u, uv->rect.v));
            GSREG(4, XYZ(x, y, z));
            GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
            GSREG(4, XYZ(x + w, y + h, z));
        } else {
            GSREG(1, RGBAQ(rgba));
            GSREG(0, (abe << 6) | 0x116);
            for (i = 0; i < (w >> 10) + partialStrip; i++) {
                GSREG(0x40, SCISSOR(i * stripWidth, (i + 1) * stripWidth - 1, 0, ph - 1));
                GSREG(3, UV(uv->rect.u, uv->rect.v));
                GSREG(4, XYZ(x, y, z));
                GSREG(3, UV(uv->rect.u + uv->rect.w, uv->rect.v + uv->rect.h));
                GSREG(4, XYZ(x + w, y + h, z));
            }
            GSREG(0x40, SCISSOR(0, pw - 1, 0, ph - 1));
        }
    }
}
