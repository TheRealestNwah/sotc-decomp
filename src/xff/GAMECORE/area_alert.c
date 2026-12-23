/* Show a sprite for a moment when the player stands on certain ground, until a game flag is set. */

#include "port.h"
#include "gc_global.h"
#include "object_class.h"

extern void *SCRGetFirstObj(void *);
extern ObjLayout *GetLayoutClass(void *);
extern ObjCharacter *GetCharacterClass(void *);
extern void *isysGetThisSubThread(void);
extern int nico_returnPlayerRidingFlag(void *);
extern int _gameFlagChk(int);
extern void _gameFlagSet(int);
extern void spritedisplay(void *, int);
extern void scrRun(void);

void r1_alert(void)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    ObjLayout *layout = GetLayoutClass(obj);
    ObjCharacter *chara = GetCharacterClass(obj);
    void *th = isysGetThisSubThread();
    unsigned EE_LONG st = 0x1400000;
    unsigned EE_LONG st2 = 0x1600000;
    unsigned EE_LONG mask = 0x1E00000;
    float start = 0.0f;

    while (!_gameFlagChk(0x109)) {
        if (!nico_returnPlayerRidingFlag(obj) && layout->hasParent) {
            unsigned EE_LONG m = (unsigned EE_LONG)chara->parentAttr & mask;
            if (m == st) {
                start = gcGlobalVar.gameTime;
            } else if (m == st2) {
                _gameFlagSet(0x109);
            }
        }
        if (start != 0.0f && gcGlobalVar.gameTime - start < 2.0f) {
            spritedisplay(th, 1);
        } else {
            spritedisplay(th, 0);
        }
        scrRun();
    }
}

void checkpoint_alert(void)
{
    void *obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    ObjLayout *layout = GetLayoutClass(obj);
    ObjCharacter *chara = GetCharacterClass(obj);
    void *th = isysGetThisSubThread();
    unsigned EE_LONG st = 0x200000;
    unsigned EE_LONG mask = 0x1E00000;
    float start = 0.0f;

    while (!_gameFlagChk(0x108)) {
        if (!nico_returnPlayerRidingFlag(obj) && layout->hasParent) {
            if (((unsigned EE_LONG)chara->parentAttr & mask) == st) {
                start = gcGlobalVar.gameTime;
            }
            if (_gameFlagChk(0x47)) {
                _gameFlagSet(0x108);
            }
        }
        if (start != 0.0f && gcGlobalVar.gameTime - start < 2.0f) {
            spritedisplay(th, 1);
        } else {
            spritedisplay(th, 0);
        }
        scrRun();
    }
}
