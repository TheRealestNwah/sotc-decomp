/* Parked: 11 differing words, same size (178 words), with -fno-strict-aliasing: the
   Original reloads the layout's 0x144 word after the hide-flag bit-field store, which gcc
   2.96 only does when the two may alias (strict aliasing scores 113). Sets the hide flags
   of layout object id (and, recursively, its linked children) when it is in the handle
   table tbl: mask 7 sets b4, otherwise bits 0-2 of mask select b5, b7 and b6; the cloth
   switch follows b4/b7. Remaining: findHyde's result lands in $v1 where the Original has
   $v0 (0xD4-0xE8), and the mask 7 cloth block (0x124-0x144) where the Original keeps an
   unthreaded beql + b CALL without the char truncation. */
#ifdef NONMATCHING
/* best_11: 11 differing words with -O2 -G0 -fno-strict-aliasing (113 without the flag). 178 words. */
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
    while (n-- != 0) {
        char *p = dldResolve(tbl);
        tbl += 2;
        if (p != 0 && *(int *)(p + 8) == id)
            return 1;
    }
    return 0;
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
                unsigned long g = lay->model->u.w;
                char a = g & 0x10;
                if (a)
                    SetClothAccessSwitch_SystemSetting(lay->cloth, on == 0);
                else if (!(g & 0x80))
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
#endif
