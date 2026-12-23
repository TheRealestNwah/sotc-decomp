#ifndef MANAGER_SPRITE_MENU_H
#define MANAGER_SPRITE_MENU_H

/* MANAGER sprite menus (src/xff/MANAGER/sprite_menu.c). Names of fields and types are descriptive; a field named xNN is
 * at offset 0xNN and its meaning is unknown. */

#include "common.h"
#include "manager/sprite.h"

#define SPRITE_MENU 0x21 /* ISys object type */

typedef struct {
    f32 t;
    f32 v;
} SpriteMenuKey;

/* Fade animation of a part, linked into its layer's list. */
typedef struct SpriteMenuAnim {
    SpriteMenuKey *open;
    SpriteMenuKey *close;
    union {
        s32 w;
        struct {
            u32 openNum : 9;
            u32 closeNum : 9;
            u32 menuId : 9;
            u32 anim : 4;
            u32 loop : 1;
        } b;
    } flags;
    f32 t;
    f32 val;
    struct SpriteMenuAnim *next;
} SpriteMenuAnim;

struct SpriteMenuPart;
struct SpriteMenuObj;

/* A part as it is defined in the file. */
typedef struct {
    u32 ref; /* Dld reference to the texture */
    s32 hash;
    s32 x8;
    s32 value;
    s32 flags;
    s32 menuId;
    s32 subMenuId;
    f32 x, y;
    f32 scaleX, scaleY;
    f32 u, v;
    f32 w, h;
    f32 r, g, b, a;
    f32 rotation;
    s32 blendMode;
    s32 blendSource;
    s32 blendDestination;
    void (*decide)(struct SpriteMenuObj *);
    u32 glyphRef; /* Dld reference to the glyph parts */
    void (*update)(struct SpriteMenuPart *, void *);
    u32 openRef;
    u32 closeRef;
    s32 cell;
    s32 ownerId; /* menu id whose cursor this part is */
    s32 align;
    s32 x7C;
} SpriteMenuPartDef;

typedef struct SpriteMenuPart {
    SpriteMenuPartDef *def;
    SpriteMenuAnim *anim;
    void *tex;
    s32 value;
    f32 fade;
    f32 alpha;
    union {
        s32 w;
        struct {
            s32 num : 10;
            u32 x10 : 10;
            u32 numFormat : 8;
            u32 x28 : 2;
            u32 soundSwitch : 2;
        } b;
    } attr;
} SpriteMenuPart;

typedef struct {
    u32 ref; /* Dld reference to the SpriteMenuPartDefs */
    s32 hash;
    s32 progressiveOffset;
    s32 type; /* slide direction */
    f32 fadeTime;
    f32 fadeDelay;
} SpriteMenuLayerDef;

typedef union {
    s32 w;
    struct {
        s32 menuNum : 9;
        u32 mode : 2;
        s32 menuId : 10;
        s32 subMenuId : 10;
        u32 top : 1;
    } b;
    struct {
        s32 menuNum : 9;
        s32 mode : 2;
    } s;
} SpriteMenuSelect;

/* A layer's anim list and cursor. */
typedef struct {
    SpriteMenuAnim *anims;
    SpriteMenuSelect sel;
} SpriteMenuCursor;

typedef struct {
    SpriteMenuLayerDef *def;
    SpriteMenuPart *parts;
    union {
        s32 w;
        struct {
            u32 status : 4;
            u32 partNum : 10;
            u32 priority : 4;
            u32 x18 : 1;
            u32 x19 : 1;
            u32 selected : 1;
        } b;
    } flags;
    f32 cur;
    f32 target;
    f32 speed;
    f32 timer;
    f32 x, y;
    s32 z;
    f32 scaleX, scaleY;
    f32 rotation;
    SpriteMenuCursor cursor;
    void (*callback)();
    void (*subCallback)();
} SpriteMenuLayer;

/* The sprite menu class, at 0x90 in its object. */
typedef struct {
    char *name;
    SpriteMenuLayer *layers;
    s32 layerNum;
    s32 selectLayer;
    s32 buttons;
    s32 decideLayer;
    s32 decideMenuId;
    s32 x1C;
    s32 param;
    void (*padCallback)();
    void (*update)();
    void (*draw)();
    void (*deleteFunc)(struct SpriteMenuObj *);
} SpriteMenu;

/* What a script sees of the object, from 0x20. */
typedef struct {
    char script[0x70];
    SpriteMenu menu;
} SpriteMenuScript;

typedef struct SpriteMenuObj {
    void *heap;
    s32 x4;
    u8 type;
    char pad9[0x17];
    SpriteMenuScript script;
} SpriteMenuObj;

typedef struct {
    s32 name;
    s32 x4;
    u32 *ref; /* Dld reference to the SpriteMenuLayerDefs */
    f32 x, y;
    f32 scaleX, scaleY;
    f32 rotation;
    f32 alpha;
    s32 priority;
    void (*deleteFunc)(struct SpriteMenuObj *);
    s32 script[1];
} SpriteMenuDef;

