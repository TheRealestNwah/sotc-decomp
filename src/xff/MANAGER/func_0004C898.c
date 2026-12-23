/* Decides one control definition: a condition on the character's or control's current state (a
 * range, a set of attribute bits, a motion and so on) and whether it should hold. */
typedef struct {
    int pad0;
    int bit;
    int mode;
} MotCond;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

/* One control definition: what to look at, the range or bits it must have, and the wanted answer.
 */
typedef struct {
    int type;
    float min;
    int pad8;
    float max;
    int pad10;
    unsigned int ref;
    long mask;
    long value;
    int expect;
    int pad2C;
} ControlDef;

typedef struct {
    void *obj;
} SysGroup;

typedef struct {
    int x0;
    float x4;
    float x8;
} CharFD0;

typedef struct {
    char pad0[0x20];
    int x20;
    char pad24[0x74];
    float x98;
} Char5F0;

typedef struct {
    char pad0[0x88];
    float x88;
} Char19C;

typedef struct {
    char pad0[0xC0];
    char xC0[0x64];
    int x124;
} LayoutClass;

/* One object of a stage set. */
typedef struct {
    char *object;
    char pad4[0x4C];
} LwsEntry;

typedef struct {
    char pad0[0x30];
    int count;
} LwsTable;

typedef struct {
    char pad0[0x11F8];
    LwsTable *table;
    int pad11FC;
    LwsEntry *entries;
} LwsOriClass;

typedef struct {
    char pad0[0x124];
    int x124;
    char pad128[0x74];
    Char19C *x19C;
    char pad1A0[0x20];
    void *x1C0;
    char pad1C4[0x18];
    float x1DC;
    char pad1E0[0x30];
    char x210[0x10];
    char pad220[0x40];
    int x260;
    char pad264[0xF8];
    signed char x35C;
    signed char x35D;
    signed char x35E;
    signed char x35F;
    char pad360[0x1];
    signed char x361;
    signed char x362;
    char pad363[0xD5];
    void *x438;
    char pad43C[0xDC];
    float x518;
    float x51C;
    float x520;
    char pad524[0xC];
    signed char x530;
    signed char x531;
    char pad532[0x3];
    signed char x535;
    char pad536[0x3];
    signed char x539;
    char pad53A[0x8A];
    float x5C4;
    float x5C8;
    char pad5CC[0xC];
    float x5D8;
    float x5DC;
    signed char x5E0;
    signed char x5E1;
    signed char x5E2;
    char pad5E3[0x2D];
    int x610;
    char pad614[0x10];
    float x624;
    char pad628[0x48];
    int x670;
    char pad674[0x8];
    float x67C;
    long x680;
    char pad688[0x4];
    int x68C;
    long x690;
    long x698;
    char pad6A0[0x14];
    float x6B4;
    float x6B8;
    float x6BC;
    float x6C0;
    char pad6C4[0x8C];
    void *x750;
    char pad754[0x1FC];
    void *x950;
    char pad954[0xC];
    void *x960;
    char pad964[0xC];
    char x970[0x10];
    char pad980[0x45];
    signed char x9C5;
    char pad9C6[0x5E];
    signed char xA24;
    char padA25[0x6F];
    signed char xA94;
    signed char xA95;
    char padA96[0x195];
    signed char xC2B;
    char padC2C[0x1C0];
    int xDEC;
    char padDF0[0x80];
    int xE70;
    char padE74[0x14];
    float xE88;
    char padE8C[0x44];
    int xED0;
    char padED4[0x8];
    float xEDC;
    char padEE0[0x8];
    float xEE8;
    char padEEC[0x4];
    char xEF0[0x10];
    char padF00[0x3C];
    int xF3C;
    long xF40;
    float xF48;
    float xF4C;
    float xF50;
    char padF54[0x1C];
    char xF70[0x10];
    char padF80[0x3C];
    int xFBC;
    char padFC0[0x10];
    CharFD0 xFD0;
    char padFDC[0xCA];
    signed char x10A6;
    char pad10A7[0x1D];
    float x10C4;
    char pad10C8[0x4];
    float x10CC;
    char pad10D0[0x14];
    int x10E4;
    char pad10E8[0x34];
    void *x111C[1];
} CharClass;

