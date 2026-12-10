extern char rootPtn[];
extern void *isysGetThisSubThread(void);
extern void *iosMallocAlign(void *, int, int);
extern void createUserPathWork(void *, void *, int, float, float);
extern void setStabilizeYPathWork(void *, int);
extern void setUserPathMode(void *, int);
extern void Kite_InitKitePathWork(void *, void *, float, float);
extern void Kite_SetAnimalID_KitePathWork(void *, int);

typedef struct {
    char p0[0xE4];
    float z;
    float x;
} Pos;

typedef struct {
    int id;
    char p4[0x1C];
    Pos *pos;
    char p24[0x360 - 0x24];
    void *path;
    char p364[0xC];
    char kite[4];
    int route;
} Obj;

static void func_000A7630(Obj *o)
{
    void *kite = o->kite;
    void *th = isysGetThisSubThread();

    if (o->route >= 0) {
        if (o->path == 0) {
            o->path = iosMallocAlign(rootPtn, 0x3C60, 0x10);
        }
        createUserPathWork(th, o->path, 2, o->pos->x, o->pos->z);
        setStabilizeYPathWork(o->path, 1);
        setUserPathMode(o->path, 1);
    }
    Kite_InitKitePathWork(kite, th, o->pos->x, o->pos->z);
    Kite_SetAnimalID_KitePathWork(kite, o->id);
}

typedef struct { long long v[4]; } P32;

extern char gcGlobalVar[];
extern float RO_0017FCE8;
extern char *GetLayoutClass(int);
extern char *GetCharacterClass(int);
extern char *GetScriptCharacterClass(int);
extern int AI_PlayerParentFlag(int, int);
extern char *getSObjNode(int);
extern void setSObjNodeLock(void *, int);
extern int Kite_CmpPathPoint(void *, void *);
extern void Kite_SucceedKitePathWork(void *, void *);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int *, int);
extern void iosFree(int);

static void func_000A7908(char *o)
{
    int thr = (int)isysGetThisSubThread();
    char *lay, *chr, *node, *a0, *a2, *t;
    int s4, s2, *e;

    if (*(int *)o == 6)
        return;
    if (*(int *)(o + 0x26C) < 0x12 && AI_PlayerParentFlag(thr, *(int *)(o + 0x24))) {
        if (*(int *)(o + 0x40) == 0) {
            lay = GetLayoutClass(thr);
            node = getSObjNode(thr);
            if (node)
                setSObjNodeLock(node, 1);
            if (*(long long *)(o + 0x38) == (0x8C00LL << 22))
                func_000A7630((Obj *)o);
            *(int *)(o + 0x3C) = 0x24;
            *(float *)(o + 0x7A0) = *(float *)(*(char **)(lay + 0x134) + 4) - *(float *)(*(char **)(o + 0x20) + 0xF4);
            *(float *)(o + 0x79C) = *(float *)(*(char **)(lay + 0x134) + 4);
        }
        *(int *)(o + 0x40) = 1;
        *(int *)(o + 0x44) = 1;
    } else {
        chr = GetCharacterClass(thr);
        if (*(int *)(o + 0x40) != 0) {
            node = getSObjNode(thr);
            if (node)
                setSObjNodeLock(node, 0);
        }
        {
            float r = RO_0017FCE8;
            *(int *)(o + 0x40) = 0;
            *(float *)(o + 0x79C) = r;
        }
        if (*(int *)(o + 0x44) != 0 && *(int *)(chr + 0xE20) == 0)
            *(int *)(o + 0x44) = 0;
        if (*(int *)(o + 0x3C) == 0x24) {
            if (*(int *)(o + 0x28) != 0 && (a0 = *(char **)(o + 0x2C)) != 0) {
                if (Kite_CmpPathPoint(a0 + 0x600, o + 0x600)) {
                    *(P32 *)(o + 0x620) = *(P32 *)(*(char **)(o + 0x2C) + 0x620);
                    *(P32 *)(o + 0x660) = *(P32 *)(*(char **)(o + 0x2C) + 0x660);
                    *(int *)(o + 0x3C) = 0x23;
                    s4 = (int)isysGetThisSubThread();
                    if (*(int *)(o + 8) != -1) {
                        s2 = 0;
                        for (e = isysGroupForFirst(gcGlobalVar + 0x2BC, 0); e; e = isysGroupForNext(e, 0)) {
                            s2 = *e;
                            t = *(char **)(GetScriptCharacterClass(s2) + 0x1200);
                            if (t == 0)
                                continue;
                            if (*(int *)t != 1)
                                continue;
                            if (*(int *)(t + 8) != *(int *)(o + 8))
                                continue;
                            if (*(int *)(t + 4) != *(int *)(o + 4))
                                continue;
                            if (*(int *)(t + 0x3C) == 0x24)
                                continue;
                            if (*(int *)(t + 0x26C) >= 0x12)
                                continue;
                            s4 = s2;
                            break;
                        }
                        if (s2 != 0)
                            isysGroupForExit((int *)s2, 0);
                    }
                    if (s4 == thr) {
                        *(int *)(o + 0x28) = thr;
                        *(int *)(o + 0x3C) = 0x22;
                        *(int *)(o + 0x38) = 1;
                        *(char **)(o + 0x2C) = o;
                    } else {
                        Kite_SucceedKitePathWork(o + 0x370, *(char **)(o + 0x2C) + 0x370);
                        if (*(int *)(o + 0x374) >= 0 && *(int *)(o + 0x360) != 0) {
                            iosFree(*(int *)(o + 0x360));
                            *(int *)(o + 0x360) = 0;
                        }
                    }
                }
            } else {
                *(int *)(o + 0x3C) = 0x22;
            }
        }
    }
    if (*(int *)o != 8 && *(int *)(o + 0x584) == 0) {
        a2 = *(char **)(o + 0x2C);
        if (a2 != 0) {
            *(P32 *)(o + 0x620) = *(P32 *)(a2 + 0x620);
            *(P32 *)(o + 0x660) = *(P32 *)(a2 + 0x660);
            Kite_SucceedKitePathWork(o + 0x370, a2 + 0x370);
        }
    }
}
