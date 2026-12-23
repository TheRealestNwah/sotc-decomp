#ifndef SCRIPT_CLASS_H
#define SCRIPT_CLASS_H

/* What the GetScript*Class functions return, as GAMECORE code sees it. All of them start with the part GetScriptClass
 * returns; MANAGER script.h has that part in full. */
#define SCRIPT_CLASS_HEAD \
    char pad0[0x2C]; \
    void *parent; /* 0x2C: parent object */ \
    char pad30[0x10]; \
    int editData; /* 0x40: for getEditWorkInitData */ \
    int controlData; /* 0x44: dld reference, for createHumanCtrlWork */ \
    int scriptData /* 0x48: dld reference, for initScriptDataSystem */

typedef struct {
    SCRIPT_CLASS_HEAD;
} ScriptClass;

/* GetScriptCharacterClass */
typedef struct {
    SCRIPT_CLASS_HEAD;
    char pad4C[0x11A4];
    int cameraNode; /* 0x11F0: node the camera looks at */
    int subjectiveCamera; /* 0x11F4: animation of the boss's subjective camera */
    char pad11F8[4];
    int partition; /* 0x11FC: memory of the script, freed with the object */
    void *work; /* 0x1200: AI work, which GetSCRCharaAIWorkPtr returns */
    int demo; /* 0x1204: 1 while a demo moves the character */
} ScriptCharacter;

/* GetScriptLayoutClass */
typedef struct {
    SCRIPT_CLASS_HEAD;
    char pad4C[0x288];
    int partition; /* 0x2D4: memory of the script, freed with the object */
    void *work; /* 0x2D8 */
    unsigned int *data; /* 0x2DC: dld reference from the object's definition */
} ScriptLayout;

/* The objects an animation (LWS) moves */
typedef struct {
    int count;
    char pad4[0x14];
    char *types; /* 0x18: 12 bytes each, starting with the type */
} AnimationSheet;

typedef struct {
    int id;
    int *light; /* game light, or 0 */
} AnimationObject;

/* GetScriptAnimationClass */
typedef struct {
    SCRIPT_CLASS_HEAD;
    char pad4C[0x2DC];
    AnimationSheet *sheet; /* 0x328 */
    char pad32C[8];
    int animation; /* 0x334: for GetObjectAnimationFloatFrame */
    AnimationObject *objects; /* 0x338 */
    char pad33C[0xC];
    int *done; /* 0x348: flag cleared when the animation starts */
    char pad34C[0x18];
    signed char state; /* 0x364 */
} ScriptAnimation;

/* GetScrLwsOriClass: a script object that an animation moves */
typedef struct {
    SCRIPT_CLASS_HEAD;
    char pad4C[0x11B8];
    int partition; /* 0x1204: memory of the script, freed with the object */
    void *work; /* 0x1208 */
    char pad120C[0x10];
    int fruitTree; /* 0x121C: tree and number of a fruit */
    int x1220;
    int fruit; /* 0x1224 */
} ScriptDemoObject;

#endif /* SCRIPT_CLASS_H */
