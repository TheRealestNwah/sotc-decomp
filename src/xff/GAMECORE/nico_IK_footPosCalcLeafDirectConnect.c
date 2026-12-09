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
/* 8 diffs with -fno-strict-aliasing (config/ee_cflags.json; 15 without), same size and same fixes as nico_IK_footPosCalc (tail call passes 1, empty asm using s after noHit = 0 so 1.0f lands in $f1). From a 30 min permuter run: do { } while (0) around the PinAttackIK lookup, the tmp copy before that empty asm, and fl = 1; fl = noHit & fl. A second run (10 to 8): ik = z before
 * the GetCharacterClass call and the do loop ending on a zero variable rather than 0. The remaining
 * differences are scheduling. */
void nico_IK_footPosCalcLeafDirectConnect(FootIK *f)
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
    } while (once);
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
                *(s128 *)tmp = ik->pos.q;
                __asm__("" : : "f"(s));
            }
        }
        if (noHit) {
            ik->pos.q = *(s128 *)tmp;
            ik->dir.q = ZeroVector;
            ik->time = -1.0f;
            ik->weight = -1.0f;
        }
    }
    fl = 1;
    fl = noHit & fl;
    ref = f->ref;
    enc = *ref;
    off = enc & 0x3FFFF;
    mod = off ? *(char **)((char *)ref - off) : 0;
    if (mod && mod != DldSysUndefSymbol)
        data = *(char **)(mod + 0x10) + ((enc >> 18) & 0xFFF) * *(int *)(*(char **)(mod + 8) + 0xC);
    else
        data = (char *)z;
    func_00038238(f, 1, data, qv, tmp, fl);
}
#endif
