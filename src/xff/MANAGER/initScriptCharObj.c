#ifdef NONMATCHING
/* Parked attempt: 21 diffs, same size (850 words) and frame, with -fno-strict-aliasing.
   Creates a script character object from its definition, puts it into the layout groups and creates up to four
   collision alias objects for it.
   The Original seems to have scheduled the fill of p as if blocks ended before p.l.w70, p.wE0 and p.w11C. The
   "+m" asm statements at the last two raise the earlier stores' priority; the last asm keeps info in $s0. */
typedef struct { float v[4]; } __attribute__((aligned(16))) Vec4;
extern int DldSysUndefSymbol;
extern char *D_00136C10;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol)
               ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size
               : 0;
}
typedef struct { Vec4 v[4]; } GeoPtr;
typedef struct { char pad0[8]; void *data; } DldRes;
typedef struct {
    int w0, w4, w8, wC, w10, w14;
    float w18;
    int w1C, w20;
    void *w24;
    int w28, w2C, w30, w34;
} LayoutInfo;
typedef struct {
    int w0, w4;
    void *w8, *wC, *w10, *w14;
    int w18, w1C;
    void *w20;
    int w24, w28, w2C, w30, w34, w38, w3C, w40;
    void *w44, *w48;
    int w4C;
    float w50;
    void *w54;
    int w58, w5C;
    void *draw;
    int w64;
    void *clip, *light;
    int w70, w74, w78;
} LayoutParam;
typedef struct {
    LayoutParam l;
    void *w7C;
    int w80;
    void *w84, *w88;
    int w8C;
    void *w90;
    int w94, w98;
    float w9C, wA0, wA4, wA8, wAC, wB0, wB4, wB8, wBC, wC0, wC4, wC8, wCC, wD0;
    int wD4;
    void *wD8;
    float wDC, wE0;
    void *wE4;
    int wE8, wEC, wF0;
    void *wF4, *wF8, *wFC, *w100, *w104, *w108, *w10C, *w110, *w114, *w118;
    int w11C, w120, w124, w128, w12C, w130, w134;
    void *w138, *w13C;
    int w140;
    void *w144;
    int w148;
} CharParam;
typedef struct {
    LayoutParam l;
    void *w7C;
    int w80, w84, w88;
    void *w8C;
    int w90, w94, w98, w9C, wA0;
} AliasParam;
typedef struct {
    int w0, w4;
    short w8, wA;
    int wC, w10, w14, w18, w1C, w20, w24[4];
    int w34, w38, w3C, w40;
    float w44;
    int w48, w4C, w50;
    float w54;
    int w58;
    float w5C, w60, w64, w68, w6C, w70, w74, w78, w7C, w80, w84, w88, w8C;
    float w90, w94, w98, w9C, wA0, wA4, wA8, wAC;
    float wB0, wB4, wB8, wBC, wC0, wC4, wC8, wCC;
    int wD0, wD4, wD8, wDC, wE0, wE4, wE8, wEC, wF0, wF4, wF8, wFC;
    int w100, w104, w108, w10C, w110, w114, w118, w11C, w120;
    int w124, w128;
    char p12C[0x20];
    int w14C;
    char w150[0xC];
    int w15C;
} CharDef;

