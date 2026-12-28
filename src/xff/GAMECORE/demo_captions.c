#include "port.h"
#include "dld.h"
#include "gc_global.h"
#include "gamecore/demo_camera.h"

extern CaptionCtx *D_00179FF4;
extern int D_00179FE8;
extern int D_00179FF0;
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosSetRootDC(void);
extern void texTransRequest(int, int, int);
extern void gsRegBegin(void);
extern void gsReg(EE_LONG, EE_LONG);
extern void gsRegEnd(void);
extern int D_00179FEC;
extern int sheetFsLanguageCode;
extern char RO_0017CA38[];
extern int gcCreateScriptObj(void (*)(void *), void *, void *, int, int, int, char *);
extern int D_00179FF8;
extern char RO_0017CA48[];
extern char RO_0017CA60[];
extern char RO_0017CA88[];
extern void iosFree(void *);

/* Weak address references preserve the original callback null checks. */
#ifdef TARGET_PC
/* The delete callbacks below, which the Original names by address. A weak extern is never linked here, so it was
 * null: no caption left the list, and every later one stayed hidden behind it. */
static void captionJobDone(void *unused, void *job);
static void captionBlockDone(void *unused, void *block);
#define D_000121C8 captionJobDone
#define D_00012210 captionBlockDone
#else
extern void D_000121C8(void *, void *) __attribute__((weak));
extern void D_00012210(void *, void *) __attribute__((weak));
#endif

/* 268 words. Caption job script (started by func_000118C8):
 * copies its 0x34-byte job, then while captions are enabled (D_00179FE8) fades alpha out when
 * *hidden is set, otherwise runs the fade-in / hold / fade-out / done states on its clock
 * and draws the caption strip (texture tex, row style, height pos) as a GS sprite on its layer.
 * The second gsReg(4) 0x8000 add is SImode and must not be CSEd with the first one, so gcc
 * folds it into an `la` (ori at / addu); the first gsReg(4) takes its 0x8000 through k,
 * laundered by an empty asm after the call (before the call it also moved addiu a0,4).
 * The rect copy goes through two long long halves, high half first, to store 0x48 before 0x40. */

static void captionTableThread(CaptionJob *arg)
{
    CaptionJob job = *arg;
    CaptionJob *j = &job;
    int run = 1;
    EE_LONG z;
    int w;
    int h;
    CaptionRect r;
    CaptionRect v;
    CaptionRect t;

    while (D_00179FE8 != 0 && run) {
        float dt = gcGlobalVar.gameDelta;
        if (*j->hidden != 0) {
            j->alpha -= dt / j->fadeOut;
            if (j->alpha <= 0.0f)
                j->alpha = 0.0f;
            j->state = 1;
        } else {
            j->time += dt;
            switch (j->state) {
            case 0:
                break;
            case 1:
                j->alpha += dt / j->fadeIn;
                if (1.0f <= j->alpha) {
                    j->alpha = 1.0f;
                    j->state = 2;
                }
                break;
            case 2:
                if (j->len - j->fadeOut < j->time || D_00179FF0 != 0)
                    j->state = 3;
                break;
            case 3:
                j->alpha -= dt / j->fadeOut;
                if (j->alpha <= 0.0f) {
                    j->alpha = 0.0f;
                    j->state = 4;
                }
                break;
            case 4:
                run = 0;
                break;
            }
            z = (EE_LONG)0xFFFFFF << 32;
            iosDlPushLayer(j->layer);
            w = getDrawScreenWidth();
            h = getDrawScreenHeight();
            v.x = 0; v.y = j->style << 10; v.w = 0x2000; v.h = 0x400;
            t.x = 0x80; t.y = 0x80; t.w = 0x80;
            r.d[1] = v.d[1]; r.d[0] = v.d[0];
            t.h = (int)(j->alpha * 128.0f);
            v = t;
            iosSetRootDC();
            texTransRequest(j->tex, 0, 0);
            gsRegBegin();
            gsReg(0x4A, 0);
            gsReg(0x3B, ((EE_LONG)0x80 << 32) | 0x80);
            gsReg(0x47, 0x31001);
            gsReg(0x42, 0x44);
            gsReg(0x14, 0);
            gsReg(0x08, 5);
            gsReg(0, 0x156);
            gsReg(1, (EE_LONG)v.x | ((EE_LONG)v.y << 8) | ((EE_LONG)v.w << 16) | ((EE_LONG)v.h << 24) | ((EE_LONG)0x3F800000 << 32));
            gsReg(3, (r.x + 8) | ((EE_LONG)(r.y + 8) << 16));
            { int p = j->pos; int k = 0x8000; gsReg(4, (k - ((w >> 1) << 4)) | ((EE_LONG)((((h >> 1) - p - 0x40) << 4) + k) << 16) | z); ASM_BARRIER("" : "+r"(k)); }
            gsReg(3, (r.x + r.w + 8) | ((EE_LONG)(r.y + r.h + 8) << 16));
            gsReg(4, (0xA000 - ((w >> 1) << 4)) | ((EE_LONG)((((h >> 1) - j->pos) << 4) + 0x8000) << 16) | z);
            gsReg(0x47, 0x50000);
            gsRegEnd();
            iosDlPopLayer();
        }
        scrRun();
    }
}

