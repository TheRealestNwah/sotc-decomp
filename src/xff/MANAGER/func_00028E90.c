/* func_00028E90: CLAMP (gsReg 8), alpha source and blend mode setup for a
 * sprite. Every 2-bit wrap field is read as (int)(FLAGS >> n) & 3, with (u64)
 * casts on the first two OR terms: the SImode compare keeps CSE from holding
 * the mask constant 3 in a register, so the Original's andi comes back. */
typedef struct {
    unsigned long lower : 40;
    unsigned long mode : 4;
    unsigned long source : 2;
    unsigned long destination : 2;
    unsigned long uvMode : 1;
    unsigned long f49 : 2;
    unsigned long f51 : 2;
    unsigned long upper : 11;
} SpriteFlags;
typedef struct {
    unsigned int pad0 : 16;
    unsigned int tw : 4;
    unsigned int th : 4;
    unsigned int pad24 : 8;
} TexSize;
typedef struct {
    char pad0[0x1C];
    TexSize size;
} TexInfo;
typedef struct {
    char pad0[0x20];
    TexInfo *info;
} Texture;
typedef struct {
    Texture *tex;
    unsigned char r, g, b, a;
    float fade;
    int colorMask;
    int u0, v0;
    int u1, v1;
    float s0, t0;
    float s1, t1;
    float x, y;
    float w, h;
    float scaleX, scaleY;
    union {
        float rotation;
        SpriteFlags flags;
    } u48;
} Sprite;

typedef unsigned long u64;
extern void gsReg(int, u64);
#define FLAGS(s) (*(u64 *)&(s)->u48)

static inline int log2i(int n)
{
    int i;
    int r = 0;

    for (i = 1; i < 11; i++) {
        if ((1 << i) < n)
            r = i;
        else
            break;
    }
    return r;
}

static int func_00028E90(Sprite *s, float *v)
{
    int ret = 1;

    gsReg(8, (u64)((int)(FLAGS(s) >> 49) & 3) | (u64)((int)(FLAGS(s) >> 51) & 3) << 2
                 | (u64)(((int)(FLAGS(s) >> 49) & 3) == 3 ? (1 << log2i(s->u1)) - 1 : s->u0) << 4
                 | (u64)(((int)(FLAGS(s) >> 49) & 3) != 3 ? s->u1 - 1 : 0) << 14
                 | (u64)(((int)(FLAGS(s) >> 51) & 3) == 3 ? (1 << log2i(s->v1)) - 1 : s->v0) << 24
                 | (u64)(((int)(FLAGS(s) >> 51) & 3) != 3 ? s->v1 - 1 : 0) << 34);
    switch (((FLAGS(s) >> 44) & 3)) {
    case 1:
        gsReg(0x4A, 0);
        gsReg(0x47, 0x3F001);
        break;
    case 2:
        break;
    default:
        gsReg(0x4A, 0);
        gsReg(0x47, 0x5900D);
        break;
    }
    switch ((int)(FLAGS(s) >> 40) & 0xF) {
    case 0:
        ret = 0;
        break;
    case 1:
        gsReg(0x42, 0x8000000044UL);
        break;
    case 2:
        gsReg(0x42, 0x8000000048UL);
        break;
    case 3:
        gsReg(0x42, 0x8000000042UL);
        break;
    case 4:
    case 5:
    case 6:
        gsReg(0x42, 0x8000000054UL);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}
