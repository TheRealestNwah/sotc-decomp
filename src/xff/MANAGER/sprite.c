/* Sprites: setup, drawing with or without rotation, and setters. */
#include "manager/sprite.h"
#include "kernel/sincos_pair.h"

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    int s0, t0, s1, t1;
} __attribute__((aligned(8))) STPair;

extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosGetSinCosf(float angle, float *sincos);
#ifdef TARGET_PC
#define iosGetSinCosf(a0, a1) ((void (*)(int, float))iosGetSinCosf)(a1, a0)
#endif
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void texTransRequest(int, int, int);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int, u64);
#ifdef TARGET_PC
#define gsReg(a0, a1) ((void (*)(long long, long long))gsReg)(a0, a1)
#endif

extern u8 D_00136240[];
extern float D_00136248[];
extern float D_00136258[];

void spriteInitObject(Sprite *s, SpriteTexture *tex)
{
    SpriteTexInfo *info = tex->info;
    float zero = 0.0f;
    float one = 1.0f;

    s->tex = tex;
    s->y = zero;
    s->x = zero;
    s->s0 = zero;
    s->t0 = zero;
    s->colorMask = 0xFFFFFF;
    s->s1 = one;
    s->t1 = one;
    s->u0 = 0;
    s->v0 = 0;
    s->u1 = (1 << info->size.tw) - 1;
    s->v1 = (1 << info->size.th) - 1;
    s->u48.rotation = zero;
    s->scaleY = one;
    s->scaleX = one;
    s->a = 0x80;
    s->b = 0x80;
    s->g = 0x80;
    s->r = 0x80;
    s->fade = one;
    s->u48.flags.mode = 1;
    s->u48.flags.source = 0;
    s->u48.flags.destination = 1;
    s->u48.flags.uvMode = 0;
    s->u48.flags.wrapS = 1;
    s->u48.flags.wrapT = 1;
    s->w = 1 << info->size.tw;
    s->h = 1 << info->size.th;
}

static void func_00026C80(float *corners, Sprite *sprite, int cell)
{
    int column;
    int row;

    if (cell == -1)
        cell = 4;
    column = cell % 3;
    row = cell / 3;
    corners[0] = sprite->w * sprite->scaleX * D_00136248[column];
    corners[1] = sprite->h * sprite->scaleY * D_00136248[row];
    corners[2] = 1.0f;
    corners[3] = sprite->w * sprite->scaleX * D_00136258[column];
    corners[4] = sprite->h * sprite->scaleY * D_00136248[row];
    corners[5] = 1.0f;
    corners[6] = sprite->w * sprite->scaleX * D_00136248[column];
    corners[7] = sprite->h * sprite->scaleY * D_00136258[row];
    corners[8] = 1.0f;
    corners[9] = sprite->w * sprite->scaleX * D_00136258[column];
    corners[10] = sprite->h * sprite->scaleY * D_00136258[row];
    corners[11] = 1.0f;
}

/* Defined before its caller: as an extern prototype gcc fills the last branch as bnel. */
static int func_00026DB0(float *p)
{
    if (p[0] < 0.0f || p[1] < 0.0f || p[2] < 0.0f || p[3] < 0.0f || p[3] < 0.0f || p[4] < 0.0f ||
        p[5] < 0.0f || p[6] < 0.0f || p[6] < 0.0f || p[7] < 0.0f || p[8] < 0.0f || p[9] < 0.0f ||
        p[9] < 0.0f || p[10] < 0.0f || p[11] < 0.0f || p[12] < 0.0f || 4096.0f <= p[0] ||
        4096.0f <= p[1] || 4096.0f <= p[2] || 4096.0f <= p[3] || 4096.0f <= p[3] ||
        4096.0f <= p[4] || 4096.0f <= p[5] || 4096.0f <= p[6] || 4096.0f <= p[6] ||
        4096.0f <= p[7] || 4096.0f <= p[8] || 4096.0f <= p[9] || 4096.0f <= p[9] ||
        4096.0f <= p[10] || 4096.0f <= p[11] || 4096.0f <= p[12])
        return 1;
    return 0;
}

