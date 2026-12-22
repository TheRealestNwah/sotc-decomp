typedef struct {
    char pad0[0x140];
    float pos[4];
    char pad150[0x50];
    float m1A0[4][4];
    float m1E0[4][4];
    char pad220[0x380];
    float m5A0[4][4];
} ClipCamera;

typedef struct {
    char pad0[0x230];
    float screen[4];
} ClipObj;

/* Transforms a bounding sphere and tests it against the view volume. Returns -1 when it is
 * completely inside, otherwise the inverse of its distance to the camera. */
static float func_0001E9C0(void *out, ClipObj *obj, void *sphere, void *matrix, ClipCamera *cam)
{
    float r;
    int clip;

    __asm__ __volatile__("di\n"
                         "lqc2 vf1, 0x0(%4)\n"
                         "lqc2 vf20, 0x0(%5)\n"
                         "lqc2 vf21, 0x10(%5)\n"
                         "lqc2 vf22, 0x20(%5)\n"
                         "lqc2 vf23, 0x30(%5)\n"
                         "vmulax.xyzw ACC, vf20, vf1x\n"
                         "vmadday.xyzw ACC, vf21, vf1y\n"
                         "vmaddaz.xyzw ACC, vf22, vf1z\n"
                         "vmaddw.xyzw vf25, vf23, vf0w\n"
                         "vaddw.x vf26, vf0, vf1w\n"
                         "vmove.yzw vf26, vf0\n"
                         "sqc2 vf25, 0x0(%2)\n"
                         "lqc2 vf3, 0x0(%6)\n"
                         "lqc2 vf4, 0x10(%6)\n"
                         "lqc2 vf5, 0x20(%6)\n"
                         "lqc2 vf6, 0x30(%6)\n"
                         "vmulax.xyzw ACC, vf3, vf26x\n"
                         "vmadday.xyzw ACC, vf4, vf26y\n"
                         "vmaddaz.xyzw ACC, vf5, vf26z\n"
                         "vmaddw.xyzw vf26, vf6, vf26w\n"
                         "lqc2 vf7, 0x0(%7)\n"
                         "lqc2 vf8, 0x10(%7)\n"
                         "lqc2 vf9, 0x20(%7)\n"
                         "lqc2 vf10, 0x30(%7)\n"
                         "vmulax.xyzw ACC, vf7, vf25x\n"
                         "vmadday.xyzw ACC, vf8, vf25y\n"
                         "vmaddaz.xyzw ACC, vf9, vf25z\n"
                         "vmaddw.xyzw vf27, vf10, vf0w\n"
                         "vaddx.w vf27, vf27, vf26x\n"
                         ".word 0x4BDBD9FF\n"
                         "lqc2 vf2, 0x0(%9)\n"
                         "lqc2 vf11, 0x0(%8)\n"
                         "lqc2 vf12, 0x10(%8)\n"
                         "lqc2 vf13, 0x20(%8)\n"
                         "lqc2 vf14, 0x30(%8)\n"
                         "cfc2.ni %1, $vi18\n"
                         "vmulax.xyzw ACC, vf11, vf20x\n"
                         "vmadday.xyzw ACC, vf12, vf20y\n"
                         "vmaddaz.xyzw ACC, vf13, vf20z\n"
                         "vmaddw.xyzw vf24, vf14, vf20w\n"
                         "vmulax.xyzw ACC, vf11, vf21x\n"
                         "vmadday.xyzw ACC, vf12, vf21y\n"
                         "vmaddaz.xyzw ACC, vf13, vf21z\n"
                         "vmaddw.xyzw vf25, vf14, vf21w\n"
                         "vmulax.xyzw ACC, vf11, vf22x\n"
                         "vmadday.xyzw ACC, vf12, vf22y\n"
                         "vmaddaz.xyzw ACC, vf13, vf22z\n"
                         "vmaddw.xyzw vf26, vf14, vf22w\n"
                         "vmulax.xyzw ACC, vf11, vf23x\n"
                         "vmadday.xyzw ACC, vf12, vf23y\n"
                         "vmaddaz.xyzw ACC, vf13, vf23z\n"
                         "vmaddw.xyzw vf27, vf14, vf23w\n"
                         "vmulax.xyzw ACC, vf11, vf20x\n"
                         "vmadday.xyzw ACC, vf12, vf20y\n"
                         "vmaddaz.xyzw ACC, vf13, vf20z\n"
                         "vmaddw.xyzw vf24, vf14, vf20w\n"
                         "vmulax.xyzw ACC, vf11, vf21x\n"
                         "vmadday.xyzw ACC, vf12, vf21y\n"
                         "vmaddaz.xyzw ACC, vf13, vf21z\n"
                         "vmaddw.xyzw vf25, vf14, vf21w\n"
                         "vmulax.xyzw ACC, vf11, vf22x\n"
                         "vmadday.xyzw ACC, vf12, vf22y\n"
                         "vmaddaz.xyzw ACC, vf13, vf22z\n"
                         "vmaddw.xyzw vf26, vf14, vf22w\n"
                         "vmulax.xyzw ACC, vf11, vf23x\n"
                         "vmadday.xyzw ACC, vf12, vf23y\n"
                         "vmaddaz.xyzw ACC, vf13, vf23z\n"
                         "vmaddw.xyzw vf27, vf14, vf23w\n"
                         "vmulax.xyzw ACC, vf24, vf1x\n"
                         "vmadday.xyzw ACC, vf25, vf1y\n"
                         "vmaddaz.xyzw ACC, vf26, vf1z\n"
                         "vmaddw.xyzw vf28, vf27, vf0w\n"
                         "vmr32.y vf28, vf28\n"
                         "vmr32.x vf28, vf28\n"
                         "vaddw.x vf28, vf28, vf1w\n"
                         "vsubw.z vf28, vf28, vf1w\n"
                         "sqc2 vf28, 0x0(%3)\n"
                         "andi $7, %1, 0x3F\n"
                         "beqz $7, 1f\n"
                         "nop\n"
                         "vsub.xyzw vf26, vf25, vf2\n"
                         "vmul.xyz vf26, vf26, vf26\n"
                         "vmulax.w ACC, vf0, vf26x\n"
                         "vmadday.w ACC, vf0, vf26y\n"
                         "vmaddz.w vf26, vf0, vf26z\n"
                         "vsubw.xyz vf27, vf0, vf0w\n"
                         ".word 0x4BBA03BD\n"
                         "vadd.xyz vf27, vf27, vf27\n"
                         "vwaitq\n"
                         "cfc2.ni $7, $vi22\n"
                         "mtc1 $7, %0\n"
                         "1:\n"
                         "ei\n"
                         : "=f"(r), "=r"(clip)
                         : "r"(out), "r"(obj->screen), "r"(sphere), "r"(matrix), "r"(cam->m1E0),
                           "r"(cam->m5A0), "r"(cam->m1A0), "r"(cam->pos)
                         : "$7", "memory");
    if ((clip & 0x3F) == 0) {
        r = -1.0f;
    }
    return r;
}
