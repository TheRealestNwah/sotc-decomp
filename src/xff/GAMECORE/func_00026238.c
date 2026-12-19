#include "gamecore/back_stage_gobj_load.h"

extern void *DldSysUndefSymbol;
extern char _GameObject[];
extern char gcGlobalVar[];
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

/* Matched with per-file -fno-gcse -fno-strict-aliasing (config/ee_cflags.json). Places a back-stage game object: resolves the GameObject definition and its optional layout through dld references, checks its display flag, takes the layout record (or the saved copy that backStageGobjLoad fills, offset by off), builds the position (+0x30), direction (+0x18, x/z negated) and rotation (Euler +0x24) vectors and a 15-word loadObj request at sp+0x40. The _GameObject compare and the layout-present flag are pinned to the Original's registers; the flag == 0 arm tests has ^ 1 as a value, and the other arm jumps to the shared return 0. resetTreeId is passed the tree id, as the Original loads it into a0. */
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

static int func_00026238(int arg0, char *r, float *off, int flag, int flag2)
{
    char geo[0x40] __attribute__((aligned(16)));
    void *req[15] __attribute__((aligned(16)));
    BackStageLayout buf __attribute__((aligned(16)));
    V4 dir;
    V4 rot;
    V4 pos;
    V4 tmp;
    unsigned int *ref = (unsigned int *)(r + 4);
    char *obj;
    char *lay;
    char *res;
    char *g;
    char *L;
    char *v1;
    int disp;
    int gf;

    { register char *t asm("$3") = *(char **)(dldBase(ref) + 8); register char *go asm("$2") = _GameObject;
    if (t != go)
        return 0; }
    obj = dldData(ref);
    v1 = dldData((unsigned int *)(r + 0xC));
    lay = 0;
    if (v1)
        lay = *(char **)(v1 + 8);
    *(int *)(r + 0x48) = 0;
    if (v1 && lay == 0)
        return 1;
    { register int has asm("$2") = v1 != 0;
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
    if (*(int *)r == 0 || disp == 0)
        return 0;
    g = 0;
    if (lay) {
        g = geo;
        getStageLayoutGeometryPointer(g, (int)lay, r + 0x10);
    }
    L = r;
    if (backStageGobjCheckEntry(obj, 0)) {
        if (backStageGobjLoad(&buf, (BackStageObject *)obj, (BackStageLayout *)r)) {
            buf.position[0] += off[0];
            buf.position[1] -= off[1];
            buf.position[2] += off[2];
        }
        L = (char *)&buf;
    }
    tmp.x = *(float *)(L + 0x30);
    tmp.y = *(float *)(L + 0x34);
    tmp.z = *(float *)(L + 0x38);
    tmp.w = 1.0f;
    pos = tmp;
    dir.x = -*(float *)(L + 0x18);
    dir.y = *(float *)(L + 0x1C);
    dir.z = -*(float *)(L + 0x20);
    dir.w = 1.0f;
    GetQuaternionByDegEulerYXZ(&rot, *(float *)(L + 0x24), -*(float *)(L + 0x28), *(float *)(L + 0x2C));
    req[0] = off;
    req[1] = &dir;
    req[2] = &rot;
    req[3] = &pos;
    req[8] = g;
    req[4] = *(void **)(L + 8);
    req[5] = resourceData((unsigned int *)(r + 0x3C));
    *(float *)&req[6] = *(float *)(L + 0x40);
    req[7] = *(void **)(L + 0x44);
    req[9] = resourceData(ref);
    req[10] = backStageGobjSave;
    req[11] = (void *)1;
    req[12] = *(void **)(L + 0x14);
    req[13] = 0;
    req[14] = 0;
    if (*(short *)(obj + 0xC) >= 0)
        setTreeId(*(short *)(obj + 0xC));
    gf = 0;
    if (res)
        gf = gStatGobjDispGflagChk(res);
    *(int *)(r + 0x48) = loadObj(ref, req, (void *)arg0, flag2 ? gcGlobalVar + 0x280 : 0, gf, 4);
    if (*(short *)(obj + 0xC) >= 0)
        resetTreeId(*(short *)(obj + 0xC));
ret0:
    return 0;
}
