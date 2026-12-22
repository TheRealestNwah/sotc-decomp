extern struct { char pad[0xFA0]; unsigned int trg; } padManagerData;
extern struct { char pad[0x168]; float time; } gcGlobalVar;
extern int D_001798CC;
extern float D_001798E0;
extern const char *D_001798E8[];
extern const char RO_0017C0E0[];
extern char *GetCharacterClass(void *);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern int getDrawScreenHeight(void);
extern void iosInitKPrintfContext(void *, int, int, float, float, float, float, float, float);
extern void kprintfContext(void *, const char *, ...);
extern void *nico_GetPlayerCharacterRidingHorseObject(void *);
extern long *GetCollisionDBAttributeAdr(void *);
extern void DebugDispCollisionDBColor(void *, float, float, float, float);
extern void DebugDispCollisionDB(void *, int);
extern void DebugDispCollisionFinder(void *, int, int);
extern void DebugDispCollisionFinderKeep(void *, float);
extern void *GetGeometryPointerCollisionDB(void *);
extern void DebugDispCollisionDBShine(void *, float);
extern int InitializeCollisionFinder(void *, void *, void *, int, int);
extern void GetCollisionDBCallBack(void *, int, void *, void *, int, int, int, int (*)(), int, float);
extern void FlushCollisionFinder(void *);
extern int func_00007988();

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define S(p, o) (*(short *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

typedef struct {
    int count;
    int max;
    int x8;
    char *entries;
} Finder;

/* Debug view of a character's collision work; a pad button steps through the eight modes. Nothing calls it. */
static void func_00001170(void *obj)
{
    char ctx[0x40] __attribute__((aligned(16)));
    char *c;
    char *who;
    void *horse;
    int n;
    char *db;

    c = GetCharacterClass(obj);
    if (c == 0)
        return;
    if ((padManagerData.trg & 0x80) != 0) {
        D_001798E0 = gcGlobalVar.time;
        D_001798CC = (D_001798CC + 1) % 8;
    }
    if (gcGlobalVar.time - D_001798E0 < 3.0f) {
        iosDlPushLayer(0x1E);
        iosInitKPrintfContext(ctx, 0, 1, 0.0f, -getDrawScreenHeight() * 0.5f + 8.0f, 1.0f, 1.0f, 1.0f, 1.0f);
        kprintfContext(ctx, RO_0017C0E0, D_001798E8[D_001798CC]);
        iosDlPopLayer();
    }
    if (D_001798CC == 0)
        return;
    who = c;
    horse = nico_GetPlayerCharacterRidingHorseObject(obj);
    if (horse != 0)
        who = GetCharacterClass(horse);
    if (D_001798CC == 7) {
        Finder *f7 = (Finder *)(who + 0xE20);

        n = f7->count;
        if (f7->max < n)
            n = f7->max;
        if (n != 0) {
            db = f7->entries;
            while (n-- != 0) {
                if (I(db, 0) != 0) {
                    switch (*GetCollisionDBAttributeAdr(db) & 0x600000000000000) {
                    case 0:
                        DebugDispCollisionDBColor(db, 0.0f, 0.0f, 1.0f, 0.2f);
                        break;
                    case 0x200000000000000:
                        DebugDispCollisionDBColor(db, 1.0f, 1.0f, 0.0f, 0.2f);
                        break;
                    case 0x400000000000000:
                        DebugDispCollisionDBColor(db, 0.0f, 1.0f, 0.0f, 0.2f);
                        break;
                    case 0x600000000000000:
                        DebugDispCollisionDBColor(db, 1.0f, 0.0f, 0.0f, 0.2f);
                        break;
                    }
                }
                db += 8;
            }
        }
    } else if (D_001798CC == 6) {
        Finder *f = (Finder *)(who + 0xE20);

        n = f->count;
        if (f->max < n)
            n = f->max;
        if (n != 0) {
            db = f->entries;
            while (n-- != 0) {
                if (I(db, 0) != 0 && (*GetCollisionDBAttributeAdr(db) & 0xF80000000) == 0xA00000000)
                    DebugDispCollisionDB(db, 0);
                db += 8;
            }
        }
        DebugDispCollisionFinder(f, 2, 0);
    } else if (D_001798CC == 3) {
        DebugDispCollisionFinderKeep(who + 0xE20, F(c, 0xE0C));
    } else {
        int mode = 0;

        if (D_001798CC == 2)
            mode = 1;
        else if (D_001798CC == 4)
            mode = 2;
        DebugDispCollisionFinder(who + 0xE20, mode, 0);
        if (mode < 2 && I(c, 0x124) != 0 && (unsigned int)(I(c, 0xF0) - 2) < 3)
            DebugDispCollisionDBShine(GetGeometryPointerCollisionDB(c + 0xC0), 0.18f);
        if (D_001798CC == 5) {
            int finder[8];
            int entries[0x200];
            int nodes[0x300];

            InitializeCollisionFinder(finder, entries, nodes, 0x100, -1);
            GetCollisionDBCallBack(finder, I(who, 0xE38) + S(who, 0x370) * 4, P(who, 0x134), P(who, 0x138), 0, 0, 0, func_00007988, 0, F(who, 0xE34));
            DebugDispCollisionFinder(finder, 0, 0);
            FlushCollisionFinder(finder);
        }
    }
}
