/* MANAGER Source group InitAmbientLightObj .. FlushLwsDemoOrientManagerObj: the ambient light
   object's init and the LWS demo orient manager object, with the manager's two static delete
   callbacks after it.

   InitAmbientLightObj                      copies the 3-word ambient colour into the object's
                                            AmbientLight class (type 0x14).
   func_0007E2D0 (static)                   for each of the group's 9 entries reads the element's
                                            geometry pointer node position (getMtx) and adds a script
                                            animation sequence to the orient group in the given mode.
                                            getMtx passes pos through an inline parameter so gcse keeps
                                            the call's and the select's stack addresses apart; the loop
                                            is its own inline (addEntries) so the first dldElement
                                            result lands in a0 like the Original's. The unused float
                                            parameter is the callers' $f12 argument (EABI: it doesn't
                                            move the int arguments).
   ExecLwsDemoOrientManagerObj              advances the demo orient list once its time has passed and
                                            rebuilds the orient group from the new entry.
   InitLwsDemoOrientManagerObj              initialises the script object and the orient list, then
                                            builds the orient group from the first entry.
   CreateLwsDemoOrientManagerObj            creates the object with T_0007E978 as its flush callback
                                            and func_0007E8E8 as its immediate-delete callback.
   SetLwoDemoOrientManagerObjCutFinishFlag  stores the cut-finish flag.
   FlushLwsDemoOrientManagerObj             flushes the script object.
   func_0007E8E8 (static)                   immediate delete: flushes the script, deletes every object
                                            in the orient group, then the group.
   T_0007E978 (static)                      flushes the script object, then its letter object.

   Needs -fno-strict-aliasing (config/ee_cflags.json), from InitLwsDemoOrientManagerObj. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { s128 q; } Q;

/* A demo orient list entry; f4 < -2.0f selects mode 5. */
typedef struct DemoOrient {
    char pad0[4];
    float f4;
} DemoOrient;

/* The orient list at object + 0x90. */
typedef struct {
    Q q;
    int pad;
    DemoOrient *cur;
} OrientList;

typedef struct { char pad[0x90]; int b0; int b4; } OrientSub;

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

extern int DldSysUndefSymbol;
extern Q IdentityQuaternion;
extern Q ZeroPoint;
extern int rootPtn;
extern void *CreateScriptAnimationSequence(SeqParam *);
extern void PlayScriptAnimationSequence(void *, int, int, int);
extern void SetGeometryPointerNodePosState(Q *, int, int, Q *, Q *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern DemoOrient *GetDemoOrientNext(void *);
extern void isysDeleteGroupAllObj(void *);
extern void isysGroupForExit(void *, int);
extern void *isysGroupForFirst(void *, int);
extern void *isysGroupForNext(void *, int);
extern void isysRequestDeleteObj(void *);
extern void initScriptObj(void *, int *, int);
extern int *SetDemoMotionOrientInfo(OrientList *, int, Q *);
extern void isysInitGroup(void *);
extern int GetScriptObjWorkSize(int *);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysInitISYSLetterObj(void *);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void flushScriptObj(void *);
extern void flushScriptObjImmediate(void *);
extern void isysFlushISYSLetterObj(void *);

static void func_0007E8E8(char *o);
static void T_0007E978(void *o);

int InitAmbientLightObj(unsigned char *o, int *v)
{
    int *c = (int *)(o[8] == 0x14 ? o + 0x1C : 0);
    c[0] = v[0];
    c[1] = v[1];
    c[2] = v[2];
    return 1;
}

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

static void func_0007E2D0(void *group, int *info, void *orient, void *obj, float unused, int mode)
{
    int *e;

    e = dldElement(info);
    if (e == 0)
        return;
    addEntries(e, group, orient, obj, mode);
}

void ExecLwsDemoOrientManagerObj(char *obj, float a, float dt)
{
    int changed = 0;
    char *g = obj + 0x20;
    char *list = obj + 0x90;
    DemoOrient *cur;
    float t;

    t = *(float *)(g + 0x94) + dt;
    cur = *(DemoOrient **)(list + 0x14);
    *(float *)(g + 0x94) = t;
    if (*(int *)(g + 0x90) != 0) {
        *(int *)(g + 0x90) = 0;
        if (cur != 0 && cur->f4 != -2.0f) {
            do {
                cur = GetDemoOrientNext(list);
            } while (cur != 0 && cur->f4 != -2.0f);
        }
        goto advance;
    }
    {
        float f1 = cur->f4;
        if (f1 > 0.0f && f1 < t) {
advance:
            cur = GetDemoOrientNext(list);
            changed = 1;
        }
    }
    {
        char *sub = g + 0x98;
        if (changed != 0) {
            void *last;
            void **e;
            __asm__ __volatile__("");
            e = isysGroupForFirst(sub, 0);
            last = 0;
            if (e != 0) {
                do {
                    last = *e;
                    isysRequestDeleteObj(last);
                    e = isysGroupForNext(e, 0);
                } while (e != 0);
            }
            if (last != 0)
                isysGroupForExit(last, 0);
            isysDeleteGroupAllObj(sub);
            if (cur != 0) {
                func_0007E2D0(sub, (int *)cur, g + 0x70, obj, a, (cur->f4 < -2.0f) ? 5 : 4);
                *(float *)(g + 0x94) = 0.0f;
            }
        }
    }
}

void InitLwsDemoOrientManagerObj(char *obj, int *script)
{
    OrientSub *sub = (OrientSub *)(obj + 0x20);
    void *group = obj + 0xB8;
    OrientList *orient = (OrientList *)(obj + 0x90);
    int *info;

    initScriptObj(obj, script, *(int *)obj);
    info = SetDemoMotionOrientInfo(orient, script[9], (Q *)script[10]);
    sub->b0 = 0;
    orient->q = *(Q *)script[10];
    sub->b4 = 0;
    isysInitGroup(group);
    func_0007E2D0(group, info, orient, obj, 0.0f, orient->cur->f4 < -2.0f ? 5 : 4);
}

void *CreateLwsDemoOrientManagerObj(void *heap, int extra, int *script)
{
    void *object;
    extra += GetScriptObjWorkSize(script);
    object = _isysCreateObj(heap, 0x1D, 0xC0, extra + 0x33, (int)T_0007E978, 16);
    if (object) {
        isysInitISYSLetterObj(object);
        InitLwsDemoOrientManagerObj(object, script);
        isysSetObjImmediateDeleteFunc(object, (int)func_0007E8E8);
    }
    return object;
}

void SetLwoDemoOrientManagerObjCutFinishFlag(void *arg0, int arg1)
{
    (*(int *)((char *)(arg0) + 0xB0)) = arg1;
}

void FlushLwsDemoOrientManagerObj(void *object)
{
    flushScriptObj(object);
}

static void func_0007E8E8(char *o)
{
    void *obj = 0;
    void **it;

    flushScriptObjImmediate(o);
    for (it = isysGroupForFirst(o + 0xB8, 0); it != 0; it = isysGroupForNext(it, 0)) {
        obj = *it;
        isysRequestDeleteObj(obj);
    }
    if (obj != 0) {
        isysGroupForExit(obj, 0);
    }
    isysDeleteGroupAllObj(o + 0xB8);
}

static void T_0007E978(void *o)
{
    flushScriptObj(o);
    isysFlushISYSLetterObj(o);
}
