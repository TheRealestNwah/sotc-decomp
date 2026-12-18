/* SCRFuncHorseStandRundmSendkey: Parked attempt, 31 diffs, same size. Picks a random horse stand motion and sends it as a key. Pinning res to $4 (sweep) took it from 34. Remaining: the two float callee registers c and e are swapped ($f23/$f22 vs the Original's $f22/$f23), which reorders the sub, add, div and store chain. */
#ifdef NONMATCHING
extern int PHMotionKind_HORSE_STAND1;
extern int PHMotionKind_HORSE_STAND2;
extern int PHMotionKind_HORSE_STAND3;
extern int PHMotionKind_HORSE_STAND4;
extern int PHMotionKind_HORSE_STAND5;
extern int *ScriptCtrlDef_SCRHorseStand1;
extern int *ScriptCtrlDef_SCRHorseStand2;
extern int *ScriptCtrlDef_SCRHorseStand3;
extern int *ScriptCtrlDef_SCRHorseStand4;
extern int *ScriptCtrlDef_SCRHorseStand5;
extern char *GetSCRCharaAIWorkPtr(void *);
extern char *GetCharacterClass(void *);
extern int execCondition(void *, int);
extern float iosGetRandom(void);


static inline int sel(float *p, float a, float b, float c, float e, float f)
{
    float r = iosGetRandom();
    float acc = 0.0f;
    float sum = a + b + c + e + f;
    int i;

    p[4] = f / sum;
    p[0] = a / sum;
    p[1] = b / sum;
    p[2] = c / sum;
    p[3] = e / sum;
    for (i = 0; i < 5; i++) {
        acc += p[i];
        if (r <= acc)
            return i;
    }
    return 0;
}

#define W(o) (*(int *)(w + (o)))
#define CTRL (*(long *)(w + 0x4208))

void SCRFuncHorseStandRundmSendkey(void *obj, int u1, int u2, int u3, int u4, int u5, int x, float a, float b,
                                   float c, float e)
{
    float p[5];
    char *w = GetSCRCharaAIWorkPtr(obj);
    char *cc;
    int *m;
    int st;
    int i;
    register int res asm("$4");
    float d, r, acc, sum, z;

    if (execCondition(obj, x)) {
    cc = GetCharacterClass(obj);
    m = (int *)(cc + 0x1C0);
    if (W(0x4244) == 0) {
        if (PHMotionKind_HORSE_STAND1 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1[1] != 0)
                CTRL |= 1L << ScriptCtrlDef_SCRHorseStand1[1];
            goto end;
        }
    } else if (W(0x4244) == 1) {
        if (PHMotionKind_HORSE_STAND2 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1[1] != 0)
                CTRL |= 1L << ScriptCtrlDef_SCRHorseStand2[1];
            goto end;
        }
    } else if (W(0x4244) == 2) {
        if (PHMotionKind_HORSE_STAND3 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1[1] != 0)
                CTRL |= 1L << ScriptCtrlDef_SCRHorseStand3[1];
            goto end;
        }
    } else if (W(0x4244) == 3) {
        if (PHMotionKind_HORSE_STAND4 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1[1] != 0)
                CTRL |= 1L << ScriptCtrlDef_SCRHorseStand4[1];
            goto end;
        }
    } else if (W(0x4244) == 4) {
        if (PHMotionKind_HORSE_STAND5 != *m) {
            if (ScriptCtrlDef_SCRHorseStand1[1] != 0)
                CTRL |= 1L << ScriptCtrlDef_SCRHorseStand5[1];
            goto end;
        }
    }
    d = c - e;
    z = 0.0f;
    if (d < z) {
        W(0x4244) = sel(p, a, b, c, e, e - c);
    } else if (d > z) {
        W(0x4244) = sel(p, a, b, c, e, d);
    } else {
        r = iosGetRandom();
        acc = z;
        sum = a + b + c + e + z;
        p[0] = a / sum;
        p[1] = b / sum;
        p[2] = c / sum;
        p[3] = e / sum;
        p[4] = z / sum;
        for (i = 0; i < 5;) {
            res = i;
            acc += p[i++];
            if (r <= acc)
                goto found3;
        }
        res = 0;
found3:
        W(0x4244) = res;
    }
    } else {
        W(0x4244) = 0;
    }
end:;
}

#endif
