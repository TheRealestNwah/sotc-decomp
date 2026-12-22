typedef struct {
    unsigned int ref;
    char pad4[0x18];
    float x1C;
    float x20;
    float x24;
    float x28;
    float x2C;
    float x30;
    float x34;
    float x38;
    float x3C;
    float x40;
    float x44;
    char pad48[4];
    float x4C;
    int x50;
    int x54;
    int x58;
} SpriteParam;

typedef struct {
    SpriteParam *p;
    int pad4;
    int tex;
    int padC;
    float fade;
    float alpha;
} SpriteMenuParam;

extern int DldSysUndefSymbol;
extern void spriteInitObject(void *, int);
extern void spriteSetFade(void *, float);
extern void spriteSetPosition(void *, float, float);
extern void spriteSetTextureCoordinateUV(void *, float, float, float, float);
extern void spriteSetColor(void *, unsigned char, unsigned char, unsigned char, unsigned char);
extern void spriteSetScale(void *, float, float);
extern void spriteSetRotation(void *, float);
extern void spriteSetPriority(void *, int);
extern void spriteSetBlendMode(void *, int, int, int);

static inline char *resolveRef(unsigned int *ref)
{
    unsigned int r = *ref & 0x3FFFF;
    int *b = r ? *(int **)((char *)ref - r) : 0;

    return (b != 0 && b != (int *)DldSysUndefSymbol) ? (char *)b[4] : 0;
}

void SpriteMenuSetSpriteObjectParam(void *obj, SpriteMenuParam *mp)
{
    int mode = 0;
    SpriteParam *p = mp->p;
    int tex = mp->tex;

    if (tex == 0)
        tex = *(int *)(resolveRef(&p->ref) + 0xC);
    spriteInitObject(obj, tex);
    spriteSetFade(obj, mp->fade);
    spriteSetPosition(obj, p->x1C, p->x20);
    spriteSetTextureCoordinateUV(obj, p->x2C, p->x30, p->x34, p->x38);
    spriteSetColor(obj, (unsigned int)p->x3C, (unsigned int)p->x40, (unsigned int)p->x44,
                   (unsigned int)mp->alpha);
    spriteSetScale(obj, p->x24, p->x28);
    spriteSetRotation(obj, p->x4C);
    spriteSetPriority(obj, 1);
    switch (p->x50) {
    case 0:
        mode = 0;
        break;
    case 1:
        mode = 1;
        break;
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    case 4:
        mode = 4;
        break;
    case 5:
        mode = 5;
        break;
    case 6:
        mode = 6;
        break;
    }
    spriteSetBlendMode(obj, mode, p->x54, p->x58);
}
extern char rootPtn[];
extern void *iosMallocAlign(void *, int, int);
extern void iosFree(void *);
extern int getDrawScreenHeight(void);
extern void spriteDrawSprite(void *, int, float, float, float, float, float, float, int, int);

typedef struct { float x, y; } OutU;

static int func_00094D40(OutU *, char *, char *);
static void func_00095218(int *, char *, char *, float);
static void func_00095458(int *, char *, char *, int, float);
static void func_000957B0(int *, char *, char *, int, float);

static void func_00095C08(void *unused, char *m, float scale)
{
    float alpha = *(float *)(m + 0xC) * scale;
    int *spr = iosMallocAlign(rootPtn, 0x50, 0x10);
    int i;
    unsigned int f;
    OutU out;

    for (i = 0; i < (int)(((f = *(unsigned int *)(m + 8)) >> 4) & 0x3FF); i++) {
        char *ent = (char *)(i * 0x1C + *(int *)(m + 4));
        char *o = *(char **)ent;
        unsigned int fl = *(unsigned int *)(o + 0x10);

        if (fl & 0x800)
            continue;
        if (fl & 4) {
            SpriteMenuSetSpriteObjectParam(spr, (SpriteMenuParam *)ent);
            if (func_00094D40(&out, m, o) == 0)
                continue;
            *(float *)((char *)spr + 0x30) = out.x;
            *(float *)((char *)spr + 0x34) = out.y;
        draw:
            {
                int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : *(int *)(*(char **)m + 8);
                float lx = *(float *)(m + 0x1C);

                f = *(unsigned int *)(m + 8);

                spriteDrawSprite(spr, *(int *)(m + 0x24), lx, *(float *)(m + 0x20) + (float)dy,
                                 *(float *)(m + 0x28), *(float *)(m + 0x2C), *(float *)(m + 0x30),
                                 (!((f >> 20) & 1) && (*(unsigned int *)(m + 0x38) & 0x1FF)) ? alpha * 0.6f : alpha,
                                 (f >> 14) & 0xF, *(int *)(o + 0x70));
            }
        } else if (fl & 0x10) {
            SpriteMenuSetSpriteObjectParam(spr, (SpriteMenuParam *)ent);
            func_00095218(spr, m, o, alpha);
        } else if (fl & 0x40) {
            SpriteMenuSetSpriteObjectParam(spr, (SpriteMenuParam *)ent);
            {
                unsigned int g = *(unsigned int *)(o + 0x10);
            if (g & 0x2000)
                func_00095458(spr, m, o, (*(int *)(*(char **)(m + 4) + i * 0x1C + 0x18) << 4) >> 24, alpha);
            else if (g & 0xC000)
                func_000957B0(spr, m, o, ((int)g >> 15) & 1, alpha);
            }
        } else if (fl & 0x200) {
            float s;

            SpriteMenuSetSpriteObjectParam(spr, (SpriteMenuParam *)ent);
            s = (float)*(int *)(o + 0xC) * 0.01f;
            {
                register float h __asm__("$f15");
                register float w __asm__("$f14") = *(float *)(o + 0x34);

                h = *(float *)(o + 0x38);
                __asm__("" : "+r"(o) : "f"(h)); /* the UV loads come last, as in the Original */
                spriteSetTextureCoordinateUV(spr, *(float *)(o + 0x2C), *(float *)(o + 0x30), w * s, h);
            }
            spriteSetScale(spr, *(float *)(o + 0x24) * s, *(float *)(o + 0x28));
            goto draw;
        } else {
            SpriteMenuSetSpriteObjectParam(spr, (SpriteMenuParam *)ent);
            {
                int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : *(int *)(*(char **)m + 8);
                float lx = *(float *)(m + 0x1C);

                float a = alpha;

                f = *(unsigned int *)(m + 8);

                spriteDrawSprite(spr, *(int *)(m + 0x24), lx, *(float *)(m + 0x20) + (float)dy,
                                 *(float *)(m + 0x28), *(float *)(m + 0x2C), *(float *)(m + 0x30),
                                 (!((f >> 20) & 1) && (*(unsigned int *)(m + 0x38) & 0x1FF)) ? a * 0.6f : a,
                                 (f >> 14) & 0xF, *(int *)(o + 0x70));
            }
        }
    }
    iosFree(spr);
}
