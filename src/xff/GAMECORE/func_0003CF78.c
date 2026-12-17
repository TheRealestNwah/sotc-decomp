typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float f[4];
} __attribute__((aligned(16))) V4;

typedef struct {
    void *id;
    void *ptn;
    void *a;
    int b;
    int c;
    int d;
    void *e;
    void *func;
    int f;
    int g;
    int h;
} LWSSetup;

extern int DldSysUndefSymbol;
extern char rootPtn[];
extern float IdentityQuaternion[];
extern int GetSkeletonFocusNode(void *);
extern void SetGeometryPointerNodePosState(void *, void *, int, float *, V4 *);
extern void *CreateScriptAnimationSequence(LWSSetup *);
extern void _SCRStartLWS(void *, int, int, int);
extern int GetAnimationDefObjLeaveType(int);
extern int isysGetThisSubThread(void);
extern char *GetCharacterClass(int);
extern void iosApplyRotMatrix(void *, void *, void *);
extern void isysRequestDeleteObj(int);
extern void _SCRPlayLWS(char *, void *, void *, int);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern int boot_camera_lws_animation(char *, void *, int, int, int, float);

typedef struct {
    float f[4];
} __attribute__((aligned(8))) V4P;

typedef struct {
    int pad;
    unsigned int res;
    int key;
    float x, y, z;
    float t0, t1;
    unsigned int res2;
    float t2;
    unsigned int res3;
    float t3;
    unsigned int res4;
} Elem;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != (int *)DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static void *func_0003CF78(void *obj, char *p)
{
    char work[0x40];
    V4 pos;
    V4 t;
    LWSSetup s;
    char *def = dldResolve((unsigned int *)(p + 0x20));
    void *seq;
    int node;

    if (def != 0) {
        node = GetSkeletonFocusNode(p + 8);
        {
            float z = *(float *)(p + 0x14);
            float y = *(float *)(p + 0x10);
            float x = *(float *)(p + 0xC);
            t.f[0] = x;
            t.f[1] = y;
            t.f[2] = z;
            t.f[3] = 1.0f;
            pos = t;
        }
        SetGeometryPointerNodePosState(work, obj, node, IdentityQuaternion, &pos);
        s.id = def;
        s.ptn = rootPtn;
        s.a = work;
        s.b = 0;
        s.c = 0;
        s.d = 0;
        s.e = obj;
        s.func = 0;
        s.f = 0;
        s.g = 1;
        s.h = -1;
        seq = CreateScriptAnimationSequence(&s);
        _SCRStartLWS(seq, -1, *(int *)(def + 0x1C), 0);
        if (!GetAnimationDefObjLeaveType(*(int *)(def + 0x1C)))
            seq = 0;
        return seq;
    }
    return 0;
}

static int func_0003D0D8(void *unused, char *d)
{
    V4 pos;
    V4P rp;
    V4 t;
    char work[0x40];
    int th = isysGetThisSubThread();
    char *cls = GetCharacterClass(th);
    Elem *arr = *(Elem **)(d + 0xC);
    int i;

    for (i = 0; i < *(int *)(d + 8); i++) {
        if (*(char **)(d + 0x14) == dldResolve(&arr[i].res)) {
            Elem *p = &arr[i];
            int node;
            t.f[0] = p->x;
            t.f[1] = p->y;
            t.f[2] = p->z;
            t.f[3] = 1.0f;
            rp = *(V4P *)&t;
            node = GetSkeletonFocusNode(&p->key);
            *(s128 *)&pos = *(s128 *)(*(char **)(cls + 0x15C) + node * 64 + 0x30);
            iosApplyRotMatrix(&rp, *(char **)(cls + 0x15C) + node * 64, &rp);
            __asm__ __volatile__("lqc2 $vf5, 0x0(%0)\n"
                                 "lqc2 $vf6, 0x0(%1)\n"
                                 "vadd.xyz $vf5, $vf5, $vf6\n"
                                 "sqc2 $vf5, 0x0(%0)\n"
                                 : : "r"(&pos), "r"(&rp) : "memory");
            if (*(float *)(d + 0x1C) <= p->t0 && p->t0 < *(float *)(d + 0x18)) {
                int o = (int)func_0003CF78((void *)th, (char *)p);
                if (o != 0 && (*(int **)(d + 0x5C))[i] != 0)
                    isysRequestDeleteObj((*(int **)(d + 0x5C))[i]);
                (*(int **)(d + 0x5C))[i] = o;
            }
            if (*(float *)(d + 0x1C) <= p->t1 && p->t1 < *(float *)(d + 0x18)) {
                if ((*(int **)(d + 0x5C))[i] != 0) {
                    isysRequestDeleteObj((*(int **)(d + 0x5C))[i]);
                    (*(int **)(d + 0x5C))[i] = 0;
                }
            }
            if (*(float *)(d + 0x1C) <= p->t2 && p->t2 < *(float *)(d + 0x18)) {
                char *r = dldResolve(&p->res3);
                *(s128 *)&t = *(s128 *)&pos;
                _SCRPlayLWS(r, &t, IdentityQuaternion, th);
            }
            if (*(float *)(d + 0x1C) <= p->t3 && p->t3 < *(float *)(d + 0x18)) {
                SetGeometryPointerGlobalState(work, *(char **)(cls + 0x154) + node * 16, &pos);
                boot_camera_lws_animation(dldResolve(&p->res4), work, 0, 0, 0, 0.0f);
            }
        }
    }
    return -1;
}