static inline int allXLess(float *p, float l)
{
    if (p[0] < l && p[2] < l && p[3] < l && p[5] < l && p[6] < l && p[8] < l && p[9] < l &&
        p[11] < l)
        return 1;
    return 0;
}

static inline int allYLess(float *p, float l)
{
    if (p[1] < l && p[3] < l && p[4] < l && p[6] < l && p[7] < l && p[9] < l && p[10] < l &&
        p[12] < l)
        return 1;
    return 0;
}

static inline int allXMore(float *p, float l)
{
    if (l < p[0] && l < p[2] && l < p[3] && l < p[5] && l < p[6] && l < p[8] && l < p[9] &&
        l < p[11])
        return 1;
    return 0;
}

static inline int allYMore(float *p, float l)
{
    if (l < p[1] && l < p[3] && l < p[4] && l < p[6] && l < p[7] && l < p[9] && l < p[10] &&
        l < p[12])
        return 1;
    return 0;
}

static int func_00026F68(float *p)
{
    int left = 0x800 - (getDrawScreenWidth() >> 1);
    int right = (getDrawScreenWidth() >> 1) + 0x800;
    int top = 0x800 - (getDrawScreenHeight() >> 1);
    int bottom = (getDrawScreenHeight() >> 1) + 0x800;

    if (allXLess(p, left) || allYLess(p, top) || allXMore(p, right) || allYMore(p, bottom) ||
        func_00026DB0(p))
        return 1;
    return 0;
}

/* 3x3 matrices, one axis per row, with the offset in the last row. */
static inline void setRotation(float *m, float angle, Vec3 *offset)
{
    if (angle == 0.0f) {
        m[0] = 1.0f;
        m[1] = 0.0f;
        m[2] = 0.0f;
        m[3] = 0.0f;
        m[4] = 1.0f;
    } else {
        float sincos[SINCOS_PAIR];

        iosGetSinCosf(angle, sincos);
        m[0] = sincos[0];
        m[1] = -sincos[1];
        m[2] = 0.0f;
        m[3] = sincos[1];
        m[4] = sincos[0];
    }
    m[5] = 0.0f;
    m[6] = offset->x;
    m[7] = offset->y;
    m[8] = 1.0f;
}

static inline void transform(float *v, float *m)
{
    Vec3 t;
    int i;

    t.x = m[0] * v[0] + m[3] * v[1] + m[6] * v[2];
    t.y = m[1] * v[0] + m[4] * v[1] + m[7] * v[2];
    t.z = m[2] * v[0] + m[5] * v[1] + m[8] * v[2];
    for (i = 0; i < 3; i++)
        v[i] = ((float *)&t)[i];
}

#define ST(s, t) ((u64) * (unsigned int *)&(s) | ((u64) * (unsigned int *)&(t) << 32))