typedef struct {
    float x0;
    float x4;
    float x8;
    int xC;
    char pad10[0x10];
    int x20;
    int x24;
    float x28;
    int x2C;
    float x30;
    int x34;
    int x38;
    float x3C;
    int x40;
    float x44;
    int x48;
    int x4C;
    float x50;
    int x54;
    float x58;
    int x5C;
    int x60;
    float x64;
    int x68;
    float x6C;
    int x70;
    float x74;
    unsigned long x78;
} Stick;

typedef struct {
    char pad0[0x80];
    Stick stick;
    int x100;
    float x104;
    char pad108[0x8];
    float x110;
    float x114;
    float x118;
    char pad11C[0x4];
    float x120;
    float x124;
    float x128;
    char pad12C[0x4];
    float x130;
    float x134;
    float x138;
    char pad13C[0x4];
    float x140;
    float x144;
    float x148;
    float x14C;
    float x150;
    float x154;
    float x158;
    char pad15C[0x14];
    float x170;
    float x174;
    char pad178[0x8];
    float x180;
    float x184;
    float x188;
    char pad18C[0x14];
    float x1A0;
    int x1A4;
    int x1A8;
    float x1AC;
    float x1B0;
    char pad1B4[0xC];
    long bits0;
    long bits1;
    char pad1D0[0x1C];
    int x1EC;
} CtrlStatus;

typedef struct {
    int x0;
    float x4;
    char pad8[0x8];
    float x10;
    float x14;
    float x18;
    char pad1C[0x4];
    float x20;
    float x24;
    float x28;
    char pad2C[0x4];
    float x30;
    float x34;
    float x38;
    char pad3C[0x4];
    float x40;
    float x44;
    float x48;
    float x4C;
    float x50;
    float x54;
    float x58;
    char pad5C[0x14];
    float x70;
    float x74;
    char pad78[0x8];
    float x80;
    float x84;
    float x88;
    char pad8C[0x14];
    float xA0;
    int xA4;
    int xA8;
    float xAC;
    float xB0;
} CtrlInfo;

typedef struct {
    void *x0;
    char pad4[0x18];
    float x1C;
} Motion1C0;

typedef struct {
    char pad0[0x10];
    char x10[0x50];
    int x60;
} Surface;

extern DldSym *DldSysUndefSymbol;
extern void *MotRootDyn_PENDULUM;
extern float ZeroVector[4];

extern CharClass *GetCharacterClass(void *);
extern LayoutClass *GetLayoutClass(void *);
extern LwsOriClass *GetScrLwsOriClass(void *);
extern SysGroup *isysGroupForFirst(void *, int);
extern SysGroup *isysGroupForNext(SysGroup *, int);
extern void isysGroupForExit(void *, int);
extern void *GetGeometryPointerObject(void *);
extern void GetGeometryPointerSurfaceAttribute(long *, void *);
extern float GetGeometryPointerSurfaceSlopeDegree(void *, float *);
extern int SearchSubAnimation(CharClass *, void *);
extern int getGameClearCnt(void);

#define BIT(f, n) ((int)((f) >> (n)) & 1)

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->data + ((*h >> 18) & 0xFFF) * t->type[3] : 0;
}

#define RANGE(x, lo, hi, noLo, noHi)        \
    {                                       \
        int above;                          \
        int below;                          \
        above = noLo ? 1 : lo <= x ? 1 : 0; \
        below = noHi ? 1 : x <= hi ? 1 : 0; \
        result = above && below;            \
    }
#define RANGE_GT(x, lo, hi, noLo, noHi)     \
    {                                       \
        int above;                          \
        int below;                          \
        above = noLo ? 1 : lo < x ? 1 : 0;  \
        below = noHi ? 1 : x <= hi ? 1 : 0; \
        result = above && below;            \
    }
#define RANGE_IN(x, lo, hi, noLo, noHi)    \
    {                                      \
        int above;                         \
        int below;                         \
        above = noLo ? 1 : lo < x ? 1 : 0; \
        below = noHi ? 1 : x < hi ? 1 : 0; \
        result = above && below;           \
    }

/* All bits of the mask given by value, or any of them when value is negative. */
#define TEST_MASK(x)               \
    {                              \
        long hit = (x) & mask;     \
        if (value < 0) {           \
            if (hit)               \
                result = 1;        \
        } else if (hit == value) { \
            result = 1;            \
        }                          \
    }

