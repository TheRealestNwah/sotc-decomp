/* The MANAGER scriptchar Source group (CreateScriptCharObj .. SetScriptCharacterObjReleaseCallBackFunc). */

#include "port.h"
#include "manager/scriptchar.h"

extern int DldSysUndefSymbol;
extern int D_00136E70;
extern int GetCharacterObjWorkSize(int *);
extern int GetScriptObjWorkSize(int *);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern void isysInitISYSLetterObj(void *);
extern EE_LONG iosGetTCount(void);
extern float iosGetSecondFromTCount(unsigned EE_LONG);
extern int InitCharacterObj(unsigned char *, int *);
extern void initScriptObj(void *, void *, int);
extern void flushScriptObj(unsigned char *);
extern void FlushCharacterObj(unsigned char *);
extern void iosFree(void *);
extern void flushScriptObjImmediate(void *);
extern void FlushCharacterObjImmediate(void *);
extern void isysFlushISYSLetterObj(void *);

static void func_00091A08(Obj *o);
static void T_00091A60(char *o);

static inline void InitScriptCharObjInline(unsigned char *obj, int *def)
{
    EE_LONG start = iosGetTCount();
    ScriptCharacterClass *cls;
    InitCharacterObj(obj, def);
    iosGetSecondFromTCount((unsigned EE_LONG)(iosGetTCount() - start));
    initScriptObj(obj, def + 71, *(int *)obj);
    iosGetSecondFromTCount((unsigned EE_LONG)(iosGetTCount() - start));
    cls = obj[8] != 9 ? 0 : (ScriptCharacterClass *)(obj + 0x20);
    cls->x11F0 = def[80];
    cls->x11F4 = def[81];
    cls->x11F8 = def[82];
    cls->x1204 = 0;
    *(int *)&cls->work = 0;
    *(int *)&cls->memory = 0;
    *(int *)&cls->cb.func = 0;
    cls->cb.arg = 0;
}

unsigned char *CreateScriptCharObj(void *heap, int extra, int *def)
{
    unsigned char *obj;
    extra = extra + (GetCharacterObjWorkSize(def) + GetScriptObjWorkSize(def + 71)) + 0x33;
    if (def[71] == DldSysUndefSymbol) {
        if (D_00136E70 == 0)
            return 0;
        def[71] = D_00136E70;
    }
    obj = _isysCreateObj(heap, 9, 0x1230, extra, (int)T_00091A60, 16);
    if (obj) {
        isysInitISYSLetterObj(obj);
        InitScriptCharObjInline(obj, def);
        isysSetObjImmediateDeleteFunc(obj, (int)func_00091A08);
    }
    return obj;
}

char *GetScriptCharacterClass(unsigned char *p)
{
    if (p[0x8] != 0x9) {
        return 0;
    }
    return (char *)p + 0x20;
}

void FlushScriptCharObj(unsigned char *p)
{
    ScriptCharacterClass *c = p[8] != 9 ? 0 : (ScriptCharacterClass *)(p + 0x20);
    void *w;
    flushScriptObj(p);
    FlushCharacterObj(p);
    w = c->memory;
    if (w != 0)
        iosFree(w);
}

void InitScriptCharObj(unsigned char *obj, int *def)
{
    EE_LONG start = iosGetTCount();
    ScriptCharacterClass *cls;
    InitCharacterObj(obj, def);
    iosGetSecondFromTCount((unsigned EE_LONG)(iosGetTCount() - start));
    initScriptObj(obj, def + 71, *(int *)obj);
    iosGetSecondFromTCount((unsigned EE_LONG)(iosGetTCount() - start));
    cls = obj[8] != 9 ? 0 : (ScriptCharacterClass *)(obj + 0x20);
    cls->x11F0 = def[80];
    cls->x11F4 = def[81];
    cls->x11F8 = def[82];
    cls->x1204 = 0;
    *(int *)&cls->work = 0;
    *(int *)&cls->memory = 0;
    *(int *)&cls->cb.func = 0;
    cls->cb.arg = 0;
}

void SetScriptCharDefaultScriptFunc(int arg0)
{
    D_00136E70 = arg0;
}

void SetScriptCharacterObjReleaseCallBackFunc(unsigned char *p, int a, int b)
{
    ScriptCharacterClass *c = p[8] != 9 ? 0 : (ScriptCharacterClass *)(p + 0x20);

    *(int *)&c->cb.func = a;
    c->cb.arg = b;
}

static void func_00091A08(Obj *o)
{
    ScriptCharacterClass *w = o->type == 9 ? &o->work : 0;

    if (w->cb.func != 0) {
        w->cb.func(w->cb.arg);
    }
    flushScriptObjImmediate(o);
    FlushCharacterObjImmediate(o);
}

static void T_00091A60(char *o)
{
    ScriptCharacterClass *w = *(unsigned char *)(o + 8) == 9 ? (ScriptCharacterClass *)(o + 0x20) : 0;

    flushScriptObj(o);
    FlushCharacterObj(o);
    if (w->memory)
        iosFree(w->memory);
    isysFlushISYSLetterObj(o);
}

int GetScriptCharObjWorkSize(unsigned char *def)
{
    int work = GetCharacterObjWorkSize(def);
    return work + GetScriptObjWorkSize((int *)(def + 0x11C));
}
