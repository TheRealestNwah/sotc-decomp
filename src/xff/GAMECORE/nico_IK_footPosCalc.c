typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;
typedef struct {
    Vec4 pos;
    Vec4 dir;
    Vec4 target;
    int node;
    float weight;
    float time;
    int flag;
} PinAttackIK;
typedef struct {
    int object;
    char pad4[0x10];
    int node;
    unsigned int *ref;
} FootIK;

extern void *DldSysUndefSymbol;
extern int CharIkTypeDef_PINATTACKIK[];
extern s128 ZeroVector;
extern char gcGlobalVar[];
extern void GetMotionNodeQuaternionPosToolCoord(void *, void *, int, int);
extern char *GetCharacterClass(int);
extern void func_00038238(void *, int, void *, void *, void *, int);

#ifdef NONMATCHING
/* 8 diffs with -fno-strict-aliasing (16 without), same size. func_00038238 takes a sixth argument (as in the
 * AimPositionXZ variants): the Original's andi t1, t1, 1 is that argument, noHit & 1, computed
 * before the dld lookup with noHit pinned to $t1 so combine keeps the mask. The entry t0 = 1 is
 * kept by an empty volatile asm reading the pinned si. An empty asm using s after noHit = 0 keeps
 * $f0 live so 1.0f goes to $f1. Remaining: the prologue sd interleave (the
 * barrier holds it back), the lui order before the DldSysUndefSymbol load, and the
 * noHit block's lq/sq order. An earlier permuter run (17 from 18) only wrapped the first calls in do/while (0); a later one (11 to 10) wrapped the
 * PINATTACKIK lookup through the data computation in do/while (0). 10 to 8: ik = z before the
 * GetCharacterClass call and the do loop ending on a zero variable (from
 * nico_IK_footPosCalcLeafDirectConnect's permuter run). */
void nico_IK_footPosCalc(FootIK *f)
{
    float qv[4] __attribute__((aligned(16)));
    float tmp[4] __attribute__((aligned(16)));
    int obj = f->object;
    int node;
    char *chr;
    PinAttackIK *ik;
    int once;
    unsigned int *ref;
    unsigned int enc;
    int off;
    char *mod;
    char *data;
    float *tp;
    register int noHit __asm__("$9");
    int fl;
    int z;
    register int si __asm__("$8") = 1;
    __asm__ __volatile__("" : : "r"(si));

    GetMotionNodeQuaternionPosToolCoord(qv, tmp, obj, f->node);
    node = f->node;
    z = 0;
    tp = tmp;
    ik = (PinAttackIK *)z;
    chr = GetCharacterClass(obj);
    once = 0;
    do {
    if (DldSysUndefSymbol != CharIkTypeDef_PINATTACKIK &&
        *(int *)(chr + 0x1100) == *CharIkTypeDef_PINATTACKIK)
        ik = *(PinAttackIK **)(chr + 0x1110) + (node & 0xFFFEFFFF);
    noHit = 1;
    if (ik != (PinAttackIK *)z) {
        float *pt = &ik->time;
        float *pw = &ik->weight;
        float t = *pt;
        if (t >= 0.0f && *pw > 0.0f) {
            t -= *(float *)(gcGlobalVar + 0x180);
            *pt = t;
            if (t > 0.0f) {
                float s = t / *pw;
                __asm__ __volatile__("mfc1 %0, %1" : "=r"(si) : "f"(s));
                __asm__ __volatile__("qmtc2.ni %2, vf7\n"
                                     "lqc2 vf5, 0x0(%0)\n"
                                     "lqc2 vf6, 0x0(%1)\n"
                                     "vsubx.w vf8, vf0, vf7x\n"
                                     "vmulax.xyz ACC, vf5, vf7x\n"
                                     "vmaddw.xyz vf5, vf6, vf8w\n"
                                     "sqc2 vf5, 0x0(%0)\n"
                                     : : "r"(&ik->pos), "r"(tp), "r"(si) : "memory");
                ik->pos.f[3] = 1.0f;
                noHit = 0;
                __asm__("" : : "f"(s));
                *(s128 *)tmp = ik->pos.q;
            }
        }
        if (noHit) {
            ik->pos.q = *(s128 *)tmp;
            ik->dir.q = ZeroVector;
            ik->time = -1.0f;
            ik->weight = -1.0f;
        }
    }
    fl = noHit & 1;
    ref = f->ref;
    enc = *ref;
    off = enc & 0x3FFFF;
    mod = off ? *(char **)((char *)ref - off) : 0;
    if (mod && mod != DldSysUndefSymbol)
        data = *(char **)(mod + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(mod + 8) + 0xC);
    else
        data = (char *)z;
    } while (once);
    func_00038238(f, z, data, qv, tmp, fl);
}
#endif
