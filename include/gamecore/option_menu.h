#ifndef GAMECORE_OPTION_MENU_H
#define GAMECORE_OPTION_MENU_H

typedef struct {
    int v[10];
} OptionBlock;

/* Snapshot of the options being edited; unk0 holds the seven settings, unk44 the five control settings. */
typedef struct {
    int unk0[7];
    OptionBlock block;
    int unk44[5];
} OptionSave;

typedef struct {
    char pad0[0x168];
    float time;
    int pad16C;
    float speed;
    char pad174[0x314 - 0x174];
    int binding[10];
} GcGlobal;

typedef struct {
    int pad0[2];
    int *result;
    int padC;
} SpriteParam;

typedef struct {
    char pad0[0x28];
    void (*exec)(void *, float, int, void (*)(void *, int *, unsigned, int), void *);
    void (*draw)(void *);
} SpriteMenu;

typedef struct {
    void *thread;
    int unk4;
    int unk8;
    int state;
    int unk10;
    float start;
    float time;
    int *result;
} OptionMenu;

typedef struct {
    char pad0[0x10];
    unsigned int flags;
    int idx;
    int val;
} MenuPart;

typedef struct {
    MenuPart *part;
    char pad4[0xC];
    union {
        float f;
        int i;
    } alpha;
    char pad14[0x8];
} MenuItem;

typedef struct {
    int unk0;
    MenuItem *items;
    unsigned int type : 4;
    unsigned int n : 10;
    char padC[0x38];
} MenuGroup;

typedef struct {
    int unk0;
    MenuGroup *groups;
    int unk8;
    int cur;
} MenuInfo;

/* Button-config rows in display order, as pointers into the saved key options. */
typedef struct {
    int *p[10];
} Keys;

void optionMenuParamSetLoadData(void);
void optionMenuScript(SpriteParam *parameters);

#endif /* GAMECORE_OPTION_MENU_H */
