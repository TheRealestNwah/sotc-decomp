/* Show a sprite for a moment when the player stands on certain ground, until a game flag is set. */

#include "object_class.h"

typedef struct { char pad0[0x178]; float time; char pad17C[0x2B0 - 0x17C]; char list[4]; } GcGlobal;
extern GcGlobal gcGlobalVar;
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
    void *obj = SCRGetFirstObj(gcGlobalVar.list);
    ObjLayout *layout = GetLayoutClass(obj);
    ObjCharacter *chara = GetCharacterClass(obj);
    void *th = isysGetThisSubThread();
    unsigned long st = 0x1400000;
    unsigned long st2 = 0x1600000;
    unsigned long mask = 0x1E00000;
    float start = 0.0f;

    while (!_gameFlagChk(0x109)) {
        if (!nico_returnPlayerRidingFlag(obj) && layout->hasParent) {
            unsigned long m = (unsigned long)chara->parentAttr & mask;
            if (m == st) {
                start = gcGlobalVar.time;
            } else if (m == st2) {
                _gameFlagSet(0x109);
            }
        }
        if (start != 0.0f && gcGlobalVar.time - start < 2.0f) {
            spritedisplay(th, 1);
        } else {
            spritedisplay(th, 0);
        }
        scrRun();
    }
}

void checkpoint_alert(void)
{
    void *obj = SCRGetFirstObj(gcGlobalVar.list);
    ObjLayout *layout = GetLayoutClass(obj);
    ObjCharacter *chara = GetCharacterClass(obj);
    void *th = isysGetThisSubThread();
    unsigned long st = 0x200000;
    unsigned long mask = 0x1E00000;
    float start = 0.0f;

    while (!_gameFlagChk(0x108)) {
        if (!nico_returnPlayerRidingFlag(obj) && layout->hasParent) {
            if (((unsigned long)chara->parentAttr & mask) == st) {
                start = gcGlobalVar.time;
            }
            if (_gameFlagChk(0x47)) {
                _gameFlagSet(0x108);
            }
        }
        if (start != 0.0f && gcGlobalVar.time - start < 2.0f) {
            spritedisplay(th, 1);
        } else {
            spritedisplay(th, 0);
        }
        scrRun();
    }
}
