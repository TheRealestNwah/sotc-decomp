#include "port.h"
#include "gc_global.h"
#include "gamecore/back_stage_gobj_load.h"

extern void *DldSysUndefSymbol;
extern char _GameObject[];
extern char backStageGobjSave[];
extern int gStatGObjDispChk(char *);
extern int gStatGobjDispGflagChk(char *);
extern void getStageLayoutGeometryPointer(void *, int, void *);
extern int backStageGobjCheckEntry(char *, int);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void setTreeId(int);
extern void resetTreeId(int);
extern int loadObj(void *, void *, void *, void *, int, int);

static inline char *dldBase(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module == 0 || module == DldSysUndefSymbol)
        return 0;
    return module;
}

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module != 0 && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10) + ((encoded >> 18) & 0xFFF) * *(int *)(*(char **)(module + 8) + 0xC);
    return 0;
}

/* Matched with per-file -fno-gcse -fno-strict-aliasing (config/ee_cflags.json). Places a back-stage game object: resolves the GameObject definition and its optional layout through dld references, checks its display flag, takes the layout record (or the saved copy that backStageGobjLoad fills, offset by off), builds the scale, position (x/z negated) and rotation (from Euler angles) and a 15-word loadObj request at sp+0x40. The _GameObject compare and the layout-present flag are pinned to the Original's registers; the flag == 0 arm tests has ^ 1 as a value, and the other arm jumps to the shared return 0. resetTreeId is passed the tree id, as the Original loads it into a0. */
typedef struct {
    float x, y, z, w;
} V4 __attribute__((aligned(16)));

typedef struct {
    float x, y, z, w;
} V4u;

static inline char *dldData(unsigned int *reference)
{
    unsigned int offset = *reference & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module != 0 && module != DldSysUndefSymbol)
        return *(char **)(module + 0x10);
    return 0;
}

static int func_00026238(int arg0, StageLayout *r, float *off, int flag, int flag2)
{
    char geo[0x40] __attribute__((aligned(16)));
    void *req[15] __attribute__((aligned(16)));
    StageLayout buf __attribute__((aligned(16)));
    V4 position;
    V4 rot;
    V4 scale;
    V4 scaleTmp;
    unsigned int *ref = &r->object;
    char *obj;
    char *lay;
    char *res;
    char *g;
    StageLayout *L;
    char *v1;
    int disp;
    int gf;

    { register char *t REGPIN("$3") = *(char **)(dldBase(ref) + 8); register char *go REGPIN("$2") = _GameObject;
    if (t != go)
        return 0; }
    obj = dldData(ref);
    v1 = dldData(&r->parent);
    lay = 0;
    if (v1)
        lay = *(char **)(v1 + 8);
    r->obj = 0;
    if (v1 && lay == 0)
        return 1;
    { register int has REGPIN("$2") = v1 != 0;
    if (flag == 0) {
        int t = has ^ 1;
        if (!t)
            return 0;
    } else if (!has)
        goto ret0; }
    res = resourceData((unsigned int *)(obj + 0x10));
    disp = 0;
    if (res == 0 || gStatGObjDispChk(res))
        disp = 1;
    if (r->enable == 0 || disp == 0)
        return 0;
    g = 0;
    if (lay) {
        g = geo;
        getStageLayoutGeometryPointer(g, (int)lay, &r->node);
    }
    L = r;
    if (backStageGobjCheckEntry(obj, 0)) {
        if (backStageGobjLoad(&buf, (BackStageObject *)obj, r)) {
            buf.position[0] += off[0];
            buf.position[1] -= off[1];
            buf.position[2] += off[2];
        }
        L = &buf;
    }
    scaleTmp.x = L->scale[0];
    scaleTmp.y = L->scale[1];
    scaleTmp.z = L->scale[2];
    scaleTmp.w = 1.0f;
    scale = scaleTmp;
    position.x = -L->position[0];
    position.y = L->position[1];
    position.z = -L->position[2];
    position.w = 1.0f;
    GetQuaternionByDegEulerYXZ(&rot, L->euler[0], -L->euler[1], L->euler[2]);
    req[0] = off;
    req[1] = &position;
    req[2] = &rot;
    req[3] = &scale;
    req[8] = g;
    req[4] = (void *)L->unk8;
    req[5] = resourceData(&r->resource);
    *(float *)&req[6] = L->unk40;
    req[7] = (void *)L->unk44;
    req[9] = resourceData(ref);
    req[10] = backStageGobjSave;
    req[11] = (void *)1;
    req[12] = (void *)L->unk14;
    req[13] = 0;
    req[14] = 0;
    if (*(short *)(obj + 0xC) >= 0)
        setTreeId(*(short *)(obj + 0xC));
    gf = 0;
    if (res)
        gf = gStatGobjDispGflagChk(res);
    r->obj = loadObj(ref, req, (void *)arg0, flag2 ? &gcGlobalVar.grp280 : 0, gf, 4);
    if (*(short *)(obj + 0xC) >= 0)
        resetTreeId(*(short *)(obj + 0xC));
ret0:
    return 0;
}
