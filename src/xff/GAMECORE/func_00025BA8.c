/* Staff-roll layout pass: sums heights by entry type. The entries and count loads go through int indexing so gcc keeps the Original order (entries, store, count in the delay slot). */
extern void *DldSysUndefSymbol;
extern char SH_StaffRollDefDEFAULT[];
extern char rootPtn[];
extern int D_0017A824;
extern float D_0017A834;
extern float D_0017A838;
extern float D_0017A83C;
extern void *iosMallocAlign(int, int, int);
extern void iosFree(void *);
extern int iosSPrintf(char *, const char *, ...);
extern int sscanf(const char *, const char *, ...);
extern unsigned int strlen(const char *);
extern int getDrawScreenHeight(void);
extern char RO_0017CD38[]; /* "%s", shared with func_00025330 */
extern char RO_0017CD58[]; /* RO_0017CD58, shared with func_00025330 */

typedef struct {
    int type;
    char *name;
} StaffEntry;

typedef struct {
    char pad[0xC];
    int count;
    StaffEntry *entries;
} StaffDef;

static int func_00025BA8(void)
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
        iosSPrintf((char *)buf, RO_0017CD38, e->name);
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
            sscanf((char *)buf, RO_0017CD58, &D_0017A824);
            break;
        case 7:
            sscanf((char *)buf, RO_0017CD58, &v);
            total += v << 4;
            break;
        case 6:
            sscanf((char *)buf, RO_0017CD58, &v);
            total += (D_0017A824 * v) << 4;
            break;
        case 8:
            sscanf((char *)buf, RO_0017CD58, &v);
            total += (getDrawScreenHeight() << 4) * v;
            break;
        case 9:
            sscanf((char *)buf, RO_0017CD58, &v);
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

/* Staff-roll main loop: sets the roll parameters, sums the entry heights through func_00025BA8, then scrolls until the roll ends (func_00025670 reports the end, after which the fade runs out). Needs -fno-strict-aliasing. The opening stores are in the Original's source order (D_0017A824, D_0017A828, D_0017A82C, D_0017A830, then D_0017A820 = 0 before the float stores; D_0017A840 before D_0017A844), which fixes the address and constant registers. Several other orders give the same words with the globals behind the wrong registers; only the splice step tells them apart. */
extern int D_0017A820, D_0017A828, D_0017A82C, D_0017A830;
extern int D_0017A840, D_0017A844, D_0017A848, D_0017A84C;
extern float D_0017A850;
extern int B_00188620[4], B_00188630[4], B_00188640[4];
extern struct { char pad[0x180]; float dt; } gcGlobalVar;
extern int func_00025670(int);
extern int getDrawScreenWidth(void);
extern void drawDemoBar(int, int, float);
extern void scrRun(void);

static void func_00025E00(int arg)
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
    total = func_00025BA8();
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
        if (func_00025670(arg) != 0) {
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
