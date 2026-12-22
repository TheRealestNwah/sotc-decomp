/* Draws an object's marker on the map: projects the world-space offset v onto the map plane at the object's
 * scale, and draws its sprite there unless it has none. */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    long lo;
    long hi;
} Pair;

#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))

extern char rootPtn[];
extern void *spriteCreateObject(char *, int);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetScale(void *, float, float);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
extern void spriteDeleteObject(void *);

static inline void drawMarker(int data, float x, float z, float scale, char *obj, int tex)
{
    if (data != 0) {
        void *sprite = spriteCreateObject(rootPtn, data);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, scale, scale);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetPosition(sprite, x, z);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0xFFFFFF, F(obj, 0x48) + F(obj, 0x50), F(obj, 0x4C) + F(obj, 0x54), 1.0f, 1.0f,
                         0.0f, F(obj, 0x14), tex, -1);
        spriteDeleteObject(sprite);
    }
}

static void func_000CE428(float *v, char *obj)
{
    Vec4 pos;
    Vec4 p;
    float scale;
    float x;
    float height;
    float z;
    int tex;
    int data;

    p.f[0] = -v[0];
    p.f[1] = v[1];
    p.f[2] = -v[2];
    p.f[3] = 1.0f;
    *(Pair *)&pos = *(Pair *)&p;
    p.q = pos.q;
    z = p.f[2] / 600.0f;
    x = p.f[0] / 600.0f;
    height = p.f[1] * -0.067f;
    scale = F(obj, 0x18);
    tex = I(obj, 0x58) - 0x18;
    data = I(obj, 0x74);
    p.f[1] = height;
    p.f[0] = ((x * F(obj, 0x40)) * 0.1f) * scale;
    p.f[2] = (-((z * F(obj, 0x40)) * 0.1f + height) * scale) * 0.85714284f;
    pos.q = p.q;
    drawMarker(data, pos.f[0], pos.f[2], scale, obj, tex);
}