int SpriteMenuIsFadeCheckSelectLayer(SpriteMenuObj *o);
void SpriteMenuSetSpriteObjectParam(Sprite *obj, SpriteMenuPart *mp);
SpriteMenu *GetSpriteMenuClass(SpriteMenuObj *p);
SpriteMenuScript *GetScriptSpriteMenuClass(SpriteMenuObj *p);
void SpriteMenuSetPadEventCallback(SpriteMenuObj *o, int i, void (*cb)());
void SpriteSubMenuSetPadEventCallback(SpriteMenuObj *o, int i, void (*cb)());
void SpriteMenuSetDispFlag(SpriteMenuObj *o, int i, int disp);
void SpriteMenuSetDispFlagNoFade(SpriteMenuObj *o, int i, int disp);
void SpriteMenuSetDispFlagByHash(SpriteMenuObj *o, int hash, int disp);
void SpriteMenuSetDispFlagAll(SpriteMenuObj *o, int disp);
void SpriteMenuSetMenuDispFlag(SpriteMenuObj *o, int layer, int id, int disp);
int SpriteMenuGetSpriteMenuClassParam(SpriteMenuObj *p);
void SpriteMenuSetLayer(SpriteMenuObj *o, int no);
void SpriteMenuSetLayerPriority(SpriteMenuObj *p, int i, int v);
void SpriteMenuSetLayerPriorityAllLayer(SpriteMenuObj *o, int priority);
int SpriteMenuGetLayerStatus(SpriteMenuObj *o, int i);
SpriteMenuLayer *SpriteMenuGetLayerByHash(SpriteMenuObj *o, int hash);
int SpriteMenuGetLayerNoByHash(SpriteMenuObj *o, int hash);
SpriteMenuPart *SpriteMenuGetPartsParamByHash(SpriteMenuObj *o, int layerHash, int partsHash);
SpriteMenuPart *SpriteMenuGetPartsParamByHashStr(SpriteMenuObj *o, const char *layer, const char *parts);
SpriteMenuPartDef *SpriteMenuGetPartsDefByHash(SpriteMenuObj *o, int layerHash, int partsHash);
SpriteMenuPartDef *SpriteMenuGetPartsDefByHashStr(SpriteMenuObj *o, const char *layer, const char *parts);
int SpriteMenuGetPartsDefValueByHash(SpriteMenuObj *o, int layerHash, int partsHash);
int SpriteMenuGetPartsDefValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts);
void SpriteMenuSetPartsDefValueByHash(SpriteMenuObj *o, int layerHash, int partsHash, int value);
void SpriteMenuSetPartsDefValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int value);
void SpriteMenuSetPartsDefValueByHashStrWithoutErrorCheck(SpriteMenuObj *o, const char *layerName,
    const char *partName, int value);
void SpriteMenuSetSpriteMenuSoundSwitchByHash(SpriteMenuObj *o, int layerHash, int partsHash, int on);
void SpriteMenuSetSpriteMenuSoundSwitchByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int on);
int SpriteMenuGetSelectLayer(SpriteMenuObj *p);
int SpriteMenuGetPadEvent(SpriteMenuObj *p);
int SpriteMenuGetProgressiveOffset(SpriteMenuLayer *layer);
int SpriteMenuGetMenuIdByPartsId(SpriteMenuObj *o, int menu, int part);
int SpriteMenuGetMenuIdByHash(SpriteMenuObj *o, int layerHash, int partHash);
int SpriteMenuGetMenuIdByHashStr(SpriteMenuObj *o, const char *layerName, const char *partName);
int SpriteMenuGetSelectMenuIdBySpriteMenuClass(SpriteMenu *menu);
int SpriteMenuGetSelectMenuId(SpriteMenuObj *p);
void SpriteMenuSetSelectMenuId(SpriteMenuObj *p, int id);
int SpriteMenuGetSelectSubMenuId(SpriteMenuObj *p);
void SpriteMenuSetSelectSubMenuId(SpriteMenuObj *o, int id);
int SpriteMenuGetSelectMenuMode(SpriteMenuObj *p);
void SpriteMenuSetSelectMenuMode(SpriteMenuObj *p, int mode);
void SpriteMenuSetDefaultSelectMenu(SpriteMenuObj *p, int i, int v);
void SpriteMenuSetSliderValue(SpriteMenuObj *o, int value);
void SpriteMenuSetSliderValueByHash(SpriteMenuObj *o, int layerHash, int partsHash, int value);
void SpriteMenuSetSliderValueByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int value);
void SpriteMenuSetCheckBoxByPartsId(SpriteMenuObj *o, int id, int idx, unsigned int val);
int SpriteMenuSetCheckBoxByHash(SpriteMenuObj *o, int layerHash, int partHash, unsigned int value);
void SpriteMenuSetNumPartsFormatByHash(SpriteMenuObj *o, int layerHash, int partsHash, int format);
void SpriteMenuSetNumPartsFormatByHashStr(SpriteMenuObj *o, const char *layer, const char *parts, int format);
void SpriteMenuSetNumPartsFormatByPartsParam(SpriteMenuObj *o, SpriteMenuPart *p, u8 f);
void SpriteMenuSetAnimParam(SpriteMenuAnim *anim, int no, int loop, int force, float t);
int SpriteMenuIsFadeCheckAllLayer(SpriteMenuObj *object);
int SpriteMenuIsFadeCheckLayer(SpriteMenuObj *o, int i);
float SpriteMenuGetFadeByLayer(SpriteMenuObj *o, int i);
void DeleteScriptSpriteMenuObj(SpriteMenuObj *p);
SpriteMenuObj *CreateScriptSpriteMenuObj(void *heap, int extra, SpriteMenuDef *def);
void setDefaultMenuControlButton(void);
int spriteMenuCheckSelectPushPad(void);
int spriteMenuObjPadChangeHorse(void);

#endif
