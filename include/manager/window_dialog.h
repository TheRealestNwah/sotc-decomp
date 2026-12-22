#ifndef MANAGER_WINDOW_DIALOG_H
#define MANAGER_WINDOW_DIALOG_H

/* MANAGER debug window dialogs (src/xff/MANAGER/window_dialog.c): USB device
 * callbacks, menus, parameter menus, and the number, yes/no and string input
 * dialogs. Structs are padded views: only the fields the group reads are named. */

typedef struct { float x, y, w, h; } WindowRect;
typedef struct { float x, y; } WindowPos;
typedef struct { int v[4]; } __attribute__((aligned(8))) WindowColor;
typedef struct { int r, g, b, a; } __attribute__((aligned(16))) WindowDescColor;
typedef struct {
    int r __attribute__((aligned(16)));
    int g, b, a;
    int flag;
} WindowFontColor;
/* A WindowFontColor constant, copied as 32 bytes. */
typedef struct { int v[8]; } __attribute__((aligned(8))) WindowFontColorData;

typedef struct { int rows; int cur; int top; } WindowScroll;

typedef struct Window {
    char pad0[0x94];
    int id;
    char pad98[0x198 - 0x98];
    float x;
    float y;
    char pad1A0[8];
    float screenX;
    float screenY;
    float w;
    float h;
    unsigned long long flags;
    int pad1C0;
    int buttons;
    char pad1C8[0x1E0 - 0x1C8];
    float wheel;
    char pad1E4[0x26C - 0x1E4];
    float viewW;
    float viewH;
    char pad274[0x3E0 - 0x274];
    void *user; /* The dialog or menu that owns the window. */
    int pad3E4;
    void *work; /* What the init callback allocated: a WindowScroll or text. */
} Window;

typedef struct {
    int id;
    Window *window;
} WindowHandle;

typedef struct {
    const char *name;
    int id;
    WindowRect r;
    WindowDescColor color;
    int i30, i34, i38, i3C, i40, i44, i48, i4C, i50, i54;
    int count;
    void *user;
    void *init;
    void *update;
    void *draw;
    void *close;
} WindowDesc;

typedef struct {
    const void *name;
    int id;
    int b;
    WindowRect r;
    WindowDescColor col0;
    WindowDescColor col1;
    int i40;
    const char *text;
    void *user;
    int i4C;
    void *draw;
    void *update;
} ControlDesc;

/* Normal, focused and current colours: x40/x70 are current, x50/x80 normal,
 * x60/x90 focused; the same goes for xA0, xA4 and xA8. */
typedef struct {
    Window *window;
    char key;
    char pad5[0x2C - 5];
    float x;
    float y;
    float w;
    float h;
    char pad3C[4];
    WindowColor x40;
    WindowColor x50;
    WindowColor x60;
    WindowColor x70;
    WindowColor x80;
    WindowColor x90;
    int xA0;
    int xA4;
    int xA8;
    char padAC[8];
    int buttons;
    int padB8;
    void *user;
} Control;

typedef struct Menu Menu;
typedef struct MenuAction {
    int id;
    int row;
    const char *text;
    int padC[2];
    void (*onDraw)(Window *, Control *, struct MenuAction *);
    void (*onSelect)(Window *, Control *, struct MenuAction *);
    void (*onDecide)(Window *, Control *, struct MenuAction *, int);
    Menu *submenu;
    int keep;
} MenuAction;

typedef struct {
    char name[0x20];
    MenuAction action;
} MenuItem;

struct Menu {
    WindowHandle *handle;
    const char *name;
    int id;
    MenuItem *items;
    int count;
    void (*onClose)(Window *, Menu *);
    void (*onFree)(Window *, Menu *);
    Menu *parent;
    int open;
    int focused;
    int cur;
    int active;
};

/* A menu of `count` numbered sheets, whose names come from data. */
typedef struct {
    const char *name;
    int id;
    char *data;
    int count;
    int offset;
    int stride;
    int cur;
    int keep;
    void *onSelect;
    void *onDecide;
    void *onFree;
    Menu menu;
} SheetMenu;

typedef struct ParamItem {
    const char *name;
    int (*get)(void);
    void (*changed)(Window *, struct ParamItem *, WindowScroll *);
    void (*select)(Window *, struct ParamItem *, WindowScroll *);
    int value; /* Address of the int, float or string shown. */
    int type;  /* 0, 1: int; 2: float; 3: string */
    float min;
    float max;
    float step;
    int readonly;
    int *color;
    char *names;
    int nameOffset;
    int nameStride;
} ParamItem;

typedef struct ParamMenu {
    const char *name;
    int id;
    void (*update)(Window *, struct ParamMenu *);
    void (*onClose)(Window *, struct ParamMenu *);
    float x;
    float y;
    int width;
    int rows;
    int alpha;
    ParamItem *items;
    int count;
    WindowHandle *handle;
    int open;
} ParamMenu;

typedef struct {
    const char *name;
    float x;
    float y;
    union { char *p; int *i; float *f; } value;
    float *min;
    float *max;
    int type;
    Window *window;
    ParamItem *items;
    int index;
    int pad28;
    WindowHandle *handle;
} NumDialog;

typedef struct {
    int id;
    const char *text;
    const char *yes;
    const char *no;
    void (*onYes)(void);
    void (*onNo)(void);
    float x;
    float y;
    int isYes;
    int open;
    WindowHandle *handle;
} YesNoDialog;

typedef struct {
    int pad0;
    int id;
    void (*onEnter)(char *);
    float x;
    float y;
    char *buf;
    int pos;
    int ch;
    int len;
    int i24;
    int pad28;
    WindowHandle *handle;
} StringDialog;

void usbdevInit(void);
void usbdevFrameInit(void);
void createMenu(Menu *menu, Menu *parent);
void createParamMenu(ParamMenu *menu, int parent);
void createNumDialog(NumDialog *dialog, int parent);
void createSheetMenu(SheetMenu *sheet, Menu *parent);
void cursorLockParamMenu(ParamMenu *menu, int lock);
void createYesNoDialog(YesNoDialog *dialog, int parent);
void createStringInputDialog(StringDialog *dialog, int parent);

#endif
