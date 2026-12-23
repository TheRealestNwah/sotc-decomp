#include "port.h"
#include "gc_global.h"

typedef struct { int pad0[2]; float *time; int pad1; } SpriteParam;

typedef struct {
    char pad0[0x28];
    void (*exec)(unsigned char *, float, int, void (*)(void), void *);
    void (*draw)(unsigned char *);
} SpriteMenu;

extern void *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(unsigned char *);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void ScrSpriteParamEnd(SpriteParam *, int);
extern void SpriteMenuSetDispFlagAll(unsigned char *, int);
extern void SpriteMenuSetLayer(unsigned char *o, int layer);
extern int SpriteMenuIsFadeCheckAllLayer(unsigned char *);
extern void scrRun(void);
static void endMessagePad();

void EndMessageScript(SpriteParam *parameters)
{
    SpriteParam local;
    int running;
    unsigned char *thread;
    SpriteMenu *menu;
    GcGlobalVar *g;
    float start;
    float time;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    g = &gcGlobalVar;
    running = 1;
    start = g->realTime;
    ScrSpriteParamSetup(&local, parameters);
    time = *local.time;
    SpriteMenuSetDispFlagAll(thread, 1);
    SpriteMenuSetLayer(thread, 0);
    while (running) {
        if (time > 0.0f) {
            if (time <= gcGlobalVar.realTime - start) {
                running = 0;
            }
        }
        PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, time <= 0.0f, endMessagePad, &running);
        menu->draw(thread);
        scrRun();
    }
    SpriteMenuSetDispFlagAll(thread, 0);
    while (SpriteMenuIsFadeCheckAllLayer(thread)) {
        PS2_CALL(menu->exec, thread, gcGlobalVar.realDelta, 0, 0, 0);
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}

/* EndMessageScript completion callback. */
static void endMessagePad(void *object, int *running, int flags)
{
    if (flags & 3) {
        *running = 0;
    }
}
