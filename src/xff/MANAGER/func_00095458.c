/* Needs -fno-strict-aliasing. spriteDrawSprite takes its six floats before the two ints (pri, then the text's 0x70 field), like func_00095218 and func_00099118. Fixes: a real float `y` (zero, copied from x) for the `+ 0.0f` y offset (original keeps it in f23), alpha as the last float argument in a conditional (`cond ? alpha * 0.6f : alpha`), `fdy` converted before the layout loads, 0.6f, the missing-glyph branch as `if (i > 0) x += w; else x += w * 0.5f`, layout+0x1C read into a local before the flags (fixes its order against pri), and iosSPrintf declared void (fixes the format lui order). The Original finishes the format address (addiu a1) before the table copy and puts `a0 = buf` in the first iosSPrintf's delay slot, which an empty asm after the iosSPrintf call reproduces; the digit table and the "%d" format are RO_00140660 and RO_00140670. */
extern int DldSysUndefSymbol;
extern char RO_00140660[];
extern char RO_00140678[];
extern char RO_00140670[];
extern int getDrawScreenHeight(void);
extern void iosSPrintf(char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
extern void spriteSetPosition(int *, float, float);
extern void spriteSetScale(int *, float, float);
extern void spriteSetTextureCoordinateUV(int *, float, float, float, float);
extern void spriteDrawSprite(int *, int, float, float, float, float, float, float, int, int);

typedef struct {
    char c[11];
} Table11;

static inline char *dldData(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol) ? *(char **)(t + 0x10) : 0;
}

static void func_00095458(int *spr, char *layout, char *text, int width, float alpha)
{
    char *glyphs;
    char *g0;
    Table11 table;
    char buf[16];
    char pad[16];
    int i, j;
    float x;
    float y;
    float f;

    g0 = dldData((unsigned int *)(text + 0x60));
    glyphs = g0;
    if (width > 0 && glyphs != 0) {
        table = *(Table11 *)RO_00140660;
        iosSPrintf(buf, RO_00140670, *(int *)(text + 0xC));
        __asm__ volatile("");
        x = 0.0f;
        y = x;
        if (strlen(buf) < (unsigned int)width) {
            char n = strlen(buf);
            strcpy(pad, buf);
            buf[0] = 0;
            while (strlen(buf) < (unsigned int)(width - n))
                strcat(buf, RO_00140678);
            strcat(buf, pad);
        }
        for (i = 0; (unsigned int)i < strlen(buf); i++) {
            unsigned int found = -1;
            unsigned int k;
            for (k = 0; k < strlen(table.c); k++)
                found = (table.c[k] == buf[i]) ? k : found;
            if ((int)found >= 0) {
                char *g = glyphs + (found << 7);
                if (i > 0)
                    x += *(float *)(g + 0x34) * 0.5f;
                *spr = *(int *)(dldData((unsigned int *)g) + 0xC);
                spriteSetPosition(spr, *(float *)(text + 0x1C) + x, *(float *)(text + 0x20) + y);
                spriteSetScale(spr, *(float *)(g + 0x24), *(float *)(g + 0x28));
                spriteSetTextureCoordinateUV(spr, *(float *)(g + 0x2C), *(float *)(g + 0x30), *(float *)(g + 0x34),
                                             *(float *)(g + 0x38));
                {
                    int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : *(int *)(*(char **)layout + 8);
                    float fdy = (float)dy;
                    float lx = *(float *)(layout + 0x1C);
                    unsigned int flags = *(unsigned int *)(layout + 8);
                    spriteDrawSprite(spr, *(int *)(layout + 0x24),
                                     lx, *(float *)(layout + 0x20) + fdy,
                                     *(float *)(layout + 0x28), *(float *)(layout + 0x2C),
                                     *(float *)(layout + 0x30),
                                     (!((flags >> 20) & 1) && (*(unsigned int *)(layout + 0x38) & 0x1FF)) ? alpha * 0.6f : alpha,
                                     (flags >> 14) & 0xF, *(int *)(text + 0x70));
                }
                f = *(float *)(g + 0x34);
                f *= 0.5f;
                x += f;
            } else {
                if (i > 0)
                    x += *(float *)(glyphs + 0x34);
                else
                    x += *(float *)(glyphs + 0x34) * 0.5f;
            }
        }
    }
}

