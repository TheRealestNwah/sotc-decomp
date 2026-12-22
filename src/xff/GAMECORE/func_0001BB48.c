typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) Vec;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; int count; char *data; } DldTable;
typedef struct {
    int unk0;
    Vec *pos;
    void *rot;
    Vec *scale;
    int unk10;
    char *res;
    float unk18;
    int unk1C;
    void *geo;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
} LoadReq;
typedef struct {
    int enable;
    int name;
    int unk8;
    int parent;
    int node;
    int unk14;
    float pos[3];
    float rot[3];
    float scale[3];
    int res;
    float unk40;
    int unk44;
    int obj;
} LayoutRec;

extern int DldSysUndefSymbol;
extern s128 IdentityQuaternion;
extern s128 ZeroPoint;
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void SetGeometryPointerNodePosState(void *, void *, int, s128 *, s128 *);
extern int loadObj(void *, LoadReq *, void *, void *, int, int);
extern void *func_0001B9A8(int *out, void *obj, int *node);

static inline DldTable *dldTable(int *h)
{
    int off = *h & 0x3FFFF;

    return off != 0 ? *(DldTable **)((char *)h - off) : 0;
}

static inline int dldCount(int *h)
{
    DldTable *t = dldTable(h);

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->count : 0;
}

static inline void *dldElement(int *h)
{
    DldTable *t = dldTable(h);

    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline void placeAtNode(void *geo, void *obj, int *ref)
{
    int node;
    void *owner = func_0001B9A8(&node, obj, ref);

    SetGeometryPointerNodePosState(geo, owner, node, &IdentityQuaternion, &ZeroPoint);
}

/* Loads the objects of a layout table: first the ones without a parent, then the children, repeating
 * until every parent they hang from has been loaded. */
static void func_0001BB48(int *h, void *ptn, void *grp, int mode)
{
    LoadReq req;
    Vec pos;
    float rot[4] __attribute__((aligned(16)));
    Vec scale;
    int n = dldCount(h);
    LayoutRec *recs = dldElement(h);
    int i;
    int retry;

    for (i = 0; i < n; i++)
        recs[i].obj = 0;
    for (i = 0; i < n; i++) {
        if (dldElement(&recs[i].parent) == 0 && recs[i].enable != 0) {
            scale = (Vec){ recs[i].scale[0], recs[i].scale[1], recs[i].scale[2], 1.0f };
            pos.x = -recs[i].pos[0];
            pos.y = recs[i].pos[1];
            pos.z = -recs[i].pos[2];
            pos.w = 1.0f;
            GetQuaternionByDegEulerYXZ(rot, recs[i].rot[0], -recs[i].rot[1], recs[i].rot[2]);
            req.pos = &pos;
            req.scale = &scale;
            req.unk0 = 0;
            req.rot = rot;
            req.geo = 0;
            req.unk10 = recs[i].unk8;
            req.res = dldElement(&recs[i].res);
            req.unk18 = recs[i].unk40;
            req.unk1C = recs[i].unk44;
            req.unk24 = 0;
            req.unk28 = 0;
            req.unk2C = 1;
            req.unk30 = recs[i].unk14;
            req.unk34 = 0;
            req.unk38 = 0;
            recs[i].obj = loadObj(&recs[i].name, &req, ptn, grp, 0, mode);
        }
    }
    do {
        retry = 0;
        for (i = 0; i < n; i++) {
            LayoutRec *p = dldElement(&recs[i].parent);

            if (p != 0 && recs[i].enable != 0) {
                if (p->obj != 0) {
                    char geo[0x40] __attribute__((aligned(16)));
                    Vec unused; /* the Original leaves a 16-byte hole in the frame here */

                    placeAtNode(geo, (void *)p->obj, &recs[i].node);
                    scale = (Vec){ recs[i].scale[0], recs[i].scale[1], recs[i].scale[2], 1.0f };
                    pos.x = -recs[i].pos[0];
                    pos.y = recs[i].pos[1];
                    pos.z = -recs[i].pos[2];
                    pos.w = 1.0f;
                    GetQuaternionByDegEulerYXZ(rot, recs[i].rot[0], -recs[i].rot[1], recs[i].rot[2]);
                    req.pos = &pos;
                    req.scale = &scale;
                    req.unk0 = 0;
                    req.rot = rot;
                    req.geo = geo;
                    req.unk10 = recs[i].unk8;
                    req.res = dldElement(&recs[i].res);
                    req.unk18 = recs[i].unk40;
                    req.unk1C = recs[i].unk44;
                    req.unk24 = 0;
                    req.unk28 = 0;
                    req.unk2C = 1;
                    req.unk30 = recs[i].unk14;
                    req.unk34 = 0;
                    req.unk38 = 0;
                    recs[i].obj = loadObj(&recs[i].name, &req, ptn, grp, 0, mode);
                } else {
                    retry = 1;
                }
            }
        }
    } while (retry);
}
