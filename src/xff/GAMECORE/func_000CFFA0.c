/* Draws the icons of the full map: the save tower of the current area (D_0017B3A0; none for 0, 0x17 and 0x63),
 * then the first D_0017B3A4 bosses, each with its cell of the 4x4 icon texture. Map scroll is D_0017B398/39C and
 * its scale D_0017B3A8. Needs -fno-strict-aliasing (config/ee_cflags.json). */
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    float f[4];
} Vec4;
typedef struct {
    float x, y, z, w;
} V4h __attribute__((aligned(8)));

#define F(b, o) (*(float *)((char *)(b) + (o)))
#define I(b, o) (*(int *)((char *)(b) + (o)))

extern const char RO_00180BE0[];
extern const char RO_00180C20[];
extern const char RO_00180C58[];
extern float D_0017B398;
extern float D_0017B39C;
extern int D_0017B3A0;
extern int D_0017B3A4;
extern float D_0017B3A8;
extern int *DldSysUndefSymbol;
extern int SH_SavePointDEFAULT[];
extern int SH_BossStatusDEFAULT[];
extern char rootPtn[];
extern int MakeStrHashValue(const char *);
extern int SpriteMenuGetLayerNoByHash(void *, int);
extern float SpriteMenuGetFadeByLayer(void *, int);
extern int texSearchMopByName(const char *);
extern void YattsukeGetSeamlessAreaCenter(Vec4 *, int);
extern void getPosOnMap(Vec4 *, float *, float *);
extern void *memset(void *, int, unsigned int);
extern void *spriteCreateObject(char *, int);
extern void spriteDeleteObject(void *);
/* The colour comes third here: that sets up the arguments in the Original's order (same registers). */
extern void spriteDrawSprite(void *, float, float, int, float, float, float, float, int, int);
extern void spriteSetBlendMode(void *, int, int, int);
extern void spriteSetColor(void *, int, int, int, int);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteSetScale(void *, float, float);
extern void spriteSetTextureCoordinateST(void *, float, float, float, float);

static inline void addXYZ(Vec4 *out, Vec4 *a, Vec4 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void drawIcon(int tex, float x, float y, float fade, int layer, int prio)
{
    if (tex != 0) {
        void *sprite = spriteCreateObject(rootPtn, tex);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, D_0017B3A8, D_0017B3A8);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetPosition(sprite, x, y);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0.0f, 0.0f, 0xFFFFFF, 1.0f, 1.0f, 0.0f, fade, layer, prio);
        spriteDeleteObject(sprite);
    }
}

static inline void drawIconCell(float size, int tex, float col, float row, float x, float y, float fade, int layer,
                                int prio)
{
    if (tex != 0) {
        void *sprite = spriteCreateObject(rootPtn, tex);

        spriteSetColor(sprite, 0x80, 0x80, 0x80, 0x80);
        spriteSetScale(sprite, D_0017B3A8 * size, D_0017B3A8 * size);
        spriteSetBlendMode(sprite, 1, 0, 1);
        spriteSetTextureCoordinateST(sprite, col * size, row * size, 0.25f, 0.25f);
        spriteSetPosition(sprite, x, y);
        spriteSetRotation(sprite, 0.0f);
        spriteDrawSprite(sprite, 0.0f, 0.0f, 0xFFFFFF, 1.0f, 1.0f, 0.0f, fade, layer, prio);
        spriteDeleteObject(sprite);
    }
}

static void func_000CFFA0(void *menu, float alpha)
{
    int icon = texSearchMopByName(RO_00180C58);
    int *bs = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *bosses = (char *)bs[4];
    float fade =
        SpriteMenuGetFadeByLayer(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180BE0))) * alpha;
    int i;
    int j;

    if (D_0017B3A0 != 0x63 && D_0017B3A0 != 0 && D_0017B3A0 != 0x17) {
        int *sh = DldSysUndefSymbol != SH_SavePointDEFAULT ? SH_SavePointDEFAULT : 0;
        int count = sh[3];
        char *list = (char *)sh[4];

        for (i = 0; i < count; i++) {
            char *p = list + i * 0x44;

            if (p[1] == D_0017B3A0) {
                Vec4 area;
                Vec4 pos;
                V4h t;
                float mx;
                float my;
                float v;

                v = F(p, 8);
                t.x = -v;
                t.y = F(p, 0xC);
                v = F(p, 0x10);
                t.z = -v;
                t.w = 1.0f;
                *(V4h *)&pos = t;
                YattsukeGetSeamlessAreaCenter(&area, p[0]);
                addXYZ(&pos, &pos, &area);
                __asm__(""); /* one more instruction, or gcc moves rootPtn's address out of the loop */
                getPosOnMap(&pos, &mx, &my);
                mx = (D_0017B398 + mx * 512.0f * 0.1f) * D_0017B3A8;
                my = (D_0017B39C - my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
                {
                    int tex = texSearchMopByName(RO_00180C20);

                    drawIcon(tex, mx, my, fade, 4, -1);
                }
                break;
            }
        }
    }
    for (j = 0; j < D_0017B3A4; j++) {
        char *boss = bosses + j * 0xEC;
        Vec4 pos;
        V4h t;
        float mx;
        float my;
        float col;
        float row;
        int cell;

        memset(&t, 0, 0x10);
        t.x = F(boss, 0x44);
        t.y = F(boss, 0x48);
        t.z = F(boss, 0x4C);
        *(V4h *)&pos = t;
        cell = I(boss, 0x14) - 1;
        getPosOnMap(&pos, &mx, &my);
        mx = (D_0017B398 - mx * 512.0f * 0.1f) * D_0017B3A8;
        my = (D_0017B39C + my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
        row = cell / 4;
        col = cell % 4;
        drawIconCell(0.25f, icon, col, row, mx, my, fade, 3, -1);
    }
}