static inline int inRange(float x, float min, float max)
{
    float none = -10000.0f;
    int above = min < none ? 1 : min <= x ? 1 : 0;
    int below = max < none ? 1 : x <= max ? 1 : 0;

    return above && below;
}

static inline int inRangeSq(float x, float min, float max)
{
    int above;
    int below;

    above = min < 0.0f ? 1 : min * min <= x ? 1 : 0;
    below = max < 0.0f ? 1 : x <= max * max ? 1 : 0;
    return above && below;
}

/* The layout of an attached object, or of the first attached part of a stage set. */
static inline LayoutClass *partLayout(void *obj)
{
    LwsOriClass *lws = GetScrLwsOriClass(obj);
    LayoutClass *result = 0;
    LayoutClass *layout;
    LwsEntry *e;
    int i;

    if (lws != 0) {
        e = lws->entries;
        for (i = 0; i < lws->table->count; i++, e++) {
            if (e->object != 0 && *(int *)(e->object + 0x144) != 0) {
                result = (LayoutClass *)(e->object + 0x20);
                break;
            }
        }
    } else {
        layout = GetLayoutClass(obj);
        result = layout;
        if (layout->x124 == 0) {
            result = 0;
        }
    }
    return result;
}

/* Whether obj is attached to self (any part of it for a stage set). */
static inline int isAttachedTo(void *self, void *obj)
{
    int found = 0;
    LayoutClass *layout = GetLayoutClass(obj);

    if (layout->x124 != 0) {
        LwsOriClass *lws = GetScrLwsOriClass(self);
        void *parent = GetGeometryPointerObject(layout->xC0);

        if (lws != 0) {
            LwsEntry *e = lws->entries;
            LayoutClass *target = GetLayoutClass(parent);
            int i;

            for (i = 0; i < lws->table->count; i++, e++) {
                if (e->object != 0 && (LayoutClass *)(e->object + 0x20) == target) {
                    found = 1;
                    break;
                }
            }
        } else {
            if (parent == self)
                found = 1;
        }
    }
    return found;
}

