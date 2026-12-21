/* Initializes a new layout object's layout class from its definition: the
 * base position, rotation and offset, the root matrix (scaled into the second
 * matrix) and the cloth's two matrix banks. */
typedef int s128 __attribute__((mode(TI)));

extern char *GetScriptLayoutClass(void *);
extern void *dynamic_cast_to_camera_obj(void *);
extern char *get_camera_obj_layout_class(void *);
extern char *GetLightClass(void *);
extern void *GetCharacterClass(void *);
extern s128 ZeroPoint;
extern s128 IdentityQuaternion;
extern s128 All1Vector;
extern void iosScaleMatrixV(s128 *, s128 *, s128 *);
extern void iosCopyMatrix(void *, void *);
extern void func_000743D0(int, char *, s128 *, s128 *, int, int, int);
extern void func_00074A78(void *, int *, int);

static inline char *layoutClass(unsigned char *o)
{
    switch (o[8]) {
    case 0xA:
        return (char *)o + 0x20;
    case 0xB:
        return GetScriptLayoutClass(o) + 0x70;
    case 0x11:
        return get_camera_obj_layout_class(dynamic_cast_to_camera_obj(o));
    case 0x13:
        return GetLightClass(o);
    case 9:
    case 0xD:
    case 0x16:
        return (char *)o + 0x90;
    default:
        return 0;
    }
}

static inline void vadd3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatToMatrix(s128 *m, s128 *q)
{
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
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
                         "sqc2 vf14, 0x0(%0)\n"
                         "sqc2 vf15, 0x10(%0)\n"
                         "sqc2 vf16, 0x20(%0)\n"
                         : : "r"(m), "r"(q) : "memory");
}

static inline void setTrans(s128 *m, s128 *t)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(t) : "memory");
}

static int func_000755D0(unsigned char *obj, int *def)
{
    int res = *(int *)obj;
    char *lc = layoutClass(obj);
    void *chr;
    s128 m[4];
    s128 sm[4];
    s128 *mp;
    s128 *p;
    s128 *q;
    s128 *d;
    s128 *rot;
    s128 *pos;
    s128 *smp;
    s128 *scale;
    int j;
    int i;
    char *src;

    chr = GetCharacterClass(obj);
    *(int *)(lc + 0x194) = 0;
    *(s128 **)(lc + 0x134) = (s128 *)(lc + 0x10);
    *(s128 **)(lc + 0x138) = (s128 *)(lc + 0x20);
    q = (s128 *)(lc + 0x50);
    *(s128 **)(lc + 0x13C) = q;
    p = (s128 *)def[10];
    if (!p)
        p = &ZeroPoint;
    *(s128 *)lc = *p;
    p = (s128 *)def[12];
    if (!p)
        p = &IdentityQuaternion;
    *q = *p;
    d = *(s128 **)(lc + 0x134);
    p = (s128 *)def[11];
    if (!p)
        p = &ZeroPoint;
    *d = *p;
    vadd3(*(s128 **)(lc + 0x134), *(s128 **)(lc + 0x134), lc);
    mp = m; /* through a register copy, as the Original passes the matrix */
    **(s128 **)(lc + 0x138) = **(s128 **)(lc + 0x134);
    rot = *(s128 **)(lc + 0x13C);
    pos = *(s128 **)(lc + 0x134);
    quatToMatrix(mp, rot);
    setTrans(mp, pos);
    smp = sm;
    scale = (s128 *)def[13];
    if (scale == 0)
        scale = &All1Vector;
    iosScaleMatrixV(smp, m, scale);
    func_000743D0(res, lc, m, smp, def[1], def[15], chr != 0);
    func_00074A78(obj, def, 1);
    if (*(int *)(lc + 0x144) != 0) {
        for (j = 0; j < 2; j++) {
            src = *(char **)(lc + 0x15C);
            /* (void *)(offset + base) gives the Original's addu operand order. */
            for (i = 0; i < (short)*(unsigned short *)(lc + 0x1B4); i++, src += 0x40)
                iosCopyMatrix((void *)((i * 4 + ((i + 1) >> 6)) * 16 + *(int *)(*(int *)(lc + 0x144) + j * 0x110 + 0x114)), src);
        }
    }
    return 1;
}
