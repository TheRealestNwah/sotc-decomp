#ifdef NONMATCHING
extern int DldSysUndefSymbol;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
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
    int w0, w4, w8, wC, w10, w14, w18, w1C, w20, w24, w28, w2C, w30, w34, w38, w3C, w40, w44, w48, w4C;
    float w50;
    int w54, w58, w5C;
    void *disp;
    int w64;
    void *clip;
    void *light;
    int w70, w74, w78, w7C, w80, w84, w88, w8C, w90, w94, w98, w9C, wA0;
} AliasInitParam;
extern void DispLayoutObjModel();
extern void ClipLayoutObjModel();
extern void CalcLightLayoutObj();

/* Parked attempt: 31 diffs (same size). Remaining: ad lands in $t4 instead of $t6 (the ad->w8/wC copies take
   $t6/$t5), and the w64/w78 zero stores are scheduled late.
   Builds the layout class init parameters for an alias layout object, like setLayoutClassInitParam
   but from an alias definition, with the alias fields appended. */
static void func_00082838(AliasInitParam *out, int a1, int a2, void *owner, AliasDef *ad, LayoutInfo *info, int t2,
                          int t3, int s0, int s1)
{
    AliasInitParam r;
    AliasInitParam p;
    int f;
    int m8 = ad->w8;
    int mC = ad->wC;

    p.w0 = ad->w0;
    p.w4 = ad->w4;
    p.w8 = a1;
    p.wC = ad->w8;
    p.w10 = a2;
    p.w14 = ad->wC;
    p.w18 = 0;
    p.w1C = 0;
    p.w20 = ad->w10 != 0 ? (int)dldElement(ad->w10) : 0;
    p.w24 = info->w20;
    p.w28 = info->w0;
    p.w2C = info->w4;
    p.w30 = info->w8;
    p.w34 = info->wC;
    p.w38 = info->w2C;
    if (mC == 0) {
        int w = info->w34;

        if (a1 != 0 || ad->w8 != 0)
            f = ad->w24 == 0 ? w | 6 : -1;
        else
            f = w;
    } else
        f = -1;
    p.w3C = f;
    p.w40 = info->w10;
    p.w44 = 0;
    p.w48 = 0;
    p.w4C = info->w14;
    p.w50 = info->w18;
    p.w54 = (int)info->w24;
    p.w58 = 0;
    p.w5C = 0;
    p.disp = ad->w24 != 0 ? ad->w24 : (void *)DispLayoutObjModel;
    p.w64 = 0;
    p.clip = ClipLayoutObjModel;
    p.light = CalcLightLayoutObj;
    p.w70 = ad->w14;
    p.w74 = info->w28;
    p.w78 = 0;
    p.w7C = ad->w18;
    p.w80 = t2;
    p.w84 = ad->w1C;
    p.w88 = t3;
    p.w8C = s0;
    p.w90 = s1;
    p.w94 = 0;
    p.w98 = 0;
    p.w9C = 0;
    p.wA0 = ad->w20;
    r = p;
    *out = r;
}
#endif
