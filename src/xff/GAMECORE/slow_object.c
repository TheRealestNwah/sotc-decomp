/* The slow objects: layout objects kept in their own group. */

#include "object_class.h"

typedef struct {
    void *name;
    int unk4;
    void *model;
    char unkC[0x30];
    int unk3C;
    char unk40[0x20];
    void *disp;
    int unk64;
    void *clip;
    void *light;
    char unk70[0xC];
} Desc;

extern int DldSysUndefSymbol;
extern char rootPtn[];
extern unsigned char RO_0017CCE0[];
extern char B_00188610[];
extern int D_0017A418; /* the group is initialized */

extern void *memset(void *, int, unsigned int);
extern void DispLayoutObjModel(void *, void *);
extern int ClipLayoutObjModel();
extern int CalcLightLayoutObj();
extern void *CreateLayoutObjVU0Secure(void *, int, Desc *);
extern void isysInitGroup(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(void *, int);
extern void isysRequestDeleteObj(void *, int);
extern ObjLayout *GetLayoutClass(void *);

static inline char *resolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    char *t = off != 0 ? *(char **)((char *)h - off) : 0;
    return (t != 0 && t != (char *)DldSysUndefSymbol)
               ? *(char **)(t + 0x10) + ((v >> 18) & 0xFFF) * *(int *)(*(char **)(t + 8) + 0xC)
               : 0;
}

void initSlowObject(char *list)
{
    int n = *(int *)(list + 0xC);
    char *e = *(char **)(list + 0x10);
    int i;

    for (i = 0; i < n; i++, e += 0xC) {
        char *p = resolve((unsigned int *)(e + 4));
        void *model;
        p = resolve((unsigned int *)(p + 4));
        model = *(void **)(p + 8);
        if (model != 0) {
            Desc d;
            void *obj;
            memset(&d, 0, 0x7C);
            d.name = RO_0017CCE0;
            d.unk4 = 1;
            d.unk3C = 6;
            d.model = model;
            d.disp = DispLayoutObjModel;
            d.clip = ClipLayoutObjModel;
            d.light = CalcLightLayoutObj;
            obj = CreateLayoutObjVU0Secure(rootPtn, 0, &d);
            if (obj != 0)
                isysAddGroupWithLinkParam(obj, B_00188610, 0, 0);
        }
    }
}

typedef struct {
    int pad;
    unsigned int ref;
    int pad2;
} SlowEntry;

void deleteSlowObject(char *w)
{
    int n = *(int *)(w + 0xC);
    SlowEntry *e = *(SlowEntry **)(w + 0x10);
    int i;

    for (i = 0; i < n; i++, e++) {
        char *p = resolve(&e->ref);
        int key = *(int *)(resolve((unsigned int *)(p + 4)) + 8);
        void *o = 0;
        int *g;

        for (g = isysGroupForFirst(B_00188610, 0); g != 0; g = isysGroupForNext(g, 0)) {
            o = (void *)*g;
            if (key == *(int *)GetLayoutClass(o)->model) {
                isysRequestDeleteObj(o, 0);
                break;
            }
        }
        if (o != 0)
            isysGroupForExit(o, 0);
    }
}

void initSlowManager(void)
{
    if (D_0017A418 == 0) {
        isysInitGroup(B_00188610);
        D_0017A418 = 1;
    }
}
