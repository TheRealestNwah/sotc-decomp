/* Parked: 28 diffs, same size (352 words). Draws the parameter menu: cursor bar, scroll marks, then one name and
 * value per visible row.
 * Remaining: scheduling and register choice where the name and value font colours are built. The Original loads the
 * first word of the second colour before storing the first one (b0 gets closest), keeps the item's colour pointer in
 * a1 and the constant 1 in t5.
 */
#ifdef NONMATCHING
typedef struct { float x, y, w, h; } Rect;
typedef struct { int v[4]; } __attribute__((aligned(8))) Color;
typedef struct {
    int rgba[4] __attribute__((aligned(16)));
    int flag;
} FontColor;
typedef struct {
    const char *name;
    int (*get)(void);
    void *changed;
    void *select;
    void *value;
    int type;
    float min;
    float max;
    float step;
    int readonly;
    int *color;
    char *names;
    int nameOffset;
    int nameStride;
} ParamItem;
typedef struct {
    char pad0[0x24];
    ParamItem *items;
    int count;
} ParamMenu;
typedef struct { int rows; int cur; int top; } Scroll;
typedef struct {
    char pad0[0x19C];
    float y;
    char pad1A0[0x10];
    float w;
    char pad1B4[0x26C - 0x1B4];
    float width;
    float height;
    char pad274[0x3E0 - 0x274];
    ParamMenu *menu;
    int pad3E4;
    Scroll *scroll;
} Win;

extern Color D_001396C0[];
extern const char RO_00140E90[];
extern const char RO_00140E98[];
extern const char RO_00140EA0[];
extern const char RO_00140EA8[];
extern void windowCursorBlink(void *, void *);
extern void windowSpriteNoTex(void *, Rect *, float, void *);
extern void windowFontColor(void *, void *);
extern void windowPrintf(void *, float, float, const char *, ...);
extern int strlen(const char *);

static inline int clampLen(int n)
{
    return n < 0 ? 0 : n > 10 ? 10 : n;
}

static void func_000D2368(void *unused, Win *w)
{
    int color[4];
    ParamMenu *menu = w->menu;
    Scroll *scroll = w->scroll;
    ParamItem *items = menu->items;
    float width = w->width;
    float height = w->height;
    int i;
    Rect r = (Rect){ 0.0f, (scroll->cur - scroll->top) * 16, width, 16.0f };

    windowCursorBlink(color, &D_001396C0[3]);
    windowSpriteNoTex(w, &r, 16777215.0f, color);
    windowCursorBlink(color, &D_001396C0[4]);
    {
    if (scroll->top > 0) {
        Rect r = (Rect){ width - 6.0f, w->y + 2.0f, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
    if (scroll->top + scroll->rows < menu->count) {
        Rect r = (Rect){ width - 6.0f, w->y + height - 6.0f, 4.0f, 4.0f };
        windowSpriteNoTex(w, &r, 16777215.0f, color);
    }
    }
    for (i = 0; i < scroll->rows; i++) {
        int selected = i == scroll->cur - scroll->top;
        ParamItem *item = &items[(scroll->top + i) % menu->count];
        Color *a = &D_001396C0[1];
        Color *b = &D_001396C0[2];
        int *c = item->color;
        FontColor name = { { c[0], c[1], c[2], c[3] }, c[4] };
        int b0 = b->v[0];
        FontColor value[2] = {
            { { a->v[0], a->v[1], a->v[2], a->v[3] }, 1 },
            { { b0, b->v[1], b->v[2], b->v[3] }, 0 }
        };

        if (selected) {
            name.flag = 0;
            name.rgba[3] = 0xFF;
        }
        windowFontColor(w, &name);
        windowPrintf(w, 4.0f, i * 16, RO_00140E90, item->name);
        windowFontColor(w, &value[selected]);
        if (item->value != 0) {
            int x = w->w - 4.0f - 70.0f;

            switch (item->type) {
            case 0:
            case 1:
                if (item->names != 0) {
                    char *s = *(char **)(item->names + item->nameOffset + item->nameStride * (*(int *)item->value - (int)item->min));
                    windowPrintf(w, x - clampLen(strlen(s) - 10) * 7, i * 16, RO_00140E98, s);
                } else {
                    windowPrintf(w, x, i * 16, RO_00140EA0, *(int *)item->value);
                }
                break;
            case 2:
                windowPrintf(w, x, i * 16, RO_00140EA8, *(float *)item->value);
                break;
            case 3:
                windowPrintf(w, x - clampLen(strlen(item->value) - 10) * 7, i * 16, RO_00140E98, item->value);
                break;
            }
        }
    }
}
#endif
