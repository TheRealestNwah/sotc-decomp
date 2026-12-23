/* The angry work and the script conditions on the anger value. */
typedef struct {
    float decay;
    float add;
    float addBig;
    int flag;
} AngryParam;

typedef struct {
    AngryParam *p;
    float val;
} AngryWork;

extern char *getSCRDataCtrlWork(void *);
extern int *GetDamageClass(void *);
extern int DldSysUndefSymbol;
extern char gcGlobalVar[];

void createAngryWork(void *a, int *h)
{
    int *w = (int *)(getSCRDataCtrlWork(a) + 0x40F4);
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int g = (t != 0 && t != (int *)DldSysUndefSymbol) ? t[4] : 0;
    w[0] = g;
    w[1] = 0;
}

void updateAngryWork(void *obj)
{
    AngryWork *w = (AngryWork *)(getSCRDataCtrlWork(obj) + 0x40F4);

    if (w->p) {
        int *dc = GetDamageClass(obj);
        int state = dc[0];
        int kind = dc[0x60 / 4];
        if (state == 3) {
            if (kind == 0 || kind == 5)
                w->val += w->p->addBig;
            else if (kind == 1 || kind == 4 || kind == 2 || (w->p->flag && kind == 3))
                w->val += w->p->add;
        } else {
            w->val -= w->p->decay * *(float *)(gcGlobalVar + 0x190);
        }
    }
    w->val = (100.0f <= w->val) ? 100.0f : w->val;
    w->val = (w->val <= 0.0f) ? 0.0f : w->val;
}

int SCRConditionOverAngryValue(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!(fparg0 <= (*(float *)((char *)(getSCRDataCtrlWork(actor)) + 0x40F8)))) {
        var_v0 = 0;
    }
    return var_v0;
}

int SCRConditionLessAngryValue(void *actor, float fparg0)
{
    int var_v0;

    var_v0 = 1;
    if (!((*(float *)((char *)(getSCRDataCtrlWork(actor)) + 0x40F8)) <= fparg0)) {
        var_v0 = 0;
    }
    return var_v0;
}
