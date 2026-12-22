/* Boss markers on the map: for every boss whose flag is clear, projects its position onto the map plane at the
 * map's scale and draws its cell of the 4x4 marker texture there. Needs -fno-strict-aliasing. */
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

extern int *DldSysUndefSymbol;
extern int SH_BossStatusDEFAULT[];
extern char rootPtn[];
extern int _gameFlagChk(int);
extern void *memset(void *, int, unsigned int);
extern void *spriteCreateObject(char *, int);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetScale(void *, float, float);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteSetTextureCoordinateST(void *, float, float, float, float);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
extern void spriteDeleteObject(void *);

static inline void drawCell(int data, float x, float z, float scale, float col, float row, char *map, int tex,
                            float size)
{
    if (data != 0) {
        void *sprite = spriteCreateObject(rootPtn, data);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, scale * size, scale * size);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetTextureCoordinateST(sprite, col * size + 0.01f, row * size + 0.01f, 0.23f, 0.23f);
        spriteSetPosition(sprite, x, z);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0xFFFFFF, F(map, 0x48) + F(map, 0x50), F(map, 0x4C) + F(map, 0x54), 1.0f, 1.0f,
                         0.0f, F(map, 0x14), tex, -1);
        spriteDeleteObject(sprite);
    }
}

static void func_000CED18(char *map)
{
    int *sh = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    int count = sh[3];
    char *list = (char *)sh[4];
    int i;

    for (i = 0; i < count; i++) {
        char *boss = list + i * 0xEC;

        if (_gameFlagChk(I(boss, 0x18)) == 0) {
            Vec4 pos;
            Vec4 p;
            float size = 0.25f;
            float scale;
            float x;
            float height;
            float z;
            float col;
            float row;
            int cell;
            int tex;
            int data;

            memset(&p, 0, 0x10);
            p.f[0] = F(boss, 0x44);
            p.f[1] = F(boss, 0x48);
            p.f[2] = F(boss, 0x4C);
            *(Pair *)&pos = *(Pair *)&p;
            cell = I(boss, 0x14) - 1;
            row = cell / 4;
            col = cell % 4;
            p.q = pos.q;
            data = I(map, 0x70);
            scale = F(map, 0x18);
            tex = I(map, 0x58) - 0x18;
            z = p.f[2] / 600.0f;
            x = p.f[0] / 600.0f;
            height = p.f[1] * -0.067f;
            p.f[1] = height;
            p.f[0] = ((x * F(map, 0x40)) * 0.1f) * scale;
            p.f[2] = (-((z * F(map, 0x40)) * 0.1f + height) * scale) * 0.85714284f;
            pos.q = p.q;
            drawCell(data, pos.f[0], pos.f[2], scale, col, row, map, tex, size);
        }
    }
}
