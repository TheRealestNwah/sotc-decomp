#ifdef NONMATCHING /* 3 diffs (was 19): ba declared first gives the Original's stack slots (ba sp+0, bb +0x10, bc +0x20, bd +0x30), and pointers to bb/bc/bd pinned to $s1/$s4/$s5 give its saved-register numbering. Left: the GetTRS_Onake_From_ObjectAnimation argument setup runs a1, a2, a3, t0 where the Original runs a2, t0, a3, a1 (arg pins, prototype-less call, sweep stay at 3). Earlier: listing v1 twice in the first blend asm fixes v1's register; each VU0 run moves t with its own mfc1, switch cases store the second field last, case 2 sits before case 1. */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; int i[4]; } Vec4;

extern void GetTRS_Onake_From_ObjectAnimation(int *, Vec4 *, Vec4 *, Vec4 *, Vec4 *);

void InterPOrObjectAnimation(int *obj, Vec4 *v1, Vec4 *v2, Vec4 *v3, Vec4 *v4, float t)
{
    Vec4 ba, bb, bc, bd, be, bf;
    float dot;
    register Vec4 *pbb asm("$17") = &bb;
    register Vec4 *pbc asm("$20") = &bc;
    register Vec4 *pbd asm("$21") = &bd;

    GetTRS_Onake_From_ObjectAnimation(obj, &ba, &bb, &bc, &bd);
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v1), "r"(&ba), "r"(&ba), "r"(v1) : "$8", "memory");
    be.q = bb.q;
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x0(%2)\n"
                         "vmul.xyzw vf15, vf14, vf15\n"
                         "vaddy.x vf15, vf15, vf15y\n"
                         "vaddz.x vf15, vf15, vf15z\n"
                         "vaddw.x vf15, vf15, vf15w\n"
                         "qmfc2.ni $2, vf15\n"
                         "mtc1 $2, %0\n"
                         : "=f"(dot) : "r"(v2), "r"(&be) : "$2", "memory");
    bf.f[0] = dot;
    if (bf.i[0] < 0) {
        __asm__ __volatile__("mfc1 $2, %1\n"
                         "lqc2 vf5, 0x0(%0)\n" "qmtc2.ni $2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                             : : "r"(&be), "f"(-1.0f) : "$2", "memory");
    }
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v2), "r"(&be), "r"(pbb) : "$8", "memory");
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v3), "r"(pbc), "r"(pbc) : "$8", "memory");
    __asm__ __volatile__("mfc1 $8, %0\n" "qmtc2.ni $8, vf7\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsubx.w vf8, vf0, vf7x\n"
                         "vmulax.xyzw ACC, vf5, vf7x\n"
                         "vmaddw.xyzw vf9, vf6, vf8w\n"
                         "sqc2 vf9, 0x0(%3)\n"
                         : : "f"(t), "r"(v4), "r"(pbd), "r"(pbd) : "$8", "memory");
    switch (*obj - 1) {
    case 0: case 4:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bb.q;
        *(s128 *)(obj + 12) = bc.q;
        ((float *)obj)[16] = bd.f[0];
        break;
    case 44:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bb.q;
        ((float *)obj)[20] = bd.f[0];
        break;
    case 2:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bc.q;
        break;
    case 11:
        *(s128 *)(obj + 4) = ba.q;
        break;
    case 1: case 6: case 8: case 10: case 37:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bb.q;
        break;
    case 3: case 9: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
    case 21: case 22: case 23: case 24: case 31: case 47:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bb.q;
        *(s128 *)(obj + 12) = bc.q;
        break;
    case 25:
        *(s128 *)(obj + 4) = bb.q;
        ((float *)obj)[8] = bc.f[1];
        ((float *)obj)[10] = bc.f[3];
        ((float *)obj)[11] = bd.f[0];
        ((float *)obj)[12] = bd.f[1];
        break;
    case 5: case 26: case 27: case 32: case 33: case 34:
        *(s128 *)(obj + 4) = ba.q;
        *(s128 *)(obj + 8) = bb.q;
        ((float *)obj)[13] = bc.f[0];
        ((float *)obj)[12] = bc.f[1];
        ((float *)obj)[14] = bc.f[3];
        ((float *)obj)[15] = bd.f[0];
        ((float *)obj)[16] = bd.f[1];
        break;
    default:
        break;
    }
}
#endif