static inline void translate(Vec3 *v, Vec3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static inline u64 color(Sprite *s, float alpha)
{
    u64 rgba = (u64)s->r | ((u64)0x3F800000 << 32);

    rgba |= ((u64)s->b << 16) | ((u64)s->g << 8);
    return rgba | ((u64)(int)((float)s->a * s->fade * alpha) << 24);
}

static inline u64 uv(int u, int v) { return (u64)u | ((u64)v << 16); }

static inline u64 xyzf(float *p, u64 z)
{
    int y = (int)p[1];
    int x = (int)p[0];

    return (u64)((x << 4) + (int)((p[0] - x) * 16.0f)) |
           (z | ((u64)((y << 4) + (int)((p[1] - y) * 16.0f)) << 16)) | ((u64)0xFF00 << 48);
}

/* Writes the sprite as a triangle strip over its four transformed corners. */
static inline void drawCorners(Sprite *s, Vec3 *vertices, unsigned int z, float alpha)
{
    int blend = 1;

    gsRegBegin();
    gsReg(8, (u64)((int)(s->u48.bits >> 49) & 3) | ((u64)((int)(s->u48.bits >> 51) & 3) << 2) |
                 ((u64)s->u0 << 4) | ((u64)s->u1 << 14) | ((u64)s->v0 << 24) | ((u64)s->v1 << 34));
    switch ((int)(s->u48.bits >> 44) & 3) {
    case 1:
        gsReg(0x4A, 0);
        gsReg(0x47, 0x3F001);
        break;
    case 2:
        gsReg(0x47, 0x39001);
        gsReg(0x4A, 0);
        gsReg(0x42, 0x8000000044ULL);
        gsReg(0, 0x54);
        gsReg(1, (u64)0x3F800000 << 32);
        gsReg(4, xyzf(&vertices[0].x, (u64)z << 32));
        gsReg(4, xyzf(&vertices[1].x, (u64)z << 32));
        gsReg(4, xyzf(&vertices[2].x, (u64)z << 32));
        gsReg(4, xyzf(&vertices[3].x, (u64)z << 32));
        gsReg(0x47, 0x3B00D);
        gsReg(0x4A, 1);
        break;
    default:
        gsReg(0x4A, 0);
        gsReg(0x47, 0x5900D);
        break;
    }
    switch ((int)(s->u48.bits >> 40) & 0xF) {
    case 0:
        blend = 0;
        break;
    case 1:
        gsReg(0x42, 0x8000000044ULL);
        break;
    case 2:
        gsReg(0x42, 0x8000000048ULL);
        break;
    case 3:
        gsReg(0x42, 0x8000000042ULL);
        break;
    case 4:
    case 5:
    case 6:
        gsReg(0x42, 0x8000000054ULL);
        break;
    default:
        blend = 0;
        break;
    }
    if (!((int)(s->u48.bits >> 48) & 1)) {
        gsReg(0, ((u64)blend << 6) | 0x11C);
        gsReg(1, color(s, alpha));
        gsReg(3, uv((s->u0 << 4) + 8, (s->v0 << 4) + 8));
        gsReg(4, xyzf(&vertices[0].x, (u64)z << 32));
        gsReg(3, uv((s->u1 << 4) + 8, (s->v0 << 4) + 8));
        gsReg(4, xyzf(&vertices[1].x, (u64)z << 32));
        gsReg(3, uv((s->u0 << 4) + 8, s->v1 << 4));
        gsReg(4, xyzf(&vertices[2].x, (u64)z << 32));
        gsReg(3, uv((s->u1 << 4) + 8, (s->v1 << 4) + 8));
        gsReg(4, xyzf(&vertices[3].x, (u64)z << 32));
    } else {
        gsReg(0, ((u64)blend << 6) | 0x1C);
        gsReg(1, color(s, alpha));
        gsReg(2, ST(s->s0, s->t0));
        gsReg(4, xyzf(&vertices[0].x, (u64)z << 32));
        gsReg(2, ST(s->s1, s->t0));
        gsReg(4, xyzf(&vertices[1].x, (u64)z << 32));
        gsReg(2, ST(s->s0, s->t1));
        gsReg(4, xyzf(&vertices[2].x, (u64)z << 32));
        gsReg(2, ST(s->s1, s->t1));
        gsReg(4, xyzf(&vertices[3].x, (u64)z << 32));
    }
    gsReg(8, 5);
    gsRegEnd();
}

/* spriteDrawSprite without the texture request, the layer and the corners: vertices is read
 * uninitialised, as in the Original. */
void spriteDrawSpriteTexNoSet(Sprite *s, unsigned int z, float x, float y, float scaleX,
                              float scaleY, float rotation, float alpha)
{
    float m[3][9];
    Vec3 position = {x, y, 1.0f};
    Vec3 origin = (Vec3){s->x, s->y, 1.0f};
    Vec3 scale = {scaleX, scaleY, 1.0f};
    Vec3 vertices[4];
    static const Vec3 screenCenter = {2048.0f, 2048.0f, 0.0f};
    Vec3 center = screenCenter;
    unsigned int i;

    setRotation(m[0], s->u48.rotation, &origin);
    setRotation(m[1], rotation, &position);
    {
        static const Vec3 noOffset = {0.0f, 0.0f, 1.0f};
        Vec3 offset = noOffset;
        float unused;

        unused = offset.x * 0.0f; /* Dead, but it keeps 0.0f in a register for the stores. */
        m[2][0] = scale.x;
        m[2][1] = 0.0f;
        m[2][2] = 0.0f;
        m[2][3] = 0.0f;
        m[2][4] = scale.y;
        m[2][5] = 0.0f;
        m[2][6] = offset.x * scale.x;
        m[2][7] = offset.y * scale.y;
        m[2][8] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        transform(&vertices[i].x, m[0]);
        transform(&vertices[i].x, m[1]);
        transform(&vertices[i].x, m[2]);
        translate(&vertices[i], &center);
    }
    if (func_00026F68(&vertices[0].x) == 0)
        drawCorners(s, vertices, z, alpha);
}

/* Draws a sprite scaled by (scaleX, scaleY), rotated and moved to (x, y). cell picks which of the
 * nine points of the sprite is the origin (-1 for the centre). */
void spriteDrawSprite(Sprite *s, unsigned int z, float x, float y, float scaleX, float scaleY,
                      float rotation, float alpha, int layer, int cell)
{
    float m[3][9];
    Vec3 position = {x, y, 1.0f};
    Vec3 origin = (Vec3){s->x, s->y, 1.0f};
    Vec3 scale = {scaleX, scaleY, 1.0f};
    Vec3 vertices[4];
    static const Vec3 screenCenter = {2048.0f, 2048.0f, 0.0f};
    Vec3 center = screenCenter;
    unsigned int i;

    if ((float)s->a * s->fade * alpha == 0.0f)
        return;
    func_00026C80(&vertices[0].x, s, cell);
    if (layer + 0x19 >= 0x1F)
        layer = 0x1E;
    iosDlPushLayer(layer + 0x19);
    texTransRequest((int)s->tex, 0, 0);
    setRotation(m[0], s->u48.rotation, &origin);
    setRotation(m[1], rotation, &position);
    {
        static const Vec3 noOffset = {0.0f, 0.0f, 1.0f};
        Vec3 offset = noOffset;
        float unused;

        unused = offset.x * 0.0f; /* Dead, but it keeps 0.0f in a register for the stores. */
        m[2][0] = scale.x;
        m[2][1] = 0.0f;
        m[2][2] = 0.0f;
        m[2][3] = 0.0f;
        m[2][4] = scale.y;
        m[2][5] = 0.0f;
        m[2][6] = offset.x * scale.x;
        m[2][7] = offset.y * scale.y;
        m[2][8] = 1.0f;
    }
    for (i = 0; i < 4; i++) {
        transform(&vertices[i].x, m[0]);
        transform(&vertices[i].x, m[1]);
        transform(&vertices[i].x, m[2]);
        translate(&vertices[i], &center);
    }
    if (func_00026F68(&vertices[0].x) == 0)
        drawCorners(s, vertices, z, alpha);
    iosDlPopLayer();
}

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

    gsReg(8, (u64)((int)(s->u48.bits >> 49) & 3) | (u64)((int)(s->u48.bits >> 51) & 3) << 2 |
                 (u64)(((int)(s->u48.bits >> 49) & 3) == 3 ? (1 << log2i(s->u1)) - 1 : s->u0) << 4 |
                 (u64)(((int)(s->u48.bits >> 49) & 3) != 3 ? s->u1 - 1 : 0) << 14 |
                 (u64)(((int)(s->u48.bits >> 51) & 3) == 3 ? (1 << log2i(s->v1)) - 1 : s->v0)
                     << 24 |
                 (u64)(((int)(s->u48.bits >> 51) & 3) != 3 ? s->v1 - 1 : 0) << 34);
    switch (((s->u48.bits >> 44) & 3)) {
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
    switch ((int)(s->u48.bits >> 40) & 0xF) {
    case 0:
        ret = 0;
        break;
    case 1:
        gsReg(0x42, 0x8000000044ULL);
        break;
    case 2:
        gsReg(0x42, 0x8000000048ULL);
        break;
    case 3:
        gsReg(0x42, 0x8000000042ULL);
        break;
    case 4:
    case 5:
    case 6:
        gsReg(0x42, 0x8000000054ULL);
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

int setVertexPos(float *v, Sprite *s, int mode, float scaleX, float scaleY)
{
    int w;
    int h;
    float t;
    float lw;
    float rw;
    float th;
    float bh;

    switch (mode) {
    case 3:
        v[0] = s->x;
        v[1] = s->y - scaleY * s->scaleY * 0.5f;
        v[2] = s->x + scaleX * s->scaleX;
        v[3] = s->y + scaleY * s->scaleY * 0.5f;
        break;
    case 4:
        v[0] = s->x - scaleX * s->scaleX * 0.5f;
        v[1] = s->y - scaleY * s->scaleY * 0.5f;
        v[2] = s->x + scaleX * s->scaleX * 0.5f;
        v[3] = s->y + scaleY * s->scaleY * 0.5f;
        break;
    case 5:
        v[0] = s->x - scaleX * s->scaleX;
        v[1] = s->y - scaleY * s->scaleY * 0.5f;
        v[2] = s->x;
        v[3] = s->y + scaleY * s->scaleY * 0.5f;
        break;
    }
    w = getDrawScreenWidth() >> 1;
    h = getDrawScreenHeight() >> 1;
    lw = (float)-w;
    if (v[0] < lw && v[2] < lw)
        goto ret1;
    rw = (float)w;
    if (rw < v[0] && rw < v[2])
        goto ret1;
    th = (float)-h;
    if (v[1] < th && v[3] < th)
        goto ret1;
    bh = (float)h;
    if (bh < v[1] && bh < v[3]) {
    ret1:
        return 1;
    }
    return 0;
}

void spriteDrawSpriteUV(Sprite *s, int mode, float c, float d, float scale)
{
    float v[4];

    if (setVertexPos(v, s, mode, c, d) != 0)
        return;
    scale = scale * (s->fade * (float)s->a * scale);
    if (scale > 0.0f) {
        u64 lo;
        u64 col;
        u64 m;
        int i0;
        int i1;

        iosDlPushLayer(0x1A);
        texTransRequest((int)s->tex, 0, 0);
        gsRegBegin();
        gsReg(0, ((u64)func_00028E90(s, v) << 6) | 0x116);
        lo = ((u64)0xFE00 << 46) | (u64)s->r;
        col = lo | ((u64)s->b << 16 | (u64)s->g << 8);
        gsReg(1, col | (u64)(unsigned int)scale << 24);
        scale = 16.0f;
        m = (u64)-1 << 32;
        gsReg(3, (u64)((s->u0 << 4) + 8) | ((u64)((s->v0 << 4) + 8) << 16));
        i0 = (int)v[0];
        i1 = (int)v[1];
        gsReg(4, (u64)((i0 << 4) + (int)((v[0] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[1] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(3, (u64)((s->u1 << 4) + 8) | ((u64)((s->v1 << 4) + 8) << 16));
        i0 = (int)v[2];
        i1 = (int)v[3];
        gsReg(4, (u64)((i0 << 4) + (int)((v[2] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[3] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(0x47, 0x5900D);
        gsReg(8, 5);
        gsRegEnd();
        iosDlPopLayer();
    }
}

void spriteDrawSpriteST(Sprite *s, int mode, float c, float d, float scale)
{
    float v[4];
    STPair st = {*(int *)&s->s0, *(int *)&s->t0, *(int *)&s->s1, *(int *)&s->t1};

    if (setVertexPos(v, s, mode, c, d) != 0)
        return;
    scale = scale * (s->fade * (float)s->a * scale);
    if (scale > 0.0f) {
        u64 lo;
        u64 col;
        u64 m;
        int i0;
        int i1;

        iosDlPushLayer(0x1A);
        texTransRequest((int)s->tex, 0, 0);
        gsRegBegin();
        gsReg(0, ((u64)func_00028E90(s, v) << 6) | 0x16);
        lo = ((u64)0xFE00 << 46) | (u64)s->r;
        col = lo | ((u64)s->b << 16 | (u64)s->g << 8);
        gsReg(1, col | (u64)(unsigned int)scale << 24);
        scale = 16.0f;
        m = (u64)-1 << 32;
        gsReg(2, (u64)st.s0 | ((u64)st.t0 << 32));
        i0 = (int)v[0];
        i1 = (int)v[1];
        gsReg(4, (u64)((i0 << 4) + (int)((v[0] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[1] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(2, (u64)st.s1 | ((u64)st.t1 << 32));
        i0 = (int)v[2];
        i1 = (int)v[3];
        gsReg(4, (u64)((i0 << 4) + (int)((v[2] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[3] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(0x47, 0x5900D);
        gsReg(8, 5);
        gsRegEnd();
        iosDlPopLayer();
    }
}

static inline int IsOutOfScreen(float *v)
{
    int w = getDrawScreenWidth() >> 1;
    int h = getDrawScreenHeight() >> 1;

    if ((v[0] < -w && v[2] < -w) || (w < v[0] && w < v[2]) || (v[1] < -h && v[3] < -h) ||
        (h < v[1] && h < v[3]))
        return 1;
    return 0;
}

void spriteDrawSpriteUV2(Sprite *s, float *v, float c, float scale)
{
    if (IsOutOfScreen(v))
        return;
    scale = scale * (s->fade * (float)s->a * scale);
    if (scale > 0.0f) {
        u64 lo;
        u64 col;
        u64 m;
        int i0;
        int i1;

        iosDlPushLayer(0x1A);
        texTransRequest((int)s->tex, 0, 0);
        gsRegBegin();
        gsReg(0, ((u64)func_00028E90(s, v) << 6) | 0x116);
        lo = ((u64)0xFE00 << 46) | (u64)(int)(s->r * c);
        col = lo | ((u64)(int)(s->b * c) << 16 | (u64)(int)(s->g * c) << 8);
        gsReg(1, col | (u64)(unsigned int)scale << 24);
        scale = 16.0f;
        m = (u64)-1 << 32;
        gsReg(3, (u64)((s->u0 << 4) + 8) | ((u64)((s->v0 << 4) + 8) << 16));
        i0 = (int)v[0];
        i1 = (int)v[1];
        gsReg(4, (u64)((i0 << 4) + (int)((v[0] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[1] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(3, (u64)((s->u1 << 4) + 8) | ((u64)((s->v1 << 4) + 8) << 16));
        i0 = (int)v[2];
        i1 = (int)v[3];
        gsReg(4, (u64)((i0 << 4) + (int)((v[2] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[3] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(0x47, 0x5900D);
        gsReg(8, 5);
        gsRegEnd();
        iosDlPopLayer();
    }
}

void spriteDrawSpriteST2(Sprite *s, float *v, float c, float scale)
{
    STPair st = {*(int *)&s->s0, *(int *)&s->t0, *(int *)&s->s1, *(int *)&s->t1};

    if (IsOutOfScreen(v))
        return;
    scale = scale * (s->fade * (float)s->a * scale);
    if (scale > 0.0f) {
        u64 lo;
        u64 col;
        u64 m;
        int i0;
        int i1;

        iosDlPushLayer(0x1A);
        texTransRequest((int)s->tex, 0, 0);
        gsRegBegin();
        gsReg(0, ((u64)func_00028E90(s, v) << 6) | 0x16);
        lo = ((u64)0xFE00 << 46) | (u64)(int)(s->r * c);
        col = lo | ((u64)(int)(s->b * c) << 16 | (u64)(int)(s->g * c) << 8);
        gsReg(1, col | (u64)(unsigned int)scale << 24);
        scale = 16.0f;
        m = (u64)-1 << 32;
        gsReg(2, (u64)st.s0 | ((u64)st.t0 << 32));
        i0 = (int)v[0];
        i1 = (int)v[1];
        gsReg(4, (u64)((i0 << 4) + (int)((v[0] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[1] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(2, (u64)st.s1 | ((u64)st.t1 << 32));
        i0 = (int)v[2];
        i1 = (int)v[3];
        gsReg(4, (u64)((i0 << 4) + (int)((v[2] - i0) * scale) + 0x8000) |
                     (u64)((i1 << 4) + (int)((v[3] - i1) * scale) + 0x8000) << 16 | m);
        gsReg(0x47, 0x5900D);
        gsReg(8, 5);
        gsRegEnd();
        iosDlPopLayer();
    }
}

void *spriteCreateObject(void *heap, SpriteTexture *tex)
{
    Sprite *s = iosMallocAlign(heap, 0x50, 0x10);
    spriteInitObject(s, tex);
    return s;
}

void spriteDeleteObject(Sprite *s)
{
    iosFree(s);
}

void spriteSetPosition(Sprite *s, float x, float y)
{
    s->x = x;
    s->y = y;
}

void spriteSetTextureCoordinateST(Sprite *s, float u, float v, float w, float h)
{
    s->u48.flags.uvMode = 1;
    s->s0 = u;
    s->t0 = v;
    s->s1 = u + w;
    s->t1 = v + h;
}

void spriteSetTextureCoordinateSTFromUV(Sprite *s, float u, float v, float w, float h)
{
    SpriteTexInfo *info = s->tex->info;
    float invWidth = 1.0f / (1 << info->size.tw);
    float invHeight = 1.0f / (1 << info->size.th);

    s->u48.flags.uvMode = 1;
    u += 0.5f;
    v += 0.5f;
    s->s0 = u * invWidth;
    s->s1 = (u + w) * invWidth;
    s->t0 = v * invHeight;
    s->t1 = (v + h) * invHeight;
}

void spriteSetTextureCoordinateUV(Sprite *s, float u, float v, float w, float h)
{
    s->u0 = (int)u;
    s->v0 = (int)v;
    s->u1 = (int)(u + w);
    s->v1 = (int)(v + h);
    s->u48.flags.uvMode = 0;
    s->w = w;
    s->h = h;
}

void spriteSetColor(Sprite *s, int r, int g, int b, int a)
{
    s->r = r;
    s->g = g;
    s->b = b;
    s->a = a;
}

void spriteSetScale(Sprite *s, float x, float y)
{
    s->scaleX = x;
    s->scaleY = y;
}

void spriteSetRotation(Sprite *s, float rotation)
{
    s->u48.rotation = rotation;
}

void spriteSetBlendMode(Sprite *s, unsigned int mode, unsigned int source, unsigned int destination)
{
    s->u48.flags.mode = mode;
    s->u48.flags.source = source;
    s->u48.flags.destination = destination;
}

void spriteSetFade(Sprite *s, float fade)
{
    s->fade = fade;
}

void spriteSetPriority(Sprite *s, signed char priority)
{
    s->u48.order.priority = priority;
}

void *getSpriteDispFlag(void)
{
    return D_00136240;
}
