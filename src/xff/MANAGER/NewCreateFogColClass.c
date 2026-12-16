/* getOutSide hands &v to its asm through a $3 "+r" operand (this gives bc1tl), the byte and float stores go in offset order with 0x54 last, and empty asms order the 0x44 store, ret = 1 and the 0x48 store. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

extern s128 IdentityQuaternion;
extern void **isysGroupForFirst(void *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern void isysGroupForExit(void *, int);
extern void gluGetLookAtPosition(Vec4 *, float);

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline float getOutSide(char *p)
{
    Vec4 v;
    float m = *(float *)(p + 0x30);
    float r;
    if (m < *(float *)(p + 0x34))
        m = *(float *)(p + 0x34);
    if (m < *(float *)(p + 0x38))
        m = *(float *)(p + 0x38);
    v.f[0] = m;
    v.f[1] = m;
    v.f[2] = m;
    {
    register Vec4 *pv asm("$3") = &v;
    __asm__ __volatile__ ("" : "+r"(pv));
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(r) : "r"(pv));
    }
    return r;
}

/* Parked: 16 diffs (was 82). gluGetLookAtPosition takes (Vec4 *, float), the {10,10,10,1} initializer is block-scope inside the if, scale4 and getOutSideVectorXYZSquare are static inline helpers, 0x54 and 0x60 are float stores, and the fields are stored in the Original order. Left: the first max compare gets bc1f instead of bc1tl, and the ret = 1 / 0x44 store order. */
int NewCreateFogColClass(char *obj, int flags, int arg)
{
    char *fog = 0;
    char *grp = 0;
    int ret = 0;
    void **first;

    first = isysGroupForFirst(obj + 0x98, 0);
    if (first != 0) {
        grp = (char *)*first;
        fog = ((*(unsigned char *)(grp + 8) ^ 0x18) == 0) ? grp + 0x20 : 0;
        isysAddGroupWithLinkParam(grp, obj + 0xA0, 0, 0);
        _isysDeleteGroup(grp, obj + 0x98, 0);
        *(int *)(obj + 0x90) |= 1;
    }
    if (grp != 0)
        isysGroupForExit(grp, 0);
    if (fog != 0) {
        Vec4 ext = { .f = { 10.0f, 10.0f, 10.0f, 1.0f } };
        Vec4 pos;
        *(int *)(fog + 0x40) = flags | 0x2401;
        gluGetLookAtPosition(&pos, 8.0f);
        *(s128 *)fog = pos.q;
        *(s128 *)(fog + 0x10) = IdentityQuaternion;
        *(s128 *)(fog + 0x20) = ext.q;
        scale4(fog + 0x30, fog + 0x20, 1.3f);
        *(unsigned char *)(fog + 0x4E) = 255;
        *(unsigned char *)(fog + 0x4F) = 0;
        *(unsigned char *)(fog + 0x50) = 0;
        *(unsigned char *)(fog + 0x51) = 0;
        *(unsigned char *)(fog + 0x52) = 0;
        *(unsigned char *)(fog + 0x53) = 255;
        *(float *)(fog + 0x58) = 35.0f;
        *(float *)(fog + 0x5C) = 65000.0f;
        *(float *)(fog + 0x60) = 0.0f;
        *(float *)(fog + 0x64) = 255.0f;
        *(float *)(fog + 0x68) = 62.0f;
        *(float *)(fog + 0x6C) = 0.5f;
        *(float *)(fog + 0x54) = 0.0f;
        {
        float o = getOutSide(fog);
        *(int *)(fog + 0x44) = arg;
        __asm__ __volatile__("");
        ret = 1;
        __asm__ __volatile__("");
        *(float *)(fog + 0x48) = o;
        }
    }
    return ret;
}
