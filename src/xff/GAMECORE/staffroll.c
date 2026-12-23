#include "port.h"
#include "gamecore/staffroll.h"

extern void *DldSysUndefSymbol;
extern char SH_StaffRollDefDEFAULT[];
extern char SH_TexListDeftex_staffroll_font_256[];
extern struct { char pad[0x180]; float dt; } gcGlobalVar;
extern char rootPtn[];
extern void *createScriptObj(void *, void *, void *, int, int, int, int, int);
extern void drawDemoBar(int, int, float);
extern void fadeOut(int, int, float);
extern int getDrawScreenHeight(void);
extern int getDrawScreenWidth(void);
extern void gsReg(EE_LONG, EE_LONG);
extern void gsRegBegin(void);
extern void gsRegEnd(void);
extern void iosDlPopLayer(void);
extern void iosDlPushLayer(int);
extern void iosFree(void *);
extern void *iosMallocAlign(int, int, int);
extern int iosSPrintf(char *, const char *, ...);
extern void scrRun(void);
extern int sscanf(const char *, const char *, ...);
extern unsigned int strlen(const char *);
extern char *strstr(const char *, const char *);
extern void texGetSize(void *, int *, int *);
extern void *texSearchMopByName(void *);
extern void texTransRequest(void *, int, int);

extern int D_0017A420[];           /* character widths */
extern int D_0017A820;             /* scroll position */
extern int D_0017A824;             /* line height */
extern int D_0017A828;             /* scroll step, as a shift */
extern int D_0017A82C, D_0017A830; /* font cell width and height */
extern float D_0017A834;           /* fade-out time */
extern float D_0017A838;           /* time left before the fade-out */
extern float D_0017A83C;           /* roll time */
extern int D_0017A840, D_0017A844; /* shadow offset */
extern int D_0017A848;             /* draw the shadow */
extern int D_0017A84C;             /* running */
extern float D_0017A850;           /* opacity */
extern StaffCharName D_0017A858[];
extern int B_00188620[4]; /* left and right edges */
extern int B_00188630[4]; /* top and bottom fade ranges */
extern int B_00188640[4]; /* text colour */

/* Draws one font character as a sprite and returns the x position after it (12.4 fixed point).
 * The corner positions are computed before the texture coordinates, and the CLAMP value's terms are in
 * this order, to give the Original's registers. */
static int staffRollDrawChar(int x, int y, unsigned int c)
{
    int cellW, cellH, charW;
    int s0, t0, s1, t1;
    int x0, y0, x1, y1;
    int u0, v0, u1, v1;

    c &= 0xFF;
    cellW = D_0017A82C;
    cellH = D_0017A830;
    charW = D_0017A420[c];
    s0 = (c & 0xF) * cellW;
    t0 = (c >> 4) * cellH;
    t1 = t0 + cellH;
    s1 = s0 + charW;
    x0 = x + 0x8000;
    y0 = y + 0x8000;
    x1 = x + ((charW + 0x800) << 4);
    y1 = y + ((cellH + 0x800) << 4);
    u0 = (s0 << 4) + 8;
    v0 = (t0 << 4) + 8;
    u1 = (s1 << 4) + 8;
    v1 = (t1 << 4) + 8;

    /* '!' to 'z' */
    if (((c + 0xDF) & 0xFF) < 0x5A) {
        gsReg(8, ((EE_LONG)s0 << 4) | 0xA | ((EE_LONG)s1 << 14) | ((EE_LONG)t0 << 24) | ((EE_LONG)t1 << 34));
        gsReg(3, (EE_LONG)u0 | ((EE_LONG)v0 << 16));
        gsReg(4, (EE_LONG)x0 | ((EE_LONG)y0 << 16) | 0xFFFE524F00000000LL);
        gsReg(3, (EE_LONG)u1 | ((EE_LONG)v1 << 16));
        gsReg(4, (EE_LONG)x1 | ((EE_LONG)y1 << 16) | 0xFFFE524F00000000LL);
    }
    return x + (charW << 4);
}