/* Caption table script thread (created by DisplayCaptionTable): while captions are enabled (D_00179FE8) it advances
   its clock by gcGlobalVar.dt whenever it is the topmost caption context, and once the next 0x18-byte entry's start
   time has passed it resolves the entry's localized text (sheetFsLanguageCode), allocates a 0x34-byte caption job
   (text, style, position, length, fade-in/out defaulting to 0.25) and starts captionTableThread as a script object,
   a child of the context's parent when there is one, with func_000121C8 as delete callback. It stops when no
   captions are left or running and then sets *done. */

static inline int dldCountLocal(unsigned int *h)
{
    int *t = dldModule(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t[3] : 0;
}

static inline int *dldDataLocal(unsigned int *h)
{
    int *t = dldModule(h);

    return (t != 0 && t != DldSysUndefSymbol) ? (int *)t[4] : 0;
}

#ifdef TARGET_PC
/* A demo can unload its captions with one still pending, so the entry's pointers
 * are junk. The PS2 reads junk there harmlessly; the port would fault. */
static int inMemory(const void *p)
{
    unsigned int a = (unsigned int)p;

    return a >= 0x100000 && a < 0x4000000 && (a & 3) == 0;
}

static int *followRef(unsigned int *h)
{
    char *slot;
    int *t;

    if (!inMemory(h))
        return 0;
    slot = (char *)h - (*h & 0x3FFFF);
    if (slot == (char *)h || !inMemory(slot))
        return 0;
    t = *(int **)slot;
    return t != DldSysUndefSymbol && inMemory(t) && inMemory((int *)t[4]) ? (int *)t[4] : 0;
}

static int captionGone(unsigned int *h)
{
    int *d = followRef(h);

    return d != 0 && !inMemory(followRef((unsigned int *)d + sheetFsLanguageCode - 1));
}
#endif

static inline int notTop(CaptionCtx *c)
{
    char *best = 0;
    char *q = (char *)D_00179FF4;
    int max = -1;

    if (D_00179FEC != 0)
        return 1;
    for (; q != 0; q = (char *)((CaptionCtx *)q)->next) {
        if (((CaptionCtx *)q)->prio >= max) {
            max = ((CaptionCtx *)q)->prio;
            best = q;
        }
    }
    return best != (char *)c;
}

static void func_000118C8(CaptionCtx *c)
{
    CaptionEnt *e = (CaptionEnt *)dldResolve(c->table);
    int n = dldCountLocal(c->table);
    int count = 0;
    int parent = c->parent;
    int *done = c->done;
    float t = 0.0f;
    int *hid;
    int *d;
    int text;
    int style;
    int pos;
    float len;
    float fi;
    float fo;
    int *p;
    int time;
    int obj;
    void (*cb)(void *, void *);
    void (*fn)(void *);
    char *nm;

    while (D_00179FE8 != 0) {
        hid = &c->hidden;
        if ((c->hidden = notTop(c)) == 0)
            t += gcGlobalVar.gameDelta;
        if (n > 0 && e->start < t) {
#ifdef TARGET_PC
            d = captionGone(&e->h) || !followRef(&e->h) ? 0 : dldDataLocal(&e->h);
#else
            d = dldDataLocal(&e->h);
#endif
            if (d != 0) {
                text = dldDataLocal((unsigned int *)d + sheetFsLanguageCode - 1)[3];
                style = e->style;
                pos = e->pos;
                len = e->end - e->start;
                fi = e->fadeIn >= 0.0f ? e->fadeIn : 0.25f;
                fo = e->fadeOut >= 0.0f ? e->fadeOut : 0.25f;
                time = c->time;
                p = (int *)iosMallocAlign(&rootPtn, 0x34, 0x10);
                p[2] = 1;
                fn = (void (*)(void *))captionTableThread;
                cb = D_000121C8;
                nm = RO_0017CA38;
                p[5] = time;
                p[0] = text;
                p[3] = style;
                p[4] = pos;
                ((float *)p)[6] = len;
                ((float *)p)[7] = fi;
                ((float *)p)[8] = fo;
                p[1] = (int)hid;
                p[11] = 0;
                p[12] = (int)&count;
                p[10] = 0;
                p[9] = 0;
                count++;
                if (parent != 0)
                    obj = (int)_gcCreateChildScriptObj(fn, p, &rootPtn, 0x1000, 0, 0xA, nm, parent);
                else
                    obj = gcCreateScriptObj(fn, p, &rootPtn, 0x1000, 0, 0xA, nm);
                if (cb != 0)
                    SetScriptObjDeleteCallBackFunc((void *)obj, cb, p);
            }
            e++;
            n--;
        }
        if (count == 0 && n == 0)
            break;
        scrRun();
    }
    if (done != 0)
        *done = 1;
}

void SetCaptionPauseFlag(int arg0)
{
    D_00179FEC = arg0;
}

/* The DisplayCaptionTable functions fill the block through casts: plain field stores are scheduled differently from the
 * Original around the list head (D_00179FF4). */
int DisplayCaptionTable(int table, int arg1)
{
    int time = 0x19;
    CaptionCtx *c = iosMallocAlign(&rootPtn, sizeof(CaptionCtx), 0x10);
    void (*cb)(void *, void *);
    int obj;

    *(int *)&c->time = time;
    *(int *)&c->table = table;
    *(int *)&c->prio = arg1;
    *(int *)&c->parent = 0;
    *(int *)&c->done = 0;
    *(int *)&c->hidden = 0;
    *(char **)&c->next = (char *)D_00179FF4;
    D_00179FF4 = c;
    D_00179FF8++;
    cb = D_00012210;
    obj = gcCreateScriptObj((void (*)(void *))func_000118C8, c, &rootPtn, 0x1000, 0, 0xA, RO_0017CA48);
    if (cb != 0)
        SetScriptObjDeleteCallBackFunc((void *)obj, cb, c);
    return obj;
}

int DisplayCaptionTableChild(int table, int parent, int arg1)
{
    int time = 0x19;
    CaptionCtx *c = iosMallocAlign(&rootPtn, sizeof(CaptionCtx), 0x10);
    void (*cb)(void *, void *);
    void (*fn)(void *);
    void *root;
    char *name;
    int obj;

    *(int *)&c->table = table;
    *(int *)&c->prio = arg1;
    *(int *)&c->parent = parent;
    *(int *)&c->time = time;
    *(int *)&c->done = 0;
    *(int *)&c->hidden = 0;
    *(char **)&c->next = (char *)D_00179FF4;
    D_00179FF4 = c;
    D_00179FF8++;
    cb = D_00012210;
    name = RO_0017CA60;
    root = &rootPtn;
    fn = (void (*)(void *))func_000118C8;
    if (parent != 0)
        obj = (int)_gcCreateChildScriptObj(fn, c, root, 0x1000, 0, 0xA, name, parent);
    else
        obj = gcCreateScriptObj(fn, c, root, 0x1000, 0, 0xA, name);
    if (cb != 0)
        SetScriptObjDeleteCallBackFunc((void *)obj, cb, c);
    return obj;
}

/* Creates a caption table block (0x1C bytes) linked into the caption block list and starts its script object, as a child of parent when given. Loading the 0x19 type through a local assigned after the first store keeps the Original's register allocation. */

int DisplayCaptionTableBlock(int table, int parent, int a2, int *layer)
{
    int k19;
    CaptionCtx *c = iosMallocAlign(&rootPtn, sizeof(CaptionCtx), 0x10);
    void (*fn)(void *);
    void (*cb)(void *, void *);
    char *name;
    int obj;

    *(int *)&c->table = table;
    k19 = 0x19;
    *(int *)&c->parent = parent;
    *(int **)&c->done = layer;
    if (layer != 0)
        *layer = 0;
    *(int *)&c->prio = a2;
    *(int *)&c->time = k19;
    *(int *)&c->hidden = 0;
    *(char **)&c->next = (char *)D_00179FF4;
    D_00179FF4 = c;
    D_00179FF8++;
    fn = (void (*)(void *))func_000118C8;
    cb = D_00012210;
    name = RO_0017CA88;
    if (parent != 0)
        obj = (int)_gcCreateChildScriptObj(fn, c, &rootPtn, 0x1000, 0, 0xA, name, parent);
    else
        obj = gcCreateScriptObj(fn, c, &rootPtn, 0x1000, 0, 0xA, RO_0017CA88);
    if (cb != 0)
        SetScriptObjDeleteCallBackFunc((void *)obj, cb, c);
    return obj;
}

int DisplayCaptionTableBlockWithDlLayer(int table, int a1, int a2, int a3, int *layer)
{
    CaptionCtx *c = iosMallocAlign(&rootPtn, sizeof(CaptionCtx), 0x10);
    void (*cb)(void *, void *);
    int obj;

    *(int *)&c->table = table;
    *(int *)&c->parent = a1;
    *(int **)&c->done = layer;
    if (layer != 0)
        *layer = 0;
    *(int *)&c->prio = a2;
    *(int *)&c->time = a3;
    *(int *)&c->hidden = 0;
    *(char **)&c->next = (char *)D_00179FF4;
    D_00179FF4 = c;
    D_00179FF8++;
    cb = D_00012210;
    obj = gcCreateScriptObj((void (*)(void *))func_000118C8, c, &rootPtn, 0x1000, 0, 0xA, RO_0017CA88);
    if (cb != 0)
        SetScriptObjDeleteCallBackFunc((void *)obj, cb, c);
    return obj;
}

void CancelCaptionSubThreadAll(void)
{
    D_00179FE8 = 0;
    scrRun();
    D_00179FE8 = 1;
}

void QuitCaptionSubThreadAll(void)
{
    D_00179FF0 = 1;
    scrRun();
    D_00179FF0 = 0;
}

static void func_000121C8(void *unused, CaptionJob *w)
{
    void (*cb)(void) = w->onFinish;

    if (cb != 0) {
        cb();
    }
    --*w->count;
    iosFree(w);
}

static void T_00012210(void *unused, CaptionCtx *n)
{
    CaptionCtx *p = D_00179FF4;
    CaptionCtx *q;

    if (n == 0) {
        return;
    }
    if (p == n) {
        D_00179FF4 = p->next;
        iosFree(p);
        D_00179FF8--;
        return;
    }
    while (p != 0) {
        q = p->next;
        if (q == n) {
            p->next = q->next;
            iosFree(q);
            D_00179FF8--;
            return;
        }
        p = q;
    }
}

#ifdef TARGET_PC
static void captionJobDone(void *unused, void *job) { func_000121C8(unused, job); }

static void captionBlockDone(void *unused, void *block) { T_00012210(unused, block); }
#endif