extern float IdentityQuaternion[4];
extern float ZeroPoint[4];
extern void DispLayoutObjModel();
extern void ClipLayoutObjModel();
extern void CalcLightLayoutObj();
extern int GetSkeletonFocusNodeDirect(void *);
extern void *CreateScriptCharObj(void *, int, void *);
extern void *CreateAliasScriptLayoutObj(void *, int, void *, void *);
extern int CheckLayoutObjChainExist(void *);
extern char *GetCharacterClass(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void SetGeometryPointerNodePosState(void *, void *, int, void *, void *);
extern int GetLayoutObjCollisionEnableFlag(void *);
extern void SetLayoutObjCollisionEnableFlag(void *, int);
extern void *memset(void *, int, unsigned int);

static inline void *createCollisionAlias(void *owner, LayoutParam *l, void *obj, void *col, void *t1, int a3, int t3)
{
    AliasParam a;
    GeoPtr gp;
    void *alias;

    memset(&a, 0, sizeof(a));
    a.w7C = t1;
    a.w84 = 0x1000;
    a.w88 = a3;
    a.w8C = obj;
    a.w90 = t3;
    a.l = *l;
    SetGeometryPointerNodePosState(&gp, obj, 0, IdentityQuaternion, ZeroPoint);
    a.l.w0 = (int)"\245\263\245\352\245\270\245\347\245\363\245\250\245\244\245\352\245\242\245\271";
    a.l.w8 = 0;
    a.l.wC = 0;
    a.l.w10 = 0;
    a.l.w14 = col;
    a.l.w24 = (int)&gp;
    a.l.w54 = 0;
    a.l.draw = DispLayoutObjModel;
    a.l.clip = ClipLayoutObjModel;
    a.l.w74 = 0;
    alias = CreateAliasScriptLayoutObj(owner, 0, &a, obj);
    if (alias != 0)
        SetLayoutObjCollisionEnableFlag(alias, GetLayoutObjCollisionEnableFlag(obj));
    return alias;
}

void *initScriptCharObj(void *owner, CharDef *def, LayoutInfo *info, int a3, void *group, void *t1, void *t2, int t3)
{
    CharParam d;
    void *motion = 0;
    void *model;
    void *shadow;
    void *cloth;
    void *collision;
    DldRes *e;
    void *obj;
    void **out;
    int *h;
    int i;
    int *mh = &def->wC;

    if (mh != 0)
        motion = ((DldRes *)dldElement(mh))->data;
    e = dldElement(&def->w14);
    model = e != 0 ? e->data : 0;
    e = dldElement(&def->w1C);
    shadow = e != 0 ? e->data : 0;
    if (motion == 0 && dldElement(mh) != 0)
        return 0;
    if (model == 0 && dldElement(&def->w14) != 0)
        return 0;
    if (shadow == 0 && dldElement(&def->w1C) != 0)
        return 0;
    collision = dldElement(&def->w20);
    cloth = dldElement(&def->w18);
    {
        CharParam p;
        int x30;

        p.l.w0 = def->w0;
        p.l.w4 = 0;
        p.l.w8 = model;
        p.l.wC = cloth;
        p.l.w10 = shadow;
        p.l.w14 = collision;
        p.l.w18 = 0;
        p.l.w1C = 0;
        p.l.w20 = dldElement(&def->w128);
        p.l.w24 = info->w20;
        p.l.w28 = info->w0;
        p.l.w2C = info->w4;
        p.l.w30 = info->w8;
        p.l.w34 = info->wC;
        p.l.w38 = info->w2C;
        p.l.w3C = -1;
        p.l.w40 = info->w10;
        p.l.w44 = dldElement(&def->w110);
        p.l.w48 = dldElement(&def->w114);
        p.l.w4C = info->w14;
        p.l.w50 = info->w18;
        p.l.w54 = info->w24;
        p.l.w58 = 0;
        p.l.w5C = 0;
        p.l.draw = DispLayoutObjModel;
        p.l.w64 = 0;
        p.l.clip = ClipLayoutObjModel;
        p.l.light = CalcLightLayoutObj;
        p.l.w70 = def->w108;
        p.l.w74 = info->w28;
        p.l.w78 = 0;
        p.w7C = dldElement(&def->wDC);
        p.w80 = def->w8;
        p.w84 = motion;
        p.w88 = dldElement(&def->wE4);
        p.w8C = def->wD4;
        p.w90 = D_00136C10 + 0x60;
        p.w94 = def->w4C;
        p.w98 = def->w48;
        p.w9C = def->w44;
        p.wA0 = def->w74;
        p.wA4 = def->w88;
        p.wA8 = def->w98;
        p.wAC = def->w94;
        p.wB0 = def->w8C;
        p.wB4 = def->w90;
        p.wB8 = def->w5C;
        p.wBC = def->wAC;
        p.wC0 = def->wB4;
        p.wC4 = def->wB8;
        p.wC8 = def->wBC;
        p.wCC = def->w54;
        p.wD0 = def->w60;
        p.wD4 = def->w40;
        p.wD8 = &def->wD0;
        p.wDC = def->wC0;
        x30 = info->w30;
        p.wE0 = def->wCC;
        p.wE4 = &def->w104;
        p.wE8 = def->w58;
        p.wEC = x30;
        __asm__("" : "+m"(p.wDC) : "m"(p.wD0), "m"(p.wD4), "m"(p.wD8));
        p.wF0 = 0;
        p.wF4 = &def->wF0;
        p.wF8 = &def->wF4;
        p.wFC = &def->wF8;
        p.w100 = &def->wDC;
        p.w104 = &def->wD8;
        p.w108 = D_00136C10 + 0x18;
        p.w10C = t2;
        p.w110 = dldElement(&def->wE8) != 0 ? dldElement(&def->wE8) : dldElement(&def->wDC);
        p.w114 = &def->wB0;
        p.w118 = def;
        __asm__("" : "+m"(p.w118) : "m"(p.w110), "m"(p.w114));
        p.w11C = def->wFC;
        p.w120 = 0;
        p.w124 = def->w100;
        p.w128 = a3;
        p.w12C = 0;
        p.w130 = t3;
        p.w134 = def->w124;
        p.w138 = &def->w14C;
        p.w13C = def->w150;
        p.w140 = GetSkeletonFocusNodeDirect(dldElement(&def->w10C));
        p.w144 = dldElement(&def->w118);
        p.w148 = def->w15C;
        d = p;
    }
    obj = CreateScriptCharObj(owner, 0, &d);
    __asm__("" :: "r"(info));
    if (obj != 0) {
        if (cloth != 0 && CheckLayoutObjChainExist(obj) != 0)
            isysAddGroupWithLinkParam(obj, D_00136C10 + 0x18, 0, 0);
        if (dldElement(&def->w128) != 0) {
            char *base = D_00136C10 + 0x1C;
            char *dp = dldElement(&def->w128);
            char *link = base + 4;
            int *slot = (int *)(dp + 0x34);
            int n;

            for (n = 0xF; n >= 0; n--) {
                int v = *slot++;
                if (v != 0)
                    isysAddGroupWithLinkParam(obj, link, 0, 0);
                link += 4;
            }
        }
        out = (void **)(GetCharacterClass(obj) + 0x5B0);
        h = def->w24;
        for (i = 4; i-- != 0; out++, h++) {
            void *col = dldElement(h);

            if (col != 0) {
                void *alias = createCollisionAlias(owner, &d.l, obj, col, t1, a3, t3);

                if (alias != 0) {
                    if (group != 0)
                        isysAddGroupWithLinkParam(alias, group, 0, 0);
                    *out = alias;
                }
            }
        }
    }
    return obj;
}
#else
extern void *initScriptCharObj(void *owner, void *def, void *info, int a3, void *group, void *t1, void *t2, int t3);
#endif
