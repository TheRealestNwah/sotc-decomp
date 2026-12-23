/* Scripted turn input: when the character's turn setup (cc+0x1C0, int +0x74 degrees) is nonzero and the work struct's +4 flag is clear, builds the layout's matrix (quaternion +0x13C, position +0x134), inverts it in place, transforms the input vector, flattens y, normalises, takes atan2(x, z) and asks calcProgRotRatio for the turn rate; with a nonzero rate and |angle| above the threshold it switches to ScriptCtrlDef_SCRGoR / SCRGoL and feeds SCRCharaTurnDirectInput (+/- rate). The register pins give the Original's allocation (zero in $f1, layout in a1, position and quaternion loaded into a0 and v0, matrix in v1). */
#include "port.h"
#include "object_class.h"
#include "vu0.h"

typedef float Vec4[4] __attribute__((aligned(16)));
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

extern char gcGlobalVar[];
extern int *ScriptCtrlDef_SCRGoR;
extern int *ScriptCtrlDef_SCRGoL;
extern ObjCharacter *GetCharacterClass(void);
extern ObjLayout *GetLayoutClass(int);
extern float iosGetATan2fExact(float, float);
extern float calcProgRotRatio(float, float, float, float, float);
extern void CharaCtrlSetScriptCtrlStatus(int, int);
extern void SCRCharaTurnDirectInput(int, float);

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
{
    register float *q REGPIN("$2") = quat;
    register float *o REGPIN("$3") = out;
    __asm__ __volatile__("vaddw.xyz vf12, vf0, vf0w\n"
                         "lqc2 vf11, 0x0(%0)\n"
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
                         "sqc2 vf14, 0x0(%1)\n"
                         "sqc2 vf15, 0x10(%1)\n"
                         "sqc2 vf16, 0x20(%1)\n"
                         : : "r"(q), "r"(o) : "memory");
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(o), "r"(pos) : "memory");
}

int _sendProgramRotInput(int obj, char *w, float *vin, float thr)
{
    Vec4 m[4];
    Vec4 v;
    ObjCharacter *cc;
    register char *lay REGPIN("$5");
    char *p;
    float ang;
    float r;

    cc = GetCharacterClass();
    lay = GetLayoutClass(obj);
    p = *(char **)(cc->anim);
    {
        register float z REGPIN("$f1") = 0.0f;

        if ((float)*(int *)(p + 0x74) == z)
            return 0;
    }
    if (*(int *)(w + 4) != 0)
        return 0;
    { register float *pp REGPIN("$4") = ((ObjLayout *)lay)->worldPos; register float *qq REGPIN("$2") = ((ObjLayout *)lay)->worldQuat; quatPosToMatrix(m[0], qq, pp); }
    vu0_invert(m[0], m[0]);
    vu0_apply(v, m[0], vin);
    *(int *)&v[1] = 0;
    vu0_normalize3(v, v);
    ang = iosGetATan2fExact(v[0], v[2]);
    r = calcProgRotRatio(ang, (float)*(int *)(p + 0x74) * 0.017453294f, *(float *)(gcGlobalVar + 0x190), cc->turnRate * 0.017453294f, *(float *)(p + 0x78));
    if (r == 0.0f)
        return 1;
    if (thr < ang) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoR[1]);
        SCRCharaTurnDirectInput(obj, r);
    } else if (ang < -thr) {
        CharaCtrlSetScriptCtrlStatus(obj, ScriptCtrlDef_SCRGoL[1]);
        SCRCharaTurnDirectInput(obj, -r);
    }
    return 1;
}
