typedef struct {
    int unk0;
    void *sheet;
    int index;
    int offset;
    int arg;
} SheetEvent;

typedef void (*SheetFunc)(SheetEvent *, int, int);

typedef struct {
    int offset;
    int pad4;
    SheetFunc func;
} SheetField;

typedef struct {
    char pad0[0xC];
    int stride;
    char pad10[8];
    int fieldCount;
    SheetField *fields;
} SheetLayout;

typedef struct {
    char pad0[8];
    SheetLayout *layout;
    int count;
    char *data;
} Sheet;

extern SheetEvent B_00151808;
extern const char RO_00141AD8[];
static inline SheetEvent *getEv(void *sheet, int i, int off, int arg)
{
    SheetEvent *ev = &B_00151808;
    ev->offset = off;
    ev->arg = arg;
    ev->unk0 = 0;
    ev->sheet = sheet;
    ev->index = i;
    return ev;
}
extern void iosJumpRecoverPoint(const char *, int);

#ifdef NONMATCHING
/* 2 diffs, same length (77 words). An inline helper fills the shared event
 * and returns it, so gcc keeps the "file not open" null check and rebuilds
 * the event address per call like the Original. Remaining: the sheet and
 * index stores swap (the Original puts index in the bnez delay slot); every
 * order of the helper's five stores stays at 2. */
void sheetFileUnloadCallBack(char *obj)
{
    Sheet *sheet = *(Sheet **)(obj + 0x38);
    int count = sheet->count;
    SheetLayout *layout = sheet->layout;
    int i;
    int j;

    for (i = 0; i < count; i++) {
        char *rec = sheet->data + layout->stride * i;

        for (j = 0; j < layout->fieldCount; j++) {
            SheetFunc func = layout->fields[j].func;
            int off = layout->fields[j].offset;

            if (func != 0) {
                int *e = (int *)(rec + off);
                int v = e[0];

                if (v != 0) {
                    SheetEvent *ev = getEv(sheet, i, off, e[1]);

                    if (ev == 0)
                        iosJumpRecoverPoint(RO_00141AD8, v);
                    func(ev, v, e[2]);
                }
            }
        }
    }
}
#endif
