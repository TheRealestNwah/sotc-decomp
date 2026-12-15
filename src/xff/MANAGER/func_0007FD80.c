/* func_0007FD80, a static of the MANAGER LWS orient Source group (0x7E9B8
 * .. 0x81198): it applies an LWS orient animation to an object's nodes.
 * Empty asm barriers after transform() and after ext = resolve() fix
 * local-alloc's live ranges, so reload's spill registers rotate like the
 * Original's. Register pins: cc ($19), ext ($17), lay ($6, w->layout,
 * re-read only in the quatMul case) and blend ($f21). The float
 * parameters of func_0007EF00, func_0007F5A0 and
 * GetMotionNS_RootShiftInfo sit where the Original passes them. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

typedef struct { int type; int pad[2]; } ResEnt;
typedef struct { char pad0[0x10]; ResEnt *entries; int count; } AnimRes;
typedef struct {
    int h;
    int h2;
    float f8, fC, f10, f14;
} MotInfo;

extern int DldSysUndefSymbol;
extern int MotRootDyn_ADDITIONAL;
extern int D_00136C08;
extern signed char D_0013F8A0[];
extern s128 ZeroVector;

extern char *GetScrLwsOriClass(int);
extern char *GetCharacterClass(int);
extern AnimRes *getAnimObjResource(int);
extern void UpdateCharacterClassPastGeometry(char *);
extern void UpdateCharacterClassGeometry(char *);
extern void acceptMotionShiftFunc(int);
extern void GetMotionNS_RootShiftInfo(void *, float, float, float, float, float, void *, AnimRes *, AnimRes *, int);
extern void GetMotionNS_RootInfo(void *, void *, AnimRes *, int, float, float, float);
extern void GetMotionNS_RootDirInfo(void *, AnimRes *, int, float);
extern void resourceRot(int, void *, void *, int, int);
extern void GetCharaRootDynamics(int, int, int, int, void *, void *, float, float, float, float);
extern void GetCharaRootDynamicsAfter(char *, int, float, float);
extern void regularizeMatAry(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern int GetObjectAnimationFloatFrame(void *, AnimRes *, int, float, float);
extern void GetTRS_Onake_From_ObjectAnimation(void *, void *, void *, void *, void *);
extern void SetTRS_Onake_From_ObjectAnimation(void *, void *, void *, void *, void *);
extern void InterPOrObjectAnimation(void *, void *, void *, void *, void *, float);
extern int IsNonISysObjTypeRes(int);
extern void func_0007F138(char *, char *, char *);
extern void func_0007EF00(char *, void *, void *, char *, int, int, float, int);
extern void func_0007F9E8(void *, float);
extern void func_0007F5A0(int, int, void *, void *, void *, float, float, void *, int, int);

static inline int resolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return t != 0 && t != (int *)DldSysUndefSymbol ? t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline int resolve2(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    int r = 0;

    if (t != 0 && t != (int *)DldSysUndefSymbol) {
        r = t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3];
    }
    return r;
}

static inline AnimRes *motRes(int h)
{
    AnimRes *r = 0;

    if (h != 0 && h + 0x50 != 0) {
        r = getAnimObjResource(h + 0x50);
    }
    return r;
}

static inline void vmul3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vmul.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void scale3(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void quatMul(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf11, 0x0(%1)\n"
                         "lqc2 vf12, 0x0(%2)\n"
                         "vmul.xyzw vf13, vf11, vf12\n"
                         "vaddy.x vf13, vf13, vf13y\n"
                         "vaddz.x vf13, vf13, vf13z\n"
                         "vsubx.w vf13, vf13, vf13x\n"
                         "vmulw.xyz vf14, vf12, vf11w\n"
                         "vmulw.xyz vf15, vf11, vf12w\n"
                         "vopmula.xyz ACC, vf12, vf11\n"
                         "vopmsub.xyz vf16, vf11, vf12\n"
                         "vadd.xyz vf13, vf14, vf15\n"
                         "vadd.xyz vf13, vf13, vf16\n"
                         "sqc2 vf13, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void normalize4(void *out, void *in)
{
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "vmul.xyzw vf15, vf14, vf14\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "vrsqrt Q, vf0w, vf15x\n"
                         "vwaitq\n"
                         "vmulq.xyzw vf15, vf14, Q\n"
                         "sqc2 vf15, 0x0(%0)\n"
                         : : "r"(out), "r"(in) : "memory");
}

static inline void transform(void *out, void *quat, void *pos, void *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%3)\n"
                         "lqc2 vf18, 0x0(%2)\n"
                         "vmove.w vf18, vf0\n"
                         "vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%1)\n"
                         "vmr32.w vf14, vf0\n"
                         "vmr32.w vf15, vf0\n"
                         "vmr32.w vf16, vf0\n"
                         "vopmula.xyz ACC, vf11, vf12\n"
                         "vmadd.xyz vf11, vf0, vf0\n"
                         "vmadd.xyz vf10, vf11, vf12\n"
                         "vmul.xyz vf13, vf11, vf10\n"
                         "vopmula.xyz ACC, vf11, vf10\n"
                         "vmaddw.xyz vf15, vf10, vf11w\n"
                         "vmsubw.xyz vf16, vf10, vf11w\n"
                         "vopmula.xyz ACC, vf13, vf12\n"
                         "vmadd.xyz vf17, vf13, vf12\n"
                         "vopmula.xyz ACC, vf15, vf12\n"
                         "vmadd.xyz vf15, vf0, vf0\n"
                         "vsub.xyz vf14, vf12, vf17\n"
                         "vmove.yz vf17, vf14\n"
                         "vmove.y vf14, vf16\n"
                         "vmove.y vf16, vf15\n"
                         "vmove.y vf15, vf17\n"
                         "vmove.z vf14, vf15\n"
                         "vmove.z vf15, vf16\n"
                         "vmove.z vf16, vf17\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf18, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(quat), "r"(pos), "r"(v) : "memory");
}

static inline void setUnit(void *p)
{
    __asm__ __volatile__("sqc2 vf0, 0x0(%0)" : : "r"(p) : "memory");
}

static inline void rotFix(char *a, void *m)
{
    switch (*(int *)a) {
    case 1:
    case 2:
    case 4:
    case 5:
    case 6:
    case 7:
    case 9:
    case 11:
    case 38:
    case 45:
        quatMul(a + 0x20, a + 0x20, m);
        break;
    }
}

typedef union { s128 q; char c[16]; } CVec;
typedef struct { char pad[0x50]; int res; } LwsHdr;

typedef struct {
    int layout;
    char pad4[0xC];
    Vec4 s;
    Vec4 t;
    Vec4 r;
    Vec4 q;
} SubWork;

typedef struct {
    int flag;
    int type;
    int param;
} SubDef;

static void func_0007FD80(int obj, float f1, float f2, void *a1)
{
    char anim[0x60];
    Vec4 pos;
    Vec4 rot;
    Vec4 v80;
    Vec4 v90;
    Vec4 vA0;
    Vec4 vB0;
    char *sc;
    register char *cc asm("$19");
    MotInfo *mi;
    char *lws;
    AnimRes *res;
    SubDef *sd;
    SubWork *w;
    int idx;
    int n;
    int found;
    int set;
    register int ext asm("$17");
    char *mat;
    int i;
    register int lay asm("$6");
    register float blend asm("$f21");

    sc = GetScrLwsOriClass(obj);
    {
        char *info = *(char **)(sc + 0x11F8);

        res = 0;
        cc = GetCharacterClass(obj);
        mi = (MotInfo *)(cc + 0x1C0);
        sd = *(SubDef **)(info + 0x54);
        w = *(SubWork **)(sc + 0x1200);
    }
    if (mi->h != 0 && mi->h + 0x50 != 0) {
        res = getAnimObjResource(mi->h + 0x50);
    }
    *(s128 *)(cc + 0x9E0) = ZeroVector;
    idx = -1;
    n = *(int *)(*(char **)(sc + 0x11F8) + 0x30);
    found = 0;
    UpdateCharacterClassPastGeometry(cc);
    if (mi->h == 0) {
        goto end;
    }
    *(int *)(cc + 0x578) = mi->h;
    lws = (char *)mi->h;
    {
        char *r = lws + 0x50;

        if (r == 0) {
            goto end;
        }
    }
    {
        int doit = 1;

        if (((*(unsigned int *)(lws + 0x68) >> 26) & 3) == 3) {
            if (*(signed char *)(cc + 0x360) != 0 && (int)lws != mi->h2) {
                *(int *)(sc + 0x1214) = 0;
            }
            if (*(int *)(sc + 0x1214) < 2) {
                *(int *)(sc + 0x1214) += 1;
            } else {
                doit = 0;
            }
        }
        if (doit) {
            ext = resolve((unsigned int *)(lws + 8));
            __asm__ __volatile__("");
            if (*(int *)(*(char **)(sc + 0x11F8) + 0x34) != 0) {
                int h2 = mi->h2;

                if (h2 == 0) {
                    goto done;
                }
                for (i = 0; i < res->count; i++) {
                    ResEnt *e = &res->entries[i];
                    if (e->type == 0xE) {
                        idx = i;
                        break;
                    }
                }
                if (*(signed char *)(cc + 0x360) != 0) {
                    GetMotionNS_RootShiftInfo(&pos, mi->f8, mi->fC, mi->f10, mi->f14, f2, &rot, res, motRes(h2), idx);
                } else {
                    GetMotionNS_RootInfo(&pos, &rot, res, idx, mi->f8, mi->fC, f2);
                }
            } else {
                setUnit(&pos);
                __asm__ __volatile__("sq $0, 0x0(%0)" : : "r"(&rot) : "memory");
            }
            resourceRot(*(int *)(cc + 0x2D0), &pos, &rot, *(int *)(lws + 0x34), 0);
            vmul3(&pos, &pos, cc + 0x90);
            vmul3(&rot, &rot, cc + 0x90);
            scale3(&rot, &rot, *(float *)(cc + 0x570));
            scale4(cc + 0x9E0, &rot, f1);
            if (!((*(unsigned int *)(lws + 0x68) >> 26) & 1)) {
                if (*(int *)(cc + 0x438) != 0) {
                    unsigned int fl = *(unsigned int *)(lws + 0x68);
                    int a = 0;

                    if ((fl >> 19) & 1) {
                        a = *(int *)(cc + 0xE3C) != 0;
                    }
                    GetCharaRootDynamics(obj, ext, a, (fl >> 20) & 1, &pos, &rot, *(float *)(lws + 0x70),
                                         D_00136C08 != 0 ? *(float *)(cc + 0x724) : 1.0f, f1, f2);
                }
            }
            func_0007F138(cc, cc, lws);
            if (*(int *)(cc + 0x3FC) > 0) {
                char *e = *(char **)(cc + 0x30C);

                for (i = 0; i < *(int *)(cc + 0x3FC); i++, e += 0x80) {
                    int *pp = (int *)(e + 4);

                    if (*(int *)(e + 0x44) >= 0 && resolve((unsigned int *)(*pp + 8)) == MotRootDyn_ADDITIONAL) {
                        found = 1;
                        break;
                    }
                }
                if (found) {
Vec4 *m = *(Vec4 **)(cc + 0x2DC); int k; for (i = 0; i < *(int *)(*(char **)(sc + 0x11F8) + 0x30); i++, m++) { setUnit(m); } k = *(int *)(*(char **)(sc + 0x11F8) + 0x30); func_0007EF00(cc + 0x40, &v80, *(Vec4 **)(cc + 0x2DC), cc, MotRootDyn_ADDITIONAL, k, f2, k);
                }
            }
            ((Vec4 *)(cc + 0x470))->q = (*(Vec4 **)(cc + 0x13C))->q;
            if (*(int *)(*(char **)(sc + 0x11F8) + 0x34) != 0) {
                GetMotionNS_RootDirInfo(&v80, res, idx, mi->f8);
                quatMul(cc + 0x470, cc + 0x470, &v80);
            }
            scale3(&v80, &pos, -1.0f);
            transform(cc + 0x460, *(void **)(cc + 0x13C), *(void **)(cc + 0x134), &v80);
            __asm__ __volatile__("");
            if (!((*(unsigned int *)(lws + 0x68) >> 26) & 1)) {
                GetCharaRootDynamicsAfter(cc, ext, f1, f2);
                *(int *)(cc + 0x438) = ext;
            }
            set = 0;
            regularizeMatAry(*(void **)(cc + 0x2DC), 1);
            blend = *(float *)(cc + 0x724);
            mat = *(char **)(cc + 0x2DC);
            if (blend < 1.0f) {
                *(char *)(cc + 0x533) = 0;
            }
            UpdateLayoutClassSimpleGeometry(cc, f2);
            for (i = 0; i < n; i++, w++, sd++, mat += 0x10) {
                GetObjectAnimationFloatFrame(anim, res, i, mi->f8, mi->fC);
                if (D_0013F8A0[*(int *)anim] != 0) {
                    GetTRS_Onake_From_ObjectAnimation(anim, &v80, &v90, &vA0, &vB0);
                    if (vA0.f[1] >= 49990.0f) {
                        set = 1;
                        SetTRS_Onake_From_ObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q);
                    }
                }
                if (set == 0 && blend < 1.0f) {
                    InterPOrObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q, blend);
                    normalize4(&w->t, &w->t);
                }
                if (*(float *)(sc + 0x1218) != 1.0f) {
                    func_0007F9E8(anim, *(float *)(sc + 0x1218));
                }
                if ((lay = w->layout) != 0) {
                    if (found) {
                        char *a = anim;

                        switch (*(int *)a) {
                        case 1:
                        case 2:
                        case 4:
                        case 5:
                        case 6:
                        case 7:
                        case 9:
                        case 11:
                        case 38:
                        case 45:
                            quatMul(a + 0x20, a + 0x20, mat);
                            lay = w->layout;
                            break;
                        }
                    }
                    func_0007F5A0(lay, obj, anim, a1, sd, f1, f2, w, resolve2((unsigned int *)(lws + 0xC8)), *(int *)(sc + 0x11FC));
                } else if (IsNonISysObjTypeRes(sd->type) != 0) {
                    func_0007F5A0(w->layout, obj, anim, a1, sd, f1, f2, w, resolve((unsigned int *)(lws + 0xC8)), *(int *)(sc + 0x11FC));
                }
                if (set == 0) {
                    GetTRS_Onake_From_ObjectAnimation(anim, &w->s, &w->t, &w->r, &w->q);
                }
            }
            *(int *)(cc + 0x344) = *(int *)(cc + 0x158);
            *(int *)(cc + 0x348) = *(int *)(cc + 0x154);
            *(char *)(cc + 0x533) = 1;
        }
        UpdateCharacterClassGeometry(cc);
        acceptMotionShiftFunc(obj);
    }
done:;
end:;
}