static int func_0004C898(void *chr, CharClass *c, CtrlStatus *s, ControlDef *def)
{
    Motion1C0 *motion = (Motion1C0 *)&c->x1C0;
    Surface *surface = (Surface *)((char *)c + 0x200);
    CtrlInfo *info = (CtrlInfo *)&s->x100;
    float max = def->max;
    float min = def->min;
    float minSq = min * min;
    float maxSq = max * max;
    int noMax = max < -10000.0f;
    int noMin = min < -10000.0f;
    int noMaxAngle = max < -180.0f;
    int noMinAngle = min < -180.0f;
    int noMaxSize = max < 0.0f;
    int noMinSize = min < 0.0f;
    long mask = def->mask;
    long value = def->value;
    void *ref = dldElem(&def->ref);
    int result = 0;
    int expect = def->expect;
    Stick *stick = &s->stick;
    long attr0[2] __attribute__((aligned(16)));
    long attr1[2] __attribute__((aligned(16)));
    long attr2[2] __attribute__((aligned(16)));
    long attr3[2] __attribute__((aligned(16)));
    int invalid = 0;

    switch (def->type) {
    case 0x4F:
        if (c->xDEC)
            result = 1;
        break;
    case 0x37:
        if (c->x111C[(int)mask] == ref)
            result = 1;
        break;
    case 0x38: {
        long bit = 1L << ((MotCond *)ref)->bit;

        if (s->bits0 & bit)
            result = 1;
    } break;
    case 0x39: {
        long bit = 1L << ((MotCond *)ref)->bit;

        if (s->bits1 & bit)
            result = 1;
    } break;
    case 0x4C: {
        SysGroup *node;
        void *obj = 0;

        for (node = isysGroupForFirst(&c->x10E4, 0); node != 0; node = isysGroupForNext(node, 0)) {
            LayoutClass *layout;

            obj = node->obj;
            layout = partLayout(obj);
            if (layout != 0) {
                if (isAttachedTo(chr, obj)) {
                    GetGeometryPointerSurfaceAttribute(attr0, layout->xC0);
                    TEST_MASK(attr0[0]);
                } else {
                    invalid = 1;
                }
                break;
            }
        }
        if (obj != 0)
            isysGroupForExit(obj, 0);
    } break;
    case 0x34:
        if (c->xA24)
            result = 1;
        break;
    case 0x35:
        if (c->x438 == MotRootDyn_PENDULUM && c->xC2B)
            result = 1;
        break;
    case 0x4A:
        if (c->x5E2) {
            if (c->x5C4 <= motion->x1C || (c->x5E0 && c->x5D8 <= motion->x1C))
                result = 1;
        }
        break;
    case 0x4B:
        if (c->x5E2) {
            if (motion->x1C <= c->x5C8 || (c->x5E1 && motion->x1C <= c->x5DC))
                result = 1;
        }
        break;
    case 0x46:
        if (c->x9C5)
            result = 1;
        break;
    case 0x45:
        if (chr != c->x960 || s->x1EC)
            result = 1;
        break;
    case 0x48:
        if (c->x9C5) {
            GetGeometryPointerSurfaceAttribute(attr1, c->x970);
            TEST_MASK(attr1[0]);
        }
        break;
    case 0x2F:
        result = c->x530;
        break;
    case 0x1E:
        if (c->x35F)
            result = 1;
        break;
    case 0x49:
        if (c->x960) {
            if (GetCharacterClass(c->x960)->x750 == ref)
                result = 1;
        }
        break;
    case 0x47: {
        void *target = GetCharacterClass(chr)->x950;

        if (target == chr) {
            invalid = 1;
        } else {
            CharClass *other = GetCharacterClass(target);

            if (other != 0) {
                if (other->x750 == ref)
                    result = 1;
            } else {
                invalid = 1;
            }
        }
    } break;
    case 0x56: {
        void *target = GetCharacterClass(chr)->x950;

        if (target == chr) {
            invalid = 1;
        } else {
            CharClass *other = GetCharacterClass(target);

            if (other != 0) {
                if (other->x1C0 == ref)
                    result = 1;
            } else {
                invalid = 1;
            }
        }
    } break;
    case 0x58:
        if (info->xA8) {
            GetGeometryPointerSurfaceAttribute(attr2, surface->x10);
            TEST_MASK(attr2[0]);
        }
        break;
    case 0x5B:
        if (info->xA8) {
            if (mask == 1)
                result = surface->x60 == 1 || surface->x60 == 3;
            else if (mask == 0)
                result = surface->x60 == 5 || surface->x60 == 0 || surface->x60 == 2 ||
                         surface->x60 == 4;
            else
                result = mask == surface->x60;
        }
        break;
    case 0x5C: {
        long kind = surface->x60;

        if (info->xA8) {
            if (mask == 0)
                result = kind == 5 || kind == 0;
            else if (mask == 1)
                result = kind == 1 || kind == 3 || kind == 2 || kind == 4;
        }
    } break;
    case 0x57:
        if (info->xA4 == mask)
            result = 1;
        break;
    case 0x61:
        if (c->x531)
            result = 1;
        break;
    case 0x60:
        if (c->x10A6)
            result = 1;
        break;
    case 0x62:
        result = getGameClearCnt() >= (int)mask;
        break;
    case 0x59:
        if (info->xA8 || info->xA4 != -1) {
            RANGE(info->xAC, min, max, noMin, noMax);
        }
        break;
    case 0x5A:
        if (info->xA8 || info->xA4 != -1) {
            RANGE(info->xB0, min, max, noMin, noMax);
        }
        break;
    case 0x4:
        TEST_MASK(c->x690);
        break;
    case 0x23:
        if (c->xF3C) {
            TEST_MASK(c->xF40);
        }
        break;
    case 0x27:
        if (c->xFBC) {
            GetGeometryPointerSurfaceAttribute(attr3, c->xF70);
            TEST_MASK(attr3[0]);
        }
        break;
    case 0xC:
        RANGE(info->x74, minSq, maxSq, noMin, noMax);
        break;
    case 0xE:
        result = inRange(info->x50, min, max);
        break;
    case 0xF:
        result = inRange(info->x54, min, max);
        break;
    case 0x10:
        result = inRange(info->x58, min, max);
        break;
    case 0xD:
        result = inRange(info->x70, min, max);
        break;
    case 0x11:
        RANGE(c->x518, minSq, maxSq, noMin, noMax);
        break;
    case 0x13:
        result = inRange(info->x80, min, max);
        break;
    case 0x14:
        result = inRange(info->x84, min, max);
        break;
    case 0x15:
        result = inRange(info->x88, min, max);
        break;
    case 0x12:
        result = inRange(info->xA0, min, max);
        break;
    case 0x2D: {
        CharFD0 *p = &c->xFD0;

        if (p->x0)
            result = inRangeSq(p->x4, min, max);
    } break;
    case 0x2E: {
        CharFD0 *p = &c->xFD0;

        if (p->x0)
            result = inRange(p->x8, min, max);
    } break;
    case 0x26:
        if (c->xFBC)
            result = 1;
        break;
    case 0x28:
        if (c->xFBC) {
            float degree = GetGeometryPointerSurfaceSlopeDegree(c->xF70, &ZeroVector);

            RANGE(degree, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x36:
        if (c->x750 == ref)
            result = 1;
        break;
    case 0x54:
        if (motion->x0 == ref)
            result = 1;
        break;
    case 0x55:
        if (SearchSubAnimation(c, ref) >= 0)
            result = 1;
        break;
    case 0x32:
        if (c->xF3C) {
            if (GetCharacterClass(GetGeometryPointerObject(c->xEF0))->x750 == ref)
                result = 1;
        }
        break;
    case 0x33:
        if (c->xFBC) {
            if (GetCharacterClass(GetGeometryPointerObject(c->xF70))->x750 == ref)
                result = 1;
        }
        break;
    case 0x40:
        RANGE_GT(stick->x0, minSq, maxSq, noMinSize, noMaxSize);
        break;
    case 0x42:
        RANGE_GT(stick->x8, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x43:
        RANGE_GT(stick->x4, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x44:
        RANGE_GT((float)stick->xC, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x41:
        if (info->x0 == 0) {
            result = 1;
        } else {
            RANGE(info->x4, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x53:
        RANGE(info->x4C, min, max, noMinAngle, noMaxAngle);
        break;
    case 0x2:
        if (c->x124) {
            RANGE(c->x6B4, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x3:
        if (c->x124) {
            RANGE(c->x6B8, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x4D:
        if (c->x124) {
            RANGE(c->x6BC, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x4E:
        if (c->x124) {
            RANGE(c->x6C0, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x22:
        if (c->xF3C) {
            RANGE(c->xF48, min, max, noMin, noMax);
        }
        break;
    case 0x25:
        if (c->xF3C)
            result = inRange(c->xF4C, min, max);
        break;
    case 0x24:
        if (c->xF3C) {
            RANGE(c->xF50, min, max, noMin, noMax);
        }
        break;
    case 0x16:
        if (c->x610) {
            RANGE(c->x624, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x17:
        if (c->x670) {
            RANGE(c->x67C, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x18:
        if (c->x670) {
            TEST_MASK(c->x680);
        }
        break;
    case 0x1A:
        if (c->x610) {
            result = c->x68C > 0;
            invalid = c->x68C == 0;
        } else {
            invalid = 1;
        }
        break;
    case 0x20:
        result = c->xA94 == 0;
        break;
    case 0x21:
        result = c->xA95 == 0;
        break;
    case 0x1C:
        if (c->xED0) {
            RANGE(c->xEDC, min, max, noMinAngle, noMaxAngle);
        }
        break;
    case 0x1B:
        if (c->xE70) {
            RANGE(c->xE88, min, max, noMin, noMax);
        }
        break;
    case 0x1D:
        if (c->xE70) {
            float x = c->xEE8;

            RANGE(x, minSq, maxSq, noMinAngle, noMaxAngle);
        }
        break;
    case 0x19:
        if (c->x124) {
            Char5F0 *p = (Char5F0 *)((char *)c + 0x5F0);

            if (p->x20) {
                float x = p->x98;

                RANGE(x, minSq, maxSq, noMinAngle, noMaxAngle);
            }
        }
        break;
    case 0x64:
        result = c->x535;
        break;
    case 0x3B:
        if (c->x35D) {
            RANGE(c->x51C, min, max, noMin, noMax);
        }
        break;
    case 0x3E:
        RANGE(c->x520, min, max, noMin, noMax);
        break;
    case 0x50:
        if (c->x361) {
            RANGE(c->x51C, min, max, noMin, noMax);
        }
        break;
    case 0x51:
        if (c->x362) {
            RANGE(c->x10C4, min, max, noMin, noMax);
        }
        break;
    case 0x52:
        if (c->x362) {
            RANGE(c->x10CC, min, max, noMin, noMax);
        }
        break;
    case 0x29:
        if (c->x35D)
            result = inRange(info->x30, min, max);
        break;
    case 0x2A:
        if (c->x35D)
            result = inRange(info->x34, min, max);
        break;
    case 0x2B:
        if (c->x35D)
            result = inRange(info->x38, min, max);
        break;
    case 0x2C:
        if (c->x35D)
            result = inRangeSq(info->x40, min, max);
        break;
    case 0x3F:
        if (c->x35E)
            result = 1;
        break;
    case 0x3C:
        if (c->x35D) {
            RANGE(info->x48, min, max, noMin, noMax);
        }
        break;
    case 0x3D:
        if (c->x35D) {
            RANGE(info->x44, min, max, noMin, noMax);
        }
        break;
    case 0x3A:
        if (c->x35C) {
            if (mask < 0) {
                result = 1;
            } else {
                TEST_MASK(c->x698);
            }
        }
        break;
    case 0x63:
        if (c->x539)
            result = 1;
        break;
    case 0xB:
        RANGE_IN(c->x19C->x88, min, max, noMin, noMax);
        break;
    case 0x5:
        RANGE_IN(info->x10, min, max, noMin, noMax);
        break;
    case 0x6:
        RANGE_IN(info->x14, min, max, noMin, noMax);
        break;
    case 0x7:
        RANGE_IN(info->x18, min, max, noMin, noMax);
        break;
    case 0x8:
        RANGE_IN(info->x20, min, max, noMin, noMax);
        break;
    case 0x9:
        RANGE_IN(info->x24, min, max, noMin, noMax);
        break;
    case 0xA:
        RANGE_IN(info->x28, min, max, noMin, noMax);
        break;
    case 0x67:
        if (stick->x20)
            result = 1;
        break;
    case 0x68:
        if (stick->x24) {
            RANGE_GT(stick->x28, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x69:
        if (stick->x2C) {
            RANGE_GT(stick->x30, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6C:
        if (stick->x34)
            result = 1;
        break;
    case 0x6D:
        if (stick->x38) {
            RANGE_GT(stick->x3C, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6E:
        if (stick->x40) {
            RANGE_GT(stick->x44, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x6F:
        if (stick->x48)
            result = 1;
        break;
    case 0x70:
        if (stick->x4C) {
            RANGE_GT(stick->x50, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x71:
        if (stick->x54) {
            RANGE_GT(stick->x58, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x72:
        if (stick->x5C)
            result = 1;
        break;
    case 0x73:
        if (stick->x60) {
            RANGE_GT(stick->x64, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x74:
        if (stick->x68) {
            RANGE_GT(stick->x6C, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x81:
        if (BIT(stick->x78, 0))
            result = 1;
        break;
    case 0x82:
        if (stick->x70) {
            RANGE_GT(stick->x74, min, max, noMinSize, noMaxSize);
        }
        break;
    case 0x65:
        if (BIT(stick->x78, 3))
            result = 1;
        break;
    case 0x6A:
        if (BIT(stick->x78, 1))
            result = 1;
        break;
    case 0x66:
        if (BIT(stick->x78, 4))
            result = 1;
        break;
    case 0x6B:
        if (BIT(stick->x78, 2))
            result = 1;
        break;
    case 0x7E:
        if (BIT(stick->x78, 5))
            result = 1;
        break;
    case 0x7F:
        if (BIT(stick->x78, 6))
            result = 1;
        break;
    case 0x80:
        if (BIT(stick->x78, 7))
            result = 1;
        break;
    case 0x83:
        if (BIT(stick->x78, 8))
            result = 1;
        break;
    case 0x75:
        if (BIT(stick->x78, 9))
            result = 1;
        break;
    case 0x76:
        if (BIT(stick->x78, 10))
            result = 1;
        break;
    case 0x78:
        if (BIT(stick->x78, 12))
            result = 1;
        break;
    case 0x7A:
        if (BIT(stick->x78, 14))
            result = 1;
        break;
    case 0x7C:
        if (BIT(stick->x78, 16))
            result = 1;
        break;
    case 0x77:
        if (BIT(stick->x78, 11))
            result = 1;
        break;
    case 0x79:
        if (BIT(stick->x78, 13))
            result = 1;
        break;
    case 0x7B:
        if (BIT(stick->x78, 15))
            result = 1;
        break;
    case 0x7D:
        if (BIT(stick->x78, 17))
            result = 1;
        break;
    }
    if (invalid)
        return 0;
    return expect ? result != 0 : result == 0;
}
