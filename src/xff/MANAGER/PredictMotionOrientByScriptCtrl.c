/* Looks through the character's motion orientation keys for the last one active in this state whose
 * kind isn't one of those handled elsewhere (turns, world directions, speed changes and so on). */
typedef long long s64;

typedef struct {
    char pad0[8];
    int stride;
} DldType;

typedef struct {
    char pad0[8];
    int *type;
    int count;
    char *data;
} DldSym;

typedef struct {
    unsigned int time;
    unsigned int cond;
    unsigned int kind;
    unsigned int param;
} MotOri;

typedef struct {
    int pad0;
    int bit;
    int mode;
} MotCond;

typedef struct {
    char pad0[0x750];
    unsigned int *motOri;
} CharClass;

extern DldSym *DldSysUndefSymbol;
extern CharClass *GetCharacterClass(int);
extern void *MotOriKind_TURN;
extern void *MotOriKind_GLOBAL_XP;
extern void *MotOriKind_GLOBAL_XM;
extern void *MotOriKind_GLOBAL_ZP;
extern void *MotOriKind_GLOBAL_ZM;
extern void *MotOriKind_SLOPEHEAD_TURN;
extern void *MotOriKind_WINDDIR;
extern void *MotOriKind_WINDINVDIR;
extern void *MotOriKind_WINDINVDIR_NATIVESPEED;
extern void *MotOriKind_ADD_ROOTPOS_OFFSET;
extern void *MotOriKind_SLOPETAIL_TURN;
extern void *MotOriKind_RADICON_TURN;
extern void *MotOriKind_FORCE_RADICON_MAXLEFTTURN;
extern void *MotOriKind_FORCE_RADICON_MAXRIGHTTURN;
extern void *MotOriKind_RADICON_TURN_INVERSE;
extern void *MotOriKind_MOTPLAYSPEEDUP;
extern void *MotOriKind_MOTPLAYSPEEDDOWN;
extern void *MotOriKind_MOTPLAYSPEEDDOWN2;
extern void *MotOriKind_AIRRESIST_MOVE;
extern void *MotOriKind_SLIP;
extern void *MotOriKind_NOCLIMBABLESLIP;
extern void *MotOriKind_CTRLCHANGE;
extern void *MotOriKind_WALLAVOIDTURN;
extern void *MotOriKind_WALLATTACKTURN;
extern void *MotOriKind_CURRENTOBJECTSELECTOR;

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

static inline int dldCount(unsigned int *h)
{
    DldSym *t = dldSym(h);

    return t != 0 && t != DldSysUndefSymbol ? t->count : 0;
}

static inline int condMatch(MotCond *c, s64 bit)
{
    s64 hit;

    if (c == 0)
        return 0;
    hit = bit & ((s64)1 << c->bit);
    switch (c->mode) {
    default:
    case 1:
        return hit != 0;
    case 2:
        return 0;
    }
}

static inline int findKind(MotOri *e, int n, int state)
{
    int result = 0;
    s64 bit = (s64)1 << state;

    while (n-- != 0) {
        MotCond *c = dldElem(&e->cond);
        unsigned int *kp = &e->kind;

        if (condMatch(c, bit) > 0) {
            void *kind = dldElem(kp);

            if (!(kind == MotOriKind_TURN || kind == MotOriKind_GLOBAL_XP ||
                  kind == MotOriKind_GLOBAL_XM || kind == MotOriKind_GLOBAL_ZP ||
                  kind == MotOriKind_GLOBAL_ZM || kind == MotOriKind_SLOPEHEAD_TURN ||
                  kind == MotOriKind_WINDDIR || kind == MotOriKind_WINDINVDIR ||
                  kind == MotOriKind_WINDINVDIR_NATIVESPEED ||
                  kind == MotOriKind_ADD_ROOTPOS_OFFSET || kind == MotOriKind_SLOPETAIL_TURN ||
                  kind == MotOriKind_RADICON_TURN || kind == MotOriKind_FORCE_RADICON_MAXLEFTTURN ||
                  kind == MotOriKind_FORCE_RADICON_MAXRIGHTTURN ||
                  kind == MotOriKind_RADICON_TURN_INVERSE || kind == MotOriKind_MOTPLAYSPEEDUP ||
                  kind == MotOriKind_MOTPLAYSPEEDDOWN || kind == MotOriKind_MOTPLAYSPEEDDOWN2 ||
                  kind == MotOriKind_AIRRESIST_MOVE || kind == MotOriKind_SLIP ||
                  kind == MotOriKind_NOCLIMBABLESLIP || kind == MotOriKind_CTRLCHANGE ||
                  kind == MotOriKind_WALLAVOIDTURN || kind == MotOriKind_WALLATTACKTURN)) {
                if (kind != MotOriKind_CURRENTOBJECTSELECTOR) {
                    result = (int)kind;
                }
            }
        }
        e++;
    }
    return result;
}

int PredictMotionOrientByScriptCtrl(int chr, int state)
{
    CharClass *c = GetCharacterClass(chr);

    if (c != 0) {
        unsigned int *h = c->motOri;

        if (h != 0) {
            int n = dldCount(h);
            MotOri *e = dldElem(h);

            return findKind(e, n, state);
        }
    }
    return 0;
}
