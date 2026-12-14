/* Parked: 160 differing words, same size (430 words). Debug camera update: takes the
   position and look-at from the locked camera or from the debug mode (manual, mode 3, pursue,
   or the mode 5 target-relative view, which stores the view in the target's frame), then
   sets the camera position, direction and up vector. From an archived draft at 194: one
   pad Vec4 instead of three fixes the frame, and one pointer to YUnitVector for both uses
   gives the Original's hoisted address (160). Remaining: cam, YUnitVector and lay rotate
   through $s5/$s2/$s4 (pins on cam or lay are far worse), and the mode 5 locals sit at other
   stack offsets. */
#ifdef NONMATCHING
typedef float Vec4[4] __attribute__((aligned(16)));
typedef unsigned int u_long128 __attribute__((mode(TI)));

typedef union {
    u_long128 q;
    Vec4 f;
} VecQ;

static inline void vecNormalize(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src) );
}

static inline void quatPosToMatrix(float *out, float *quat, float *pos)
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
                         : : "r"(out), "r"(quat) );
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) );
}


static inline void matInverse(float *dst, float *src)
{
    __asm__ __volatile__("lqc2 vf24, 0x30(%1)\n"
                         "vsubw.x vf25, vf0, vf0w\n"
                         "vmulx.xyz vf28, vf24, vf25x\n"
                         "vsub.w vf28, vf28, vf28\n"
                         "lq $8, 0x0(%1)\n"
                         "lq $9, 0x10(%1)\n"
                         "lq $10, 0x20(%1)\n"
                         "qmfc2.ni $11, vf0\n"
                         "pextlw $12, $9, $8\n"
                         "pextuw $13, $9, $8\n"
                         "pextlw $14, $11, $10\n"
                         "pextuw $15, $11, $10\n"
                         "pcpyld $8, $14, $12\n"
                         "pcpyud $9, $12, $14\n"
                         "pcpyld $10, $15, $13\n"
                         "pcpyud $11, $13, $15\n"
                         "qmtc2.ni $8, vf24\n"
                         "qmtc2.ni $9, vf25\n"
                         "qmtc2.ni $10, vf26\n"
                         "vmulax.xyzw ACC, vf24, vf28x\n"
                         "vmadday.xyzw ACC, vf25, vf28y\n"
                         "vmaddaz.xyzw ACC, vf26, vf28z\n"
                         "vmaddw.xyzw vf29, vf0, vf28w\n"
                         "vsub.w vf29, vf29, vf29\n"
                         "vadd.w vf29, vf29, vf0\n"
                         "sqc2 vf24, 0x0(%0)\n"
                         "sqc2 vf25, 0x10(%0)\n"
                         "sqc2 vf26, 0x20(%0)\n"
                         "sqc2 vf29, 0x30(%0)\n"
                         : : "r"(dst), "r"(src) : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15");
}

static inline void matApply(float *out, float *m, float *v)
{
    __asm__ __volatile__("lqc2 vf8, 0x0(%0)\n"
                         "lqc2 vf14, 0x0(%1)\n"
                         "lqc2 vf15, 0x10(%1)\n"
                         "lqc2 vf16, 0x20(%1)\n"
                         "lqc2 vf17, 0x30(%1)\n"
                         "vmulax.xyzw ACC, vf14, vf8x\n"
                         "vmadday.xyzw ACC, vf15, vf8y\n"
                         "vmaddaz.xyzw ACC, vf16, vf8z\n"
                         "vmaddw.xyzw vf10, vf17, vf8w\n"
                         "sqc2 vf10, 0x0(%2)\n"
                         : : "r"(v), "r"(m), "r"(out) : "memory");
}

static inline void vecAdd(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) );
}

static inline void vecSub(float *out, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) );
}

