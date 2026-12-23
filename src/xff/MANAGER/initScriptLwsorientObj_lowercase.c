/* The file name avoids colliding with InitScriptLwsOrientObj.c on case-insensitive file systems. */
#define W(o) (*(int *)((char *)e + (o)))
#define FL(o) (*(float *)((char *)e + (o)))
extern int DldSysUndefSymbol;
extern char *D_00136C10;

typedef struct {
    char pad[0xC];
    int size;
} DldType;
typedef struct {
    char pad[8];
    DldType *type;
    char pad2[4];
    char *data;
} DldTable;

/* The nesting follows the groups the Original's stores fall into. */
typedef struct {
    struct {
        int w0;
        int w4;
        int w8;
        int wC;
        int w10;
        int w14;
        int w18;
        int w1C;
        int w20;
        int w24;
        int w28;
        int w2C;
        int w30;
        int w34;
        int w38;
        int w3C;
        int w40;
        int w44;
        int w48;
        int w4C;
        float w50;
        int w54;
        int w58;
        int w5C;
        int w60;
        int w64;
        int w68;
        int w6C;
        int w70;
        int w74;
        int w78;
    } g4_0;
    struct {
        int w7C;
        int w80;
        int w84;
        int w88;
        int w8C;
        int w90;
        int w94;
        int w98;
        float w9C;
        float wA0;
        float wA4;
        float wA8;
        float wAC;
        float wB0;
        float wB4;
        float wB8;
        float wBC;
        float wC0;
        float wC4;
        float wC8;
        float wCC;
        float wD0;
        int wD4;
        int wD8;
        float wDC;
    } g4_1;
    struct {
        float wE0;
        int wE4;
        int wE8;
        int wEC;
        int wF0;
        int wF4;
        int wF8;
        int wFC;
        int w100;
        int w104;
        int w108;
        int w10C;
        int w110;
        int w114;
        int w118;
        int w11C;
        int w120;
        int w124;
        int w128;
        float w12C;
        int w130;
    } g4_2;
    struct {
        int w134;
        int w138;
        int w13C;
        int w140;
        int w144;
        int w148;
        int w14C;
        int w150;
        int w154;
    } g4_3;
} Def;

extern void *CreateScriptLwsOri(void *, int, Def);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}

#define W(o) (*(int *)((char *)e + (o)))
#define FL(o) (*(float *)((char *)e + (o)))
/* Creates an Lws orient object from a script element (src), the info block and the arguments. */
void *initScriptLwsorientObj(int a0, void *heap, char *src, int *info, int t0, int t1, int t2,
                             int t3, int t4)
{
    char *e;
    char *p14, *p18, *p20;
    int v14, v18, v20;

    e = dldElement((int *)(src + 4));
    p14 = dldElement((int *)(e + 0x14));
    v14 = p14 != 0 ? *(int *)(p14 + 8) : 0;
    p18 = dldElement((int *)(e + 0x18));
    v18 = p18 != 0 ? *(int *)(p18 + 8) : 0;
    p20 = dldElement((int *)(e + 0x20));
    v20 = p20 != 0 ? *(int *)(p20 + 8) : 0;
    if (v14 == 0 && dldElement((int *)(e + 0x14)) != 0)
        return 0;
    if (v20 == 0 && dldElement((int *)(e + 0x20)) != 0)
        return 0;
    if (v18 == 0 && dldElement((int *)(e + 0x18)) != 0)
        return 0;

    {
        Def c = {{W(0),
                  1,
                  0,
                  0,
                  0,
                  0,
                  0,
                  0,
                  (int)dldElement((int *)(e + 0x128)),
                  info[8],
                  info[0],
                  info[1],
                  info[2],
                  info[3],
                  info[0xB],
                  info[0xD] | 7,
                  info[4],
                  0,
                  0,
                  info[5],
                  *(float *)&info[6],
                  info[9],
                  0,
                  0,
                  0,
                  0,
                  0,
                  0,
                  0,
                  info[0xA],
                  0},
                 {(int)dldElement((int *)(e + 0xDC)),
                  *(short *)(e + 8),
                  0,
                  (int)dldElement((int *)(e + 0xE4)),
                  W(0xD4),
                  (int)(D_00136C10 + 0x60),
                  W(0x4C),
                  W(0x48),
                  FL(0x44),
                  FL(0x74),
                  FL(0x88),
                  FL(0x98),
                  FL(0x94),
                  FL(0x8C),
                  FL(0x90),
                  FL(0x5C),
                  FL(0xAC),
                  FL(0xB4),
                  FL(0xB8),
                  FL(0xBC),
                  FL(0x54),
                  FL(0x60),
                  W(0x40),
                  (int)(e + 0xD0),
                  FL(0xC0)},
                 {FL(0xCC),
                  (int)(e + 0x104),
                  W(0x58),
                  info[0xC],
                  0,
                  (int)(e + 0xF0),
                  (int)(e + 0xF4),
                  (int)(e + 0xF8),
                  (int)(e + 0xDC),
                  (int)(e + 0xD8),
                  (int)(D_00136C10 + 0x18),
                  0,
                  (int)(dldElement((int *)(e + 0xE8)) != 0 ? dldElement((int *)(e + 0xE8))
                                                           : dldElement((int *)(e + 0xDC))),
                  (int)(e + 0xB0),
                  (int)e,
                  (int)src,
                  a0,
                  t1,
                  0,
                  *(float *)(src + 0xC) * 0.5f,
                  0},
                 {t2, 0, W(0x100), t0, t3, t4, 0, 0, (int)(e + 0x150)}};

        return CreateScriptLwsOri(heap, 0, c);
    }
}
