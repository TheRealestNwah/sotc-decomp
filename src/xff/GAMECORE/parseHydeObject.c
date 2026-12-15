/* parseHydeObject sets the hide flags of layout object id (and, recursively, its linked
 * children) when it is in the handle table tbl. -fno-strict-aliasing: the Original reloads
 * the layout's 0x144 word after the hide-flag bit-field store. findHyde reuses one variable
 * for the loaded id and the result so if-conversion can't hoist the = 1 above the compare;
 * the empty asm in the mask 7 cloth block keeps the two calls from cross-jumping early. */
extern int *DldSysUndefSymbol;
extern char *GetLayoutClass(int);
extern void *GetTwoWayLinkNext(void *);
extern int GetTwoWayLinkData(void *);
extern void SetClothAccessSwitch_SystemSetting(int, int);

typedef struct {
    unsigned long pad : 4;
    unsigned long b4 : 1;
    unsigned long b5 : 1;
    unsigned long b6 : 1;
    unsigned long b7 : 1;
} HydeFlags;

typedef struct { char pad[0x260]; union { HydeFlags f; unsigned long w; } u; } Model;
typedef struct {
    char pad[0x10C];
    char link[0x38];
    Model *model;
    char pad148[0x30];
    int cloth;
    char pad17C[4];
    int hasCloth;
} Layout;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

static inline int findHyde(int id, unsigned int *tbl, int n)
{
    char *p;
    int r;
    while (n-- != 0) {
        p = dldResolve(tbl);
        tbl += 2;
        if (p != 0 && (r = *(int *)(p + 8)) == id) {
            r = 1;
            goto out;
        }
    }
    r = 0;
out:
    return r;
}

void parseHydeObject(int id, unsigned int *tbl, int n, int on, unsigned int mask)
{
    Layout *lay = (Layout *)GetLayoutClass(id);
    int i;

    if (lay == 0)
        return;
    if (findHyde(id, tbl, n) && lay->model != 0) {
        if (mask == 7) {
            lay->model->u.f.b4 = on;
            if (lay->hasCloth != 0) {
                if (lay->model->u.w & 0x10) {
                    asm("");
                    SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                } else if (!(lay->model->u.w & 0x80))
                    SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
            }
        } else {
            for (i = 0; i < 3; i++) {
                if ((mask >> i) & 1) {
                    switch (i) {
                    case 0:
                        lay->model->u.f.b5 = on;
                        break;
                    case 1:
                        lay->model->u.f.b7 = on;
                        if (lay->hasCloth != 0) {
                            if (lay->model->u.w & 0x80)
                                SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                            else if (!(lay->model->u.w & 0x10))
                                SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                        }
                        break;
                    case 2:
                        lay->model->u.f.b6 = on;
                        break;
                    }
                }
            }
        }
    }
    for (lay = GetTwoWayLinkNext(lay->link); lay != 0; lay = GetTwoWayLinkNext(lay))
        parseHydeObject(GetTwoWayLinkData(lay), tbl, n, on, mask);
}
