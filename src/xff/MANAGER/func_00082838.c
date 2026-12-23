extern int DldSysUndefSymbol;
typedef struct {
    char pad0[0xC];
    int size;
} DldType;
typedef struct {
    char pad0[8];
    DldType *type;
    char padC[4];
    char *data;
} DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}
typedef struct {
    int w0, w4, w8, wC, w10, w14;
    float w18;
    int w1C, w20;
    void *w24; /* a pointer: loading it as int schedules the load too early */
    int w28, w2C, w30, w34;
} LayoutInfo;
typedef struct {
    int w0;
    int w4;
    int w8;
    int wC;
    int *w10;
    int w14;
    int w18;
    int w1C;
    int w20;
    void *w24;
} AliasDef;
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
        void *w60;
        int w64;
        void *w68;
        void *w6C;
        int w70;
        int w74;
        int w78;
    } head;
    struct {
        int w7C;
        int w80;
        int w84;
        int w88;
        int w8C;
        int w90;
        int w94;
        int w98;
        int w9C;
        int wA0;
    } tail;
} AliasInitParam;

extern void DispLayoutObjModel();
extern void ClipLayoutObjModel();
extern void CalcLightLayoutObj();

static inline int kindFlags(int a1, AliasDef *ad, LayoutInfo *info)
{
    int f;

    if (ad->wC == 0) {
        int w = info->w34;

        if (a1 != 0 || ad->w8 != 0)
            f = ad->w24 == 0 ? w | 6 : -1;
        else
            f = w;
    } else
        f = -1;
    return f;
}

/* Builds the layout class init parameters for an alias layout object, from its alias definition and
 * the info block. */
static void func_00082838(AliasInitParam *out, int a1, int a2, void *owner, AliasDef *ad,
                          LayoutInfo *info, int t2, int t3, int s0, int s1)
{
    AliasInitParam r;

    r = (AliasInitParam){{ad->w0,
                          ad->w4,
                          a1,
                          ad->w8,
                          a2,
                          ad->wC,
                          0,
                          0,
                          (ad->w10 != 0 ? (int)dldElement(ad->w10) : 0),
                          info->w20,
                          info->w0,
                          info->w4,
                          info->w8,
                          info->wC,
                          info->w2C,
                          kindFlags(a1, ad, info),
                          info->w10,
                          0,
                          0,
                          info->w14,
                          info->w18,
                          (int)info->w24,
                          0,
                          0,
                          ad->w24 != 0 ? ad->w24 : (void *)DispLayoutObjModel,
                          0,
                          ClipLayoutObjModel,
                          CalcLightLayoutObj,
                          ad->w14,
                          info->w28,
                          0},
                         {ad->w18, t2, ad->w1C, t3, s0, s1, 0, 0, 0, ad->w20}};
    *out = r;
}