/* The timer draw. Its " " sign string is the one func_00095458 uses (RO_00140678), so the sign table names it; the time value is read from the text each time it is needed (a local moves it out of $a3), t is shared by both branches, and the divisions are split into steps so gcc does not fold t / 100 / 60 into t / 6000. */
static void func_000957B0(int *spr, char *layout, char *text, int mode, float alpha)
{
    char *glyphs;
    int i;
    unsigned int k;
    int found;
    float x;
    float y;
    int t;

    glyphs = dldData((unsigned int *)(text + 0x60));
    if (glyphs != 0) {
    char table[14] = "0123456789:/-";
    char buf[0x40];
    const char *signs[2] = {RO_00140678, "-"};

    x = 0.0f;
    y = x;
    if (*(int *)(text + 0xC) == 0) {
        iosSPrintf(buf, "/--:--:--");
    } else if (mode) {
        int sg;
        float f;

        t = *(int *)(text + 0xC);
        f = (float)t;
        sg = f < x ? -1 : (x < f ? 1 : 0);
        t *= sg;
        if (t > 5999999)
            t = 5999999;
        {
            int cs = t % 100;
            int s;
            t /= 100;
            s = t % 60;
            t /= 60;
            iosSPrintf(buf, "/%s%d:%02d:%02d", signs[sg < 0], t % 60, s, cs);
        }
    } else {
        int sg;
        float f;

        t = *(int *)(text + 0xC) / 60;
        f = (float)t;
        sg = f < x ? -1 : (x < f ? 1 : 0);
        t *= sg;
        if (t > 3599999)
            t = 3599999;
        {
            int s = t % 60;
            int m;
            t /= 60;
            m = t % 60;
            t /= 60;
            iosSPrintf(buf, "/%s%d:%02d:%02d", signs[sg < 0], t, m, s);
        }
    }
    for (i = 0; (unsigned int)i < strlen(buf); i++) {
        found = -1;
        for (k = 0; k < strlen(table); k++)
            found = (table[k] == buf[i]) ? k : found;
        if (found >= 0) {
            char *g = glyphs + (found << 7);
            float f;

            if (i > 0)
                x += *(float *)(g + 0x34) * 0.5f;
            *spr = *(int *)(dldData((unsigned int *)g) + 0xC);
            spriteSetPosition(spr, *(float *)(text + 0x1C) + x, *(float *)(text + 0x20) + y);
            spriteSetScale(spr, *(float *)(g + 0x24), *(float *)(g + 0x28));
            spriteSetTextureCoordinateUV(spr, *(float *)(g + 0x2C), *(float *)(g + 0x30), *(float *)(g + 0x34),
                                         *(float *)(g + 0x38));
            {
                int dy = getDrawScreenHeight() >= 0x1C0 ? 0 : *(int *)(*(char **)layout + 8);
                float fdy = (float)dy;
                float lx = *(float *)(layout + 0x1C);
                unsigned int flags = *(unsigned int *)(layout + 8);
                spriteDrawSprite(spr, *(int *)(layout + 0x24), lx, *(float *)(layout + 0x20) + fdy,
                                 *(float *)(layout + 0x28), *(float *)(layout + 0x2C), *(float *)(layout + 0x30),
                                 (!((flags >> 20) & 1) && (*(unsigned int *)(layout + 0x38) & 0x1FF)) ? alpha * 0.6f : alpha,
                                 (flags >> 14) & 0xF, *(int *)(text + 0x70));
            }
            f = *(float *)(g + 0x34);
            f *= 0.5f;
            x += f;
        } else if (glyphs) {
            x += *(float *)(glyphs + 0x34);
        }
    }
    }
}
