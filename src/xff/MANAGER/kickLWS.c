/* Starts the script animation ("LWS") a definition names on a geometry point: optionally spun at random about Y,
 * attached to the point's object or placed at the point facing along its surface, then in step with the character's
 * animation or added to a group. */
typedef int s128 __attribute__((mode(TI)));
typedef union { float f[4]; s128 q; } Vec4;
typedef struct { float x, y, z, w; } FVec;
typedef float F4[4];

typedef struct {
    char pad0[0x14];
    unsigned int flags; /* 9: attach to gp, 10: link to its object, 11/12: groups, 13: face out, 14: random spin. */
    char pad18[4];
    int mode;
} LwsDef;

typedef struct {
    void *def;
    void *pattern;
    void *gp;
    void *pos;
    void *quat;
    void *link;
    void *obj;
    int x1C;
    int x20;
    int x24;
    int x28;
} SeqParam;

extern char rootPtn[];
extern Vec4 YUnitVector;
extern Vec4 ZUnitVector;
extern void *memset(void *, int, unsigned int);
extern int rand(void);
extern int CheckLegalCollisionGP(void *);
extern void *GetGeometryPointerObject(void *);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void GetGeometryPointerQuaternion(void *, void *);
extern void SetQuaternionByAxisRotateVWithNoRegularize(void *, short, void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern char *GetAnimationClass(void *);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *CreateScriptAnimationSequence(SeqParam *);
extern void PlayScriptAnimationSequence(void *, int, int, int);

static inline void mulQuat(Vec4 *out, Vec4 *a, Vec4 *b)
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

static inline void localDirZ(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

static inline void spinY(Vec4 *out, Vec4 *in, short angle)
{
    Vec4 r;

    SetQuaternionByAxisRotateVWithNoRegularize(&r, angle, &YUnitVector);
    mulQuat(out, in, &r);
}

void *kickLWS(LwsDef *def, int unused, void *obj, int anim, void *group, void *gp)
{
    Vec4 q;
    char *link = 0;
    void *s;

    memset(&q, 0, 16);
    q.f[3] = 1.0f;
    /* volatile: otherwise gcse shares this read with the later tests, which the Original does not. */
    if ((*(volatile unsigned int *)&def->flags >> 10) & 1) {
        if (!CheckLegalCollisionGP(gp)) {
            void *o = GetGeometryPointerObject(gp);

            if (o)
                link = GetLayoutClass(o) + 0x90;
        }
    }
    if ((def->flags >> 14) & 1) {
        spinY(&q, &q, -(rand() << 16) >> 16);
    }
    if ((def->flags >> 9) & 1) {
        SeqParam p = (SeqParam){def, rootPtn, gp, 0, &q, link, obj, 0, 0, 1, -1};

        s = CreateScriptAnimationSequence(&p);
    } else {
        FVec unused1; /* Never used; it takes the first free stack slot like the Original's. */
        FVec rot;
        FVec pos;
        Vec4 dir;
        int have = 0;

        if ((def->flags >> 13) & 1) {
            if (CheckLegalCollisionGP(gp)) {
                have = 1;
                dir.q = ZUnitVector.q;
            } else {
                char *lc = GetLayoutClass(GetGeometryPointerObject(gp));

                if (*(int *)(lc + 0x124)) {
                    void *g = lc + 0xC0;

                    if (CheckLegalCollisionGP(g)) {
                        gp = g;
                        localDirZ(&dir, *(Vec4 **)(lc + 0x13C));
                        have = 1;
                    }
                }
            }
        }
        if (have)
            GetQuaternionByAxisDirZY(&rot, &dir, GetGeometryPointerSurfacePlane(gp));
        else
            GetGeometryPointerQuaternion(&rot, gp);
        mulQuat((Vec4 *)&rot, (Vec4 *)&rot, &q);
        GetGeometryPointerPosition(&pos, gp);
        {
            SeqParam p = (SeqParam){def, rootPtn, 0, &pos, &rot, link, obj, 0, 0, 1, -1};

            s = CreateScriptAnimationSequence(&p);
        }
    }
    if (s) {
        int linked = 0;
        int add;

        if ((def->flags >> 12) & 1) {
            char *cls = GetCharacterClass(obj);

            if (cls) {
                float t;

                PlayScriptAnimationSequence(s, anim, -1, 4);
                t = *(float *)(GetAnimationClass(obj) + 8);
                *(float *)(GetAnimationClass(s) + 8) = t;
                isysAddGroupWithLinkParam(s, cls + 0xD96, 0, 0);
                linked = 1;
            }
        }
        add = group && ((def->flags >> 11) & 1);
        if (!linked)
            PlayScriptAnimationSequence(s, anim, -1, def->mode);
        else if (add)
            isysAddGroupWithLinkParam(s, group, 0, 0);
    }
    return s;
}
