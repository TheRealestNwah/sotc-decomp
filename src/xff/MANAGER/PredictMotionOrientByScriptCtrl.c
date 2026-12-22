/* Parked: 26 diffs of 273 words, same length, register choices only: the Original keeps ok in $v0,
   the constant 1 in $a2 and reload temporaries in $a3; here they are $a2, $a3 and $a2. Looks
   through the character's motion orientation keys for the last one active in this state whose kind
   isn't a plain turn. */
#ifdef NONMATCHING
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
extern int MotOriKind_TURN;
extern int MotOriKind_GLOBAL_XP;
extern int MotOriKind_GLOBAL_XM;
extern int MotOriKind_GLOBAL_ZP;
extern int MotOriKind_GLOBAL_ZM;
extern int MotOriKind_SLOPEHEAD_TURN;
extern int MotOriKind_WINDDIR;
extern int MotOriKind_WINDINVDIR;
extern int MotOriKind_WINDINVDIR_NATIVESPEED;
extern int MotOriKind_ADD_ROOTPOS_OFFSET;
extern int MotOriKind_SLOPETAIL_TURN;
extern int MotOriKind_RADICON_TURN;
extern int MotOriKind_FORCE_RADICON_MAXLEFTTURN;
extern int MotOriKind_FORCE_RADICON_MAXRIGHTTURN;
extern int MotOriKind_RADICON_TURN_INVERSE;
extern int MotOriKind_MOTPLAYSPEEDUP;
extern int MotOriKind_MOTPLAYSPEEDDOWN;
extern int MotOriKind_MOTPLAYSPEEDDOWN2;
extern int MotOriKind_AIRRESIST_MOVE;
extern int MotOriKind_SLIP;
extern int MotOriKind_NOCLIMBABLESLIP;
extern int MotOriKind_CTRLCHANGE;
extern int MotOriKind_WALLAVOIDTURN;
extern int MotOriKind_WALLATTACKTURN;
extern int MotOriKind_CURRENTOBJECTSELECTOR;

static inline DldSym *dldSym(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;

    return off != 0 ? *(DldSym **)((char *)h - off) : 0;
}

static inline void *dldElem(unsigned int *h)
{
    DldSym *t = dldSym(h);

    if (t != 0 && t != DldSysUndefSymbol) {
        return t->data + ((*h >> 18) & 0xFFF) * t->type[3];
    }
    return 0;
}

static inline int dldCount(unsigned int *h)
{
    DldSym *t = dldSym(h);

    if (t != 0 && t != DldSysUndefSymbol) {
        return t->count;
    }
    return 0;
}

static inline int condMatch(MotCond *c, s64 bit)
{
    s64 hit;

    if (c == 0) {
        return 0;
    }
    hit = bit & ((s64)1 << c->bit);
    if (c->mode != 1) {
        if (c->mode == 2) {
            return 0;
        }
    }
    return hit != 0;
}

static inline int findKind(MotOri *e, int n, int state)
{
    int result = 0;
    s64 bit = (s64)1 << state;
    int *cur = &MotOriKind_CURRENTOBJECTSELECTOR;

    while (n-- != 0) {
        MotCond *c = dldElem(&e->cond);
        register unsigned int *kp asm("$5") = &e->kind;
        int ok = condMatch(c, bit);

        if (ok > 0) {
            int kind = (int)dldElem(kp);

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
                if (kind != *cur) {
                    result = kind;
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
#endif
