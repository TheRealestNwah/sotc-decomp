/* Parked attempt: 6 differing words (183/183), with -fno-strict-aliasing. Static
 * window init called from CreateWindowObj: copies the definition's name, title,
 * rect and parameters into the window object, clears its state, calls the
 * optional init callback (def+0x60) and starts the window's script object.
 * Remaining: the scheduler places the f1A0 store right after the f248 load,
 * where the Original stores f1A4 first and f1A0 last. Source order, a chained
 * assignment and a barrier don't move it; a 30-minute permuter run reached 6. */
#ifdef NONMATCHING
typedef struct { int a, b, c, d; } Q16;
typedef struct { long a, b; } D16;
typedef struct { int a, b, c, d; } B16 __attribute__((aligned(8)));
typedef struct { int v[8]; } C32 __attribute__((aligned(8)));

typedef struct {
    unsigned int name;
    unsigned int title;
    Q16 rect;
    char pad18[8];
    D16 d20;
    int w30, w34, w38, w3C, w40;
    unsigned int f44;
    unsigned int f48;
    unsigned int f4C;
    char pad50[0xC];
    int w5C;
    int (*fn60)(int, void *);
    int w64, w68, w6C;
} WinDef;

typedef struct {
    char pad0[0x70];
    char group[4];
    char title[0x24];
    char name[0x100];
    float f198, f19C, f1A0, f1A4;
    Q16 rect;
    unsigned long pad0b : 2;
    unsigned long b2 : 1;
    unsigned long b3 : 1;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
    unsigned long b8 : 1;
    unsigned long b9 : 1;
    unsigned long b10 : 1;
    unsigned long rest : 21;
    unsigned long hi : 32;
    int w1C0, w1C4, w1C8, w1CC, w1D0, w1D4;
    float f1D8, f1DC, f1E0;
    int pad1E4[3];
    C32 color;
    D16 d210;
    B16 b220;
    int w230, w234, w238, pad23C, w240, w244;
    float f248, f24C, f250;
    char pad254[0x3E0 - 0x254];
    int w3E0, w3E4, w3E8, w3EC, w3F0, w3F4, w3F8;
} Win;

typedef struct {
    int pad0;
    int pad4;
    unsigned char type;
    char pad9[0x17];
    Win w;
} Obj;

extern void *memset(void *, int, unsigned int);
extern int iosSPrintf(char *, const char *, ...);
extern void isysInitGroup(void *);
extern void initScriptObj(void *, int *, int);

static int func_000DB0B8(Obj *obj, WinDef *def, int thread, int a3, int t0, int t1)
{
    Win *w = obj->type == 0xC ? &obj->w : 0;
    C32 color = { { 0x80, 0x80, 0x80, 0x80, 1, 0, 0, 0 } };
    B16 b;
    int info[9];

    memset(&b, 0, sizeof(b));
    b.d = 0x40;
    iosSPrintf(w->name, "%s", def->title);
    iosSPrintf(w->title, "%s", def->name);
    isysInitGroup(w->group);
    w->rect = def->rect;
    w->d210 = def->d20;
    w->color = color;
    w->b220 = b;
    w->w230 = def->w30;
    w->w234 = def->w34;
    w->w238 = def->w38;
    w->w240 = def->w3C;
    w->w244 = def->w40;
    w->b2 = 0;
    w->b3 = 0;
    w->b4 = 0;
    *(int *)&w->f248 = 0;
    *(int *)&w->f24C = 0;
    *(int *)&w->f250 = 0;
    w->hi = 0;
    w->b5 = def->f4C;
    w->b8 = 0;
    w->b9 = 0;
    w->b10 = 0;
    w->b6 = def->f44;
    w->b7 = def->f48;
    {
        float z = w->f248;

        w->w1C4 = 0;
        w->w1C0 = 0;
        w->f1A4 = z;
        w->f1DC = z;
        w->f1E0 = z;
        w->f1D8 = z;
        w->f198 = z;
        w->f19C = z;
        w->f1A0 = z;
    }
    w->w1C8 = 0;
    w->w1CC = 0;
    w->w1D0 = 0;
    w->w1D4 = 0;
    w->w3E0 = def->w5C;
    w->w3E4 = 0;
    {
        int (*fn)(int, Win *) = def->fn60;

        w->w3EC = (int)fn;
        w->w3E8 = fn != 0 ? fn(*(int *)obj, w) : 0;
    }
    w->w3F0 = def->w64;
    w->w3F4 = def->w68;
    w->w3F8 = def->w6C;
    memset(info, 0, sizeof(info));
    info[0] = thread;
    info[2] = a3;
    info[3] = t0;
    info[5] = t1;
    initScriptObj(obj, info, *(int *)obj);
    return 1;
}
#endif
