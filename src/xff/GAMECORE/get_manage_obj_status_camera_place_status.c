/* Finds the camera-place entry (0x18-byte records: two dld refs, a frame range lo/hi and the status value at +0x14) of a managed object whose motion kind (cc+0x750) and sub-kind (cc+0x578) match and whose range contains the current animation frame, returning its status or 0. The base is read inline into its variable, each dld handle dereferences the layout pointer again (typed differently, so not CSE-d), and the loop indexes the table by i so the entry and its +4 handle become loop givs. */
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

static inline int dldCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern float GetCharacterClassCurAnimationCurFrame(void *);

int get_manage_obj_status_camera_place_status(char *obj)
{
    char *found = 0;
    char *lc;
    char *cc;
    int s3;
    int s2;

    if (*(void **)(obj + 8) != 0) {
        lc = GetLayoutClass(*(void **)(obj + 8));
        if (lc != 0 && *(char **)(lc + 0x1A8) != 0 && **(char ***)(lc + 0x1A8) != 0) {
            cc = GetCharacterClass(*(void **)(obj + 8));
            if (cc != 0 && (s3 = *(int *)(cc + 0x750)) != 0 && (s2 = *(int *)(cc + 0x578)) != 0) {
                char *p = *(char **)(lc + 0x1A8);
                int n = dldCount(*(unsigned int **)p + 8);
                char *e;
                char *q;
                float f;
                int i;
                unsigned int *h = (unsigned int *)(*(char **)p + 0x20);
                int off = *h & 0x3FFFF;
                int *t = off != 0 ? *(int **)((char *)h - off) : 0;

                if (t != 0 && t != DldSysUndefSymbol)
                    e = (char *)t[4];
                else
                    e = 0;
                f = GetCharacterClassCurAnimationCurFrame(cc);

                for (i = 0; i < n; i++) {
                    char *a;
                    char *b;
                    q = e + i * 0x18;
                    a = dldResolve((unsigned int *)q);
                    b = dldResolve((unsigned int *)(e + i * 0x18 + 4));

                    if (a != 0 && a != (char *)s3)
                        continue;
                    if (b != 0 && b != (char *)s2)
                        continue;
                    if (!(*(float *)(q + 8) <= 0.0f || *(float *)(q + 8) <= f))
                        continue;
                    if (*(float *)(q + 0xC) <= 0.0f || f <= *(float *)(q + 0xC)) {
                        found = q;
                        break;
                    }
                }
            }
        }
    }
    return found != 0 ? *(int *)(found + 0x14) : 0;
}
