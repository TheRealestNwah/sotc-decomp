/* The GAMECORE progressive check Source group (progressiveCheckPad, progressive_check_script). */

#include "port.h"
#include "gamecore/progressive_check.h"

extern GV gcGlobalVar;
extern void _optionWorkSet(int, int);
extern void graphFrameBufferReInitializeRequest(void);
extern void setAspect(int);
extern int *getProgressiveMode(void);
extern void scrRun(void);
extern void SpriteMenuSetDispFlag(void *, int, int);
extern void SpriteMenuSetLayer(void *, int);
extern void SpriteMenuSetSelectMenuId(void *, int);
#define GF(o) (gcGlobalVar.x168)
extern void *isysGetThisSubThread(void);
extern SpriteMenu *GetSpriteMenuClass(unsigned char *);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void ScrSpriteParamEnd(SpriteParam *, int);

static void progressiveCheckPad(void *menu, int *w, int flag, int act)
{
    if (!(flag & 1))
        return;
    switch (w[1]) {
    case 0:
        switch (act) {
        case 1:
            _optionWorkSet(6, 0);
            graphFrameBufferReInitializeRequest();
            setAspect(-1);
            w[0] = 0;
            break;
        case 0:
            if (*getProgressiveMode() != 1) {
                *getProgressiveMode() = 1;
                _optionWorkSet(6, 1);
                graphFrameBufferReInitializeRequest();
                scrRun();
                setAspect(-1);
            }
            SpriteMenuSetDispFlag(menu, 0, 0);
            SpriteMenuSetDispFlag(menu, 1, 1);
            SpriteMenuSetLayer(menu, 1);
            w[1] = 1;
            ((float *)w)[2] = GF(0x168);
            ((float *)w)[3] = GF(0x168);
            break;
        }
        break;
    case 1:
        switch (act) {
        case 0:
            if (*getProgressiveMode() != 0) {
                *getProgressiveMode() = 0;
                _optionWorkSet(6, 0);
                graphFrameBufferReInitializeRequest();
                scrRun();
                setAspect(-1);
            }
            SpriteMenuSetDispFlag(menu, 1, 0);
            SpriteMenuSetDispFlag(menu, 0, 1);
            SpriteMenuSetLayer(menu, 0);
            SpriteMenuSetSelectMenuId(menu, 1);
            w[1] = 0;
            ((float *)w)[3] = GF(0x168) - 3.0f + 1.0f;
            break;
        case 1:
            w[1] = 0;
            w[0] = 0;
            break;
        }
        break;
    }
}

void progressive_check_script(SpriteParam *parameters)
{
    static const ProgressiveCheck init = { 1, 0, 0.0f, 0.0f };
    ProgressiveCheck st;
    SpriteParam local;
    unsigned char *thread;
    SpriteMenu *menu;
    int ready;

    thread = isysGetThisSubThread();
    menu = GetSpriteMenuClass(thread);
    st = init;
    ScrSpriteParamSetup(&local, parameters);
    _optionWorkSet(6, 0);
    SpriteMenuSetDispFlag(thread, 0, 1);
    SpriteMenuSetLayer(thread, 0);
    SpriteMenuSetSelectMenuId(thread, 1);

    st.start = (*(GcGlobal *)&gcGlobalVar).time - 3.0f;
    while (st.active) {
        ready = 3.0f <= (*(GcGlobal *)&gcGlobalVar).time - st.start;
        if (st.mode == 1 && 15.0f < (*(GcGlobal *)&gcGlobalVar).time - st.t8) {
            if (*getProgressiveMode() != 0) {
                *getProgressiveMode() = 0;
                _optionWorkSet(6, 0);
                graphFrameBufferReInitializeRequest();
                scrRun();
                setAspect(-1);
            }
            SpriteMenuSetDispFlag(thread, 1, 0);
            SpriteMenuSetDispFlag(thread, 0, 1);
            SpriteMenuSetLayer(thread, 0);
            SpriteMenuSetSelectMenuId(thread, 1);
            st.mode = 0;
            st.start = (*(GcGlobal *)&gcGlobalVar).time - 3.0f + 1.0f;
        }
        PS2_CALL(menu->exec, thread, (*(GcGlobal *)&gcGlobalVar).speed, ready | 4, progressiveCheckPad, &st);
        menu->draw(thread);
        scrRun();
    }
    ScrSpriteParamEnd(&local, 1);
}
