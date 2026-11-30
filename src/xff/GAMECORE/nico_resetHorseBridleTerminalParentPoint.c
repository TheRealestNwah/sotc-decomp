/* The tail is an inlined copy of nico_setHorseBridleTerminalParentPoint (src/xff/GAMECORE/nico_setHorseBridleTerminalParentPoint.c). */
typedef struct { char data[0x40]; } GeometryPointer;
typedef struct { char data[0x90]; } ClothChain;
typedef struct { ClothChain *chains; short count; } ClothChainList;
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; struct { float x, y, z, w; } v; } Vec4;

extern unsigned char RO_0017D4F0[];
extern char RO_0017D500[];
extern Vec4 RO_0017D510;
extern float IdentityQuaternion[4];
extern void SetGeometryPointerNodePosState(GeometryPointer *, void *, int, float *, void *);
extern char *GetLayoutClass(void *);
extern void SetClothSingleFixedChainLeafFixGeometryPointer(ClothChain *, GeometryPointer *);
extern void ParentLayoutObj(void *, GeometryPointer *);
extern void SetClothSingleFixedChainLeafFixNodeOffset(ClothChain *, int);
extern void SetClothWorkDispFlag(void *, int, int);

static inline void inl_setHorseBridleTerminalParentPoint(void *obj, void *target, int node, Vec4 *pos, float ofs)
{
    GeometryPointer pointer[2];
    Vec4 p;
    GeometryPointer *first, *second;
    ClothChainList *list;
    ClothChain *chain;
    int i, count;

    p.q = pos->q;
    p.v.x = pos->v.x - ofs;
    SetGeometryPointerNodePosState(&pointer[0], target, node, IdentityQuaternion, &p);
    p.v.x = pos->v.x + ofs;
    SetGeometryPointerNodePosState(&pointer[1], target, node, IdentityQuaternion, &p);
    first = &pointer[0];
    list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    count = list->count;
    chain = list->chains;
    for (i = 0; i < count; i++, chain++)
        SetClothSingleFixedChainLeafFixGeometryPointer(chain, (i & 1) ? first : &pointer[1]);
    ParentLayoutObj(obj, &pointer[0]);
}

void nico_resetHorseBridleTerminalParentPoint(void *obj)
{
    ClothChainList *list = *(ClothChainList **)(GetLayoutClass(obj) + 0x178);
    int count = list->count;
    unsigned char *base = RO_0017D4F0;
    unsigned char *tbl;
    ClothChain *chain = list->chains;
    int i;

    tbl = base + 0xC;
    for (i = 0; i < count; i++, chain++) {
        SetClothSingleFixedChainLeafFixNodeOffset(chain, *tbl++);
        SetClothWorkDispFlag(list, i, RO_0017D500[i]);
    }
    inl_setHorseBridleTerminalParentPoint(obj, *(void **)(GetLayoutClass(obj) + 0x194), 0, &RO_0017D510, 0.0f);
}