/* Draws a text line, aligned by its entry type (centre, right, left) and faded near the top and bottom.
 * The screen-centre offset of y is pinned to $v1 so the subtractions get the Original's registers. */
static void staffRollDrawLine(int y, unsigned char *str, int mode)
{
    int alpha = (int)(D_0017A850 * 128.0f);
    int x = 0;
    int line = y >> 4;
    int sw = getDrawScreenWidth();
    int sh = getDrawScreenHeight();
    unsigned char *s;
    int width;
    int px;

    switch (mode) {
    case 0:
    case 1:
        {
            unsigned char *p = str;
            width = 0;
            while (*p != 0)
                width += D_0017A420[*p++];
        }
        x = ((B_00188620[0] + B_00188620[1] - width) >> 1) << 4;
        break;
    case 2:
    case 3:
        {
            unsigned char *p = str;
            width = 0;
            while (*p != 0)
                width += D_0017A420[*p++];
        }
        x = (B_00188620[1] - width) << 4;
        break;
    case 4:
    case 5:
        x = B_00188620[0] << 4;
        break;
    }
    if (line < B_00188630[1] && B_00188630[1] != B_00188630[0]) {
        alpha = B_00188640[3] * (line + (D_0017A824 >> 1) - B_00188630[0]) / (B_00188630[1] - B_00188630[0]);
    } else if (B_00188630[2] < line && B_00188630[2] != B_00188630[3]) {
        alpha = B_00188640[3] * (line + (D_0017A824 >> 1) - B_00188630[3]) / (B_00188630[2] - B_00188630[3]);
    }
    alpha = alpha < 0 ? 0 : (alpha > 0x80 ? 0x80 : alpha);
    {
        register int hy REGPIN("$3");
        int hx;
        hy = (sh >> 1) << 4;
        hx = (sw >> 1) << 4;
        y -= hy;
        x -= hx;
    }
    gsRegBegin();
    gsReg(1, (EE_LONG)B_00188640[0] | ((EE_LONG)B_00188640[1] << 8) | ((EE_LONG)B_00188640[2] << 16) | ((EE_LONG)alpha << 24) | 0x3F80000000000000LL);
    if (D_0017A848 != 0) {
        int yy;
        px = x + D_0017A840;
        yy = y + D_0017A844;
        s = str;
        gsReg(0x42, 0x8000000042LL);
        for (; *s != 0; s++)
            px = staffRollDrawChar(px, yy, *s);
    }
    gsReg(0x42, 0x8000000044LL);
    px = x;
    for (s = str; *s != 0; s++)
        px = staffRollDrawChar(px, y, *s);
    gsRegEnd();
}

/* Draws the page at the scroll position. Returns 1 without the staff-roll font, otherwise whether the
 * last line is still above the bottom of the screen. '_' becomes a space, and the names in D_0017A858
 * become their characters. The count and entries loads go through int indexing, and the token shift loop
 * has an empty asm after p++, to keep the Original's order. */
