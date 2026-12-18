/* mode is a 128-bit scalar (the Vec4 the limit-mode getters fill): its address stays an ADDRESSOF through the first CSE pass, so &mode is rebuilt at every call instead of living in a saved register. The fitting call takes its two floats before the last two pointers, as in charrootdyn_parentpointxzfitstab. */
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

extern int charrootdyn_findLocalYGeometryPoint(void *, void *, void *, void *, float);
extern void ParentLayoutObj(void *, void *);
extern void charrootdyn_getLimitMode(void *, void *);
extern void charrootdyn_getForceNoLimitMode(void *, void *);
extern void charrootdyn_getNoLimitMode(void *, void *);
extern void charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(void *, void *, void *, float, float, void *, void *);
extern void SetLayoutClassRootQuaternion(void *, void *);
extern void charrootdyn_getLocalYGlobalXZOffsetFromParentGP(void *, void *, void *, void *, void *);

static void func_0006D2D0(void *obj, char *root)
{
    char g[0x50];
    int mode __attribute__((mode(TI)));
    char *gp = root + 0xC0;
    char *db = root + 0xE20;
    char *off = root + 0x6D0;
    char *pos = *(char **)(root + 0x134);
    char *q = *(char **)(root + 0x13C);
    unsigned int *flags;
    float lim;

    if (charrootdyn_findLocalYGeometryPoint(g, q, pos, db, *(float *)(root + 0xE34)) == 0)
        return;
    lim = *(float *)(root + 0x40C);
    ParentLayoutObj(obj, g);
    flags = (unsigned int *)dldResolve((unsigned int *)(*(char **)(root + 0x1C0) + 0xC));
    charrootdyn_getLimitMode(&mode, root);
    if (flags != 0) {
        if (*flags & 1)
            charrootdyn_getForceNoLimitMode(&mode, root);
        if ((*flags >> 1) & 1)
            charrootdyn_getNoLimitMode(&mode, root);
        if ((*flags >> 2) & 1) {
            int (*cb)(void *) = *(int (**)(void *))(root + 0xC30);

            if (cb != 0 && *(int *)(root + 0x124) != 0) {
                if (cb(gp) == 0)
                    charrootdyn_getForceNoLimitMode(&mode, root);
            }
        }
    }
    charrootdyn_getCompleteFittingYQFromStabGPWithSlopeLimit(q, gp, db, lim, lim, q, &mode);
    SetLayoutClassRootQuaternion(root, q);
    charrootdyn_getLocalYGlobalXZOffsetFromParentGP(off, root + 0x6E0, q, pos, gp);
}
