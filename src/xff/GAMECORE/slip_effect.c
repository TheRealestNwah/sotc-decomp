#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* The player's slip effect. */
#include "port.h"
#include "common.h"

typedef struct { char b[0x10]; } __attribute__((aligned(16))) Q;

typedef union { s128 q; char *p; } QU;

typedef union {
    EE_LONG l;
    int i[2];
} SlipVal;

typedef struct {
    int flag;
    SlipVal val;
} SlipWork;

extern char *GetCharacterClass(int);
extern int GetGeometryPointerCollisionDB(void *);
extern EE_LONG *GetCollisionDBAttributeAdr(int);
extern void *GetGeometryPointerSurfacePlane(void *);
extern void GetQuaternionByAxisDirZY(void *, void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern char *GetLayoutClass(int);
extern void UpdateLayoutClassSimpleGeometry(void *, void *, void *, float);
extern void isysRequestDeleteObj();
extern int initLayoutObj(void *, void *, int, void *);
extern void SetGeometryPointerNodePosState(void *, int, int, void *, void *);
extern void ExecEff(int, int, int, int, void *);
extern struct { int x; void *pos; void *rot; } B_0018B808;
extern char RO_0017F678[];
extern char rootPtn[];
extern char IdentityQuaternion[];
extern char ZeroPoint[];
extern int ControlMode_PLAYER_DEFAULT;
extern int ScriptRequestEffectDef_PLA_SLIP;

static inline void setPR(char *lc, Q *pos, Q *rot)
{
    register char *p REGPIN("$6"); /* pinned to match */
    register char *r REGPIN("$5"); /* pinned to match */
    p = *(char **)(lc + 0x134);
    ((QU *)p)->q = *(s128 *)pos;
    r = *(char **)(lc + 0x13C);
    ((QU *)r)->q = *(s128 *)rot;
    UpdateLayoutClassSimpleGeometry(lc, r, p, 0.0f);
}

static void player_updateSlipEffect(int a00, char *st)
{
    register int a0 = a00;
    Q pos;
    Q rot;
    Q tmp;
    char mat[0x40] __attribute__((aligned(16)));
    register int gone REGPIN("$19"); /* pinned to match */
    char *cc;
    int mode;
    char *geo;
    int dbp;

    gone = 0;
    cc = GetCharacterClass(a0);
    mode = *(int *)(cc + 0x750);
    if (*(int *)(cc + 0x124) != 0 && *(signed char *)(cc + 0x10A1) != 0 && mode == ControlMode_PLAYER_DEFAULT
        && (geo = cc + 0xC0, dbp = GetGeometryPointerCollisionDB(geo), dbp != 0)) {
        {
            register EE_LONG attr;
            register Q *qp;
            int obj;
            char *plane;
            int mk;
            attr = *GetCollisionDBAttributeAdr(dbp);
            plane = (char *)GetGeometryPointerSurfacePlane(geo);

#ifdef TARGET_PC
            {
                EeReg o0 = EE_REG(&tmp);
                EeReg o1 = EE_REG(*(char **)(cc + 0x13C));
                vu0_load(4, EE_ADDR(o1, 0x0));
                vu0_mul(&VF(5), VU0_XYZW, VF(4), VF(4));
                vu0_mr32(&VF(6), VU0_XYZW, VF(4));
                vu0_mul(&VF(7), VU0_XYZW, VF(6), VF(4));
                vu0_mr32(&VF(6), VU0_XYZW, VF(6));
                vu0_mul(&VF(8), VU0_XYZW, VF(6), VF(4));
                vu0_sub(&VF(6), VU0_Z, VF(0), vu0_bc(VF(5), 0));
                vu0_sub(&VF(6), VU0_Z, VF(6), vu0_bc(VF(5), 1));
                vu0_add(&VF(6), VU0_Y, VF(7), vu0_bc(VF(7), 3));
                vu0_sub(&VF(6), VU0_X, VF(8), vu0_bc(VF(8), 1));
                vu0_sub(&VF(6), VU0_W, VF(0), VF(0));
                vu0_add(&VF(5), VU0_W, VF(0), VF(0));
                vu0_mul(&VF(6), VU0_XYZ, VF(6), vu0_bc(VF(5), 3));
                vu0_add(&VF(6), VU0_Z, VF(6), vu0_bc(VF(0), 3));
                vu0_store(EE_ADDR(o0, 0x0), 6);
            }
#else
            __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                                 "vmul.xyzw vf5, vf4, vf4\n"
                                 "vmr32.xyzw vf6, vf4\n"
                                 "vmul.xyzw vf7, vf6, vf4\n"
                                 "vmr32.xyzw vf6, vf6\n"
                                 "vmul.xyzw vf8, vf6, vf4\n"
                                 "vsubx.z vf6, vf0, vf5x\n"
                                 "vsuby.z vf6, vf6, vf5y\n"
                                 "vaddw.y vf6, vf7, vf7w\n"
                                 "vsuby.x vf6, vf8, vf8y\n"
                                 "vsub.w vf6, vf0, vf0\n"
                                 "vadd.w vf5, vf0, vf0\n"
                                 "vmulw.xyz vf6, vf6, vf5w\n"
                                 "vaddw.z vf6, vf6, vf0w\n"
                                 "sqc2 vf6, 0x0(%0)\n"
                                 : : "r"(&tmp), "r"(*(char **)(cc + 0x13C)) : "memory");
#endif
            mk = 0;
            qp = &rot;
            GetQuaternionByAxisDirZY(qp, plane, &tmp);
            GetGeometryPointerPosition(&pos, geo);
            if (*(int *)st != 0) {
                setPR(GetLayoutClass(*(int *)st), &pos, &rot);
                if (*(EE_LONG *)(st + 8) != attr) {
                    mk = 1;
                    isysRequestDeleteObj(*(int *)st);
                    *(int *)st = 0;
                }
            } else {
                mk = 1;
            }
            if (mk != 0) {
                B_0018B808.pos = &pos;
                B_0018B808.rot = qp;
                obj = initLayoutObj(RO_0017F678, rootPtn, 0, &B_0018B808);
                {
                    char *q = mat;

                    ASM_BARRIER("" : "+r"(q)); /* needed to match */
                    SetGeometryPointerNodePosState(q, obj, 0, IdentityQuaternion, ZeroPoint);
                }
                ExecEff(ScriptRequestEffectDef_PLA_SLIP, a0, a0, 0, mat);
                *(int *)st = obj;
                *(EE_LONG *)(st + 8) = attr;
            }
        }
    } else {
        gone = 1;
    }
    if (gone != 0) {
        int o = *(int *)st;
        if (o != 0) {
            isysRequestDeleteObj(o);
            *(int *)st = 0;
        }
    }
}

void player_initSlipEffect(void *p, SlipWork *w)
{
    w->flag = 0;
    w->val.l = 0;
    ((int *)&B_0018B808)[0] = 0;
    ((int *)&B_0018B808)[1] = 0;
    ((int *)&B_0018B808)[2] = 0;
    ((int *)&B_0018B808)[3] = 0;
    ((int *)&B_0018B808)[8] = 0;
    ((int *)&B_0018B808)[4] = 0;
    ((int *)&B_0018B808)[5] = 0;
    ((int *)&B_0018B808)[6] = 0;
    ((int *)&B_0018B808)[9] = 0;
    ((int *)&B_0018B808)[10] = 0;
    ((int *)&B_0018B808)[11] = 0;
    ((int *)&B_0018B808)[12] = 0;
    ((int *)&B_0018B808)[7] = 1;
    ((int *)&B_0018B808)[13] = 2;
    ((int *)&B_0018B808)[14] = 0;
}

void player_resetSlipEffect(void *actor, void **effect)
{
    if (*effect != 0) {
        isysRequestDeleteObj(*effect);
        *effect = 0;
    }
}