static int staffRollDrawPage(void *tex)
{
    StaffDef *def = (StaffDef *)((void *)DldSysUndefSymbol == (void *)SH_StaffRollDefDEFAULT ? 0 : SH_StaffRollDefDEFAULT);
    char *font = (void *)DldSysUndefSymbol == (void *)SH_TexListDeftex_staffroll_font_256 ? 0 : SH_TexListDeftex_staffroll_font_256;
    int shift = D_0017A828;
    int top = (D_0017A820 >> shift) << shift;
    int v;
    StaffEntry *e;
    int i;
    int count;
    unsigned char *buf;
    int line;
    int y;

    e = (StaffEntry *)((int *)def)[4];
    count = ((int *)def)[3];
    v = 0;

    if (font == 0) {
        D_0017A84C = 0;
        return 1;
    }
    buf = (unsigned char *)iosMallocAlign((int)rootPtn, 0x400, 0x10);
    texGetSize(tex, &D_0017A82C, &D_0017A830);
    y = top;
    line = y >> 4;
    D_0017A82C >>= 4;
    D_0017A830 >>= 4;
    iosDlPushLayer(0x1C);
    texTransRequest(tex, 0, 0);
    gsRegBegin();
    gsReg(0x14, 0x60);
    gsReg(0x47, 0x31001);
    gsReg(0x42, (0x80LL << 32) | 0x44);
    gsReg(0, 0x156);
    gsRegEnd();
    for (i = 0; i < count; i++, e++) {
        unsigned int j;
        iosSPrintf((char *)buf, "%s", e->name);
        for (j = 0; j < strlen((char *)buf); j++) {
            if (buf[j] == '_')
                buf[j] = ' ';
        }
        switch (e->type) {
        case 10:
            sscanf((char *)buf, "%d %d", &B_00188620[0], &B_00188620[1]);
            break;
        case 11:
            sscanf((char *)buf, "%d %d %d %d", &B_00188630[0], &B_00188630[1], &B_00188630[2], &B_00188630[3]);
            break;
        case 13:
            sscanf((char *)buf, "%d", &D_0017A824);
            break;
        case 14:
            sscanf((char *)buf, "%d %d %d %d", &B_00188640[0], &B_00188640[1], &B_00188640[2], &B_00188640[3]);
            break;
        case 7:
            sscanf((char *)buf, "%d", &v);
            line += v;
            y += v << 4;
            break;
        case 8:
            sscanf((char *)buf, "%d", &v);
            y += (getDrawScreenHeight() << 4) * v;
            line += getDrawScreenHeight() * v;
            break;
        case 9:
            sscanf((char *)buf, "%d", &v);
            y += (getDrawScreenHeight() << 3) * v;
            line += (getDrawScreenHeight() >> 1) * v;
            break;
        case 6:
            sscanf((char *)buf, "%d", &v);
            line += D_0017A824 * v;
            y += (D_0017A824 * v) << 4;
            break;
        case 18:
            sscanf((char *)buf, "%d %d", &D_0017A840, &D_0017A844);
            break;
        case 12:
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5: {
            int mid = line + (D_0017A824 >> 1);
            if (B_00188630[0] < mid && mid < B_00188630[3]) {
                unsigned int k;
                for (k = 0; k < 2; k++) {
                    unsigned char *p;
                    while ((p = (unsigned char *)strstr((char *)buf, D_0017A858[k].name)) != 0) {
                        *p = D_0017A858[k].c;
                        do {
                            p++;
                            ASM_BARRIER("");
                            *p = p[strlen(D_0017A858[k].name) - 1];
                        } while (*p != 0);
                    }
                }
                staffRollDrawLine(y, buf, e->type);
            }
            switch (e->type) {
            case 1:
            case 3:
            case 5:
                line += D_0017A824;
                y += D_0017A824 << 4;
                break;
            }
            break;
        }
        }
    }
    gsRegBegin();
    gsReg(8, 0);
    gsReg(0x47, 0x5100D);
    gsReg(0x42, (0x80LL << 32) | 0x44);
    gsRegEnd();
    iosDlPopLayer();
    iosFree(buf);
    return line < getDrawScreenHeight() - D_0017A824;
}

/* Sums the roll's height by entry type and reads its timing parameters. The entries and count loads go
 * through int indexing to keep the Original's order. */
