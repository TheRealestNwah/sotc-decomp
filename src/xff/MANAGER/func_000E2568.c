typedef struct {
    int addr;
    int id;
    unsigned int pad0 : 10;
    unsigned int weak : 1;
    unsigned int lang : 4;
    unsigned int pad15 : 17;
} Imp;
typedef struct { char pad0[0x18]; int nimp; Imp *imp; } ModHdr;
typedef struct {
    unsigned int pad0 : 19;
    unsigned int locked : 1;
    int refs : 10;
    unsigned int pad30 : 2;
} SheetFlags;
typedef struct Sheet {
    char pad0[0x38];
    ModHdr *mod;
    char pad3C[8];
    SheetFlags f;
} Sheet;
typedef struct { char pad0[0x14]; Sheet *sheet; } ImpObj;

extern int sheetFsLanguageCode;
extern int DldSysUndefSymbol;

/* Needs -fno-strict-aliasing (config/ee_cflags.json): the Original reloads
   h->nimp after every refcount store. */
/* Drops a reference to sheet s and to every sheet it imports from (skipping
 * imports for another language, weak imports and locked sheets), calling
 * release on each one whose count reaches 0. */
static void func_000E2568(Sheet *s, void (*release)(Sheet *))
{
    ModHdr *h;
    int i;

    h = s->mod;
    s->f.refs--;
    if (s->f.refs == 0)
        release(s);
    for (i = 0; i < h->nimp; i++) {
        Imp *e = &h->imp[i];
        ImpObj *o;
        Sheet *t;
        if (e->lang != 0 && e->lang != sheetFsLanguageCode)
            continue;
        if (e->addr == 0 || e->addr == DldSysUndefSymbol)
            o = 0;
        else
            o = (ImpObj *)e->addr;
        if (o == 0)
            continue;
        if (e->weak)
            continue;
        t = o->sheet;
        if (t->f.locked)
            continue;
        t->f.refs--;
        if (t->f.refs == 0)
            release(t);
    }
}
