/* LWS demo orient manager helper (static, called from ExecLwsDemoOrientManagerObj and
   InitLwsDemoOrientManagerObj): for each of the group's 9 entries it reads the element's
   geometry pointer node position (getMtx) and adds it to the orient object in the given
   mode. getMtx passes pos through an inline parameter so gcse keeps the call's and the
   select's stack addresses apart; the loop is its own inline (addEntries) so the first
   dldElement result lands in a0 like the Original's. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { s128 q; } Q;
extern int DldSysUndefSymbol;
typedef struct { char pad0[0xC]; int size; } DldType;
typedef struct { char pad0[8]; DldType *type; char padC[4]; char *data; } DldTable;
typedef struct { char pad0[8]; int node; } Elem;
typedef struct {
    void *res;
    void *parent;
    void *a8;
    void *aC;
    void *a10;
    int a14;
    void *a18;
    int a1C;
    int a20;
    int a24;
    int a28;
} SeqParam;

extern Q IdentityQuaternion;
extern Q ZeroPoint;
extern int rootPtn;
extern void *CreateScriptAnimationSequence(SeqParam *);
extern void PlayScriptAnimationSequence(void *, int, int, int);
extern void SetGeometryPointerNodePosState(Q *, int, int, Q *, Q *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);

static inline void *dldElement(int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + (((unsigned int)*h >> 18) & 0xFFF) * t->type->size : 0;
}

static inline void getMtx(Q *m, Elem *a, Elem *b)
{
    SetGeometryPointerNodePosState(m, a->node, b->node, &IdentityQuaternion, &ZeroPoint);
}

static inline void addEntries(int *e, void *group, void *orient, void *obj, int mode)
{
    SeqParam p;
    Q pos[4];
    int i;
    void *res;
    Elem *a;
    Elem *b;
    void *s;

    for (i = 8; i != -1; i--, e += 3) {
        if (dldElement(&e[0]) == 0)
            continue;
        res = dldElement(&e[0]);
        a = dldElement(&e[1]);
        b = dldElement(&e[2]);
        s = 0;
        if (res != 0) {
            if (a != 0)
                getMtx(pos, a, b);
            p.res = res;
            p.parent = &rootPtn;
            p.a8 = a != 0 ? pos : 0;
            p.aC = a != 0 ? 0 : orient;
            p.a10 = a != 0 ? 0 : &IdentityQuaternion;
            p.a14 = 0;
            p.a18 = obj;
            p.a1C = 0;
            p.a20 = 0;
            p.a24 = 1;
            p.a28 = -1;
            s = CreateScriptAnimationSequence(&p);
            if (s != 0)
                PlayScriptAnimationSequence(s, 0, -1, mode);
        }
        isysAddGroupWithLinkParam(s, group, 0, 0);
    }
}

static void func_0007E2D0(void *group, int *info, void *orient, void *obj, int mode)
{
    int *e;

    e = dldElement(info);
    if (e == 0)
        return;
    addEntries(e, group, orient, obj, mode);
}