static int staffRollInitParam(void)
{
    StaffDef *def = (StaffDef *)((void *)DldSysUndefSymbol == (void *)SH_StaffRollDefDEFAULT ? 0 : SH_StaffRollDefDEFAULT);
    StaffEntry *e;
    int count;
    int total = 0;
    int i = 0;
    int v;
    unsigned char *buf;

    e = (StaffEntry *)((int *)def)[4];
    v = 0;
    count = ((int *)def)[3];
    buf = (unsigned char *)iosMallocAlign((int)rootPtn, 0x400, 0x10);
    for (; i < count; i++, e++) {
        unsigned int j;
        iosSPrintf((char *)buf, "%s", e->name);
        for (j = 0; j < strlen((char *)buf); j++) {
            if (buf[j] == '_')
                buf[j] = ' ';
        }
        switch (e->type) {
        case 0:
        case 2:
        case 4:
        case 10:
        case 11:
        case 12:
        case 14:
            break;
        case 15:
            sscanf((char *)buf, "%f", &D_0017A83C);
            break;
        case 16:
            sscanf((char *)buf, "%f", &D_0017A834);
            break;
        case 17:
            sscanf((char *)buf, "%f", &D_0017A838);
            break;
        case 13:
            sscanf((char *)buf, "%d", &D_0017A824);
            break;
        case 7:
            sscanf((char *)buf, "%d", &v);
            total += v << 4;
            break;
        case 6:
            sscanf((char *)buf, "%d", &v);
            total += (D_0017A824 * v) << 4;
            break;
        case 8:
            sscanf((char *)buf, "%d", &v);
            total += (getDrawScreenHeight() << 4) * v;
            break;
        case 9:
            sscanf((char *)buf, "%d", &v);
            total += (getDrawScreenHeight() << 3) * v;
            break;
        case 1:
        case 3:
        case 5:
            total += D_0017A824 << 4;
            break;
        }
    }
    iosFree(buf);
    return total;
}

/* The staff-roll script: sets the parameters, then scrolls until the roll and its fade-out end. The
 * opening stores are in the Original's order. Several other orders give the same words with the globals
 * behind the wrong registers; only the splice step tells them apart. */
static void staffRollThread(int arg)
{
    float total;
    float pos;
    float dt;

    D_0017A824 = 0x10;
    D_0017A828 = 4;
    D_0017A82C = 0x10;
    D_0017A830 = 0x10;
    D_0017A820 = 0;
    D_0017A834 = 2.0f;
    D_0017A838 = 5.0f;
    D_0017A83C = 200.0f;
    D_0017A840 = 8;
    D_0017A844 = 8;
    D_0017A848 = 1;
    D_0017A850 = 1.0f;
    total = staffRollInitParam();
    pos = 0.0f;
    D_0017A84C = 1;
    do {
        B_00188620[0] = 0;
        dt = gcGlobalVar.dt;
        {
            int w = getDrawScreenWidth();
            B_00188630[0] = 0;
            B_00188620[1] = w << 4;
        }
        B_00188630[1] = 0x400;
        B_00188630[2] = (getDrawScreenHeight() - 0x40) << 4;
        B_00188630[3] = getDrawScreenHeight() << 4;
        B_00188640[3] = 0x80;
        B_00188640[2] = 0x80;
        B_00188640[1] = 0x80;
        B_00188640[0] = 0x80;
        if (staffRollDrawPage(arg) != 0) {
            D_0017A838 -= dt;
            if (D_0017A838 < 0.0f) {
                if (D_0017A834 + D_0017A838 < 0.0f)
                    D_0017A84C = 0;
                D_0017A850 = (D_0017A834 + D_0017A838) / D_0017A834;
            }
            dt = 0.0f;
        }
        pos += dt;
        D_0017A820 = -(int)(pos * total / D_0017A83C);
        drawDemoBar(0x1C, 0x40, 1.0f);
        scrRun();
    } while (D_0017A84C != 0);
}

void StaffRollStart(void)
{
    void *m;
    if (D_0017A84C != 0)
        return;
    m = texSearchMopByName("staffroll_font_256");
    createScriptObj(staffRollThread, m, rootPtn, 0x2000, 0, 9, 0, 0);
}

void StaffRollCancel(void)
{
    D_0017A84C = 0;
    fadeOut(0, 0, 3.0f);
}
