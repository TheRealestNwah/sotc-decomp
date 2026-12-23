/* Creates a script character object from its definition, puts it into the layout groups and creates up to four
   collision alias objects for it. The nested parts of CharParam give the Original's order of the stores. */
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
    LayoutParam p0;
    struct {
        void *w7C;
        int w80;
        void *w84, *w88;
        int w8C;
        void *w90;
        int w94, w98;
        float w9C, wA0, wA4, wA8, wAC, wB0, wB4, wB8, wBC, wC0, wC4, wC8, wCC, wD0;
        int wD4;
        void *wD8;
    } p1;
    struct {
        float wDC;
    } p2;
    struct {
        float wE0;
        void *wE4;
        int wE8, wEC, wF0;
        void *wF4, *wF8, *wFC, *w100, *w104, *w108, *w10C, *w110, *w114, *w118;
    } p3;
    struct {
        int w11C, w120, w124, w128, w12C, w130, w134;
        void *w138, *w13C;
        int w140;
        void *w144;
        int w148;
    } p4;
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
extern void *CreateScriptCharObj(void *, int, CharParam);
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
        CharParam p = {
            {def->w0, 0, model, cloth, shadow, collision, 0, 0, dldElement(&def->w128), info->w20, info->w0,
             info->w4, info->w8, info->wC, info->w2C, -1, info->w10, dldElement(&def->w110),
             dldElement(&def->w114), info->w14, info->w18, info->w24, 0, 0, DispLayoutObjModel, 0,
             ClipLayoutObjModel, CalcLightLayoutObj, def->w108, info->w28, 0},
            {dldElement(&def->wDC), def->w8, motion, dldElement(&def->wE4), def->wD4, D_00136C10 + 0x60,
             def->w4C, def->w48, def->w44, def->w74, def->w88, def->w98, def->w94, def->w8C, def->w90,
             def->w5C, def->wAC, def->wB4, def->wB8, def->wBC, def->w54, def->w60, def->w40, &def->wD0},
            {def->wC0},
            {def->wCC, &def->w104, def->w58, info->w30, 0, &def->wF0, &def->wF4, &def->wF8, &def->wDC,
             &def->wD8, D_00136C10 + 0x18, t2,
             dldElement(&def->wE8) != 0 ? dldElement(&def->wE8) : dldElement(&def->wDC), &def->wB0, def},
            {def->wFC, 0, def->w100, a3, 0, t3, def->w124, &def->w14C, def->w150,
             GetSkeletonFocusNodeDirect(dldElement(&def->w10C)), dldElement(&def->w118), def->w15C},
        };

        obj = CreateScriptCharObj(owner, 0, p);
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
                    void *alias = createCollisionAlias(owner, &p.p0, obj, col, t1, a3, t3);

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
}
