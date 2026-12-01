/* ~21 diffs, same length as the Original. Mirror of backStageGobjSave (see that park): resolves the stage object type the same way (dld ref at o+0x10, 0x303 only when the boss test passes), copies the 0x48-byte stage record src into dst (int[0x13] struct copy: gives the Original's runtime 8-byte alignment check with aligned ld/sd and unaligned ldl/ldr loops plus the lw tail), then picks the checkpoint record by type (0x103 -> B_00183B58 when its id != -1, 0x203 -> B_00183B7C likewise, 0x303 -> the boss record B_00183BA0 when its id equals the object id at o+0xE) and, if one is found, copies its 6 floats into dst+0x18..0x2C and returns 1. default first in the switch places the fallthrough; the boss result pinned to $17 fixes the saved-register order; the empty asm in case 0x203 stops gcc merging identical case tails; the do/while around the first float copy (permuter) moves its schedule closer. Remaining diffs: the Original computes the dst|src alignment test before copying dst into v1 (v1 copy sits in the beqz delay slot), and the 0x203 asm blocks one delay-slot fill. */
extern int *DldSysUndefSymbol;
static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != DldSysUndefSymbol)
        return (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    return 0;
}

typedef struct {
    int v[0x93];
} CheckPoint;

extern CheckPoint B_00183B58;
extern CheckPoint B_00183B7C;
extern unsigned char B_00183BA0[];
extern void *bossStatGetActiveBoss(void);
extern char *GetLayoutClass(void *);
extern void GetEulerYXZFromQuaternion(float *, void *);


#ifdef NONMATCHING
typedef struct { int v[0x13]; } StageCopy;

int backStageGobjLoad(StageCopy *dst, unsigned char *o, StageCopy *src)
{
    char *s1;
    int t;
    int *rec;
    float *f;
    int r;

    s1 = dldResolve((unsigned int *)(o + 0x10));
    t = 0;
    if (s1 != 0) {
        int k = *(int *)(s1 + 4);
        if (k == 0x303) {
            register char *b __asm__("$17") = dldResolve((unsigned int *)s1);
            if (b != bossStatGetActiveBoss()) {
                t = 0;
                goto sw;
            }
            k = *(int *)(s1 + 4);
        }
        t = k;
    }
sw:
    *dst = *src;
    switch (t) {
    default:
        return 0;
    case 0x103:
        rec = B_00183B58.v[0] != -1 ? B_00183B58.v : 0;
        break;
    case 0x203:
        rec = B_00183B7C.v[0] != -1 ? B_00183B7C.v : 0;
        __asm__("" : "+r"(rec));
        break;
    case 0x303:
        rec = *(int *)B_00183BA0 == *(unsigned short *)(o + 0xE) ? (int *)B_00183BA0 : 0;
        break;
    }
    if (rec != 0) {
        r = 1;
        do { f = (float *)(rec + 1); ((float *)dst)[6] = f[0]; } while (0);
        ((float *)dst)[7] = f[1];
        ((float *)dst)[8] = f[2];
        ((float *)dst)[9] = f[3];
        ((float *)dst)[10] = f[4];
        ((float *)dst)[11] = f[5];
    } else
        r = 0;
    return r;
}
#endif
