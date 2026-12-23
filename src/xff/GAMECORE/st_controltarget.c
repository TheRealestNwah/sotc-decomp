#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
#include "script_class.h"
#include "gc_global.h"

typedef struct {
    char pad000[0x370];
    short x370;
    char pad372[0x94C - 0x372];
    int x94C;
} Chara;

extern int __gameMode;
extern int D_0017A920;
extern int D_0017A924;
extern int get_main_cameraman(void);
extern int get_main_cameraman_camera_obj(void);
extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(int, int);
extern int GetLayoutClass(int);
extern Chara *GetCharacterClass(int);
extern int get_cur_camera_target(int);
extern void DebugControl(int, int, void *, float, float, float, int);
#ifdef TARGET_PC
#define DebugControl(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, float, float, float))DebugControl)(a0, a1, a2, a6, a3, a4, a5)
#endif
extern void CharaCtrlAIControl(int, int, float, float);
extern ScriptCharacter *GetScriptCharacterClass(int);
extern void CharaCtrlPlayableControlExt(int, int, void *, float);
extern void scrRun(void);

void st_controltarget(void)
{
    int cm;
    int camobj;
    int *g;
    int o;
    Chara *c;
    int dbg;

    for (;;) {
        cm = get_main_cameraman();
        if (cm != 0) {
            o = 0;
            camobj = get_main_cameraman_camera_obj();
            for (g = isysGroupForFirst(&gcGlobalVar.grp270, 0); g != 0; g = isysGroupForNext(g, 0)) {
                o = *g;
#ifdef TARGET_PC
                {
                }
#else
                __asm__ __volatile__("pref 0, 0(%0)" : : "r"(o));
#endif
                if (GetLayoutClass(o) == 0)
                    continue;
                dbg = 0;
                c = GetCharacterClass(o);
                if (c != 0)
                    c->x94C = 0;
                if (o == get_cur_camera_target(cm) && !(__gameMode & 1)) {
                    dbg = 1;
                    if (c != 0)
                        c->x94C = 1;
                }
                if (dbg != 0) {
                    DebugControl(o, camobj, gcGlobalVar.button,
                                 gcGlobalVar.realDelta, gcGlobalVar.animeTime, gcGlobalVar.animeDelta, D_0017A924);
                } else if (c != 0) {
                    if (c->x370 == 4) {
                        if (D_0017A920 != 0) {
                        GetScriptCharacterClass(o)->demo = 1;
                        CharaCtrlPlayableControlExt(o, camobj, gcGlobalVar.button, gcGlobalVar.animeDelta);
                    } else {
                        GetScriptCharacterClass(o)->demo = 0;
                        CharaCtrlAIControl(o, camobj, gcGlobalVar.animeTime, gcGlobalVar.animeDelta);
                        }
                    } else {
                        CharaCtrlAIControl(o, camobj, gcGlobalVar.animeTime, gcGlobalVar.animeDelta);
                    }
                }
            }
            if (o != 0)
                isysGroupForExit(o, 0);
        }
        scrRun();
    }
}

/* Returns the boss external control word. */
void *getBossExtControl(void)
{
    return &D_0017A920;
}

/* Returns the target AI control mode word. */
void *getTargetAIControlMode(void)
{
    return &D_0017A924;
}
