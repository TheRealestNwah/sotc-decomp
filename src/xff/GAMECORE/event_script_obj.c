/* The event script object: a script object with its work sizes passed in through D_0017B8D0. */
#include "port.h"

typedef struct {
    char pad0[0x10];
    int x10;
} ScriptDesc;

extern int flushScriptObjImmediate();
#ifdef TARGET_PC
#define flushScriptObjImmediate(...) (((void (*)())flushScriptObjImmediate)(__VA_ARGS__), 0)
#endif
extern void flushScriptObj(int);
extern void initScriptObj();
extern int GetScriptObjWorkSize(void *);
extern void *_isysCreateObj(void *, int, int, int, int, int);
extern void isysSetObjImmediateDeleteFunc(void *, int);
extern ScriptDesc D_0017B8D0;

static void deleteScriptObjImmediate(void *obj);
static void deleteScriptObj(void *obj);

char *getEventScriptClass(unsigned char *p)
{
    if (p[0x8] != 0x20) {
        return 0;
    }
    return (char *)p + 0x20;
}

int flushEventScriptObjImmediate(int a, int b, int c, int d)
{
    return flushScriptObjImmediate(a, b, c, d);
}

void flushEventScriptObj(int object)
{
    flushScriptObj(object);
}

void initEventScriptObj(unsigned char *o, int *a)
{
    unsigned char *s;
    D_0017B8D0.x10 = a[0];
    initScriptObj(o, &D_0017B8D0 PS2_IMPLICIT(, 0)); /* stack: whatever $a2 held */
    s = o[8] != 0x20 ? 0 : o + 0x20;
    *(int *)(s + 0x70) = a[1];
    *(int *)(s + 0x74) = a[2];
}

int getEventScriptObjWorkSize(int *p)
{
    int r;
    D_0017B8D0.x10 = *p;
    r = GetScriptObjWorkSize(&D_0017B8D0);
    p = 0;
    return r;
}

static inline ScriptDesc *setupDesc(int *desc)
{
    D_0017B8D0.x10 = desc[0];
    return &D_0017B8D0;
}

unsigned char *createEventScriptObj(void *parent, int extra, int *desc)
{
    unsigned char *o;
    char *c;
    int w;

    o = _isysCreateObj(parent, 0x20, 0xA0, extra + GetScriptObjWorkSize(setupDesc(desc)) + 0x33, (int)deleteScriptObj,
                       4);
    isysSetObjImmediateDeleteFunc(o, (int)deleteScriptObjImmediate);
    w = *(int *)o;
    initScriptObj(o, setupDesc(desc), w);
    c = o[8] == 0x20 ? (char *)o + 0x20 : 0;
    *(int *)(c + 0x70) = desc[1];
    *(int *)(c + 0x74) = desc[2];
    return o;
}

static void deleteScriptObjImmediate(void *obj)
{
    flushScriptObjImmediate(obj);
}

static void deleteScriptObj(void *obj)
{
    flushScriptObj((int)obj);
}
