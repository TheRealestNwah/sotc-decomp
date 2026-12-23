#ifndef MANAGER_WINDOW_H
#define MANAGER_WINDOW_H

#include "port.h"

/* MANAGER debug windows (src/xff/MANAGER/window.c). Structs are padded views: only the fields the file reads are
 * named. window_dialog.h has the dialogs' own view of the same window. */

typedef unsigned EE_LONG u64;
typedef unsigned int u32;
typedef int s128 __attribute__((mode(TI)));

typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct { float x, y; } Vec2;
typedef struct { float x, y, w, h; } Rect;
typedef struct { u32 r, g, b, a; } __attribute__((aligned(16))) Color;
/* A printf colour; mode is kColor's first argument. */
typedef struct { int r, g, b, a; int mode; } __attribute__((aligned(16))) FontColor;

/* The 24 rectangles func_000D7AF0 lays out. */
enum {
    WINDOW_FRAME = 0,
    WINDOW_BODY = 1,
    WINDOW_TITLE = 3,
    WINDOW_CLOSE = 5,
    WINDOW_TOP_LEFT = 8, WINDOW_TOP, WINDOW_TOP_RIGHT, WINDOW_LEFT, WINDOW_RIGHT,
    WINDOW_BOTTOM_LEFT, WINDOW_BOTTOM, WINDOW_BOTTOM_RIGHT
};

/* What the mouse is dragging (Window.flags.p.drag). */
enum {
    DRAG_NONE, DRAG_TITLE, DRAG_MOVE, DRAG_TOP, DRAG_LEFT, DRAG_RIGHT, DRAG_BOTTOM,
    DRAG_TOP_LEFT, DRAG_TOP_RIGHT, DRAG_BOTTOM_LEFT, DRAG_BOTTOM_RIGHT
};

struct Window;
typedef struct Control {
    struct Window *window;
    char name[0x20];
    int id;
    int type;
    Rect rect;
    char pad3C[4];
    Color col[6]; /* Current, normal and focused, for the back and then the text. */
    int mode;
    int modeNormal;
    int modeFocused;
    char padAC[0xB4 - 0xAC];
    int state;
    void *data;
    void *user;
    void (*draw)(struct Control *);
    void (*update)(struct Control *);
    struct Control *next;
    char padCC[4];
} Control;

typedef struct {
    u32 closing : 1;
    u32 opening : 1;
    u32 current : 1;
    u32 target : 1;
    u32 hover : 1;
    u32 visible : 1;
    u64 rest : 58;
} WindowFlags;

typedef struct Window {
    char pad0[0x70];
    int group;
    char pad74[0x94 - 0x74];
    struct WindowRec *rec;
    char title[0x100];
    Vec2 ofs;     /* Where the contents start, from the body rectangle. */
    Vec2 extent;  /* How far the controls reach. */
    Rect rect;
    union {
        u64 l;
        int i;
        WindowFlags b;
        struct { int low; int drag; } p;
    } flags;
    u32 folded;
    int status;
    int raise;
    int destroy;
    char pad1D0[8];
    Vec2 cursor;
    float wheel;
    char pad1E4[0x1F0 - 0x1E4];
    FontColor font;
    Color color;
    Color active;
    int hasTitle;
    int hasClose;
    int hasFold;
    int size2;
    char pad240[0x250 - 0x240];
    int border;
    Rect r[24];
    char pad3D4[0x3E4 - 0x3D4];
    Control *controls;
    char pad3E8[8];
    void (*drawBody)(int, struct Window *);
    void (*draw)(int, struct Window *);
    void (*close)(int, struct Window *);
} Window;

typedef struct { char pad0[0x190]; } DC;
typedef struct {
    char pad0[0x1C];
    DC *dc;
} DCRes;

/* A window's handle, on the list from back (head) to front (tail). */
typedef struct WindowRec {
    int *obj;
    Window *win;
    DCRes *res;
    float start;
    float open; /* 0 to 0.99 while the window fades in. */
    struct WindowRec *parent;
    struct WindowRec *next;
    struct WindowRec *prev;
} WindowRec;

typedef struct {
    float x, y, dx, dy;
    float wheel;
    int held[3];
    int trig[3];
    int dbl[3];
    int rel[3];
} Mouse;

typedef struct {
    void *tex;
    Mouse *mouse;
    int x8;
    int xC;
    Vec4 cur;
    int cursor;
    WindowRec *head;
    WindowRec *tail;
    int pad2C;
    Color title;
    int fade;
    int mode;
} WindowState;

typedef struct {
    char pad0[8];
    float x;
    float y;
    char pad10[0x50 - 0x10];
    int top;
} WindowDesc;

typedef struct {
    char *name;
    int id;
    int type;
    Rect rect;
    char pad1C[4];
    Color back;
    Color text;
    char pad40[4];
    void *data;
    void *user;
    char pad4C[4];
    void *draw;
    void *update;
} ControlDesc;

#endif
