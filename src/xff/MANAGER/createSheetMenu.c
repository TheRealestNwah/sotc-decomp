typedef struct Ptn Ptn;

typedef struct SheetItem {
    char name[0x20];
    int id20;
    int id24;
    int value;
    int w2C;
    int w30;
    int w34;
    int w38;
    int w3C;
    int w40;
    int w44;
} SheetItem;

typedef struct Menu {
    int w0;
    int x;
    int y;
    SheetItem *items;
    int count;
    void (*func)(void);
    int w44;
    int arg;
    int pad4C;
    int w50;
    int w54;
    int w58;
} Menu;

typedef struct SheetMenu {
    int x;
    int y;
    char *data;
    int count;
    int offset;
    int stride;
    int w18;
    int w1C;
    int w20;
    int w24;
    int w28;
    Menu menu;
} SheetMenu;

extern Ptn rootPtn;
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosSPrintf(char *, const char *, ...);
extern void func_000D4540(void);
extern void createMenu(Menu *, int);

#ifdef NONMATCHING
/* 5 diffs (was 9): menu stores in the order x, y, items, count, arg, func, w50, w54, w58, w44 (found by trying all orders of the last six). Left: the value address loads stride/offset before data, where the Original loads data first (operand orders and pins 5-13). Earlier: an item++ pointer loop replaces items[i]; the value address as data + stride * i + offset loads the fields in the Original order. */
void createSheetMenu(SheetMenu *s, int arg)
{
    int i = 0;
    SheetItem *item;
    SheetItem *items;

    s->menu.x = s->x;
    s->menu.y = s->y;
    items = iosMallocAlign(&rootPtn, s->count * sizeof(SheetItem), 4);
    s->menu.items = items;
    s->menu.count = s->count;
    s->menu.arg = arg;
    s->menu.func = func_000D4540;
    s->menu.w50 = 1;
    s->menu.w54 = s->w18;
    s->menu.w58 = 1;
    s->menu.w44 = s->w28;
    for (item = items; i < s->menu.count; i++, item++) {
        iosSPrintf(item->name, "sheet_%02d", i);
        item->id20 = i;
        item->id24 = i;
        item->value = *(int *)(s->data + s->stride * i + s->offset);
        item->w2C = 0;
        item->w30 = 0;
        item->w34 = 0;
        item->w38 = s->w20;
        item->w3C = s->w24;
        item->w40 = 0;
        item->w44 = s->w1C;
    }
    createMenu(&s->menu, arg);
}
#endif
