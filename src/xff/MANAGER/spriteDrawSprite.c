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

typedef struct {
    float x, y, z;
} Vec3;

extern void iosGetSinCosf(float angle, float *sincos);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void gsReg(int, u64);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void texTransRequest(int, int, int);

#define FLAGS(s) (*(u64 *)&(s)->u48)

static int func_00026F68(float *p);
static void func_00026C80(float *uv, Sprite *sprite, int cell);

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
        float sincos[2];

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
    Vec3 center = {2048.0f, 2048.0f, 0.0f};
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
    /* Open-coded, not an inline function: each caller has its own copy of the constant. */
    {
        Vec3 offset = {0.0f, 0.0f, 1.0f};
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
    if (func_00026F68(&vertices[0].x) == 0) {
        int blend = 1;

        gsRegBegin();
        gsReg(8, (u64)((int)(FLAGS(s) >> 49) & 3) | ((u64)((int)(FLAGS(s) >> 51) & 3) << 2) |
                     ((u64)s->u0 << 4) | ((u64)s->u1 << 14) | ((u64)s->v0 << 24) |
                     ((u64)s->v1 << 34));
        switch ((int)(FLAGS(s) >> 44) & 3) {
        case 1:
            gsReg(0x4A, 0);
            gsReg(0x47, 0x3F001);
            break;
        case 2:
            gsReg(0x47, 0x39001);
            gsReg(0x4A, 0);
            gsReg(0x42, 0x8000000044UL);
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
        switch ((int)(FLAGS(s) >> 40) & 0xF) {
        case 0:
            blend = 0;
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
            blend = 0;
            break;
        }
        if (!((int)(FLAGS(s) >> 48) & 1)) {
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
    iosDlPopLayer();
}
