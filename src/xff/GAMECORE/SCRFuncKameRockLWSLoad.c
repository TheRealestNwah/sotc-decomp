typedef int s128 __attribute__((mode(TI)));

extern char rootPtn[], gcGlobalVar[], ZeroPoint[], RO_00180AC0[];
extern void *DldSysUndefSymbol;
extern char *GetSCRCharaAIWorkPtr(int);
extern char *getSCRDataCtrlWork(int);
extern int getPlayerColCont2(int);
extern int ColCont2_IsColStatus(int, int, int);
extern float iosGetRandom(void);
extern int SCRGetCollision(void *, void *, void *, void *);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern int loadObj(char *, void *, void *, void *, int, int);
extern void isysAddGroupWithLinkParam(int, void *, int, int);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

#ifdef NONMATCHING /* 4 diffs (was 30), same size (368 words). The rock template is the resolved ref, its +4 reference is the object definition passed to loadObj, the rock count lives in the AI work, the hit offsets use pos[0]/pos[2], and the loaded object is passed to isysAddGroupWithLinkParam. Type-based aliasing decides the store order: centre is copied as ints (I4P) so the count load stays behind it, the p70/p80 copies and the req[6] float store go through the U4 union so they stay in source order, pos and hit are both stored in each branch, and one = 1.0f is set inside the hit block (loop.c hoists it after the entry test). n % 4 goes through its own variable q (fixes the v0/v1 swap; permuter). Remaining: in both branches and the retry block the two sq of the same register come out hit (0x40) before pos (0x50); statement order, chained and temp forms (sweep) don't change it. */
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(8))) V4P;
typedef struct {
    int a[4];
} __attribute__((aligned(8))) I4P;
typedef union {
    s128 q;
    int i[4];
    float f[4];
} U4;

void SCRFuncKameRockLWSLoad(int obj, int limit, int base, int unused, int u1, int u2, unsigned int *ref,
                            float f12, float f13, float f14, float f15)
{
    char buf[0x40] __attribute__((aligned(16)));
    float hit[4] __attribute__((aligned(16)));
    float pos[4] __attribute__((aligned(16)));
    V4P centre;
    float p70[4] __attribute__((aligned(16)));
    float p80[4] __attribute__((aligned(16)));
    int req[16] __attribute__((aligned(16)));
    float sc[4] __attribute__((aligned(16)));
    float rv[4] __attribute__((aligned(16)));
    float m0[4] __attribute__((aligned(16)));
    V4P tp;
    V4P tt;
    char *ai = GetSCRCharaAIWorkPtr(obj);
    char *work = getSCRDataCtrlWork(obj);
    char *r = resourceData(ref);
    char *def;
    int tries = 0;
    int off, k, n, o, q;
    float base_f, t, one;

    *(I4P *)&centre = *(I4P *)RO_00180AC0;
    if (*(int *)(ai + 0x41C8) < limit && r) {
        def = resourceData((unsigned int *)(r + 4));
        if (def) {
            if (ColCont2_IsColStatus(getPlayerColCont2(*(int *)(work + 0x4078)), 0x1E00000, 0x200000)) {
                off = base + 1;
                *(s128 *)pos = **(s128 **)(*(char **)(work + 0x407C) + 0x134);
                *(s128 *)hit = *(s128 *)pos;
            } else {
                off = base + 5;
                *(s128 *)pos = *(s128 *)&centre;
                *(s128 *)hit = *(s128 *)pos;
            }
            while ((n = *(int *)(ai + 0x41C8)) < limit) {
                base_f = (float)n * 3.5f;
                q = n % 4;
                switch (q) {
                case 0:
                    hit[0] = pos[0] - (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] - (base_f + (float)off) * iosGetRandom();
                    break;
                case 1:
                    hit[0] = pos[0] - (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] + (base_f + (float)off) * iosGetRandom();
                    break;
                case 2:
                    hit[0] = pos[0] + (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] - (base_f + (float)off) * iosGetRandom();
                    break;
                case 3:
                    hit[0] = pos[0] + (base_f + (float)off) * iosGetRandom();
                    hit[2] = pos[2] + (base_f + (float)off) * iosGetRandom();
                    break;
                }
                ((U4 *)p70)->q = *(s128 *)hit;
                ((U4 *)p80)->q = *(s128 *)hit;
                p70[1] = 70.0f;
                p80[1] = -30.0f;
                if (SCRGetCollision(buf, p70, p80, gcGlobalVar + 0x248)) {
                    one = 1.0f;
                    hit[1] = f12 + (pos[1] + f13 * iosGetRandom());
                    sc[0] = f14;
                    sc[1] = f14;
                    sc[2] = f14;
                    sc[3] = one;
                    tt.x = *(float *)(r + 0x30);
                    tt.y = *(float *)(r + 0x34);
                    tt.z = *(float *)(r + 0x38);
                    tt.w = one;
                    tp = tt;
                    rv[0] = -*(float *)(r + 0x18);
                    rv[1] = *(float *)(r + 0x1C);
                    rv[2] = -*(float *)(r + 0x20);
                    rv[3] = one;
                    GetQuaternionByDegEulerYXZ(m0, *(float *)(r + 0x24), -*(float *)(r + 0x28), *(float *)(r + 0x2C));
                    req[1] = (int)rv;
                    req[3] = (int)&tp;
                    req[0] = 0;
                    req[2] = (int)m0;
                    req[8] = 0;
                    req[4] = *(int *)(r + 8);
                    req[5] = (int)resourceData((unsigned int *)(r + 0x3C));
                    ((U4 *)&req[4])->f[2] = ((U4 *)(r + 0x40))->f[0];
                    req[7] = *(int *)(r + 0x44);
                    req[9] = 0;
                    req[10] = 0;
                    req[11] = 1;
                    req[12] = *(int *)(r + 0x14);
                    req[13] = 0;
                    req[14] = 0;
                    sc[0] += f15 * iosGetRandom();
                    sc[1] += f15 * iosGetRandom();
                    sc[2] += f15 * iosGetRandom();
                    req[1] = (int)hit;
                    req[3] = (int)sc;
                    req[0] = (int)ZeroPoint;
                    o = loadObj(def, req, rootPtn, gcGlobalVar + 0x280, 1, 4);
                    if (o) {
                        *(int *)(ai + 0x41C8) += 1;
                        isysAddGroupWithLinkParam(o, gcGlobalVar + 0x280 + 0x84, 0, 0);
                    }
                } else {
                    *(s128 *)pos = *(s128 *)&centre;
                    *(s128 *)hit = *(s128 *)&centre;
                    if (++tries >= 11)
                        break;
                }
            }
        }
    }
}
#endif
