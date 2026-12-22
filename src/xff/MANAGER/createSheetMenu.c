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

/* Lays out the debug sheet menu: one "sheet_NN" item per sheet, its value read from the sheet's data
   table. The pins and empty asms reproduce the Original's load order and saved registers. */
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
        {
            register int n __asm__("$6") = i;

            iosSPrintf(item->name, "sheet_%02d", n);
        }
        item->id20 = i;
        item->id24 = i;
        {
            register int step __asm__("$4") = s->stride;
            register int off __asm__("$2") = s->offset;
            register char *p __asm__("$3");

            __asm__("" : : "r"(step), "r"(off));
            p = s->data;
            step *= i;
            p += off;
            p += step;
            off = *(int *)p;
            item->value = off;
        }
        item->w2C = 0;
        item->w30 = 0;
        item->w34 = 0;
        item->w38 = s->w20;
        item->w3C = s->w24;
        item->w40 = 0;
        item->w44 = s->w1C;
    }
    __asm__("");
    createMenu(&s->menu, arg);
}
