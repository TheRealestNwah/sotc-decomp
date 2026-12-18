/* func_000CFFA0: Parked attempt, 130 diffs (164 before -fno-strict-aliasing, set in config/ee_cflags.json). Boss and save-tower map icons (two loops). Was dropped at 206 (real DrawSprite prototype applied); an empty asm (sweep) took it to 164. Remaining: register allocation and scheduling in both loops. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float x, y, z, w; } V4h __attribute__((aligned(8)));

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
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);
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

static void func_000CFFA0(void *menu, float alpha)
{
    int icon = texSearchMopByName(RO_00180C58);
    int *bs = DldSysUndefSymbol != SH_BossStatusDEFAULT ? SH_BossStatusDEFAULT : 0;
    char *boss = (char *)bs[4];
    float fade = SpriteMenuGetFadeByLayer(menu, SpriteMenuGetLayerNoByHash(menu, MakeStrHashValue(RO_00180BE0))) * alpha;
    int i, j;

    if (D_0017B3A0 != 0x63 && D_0017B3A0 != 0 && D_0017B3A0 != 0x17) {
        int *sh = DldSysUndefSymbol != SH_SavePointDEFAULT ? SH_SavePointDEFAULT : 0;
        int count = sh[3];
        char *p = (char *)sh[4];
        for (i = 0; i < count; i++, p += 0x44) {
            if (p[1] == D_0017B3A0) {
                Vec4 area;
                Vec4 pos;
                float mx, my, x, y;
                int tex;
                float zero = 0.0f;
                {
                    V4h t;
                    t.x = -*(float *)(p + 8);
                    t.y = *(float *)(p + 0xC);
                    t.z = -*(float *)(p + 0x10);
                    t.w = 1.0f;
                    *(V4h *)&pos = t;
                }
                YattsukeGetSeamlessAreaCenter(&area, p[0]);
                addXYZ(&pos, &pos, &area);
                getPosOnMap(&pos, &mx, &my);
                mx = (D_0017B398 + mx * 512.0f * 0.1f) * D_0017B3A8;
                my = (D_0017B39C - my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
                tex = texSearchMopByName(RO_00180C20);
                x = mx;
                y = my;
                __asm__ volatile("");
                if (tex != 0) {
                    void *s = spriteCreateObject(rootPtn, tex);
                    spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
                    spriteSetScale(s, D_0017B3A8, D_0017B3A8);
                    spriteSetBlendMode(s, 1, 0, 1);
                    spriteSetPosition(s, x, y);
                    spriteSetRotation(s, zero);
                    spriteDrawSprite(s, 0xFFFFFF, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, fade, 4, -1);
                    spriteDeleteObject(s);
                }
                break;
            }
        }
    }
    for (j = 0; j < D_0017B3A4; j++) {
        Vec4 c;
        V4h pos;
        float mx, my, fr, fc;
        int k, row, col;
        memset(&pos, 0, 0x10);
        pos.x = *(float *)(boss + 0x44);
        pos.y = *(float *)(boss + 0x48);
        pos.z = *(float *)(boss + 0x4C);
        *(V4h *)&c = pos;
        k = *(int *)(boss + 0x14);
        boss += 0xEC;
        getPosOnMap(&c, &mx, &my);
        k = k - 1;
        mx = (D_0017B398 - mx * 512.0f * 0.1f) * D_0017B3A8;
        my = (D_0017B39C + my * 512.0f * 0.1f) * D_0017B3A8 + 32.0f;
        row = k / 4;
        col = k - row * 4;
        fr = row;
        fc = col;
        if (icon != 0) {
            void *s = spriteCreateObject(rootPtn, icon);
            spriteSetColor(s, 0x80, 0x80, 0x80, 0x80);
            spriteSetScale(s, D_0017B3A8 * 0.25f, D_0017B3A8 * 0.25f);
            spriteSetBlendMode(s, 1, 0, 1);
            spriteSetTextureCoordinateST(s, fc * 0.25f, fr * 0.25f, 0.25f, 0.25f);
            spriteSetPosition(s, mx, my);
            spriteSetRotation(s, 0.0f);
            spriteDrawSprite(s, 0xFFFFFF, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f, fade, 3, -1);
            spriteDeleteObject(s);
        }
    }
}

#endif
