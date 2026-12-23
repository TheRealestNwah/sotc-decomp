/* MANAGER window objects (func_000DB0B8 .. T_000DB500): an ISys object that holds a debug window and its script
   thread. */

#include "port.h"

#define WINDOW_OBJ 0xC /* ISys object type */

typedef struct {
    int a, b, c, d;
} Q16;

typedef struct {
    EE_LONG a, b;
} D16;

typedef struct {
    int a, b, c, d;
} B16 __attribute__((aligned(8)));

typedef struct {
    int v[8];
} C32 __attribute__((aligned(8)));

typedef struct {
    char pad0[0x70];
    char group[4];
    char title[0x24];
    char name[0x100];
    float f198, f19C, f1A0, f1A4;
    Q16 rect;
    unsigned EE_LONG pad0b : 2;
    unsigned EE_LONG b2 : 1;
    unsigned EE_LONG b3 : 1;
    unsigned EE_LONG b4 : 1;
    unsigned EE_LONG b5 : 1;
    unsigned EE_LONG b6 : 1;
    unsigned EE_LONG b7 : 1;
    unsigned EE_LONG b8 : 1;
    unsigned EE_LONG b9 : 1;
    unsigned EE_LONG b10 : 1;
    unsigned EE_LONG rest : 21;
    unsigned EE_LONG hi : 32;
    int w1C0, w1C4, w1C8, w1CC, w1D0, w1D4;
    float f1D8, f1DC, f1E0;
    int pad1E4[3];
    C32 color;
    D16 d210;
    B16 b220;
    int w230, w234, w238, pad23C, w240, w244;
    float f248, f24C, f250;
    char pad254[0x3E0 - 0x254];
    int w3E0, w3E4, w3E8, w3EC;
    void (*update)(void *heap, void *window);
    int w3F4, w3F8;
} Window;

typedef struct {
    unsigned int name;
    unsigned int title;
    Q16 rect;
    char pad18[8];
    D16 d20;
    int w30, w34, w38, w3C, w40;
    unsigned int f44;
    unsigned int f48;
    unsigned int f4C;
    char pad50[4];
    int base;
    int index;
    int w5C;
    int (*fn60)(void *, Window *);
    void (*update)(void *heap, void *window);
    int w68, w6C;
} WindowDef;

typedef struct {
    void *heap;
    int x4;
    unsigned char type;
    char pad9[0x17];
    Window w;
} WindowObj;


extern void *_isysCreateObj(void *, int, int, int, void *, int);
extern void isysSetObjImmediateDeleteFunc(void *, void *);
extern void isysRequestDeleteObj(void *);
extern void isysInitGroup(void *);
extern WindowObj *isysGetThisSubThread(void);
extern void isysSleepSubThread(void);
extern void initScriptObj(void *, int *, void *);
extern void flushScriptObj();
extern void flushScriptObjImmediate(void *);
extern void windowDelete(int);
extern void *memset(void *, int, unsigned int);
extern int iosSPrintf(char *, const char *, ...);

#ifdef TARGET_PC
static void func_000DB490(void *obj);
#else
static void func_000DB490(void);
#endif
static void T_000DB4A8(void);
static void T_000DB500(WindowObj *obj);

/* Copies the definition's name, title, rect and parameters into the window object. The float stores end with
 * f1A4 = z, since gcc's scheduler moves the last z store to the front. */
static int func_000DB0B8(WindowObj *obj, WindowDef *def, void *thread, int x8, int xC, int x14)
{
    Window *w = obj->type == WINDOW_OBJ ? &obj->w : 0;
    C32 color = { { 0x80, 0x80, 0x80, 0x80, 1, 0, 0, 0 } };
    B16 b;
    int info[9];

    memset(&b, 0, sizeof(b));
    b.d = 0x40;
    iosSPrintf(w->name, "%s", def->title);
    iosSPrintf(w->title, "%s", def->name);
    isysInitGroup(w->group);
    w->rect = def->rect;
    w->d210 = def->d20;
    w->color = color;
    w->b220 = b;
    w->w230 = def->w30;
    w->w234 = def->w34;
    w->w238 = def->w38;
    w->w240 = def->w3C;
    w->w244 = def->w40;
    w->b2 = 0;
    w->b3 = 0;
    w->b4 = 0;
    w->f248 = 0;
    w->f24C = 0;
    w->f250 = 0;
    w->hi = 0;
    w->b5 = def->f4C;
    w->b8 = 0;
    w->b9 = 0;
    w->b10 = 0;
    w->b6 = def->f44;
    w->b7 = def->f48;
    {
        float z = w->f248;

        w->w1C4 = 0;
        w->w1C0 = 0;
        w->f1DC = z;
        w->f1D8 = z;
        w->f1E0 = z;
        w->f198 = z;
        w->f19C = z;
        w->f1A0 = z;
        w->f1A4 = z;
    }
    w->w1C8 = 0;
    w->w1CC = 0;
    w->w1D0 = 0;
    w->w1D4 = 0;
    w->w3E0 = def->w5C;
    w->w3E4 = 0;
    {
        int (*fn)(void *, Window *) = def->fn60;

        w->w3EC = (int)fn;
        w->w3E8 = fn != 0 ? fn(obj->heap, w) : 0;
    }
    w->update = def->update;
    w->w3F4 = def->w68;
    w->w3F8 = def->w6C;
    memset(info, 0, sizeof(info));
    info[0] = (int)thread;
    info[2] = x8;
    info[3] = xC;
    info[5] = x14;
    initScriptObj(obj, info, obj->heap);
    return 1;
}

Window *GetWindowClass(WindowObj *obj)
{
    if (obj->type != WINDOW_OBJ)
        return 0;
    return &obj->w;
}

WindowObj *CreateWindowObj(void *heap, WindowDef *def, void *thread, int arg)
{
    WindowObj *obj = _isysCreateObj(heap, WINDOW_OBJ, 0x420, def->base + def->index * 259 + 0x4703, func_000DB490,
            0x10);

    isysSetObjImmediateDeleteFunc(obj, T_000DB500);
    func_000DB0B8(obj, def, thread ? thread : (void *)T_000DB4A8, 0x41A0, 3, arg);
    return obj;
}

void RequestDeleteWindowObj(void *obj)
{
    isysRequestDeleteObj(obj);
}

#ifdef TARGET_PC
static void func_000DB490(void *obj)
#else
static void func_000DB490(void)
#endif
{
#ifdef TARGET_PC
    ((void (*)(void *))flushScriptObj)(obj);
#else
    flushScriptObj();
#endif
}

/* The window's thread: calls its update function every frame. */
static void T_000DB4A8(void)
{
    WindowObj *obj = isysGetThisSubThread();
    Window *w = obj->type == WINDOW_OBJ ? &obj->w : 0;

    for (;;) {
        void (*update)(void *, void *) = w->update;

        if (update)
            update(obj->heap, w);
        isysSleepSubThread();
    }
}

static void T_000DB500(WindowObj *obj)
{
    windowDelete(*(int *)((char *)obj + 0xB4));
    flushScriptObjImmediate(obj);
}
