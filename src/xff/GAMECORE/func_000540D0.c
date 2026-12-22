/* Places the layout of one arrow-water slot, or frees the slot when its layout is gone. The pins in
 * the three VU0 helpers fix their operand registers. Needs -fno-strict-aliasing. */
typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { int on; int prev; int id; int xC; int x10; } Slot;

extern Slot B_0018AD70[];
extern char *GetLayoutClass(int);
extern void UpdateLayoutClassPastGeometry(char *);
extern void UpdateLayoutClassGeometry(char *);
extern void SetQuaternionByCosineAxisRotateVWithNoRegularize(void *, void *, float);

static inline void rotateByQuat(void *out, void *v, void *q)
{
    register void *q1 __asm__("$3") = q;
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)\n" "vaddw.xyz vf12, vf0, vf0w\n"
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
                         "vmaddw.xyzw vf10, vf0, vf8w\n"
                         "sqc2 vf10, 0x0(%0)\n"
                         : : "r"(out), "r"(q1), "r"(v));
}

static inline void vecSub(void *out, void *a, void *b)
{
    register void *a1 __asm__("$5") = a;
    register void *out1 __asm__("$4") = out;
    register void *b1 __asm__("$2") = b;
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out1), "r"(a1), "r"(b1));
}

static inline void quatPosToMatrix(void *out, void *q, void *pos)
{
    register void *pos1 __asm__("$4") = pos;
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
                         "lqc2 vf4, 0x0(%2)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(q), "r"(pos1));
}

static inline void freeSlot(int id)
{
    int i;

    for (i = 0; i < 25; i++) {
        if (B_0018AD70[i].id == id) {
            B_0018AD70[i].on = 0;
            B_0018AD70[i].id = 0;
            B_0018AD70[i].xC = 0;
            B_0018AD70[i].x10 = 1;
            break;
        }
    }
}

static void func_000540D0(char *o, int idx)
{
    char *lay = GetLayoutClass(B_0018AD70[idx].id);

    if (lay != 0) {
        if (B_0018AD70[idx].x10 == 0)
            return;
        {
        V4 axis = { 0.0f, 1.0f, 0.0f, 0.0f };
        V4 q;
        V4 v;

        UpdateLayoutClassPastGeometry(lay);
        axis.y = *(float *)(o + 0x34) < 0.0f ? -axis.y : axis.y;
        SetQuaternionByCosineAxisRotateVWithNoRegularize(&q, &axis, *(float *)(o + 0x30));
        **(s128 **)(lay + 0x13C) = *(s128 *)&q;
        v = (V4){ *(float *)(*(char **)(*(char **)o + 0x114) + 0x70), 0.0f, *(float *)(*(char **)(*(char **)o + 0x114) + 0x74), 0.0f };
        rotateByQuat(&v, &v, *(void **)(lay + 0x13C));
        vecSub(*(void **)(lay + 0x134), o + 0x20, &v);
        quatPosToMatrix(*(void **)(lay + 0x158), *(void **)(lay + 0x13C), *(void **)(lay + 0x134));
        UpdateLayoutClassGeometry(lay);
        return;
        }
    }
    freeSlot(B_0018AD70[idx].id);
}