extern int get_camera_obj(void);
extern int DEBUG_is_locking_debug_camera(void);
extern float *get_camera_position(int);
extern float *get_camera_direction(int);
extern char *get_camera_obj_layout_class(int);
extern int get_cur_camera_mode(int);
extern int get_cur_camera_target(int);
extern void DebugGetCameraWithManual(float *, float *, float *, void *, void *);
extern void func_000E41A0(float *, float *, int, void *, void *);
extern void DebugGetCameraWithPursue2(float *, float *, int, void *, void *);
extern int func_000E45D0(float *, float *, int, float *);
extern char *GetLayoutClass(int);
extern void CopyGeometryPointer(void *, void *);
extern void GetGeometryPointerQuatPos(float *, void *);
extern int CAM_get_camera_space_axisXY(int, float *, float *, float);
extern void set_camera_position(int, float *);
extern void set_camera_direction(int, float *);
extern void set_camera_up_direction(int, float *);
extern Vec4 YUnitVector;
extern unsigned char D_0017B690[];
extern unsigned char D_0017B694[];
extern int D_0017B6A0;
extern Vec4 D_0017B6B0;
extern Vec4 D_0017B6C0;
extern unsigned char D_0017B6D0[];

void doit_debug_camera(int arg)
{
    VecQ pos;
    Vec4 look;
    VecQ up;
    Vec4 dir;
    int cam = get_camera_obj();
    float *yu = YUnitVector;
    float rot = 0.0f;
    char *lay;
    int mode;
    int target;

    up.q = *(u_long128 *)yu;
    if (DEBUG_is_locking_debug_camera() == 1) {
        pos.q = *(u_long128 *)get_camera_position(cam);
        vecAdd(look, get_camera_position(cam), get_camera_direction(cam));
    } else {
        lay = get_camera_obj_layout_class(cam);
        mode = get_cur_camera_mode(arg);
        target = get_cur_camera_target(arg);
        if (mode == 2 || mode == 6) {
            DebugGetCameraWithManual(pos.f, look, *(float **)(lay + 0x134), D_0017B690, D_0017B694);
            if (mode == 6)
                rot = 1.5707963f;
        } else if (mode == 3) {
            func_000E41A0(pos.f, look, target, D_0017B690, D_0017B694);
        } else if (mode == 4) {
            DebugGetCameraWithPursue2(pos.f, look, target, D_0017B690, D_0017B694);
            if (target != 0) {
                char *tl = GetLayoutClass(target);
                if (*(int *)(tl + 0x124) != 0) {
                    struct { Vec4 q; Vec4 p; } qp;
                    Vec4 m[4];
                    float *cp;

                    CopyGeometryPointer(D_0017B6D0, tl + 0xC0);
                    cp = *(float **)(lay + 0x134);
                    GetGeometryPointerQuatPos((float *)&qp, D_0017B6D0);
                    quatPosToMatrix(m[0], qp.q, qp.p);
                    matInverse(m[0], m[0]);
                    matApply(D_0017B6B0, m[0], cp);
                    matApply(D_0017B6C0, m[0], yu);
                }
                D_0017B6A0 = *(int *)(tl + 0x124);
            } else {
                D_0017B6A0 = 0;
            }
        } else if (mode == 5) {
            Vec4 ref;
            Vec4 qp[2];
            Vec4 pad[1];
            Vec4 m[4];
            Vec4 qp2[2];
            Vec4 m2[4];

            if (target == 0)
                D_0017B6A0 = 0;
            if (D_0017B6A0 != 0) {
                GetGeometryPointerQuatPos(qp[0], D_0017B6D0);
                quatPosToMatrix(m[0], qp[0], qp[1]);
                matApply(ref, m[0], D_0017B6B0);
                matApply(up.f, m[0], D_0017B6C0);
            } else {
                *(u_long128 *)ref = **(u_long128 **)(lay + 0x134);
            }
            if (func_000E45D0(pos.f, look, target, ref) != 0) {
                GetGeometryPointerQuatPos(qp2[0], D_0017B6D0);
                quatPosToMatrix(m2[0], qp2[0], qp2[1]);
                matInverse(m2[0], m2[0]);
                matApply(D_0017B6B0, m2[0], pos.f);
                matApply(D_0017B6C0, m2[0], up.f);
            }
        } else {
            __asm__ __volatile__("break 0");
        }
    }
    vecSub(dir, look, pos.f);
    vecNormalize(dir, dir);
    CAM_get_camera_space_axisXY(0, up.f, dir, rot);
    set_camera_position(cam, pos.f);
    set_camera_direction(cam, dir);
    set_camera_up_direction(cam, up.f);
}
#endif
