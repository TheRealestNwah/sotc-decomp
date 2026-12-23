/* MANAGER Source group get_cur_camera_context .. free_camera_lws_animation_segment: the camera
   LWS animation manager (ten 0xC0-byte slots at B_0015DBD0) and the static helpers after it, up
   to func_000E77A8.

   get_cur_camera_context            returns the current camera context.
   func_000E5CF8 (static)            per-slot update: advances the animation class (frame rate from
                                     func_000E72E0), follows the geometry pointer, checks the effect
                                     trigger (func_000E7388) and ends a finished one-shot animation.
   func_000E5EA0 (static)            sub-type blend scale: 1, or the in/out rate of the reference
                                     point in the animation's sphere or box volume.
   func_000E6100 (static)            draws a slot's inner (red) and outer (blue) volume for debug.
                                     The int mode argument of the DEBUG_disp_* prototypes is
                                     declared last: under EABI it still goes in a3 (floats use
                                     f12-f14), but loading it last lets gcc cross-jump the type 1
                                     call's tail into the type 2 call, as the Original does.
   get_blend_sub_camera_lws_animation sums the six vectors of every active sub-type slot into out.
                                     The constant 1 is a loop-hoisted invariant (fp): the subtype
                                     test is an if/return helper (if-converted after loop.c, so its
                                     xor uses the register), the id is an if/else, and addXYZOut
                                     names out twice so the six pointers outrank the 1 in global
                                     allocation.
   boot_camera_lws_animation (static) boots an animation in a free slot (one main, interest and
                                     fixed-point animation at a time).
   disp_camera_lws_animation_debug_info prints the active count and draws each slot's volume and
                                     effect radius.
   constructor_camera_lws_anime_data initialises a CameraLwsAnimeData.
   get_camera_lws_animation_param .. is_fixed_point_type_camera_lws_animation
                                     slot and parameter accessors.
   get_camera_lws_animation_data     a slot's current camera data (rotation, position, target).
   get_interest_type_camera_lws_animation_data
                                     an interest-type slot's target data.
   is_main_type_camera_lws_animation_update / reset_main_type_camera_lws_animation_update_flag
                                     the main-type update flag (D_00139F40).
   get_camera_lws_animation_parameter_by_name
                                     looks a parameter up by name in a resource.
   is_same_camera_lws_animation      whether slot i plays anim.
   get_main/interest/fixed_point_type_camera_lws_animation
                                     the slot playing that type (func_000E7758).
   boot_camera_lws_animation_by_script boots without geometry pointer or callback.
   stop_camera_lws_animation_geometry_pointer_reference / stop_camera_lws_animation_callback
                                     clear a slot's geometry reference or callback flag.
   end_camera_lws_animation / end_camera_lws_animation_by_paramID
                                     call the callback and reset the slot.
   init_camera_lws_animation_manager resets every slot.
   doit_camera_lws_animation_manager updates every slot (func_000E5CF8).
   add_camera_lws_animation_segment  empty.
   free_camera_lws_animation_segment ends every animation of a segment.
   func_000E72E0 (static)            an animation's frame rate: its own, or the character's.
   func_000E7388 (static)            sets the effect's parameters once the layout is in its radius.
   func_000E74B8 (static)            a slot's rotation and position from its animation class,
                                     scaled by func_000E5EA0.
   func_000E75F8 (static)            a slot's target from its animation class, scaled likewise.
   func_000E7688 (static)            applies the layout scale and offset to a vector.
   func_000E7728 (static)            whether a sub-type animation has a blend volume.
   func_000E7758 (static)            the slot playing the given type.
   func_000E77A8 (static)            the number of active slots.

   The slots are CameraAnimation; func_000E5CF8 (CameraLwsAnime), func_000E6100 (ShapeSlot) and
   disp_camera_lws_animation_debug_info (DebugSlot) keep their own views of them, and
   func_000E74B8 its char-offset view of CameraLwsAnimeData.
   Needs -fno-strict-aliasing (config/ee_cflags.json), from get_blend_sub_camera_lws_animation,
   get_camera_lws_animation_data and get_interest_type_camera_lws_animation_data. */

#include "port.h"
#include "object_class.h"
#include "vu0.h"
#include "manager/camera_lws.h"
#ifdef TARGET_PC
#include "vu0_regs.h"
#endif

/* A camera LWS animation slot. */

/* B_0015DC18 and B_0015DC70: one word of each slot, referenced by name. */

/* func_000E5CF8's view of a slot. */

/* func_000E6100's view of a slot. */

/* disp_camera_lws_animation_debug_info's view of a slot. */

/* func_000E7388's views. */

extern int D_00139F3C;
extern int D_00139F40;
extern void *B_0015D4B0[];
extern CameraAnimation B_0015DBD0[10];
extern CamLwsRef B_0015DC18[];
extern CamLwsRef B_0015DC70[];
extern Vector ZeroVector;
extern Vector ZeroPoint;
extern char InitialGeometryPointer[];
extern void *DldSysUndefSymbol;
extern float IdentityQuaternion[];
extern Pair RO_00141DF0;
extern char RO_00141E00[];

extern void UpdateAnimationClassPastSimpleInfo(void *);
extern int GetAnimationClassCurrentInfoDirectResource(void *, int, float, float);
extern void SetAnimationClassLastInfoDirectResource(void *, int);
extern void GetGeometryPointerPosition(void *, void *);
extern void InitAnimationClass(void *, char *);
extern void InitAnimationClassWithFrame(AnimClass *, char *, float);
extern void CopyGeometryPointer(void *, void *);
extern char *initAnimationObjResource(void *);
extern ObjLayout *GetLayoutClass(void *);
extern void GetGeometryPointerQuaternion(float *, void *);
extern float GetRateInOutEllipticalSphereVolume(float *, void *, V *, V *);
extern float GetRateInOutCubeVolume(float *, void *, V *, V *);
extern int GetAnimationClassObjectAnimation(void *, float *, void *, int);
extern void GetEulerYXZFromQuaternion(void *, void *);
extern void DEBUG_disp_sphere_object(void *, void *, void *, float, float, float, int);
#ifdef TARGET_PC
#define DEBUG_disp_sphere_object(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int, float, float, float))DEBUG_disp_sphere_object)(a0, a1, a2, a6, a3, a4, a5)
#endif
extern void DEBUG_disp_box_object(void *, void *, void *, float, float, float, int);
#ifdef TARGET_PC
#define DEBUG_disp_box_object(a0, a1, a2, a3, a4, a5, a6) \
    ((void (*)(int, int, int, int))DEBUG_disp_box_object)(a0, a1, a2, a6)
#endif
extern int getDrawScreenWidth(void);
extern int getDrawScreenHeight(void);
extern void iosDlPushLayer(int);
extern void iosDlPopLayer(void);
extern void iosInitKPrintfContext(Ctx *, int, int, float, float, float, float, float, float);
extern void kprintfContext(Ctx *, char *, int, int);
extern int strcmp(const char *, const char *);
extern ObjCharacter *GetCharacterClass(void *);
extern int GetCharacterClassCurAnimationFrameRate(char *cls);
extern void fsEffectSetParam(void *);

static float func_000E72E0(char *p, void *a, void *b);
static void func_000E7388(EffectObj *obj, EffectDef *def, void *layout);
static void func_000E74B8(char *out, int **anim, int a, int b);
static void func_000E75F8(CameraLwsAnimeData *out, void *animation, const Vector *reference);
static void func_000E7688(Vector *out, const Vector *input, void *parameter, unsigned char *object, int mode, const Vector *offset);
static int func_000E7728(char *p);
static void *func_000E7758(int mode);
static int func_000E77A8(void);

static inline void multiplyXYZ(Vector *out, const Vector *scale)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(out));
        vu0_load(6, (char *)(scale));
        vu0_mul(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%0)\n"
        "lqc2 vf6, 0x0(%1)\n"
        "vmul.xyz vf5, vf5, vf6\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(scale) : "memory");
#endif
}

static inline void addXYZ(Vector *out, const Vector *offset)
{
#ifdef TARGET_PC
    {
        vu0_load(5, (char *)(out));
        vu0_load(6, (char *)(offset));
        vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
        vu0_store((char *)(out), 5);
    }
#else
    __asm__ __volatile__(".set noreorder\n"
        "lqc2 vf5, 0x0(%0)\n"
        "lqc2 vf6, 0x0(%1)\n"
        "vadd.xyz vf5, vf5, vf6\n"
        "sqc2 vf5, 0x0(%0)\n"
        ".set reorder\n"
        : : "r"(out), "r"(offset) : "memory");
#endif
}

static inline void initAnimeData(CameraLwsAnimeData *out)
{
    out->id = -1;
    out->frame = 0;
    out->next = -1;
    out->rot = ZeroVector;
    out->rot_speed = ZeroVector;
    out->pos = ZeroPoint;
    out->pos_speed = ZeroPoint;
    out->unk50 = 0;
    out->unk54 = -1;
    out->target = ZeroPoint;
    out->target_speed = ZeroPoint;
    out->scale = 1.0f;
    out->unk80 = 0;
    out->unk84 = 0;
    out->unk88 = 0;
}

void *get_cur_camera_context(void)
{
    return B_0015D4B0[D_00139F3C];
}

static void func_000E5CF8(CameraLwsAnime *a, int layout, int unused, float time)
{
    LwsDef *def;
    int on;
    float t;

    def = a->def;
    on = def != 0;
    if (def == 0) {
        return;
    }
#ifdef TARGET_PC
    t = ((float (*)(void *, int, int))func_000E72E0)(def, layout, unused);
#else
    t = ((float (*)(LwsDef *))func_000E72E0)(def);
#endif
    UpdateAnimationClassPastSimpleInfo(a->anim);
    if (a->started == 0) {
        if (GetAnimationClassCurrentInfoDirectResource(a->anim, a->motion, t, time) != 0) {
            a->started = on;
            if ((def->flags & 7) == 2) {
                SetAnimationClassLastInfoDirectResource(a->anim, a->motion);
            }
        }
    } else if ((def->flags & 7) != 2) {
        GetAnimationClassCurrentInfoDirectResource(a->anim, a->motion, t, time);
    }
    if (a->usePos != 0) {
        GetGeometryPointerPosition(&a->pos, a->gp);
    }
    func_000E7388((EffectObj *)a, (EffectDef *)def, (void *)layout);
    if ((def->flags & 7) == 0 && a->started == 1) {
        if (a->xA0 != 0 && a->callback != 0) {
            a->callback(a->callbackArg);
        }
        a->def = 0;
        InitAnimationClass(a->anim, 0);
        a->motion = 0;
        a->usePos = 0;
        CopyGeometryPointer(a->gp, InitialGeometryPointer);
        a->pos = ZeroPoint.q;
        a->xA0 = 0;
        a->callback = 0;
        a->callbackArg = 0;
        a->xAC = 0;
        a->started = 0;
        a->xB4 = 0;
    }
}

static inline void quatToMatrix(float *m0, float *q, void *pos)
{
    register float *m REGPIN("$6") = m0;
    register void *pp REGPIN("$3") = pos;
#ifdef TARGET_PC
    {
        vu0_add(&VF(12), VU0_XYZ, VF(0), vu0_bc(VF(0), 3));
        vu0_load(11, (char *)(q));
        vu0_mr32(&VF(14), VU0_W, VF(0));
        vu0_mr32(&VF(15), VU0_W, VF(0));
        vu0_mr32(&VF(16), VU0_W, VF(0));
        vu0_opmula(VF(11), VF(12));
        vu0_madd(&VF(11), VU0_XYZ, VF(0), VF(0));
        vu0_madd(&VF(10), VU0_XYZ, VF(11), VF(12));
        vu0_mul(&VF(13), VU0_XYZ, VF(11), VF(10));
        vu0_opmula(VF(11), VF(10));
        vu0_madd(&VF(15), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_msub(&VF(16), VU0_XYZ, VF(10), vu0_bc(VF(11), 3));
        vu0_opmula(VF(13), VF(12));
        vu0_madd(&VF(17), VU0_XYZ, VF(13), VF(12));
        vu0_opmula(VF(15), VF(12));
        vu0_madd(&VF(15), VU0_XYZ, VF(0), VF(0));
        vu0_sub(&VF(14), VU0_XYZ, VF(12), VF(17));
        vu0_move(&VF(17), 6, VF(14));
        vu0_move(&VF(14), VU0_Y, VF(16));
        vu0_move(&VF(16), VU0_Y, VF(15));
        vu0_move(&VF(15), VU0_Y, VF(17));
        vu0_move(&VF(14), VU0_Z, VF(15));
        vu0_move(&VF(15), VU0_Z, VF(16));
        vu0_move(&VF(16), VU0_Z, VF(17));
        vu0_store((char *)(m), 14);
        vu0_store((char *)(m) + 0x10, 15);
        vu0_store((char *)(m) + 0x20, 16);
    }
#else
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
#endif
#ifdef TARGET_PC
    {
        vu0_load(4, (char *)(pp));
        vu0_move(&VF(4), VU0_W, VF(0));
        vu0_store((char *)(m) + 0x30, 4);
    }
#else
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(m), "r"(pp) : "memory");
#endif
}

static float func_000E5EA0(void *animation, const Vector *reference)
{
    void **anim = animation;
    void *pos = (void *)reference;
    char *s;
    float scale = 1.0f;
    float rate;
    float d;

    s = *anim;
    if (is_sub_type_camera_lws_animation(s) == 1) {
        scale = *(float *)(s + 0x60);
        if (func_000E7728(s) == 1) {
            rate = 1.0f;
            if (*(int *)(s + 0x64) == 1) {
#ifdef TARGET_PC
                {
                    int g2[4] = {0};
                    vu0_load(5, (char *)((char *)anim + 0x90));
                    vu0_load(6, (char *)(pos));
                    vu0_sub(&VF(7), VU0_XYZW, VF(5), VF(6));
                    vu0_mul(&VF(7), VU0_XYZ, VF(7), VF(7));
                    vu0_mul(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 0));
                    vu0_madd(&vu0_acc, VU0_W, VF(0), vu0_bc(VF(7), 1));
                    vu0_madd(&VF(7), VU0_W, VF(0), vu0_bc(VF(7), 2));
                    vu0_sqrtq(VF(7).f[3]);
                    __builtin_memcpy(g2, &vu0_q, 4);
                    { int t_ = (int)(g2[0]);
                    { __typeof__((d) + 0) d_; __builtin_memcpy(&d_, &t_, 4); d = d_; }
                    }
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                                     "lqc2 vf6, 0x0(%2)\n"
                                     "vsub.xyzw vf7, vf5, vf6\n"
                                     "vmul.xyz vf7, vf7, vf7\n"
                                     "vmulax.w ACC, vf0, vf7x\n"
                                     "vmadday.w ACC, vf0, vf7y\n"
                                     "vmaddz.w vf7, vf0, vf7z\n"
                                     "vsqrt Q, vf7w\n"
                                     "vwaitq\n"
                                     "cfc2.ni $2, $22\n"
                                     "mtc1 $2, %0\n"
                                     : "=f"(d) : "r"((char *)anim + 0x90), "r"(pos) : "$2", "memory");
#endif
                if (!(d <= *(float *)(s + 0x68))) {
                    if (*(float *)(s + 0x74) <= d)
                        rate = 0.0f;
                    else
                        rate = (*(float *)(s + 0x74) - d) / (*(float *)(s + 0x74) - *(float *)(s + 0x68));
                }
            } else {
                V lo;
                lo = (V){ *(float *)(s + 0x68), *(float *)(s + 0x6C), *(float *)(s + 0x70), 0 };
                {
                V hi;
                hi = (V){ *(float *)(s + 0x74), *(float *)(s + 0x78), *(float *)(s + 0x7C), 0 };
                {
                V q;
                float m[16] __attribute__((aligned(16)));
                GetGeometryPointerQuaternion((float *)&q, (char *)anim + 0x50);
                quatToMatrix(m, (float *)&q, (char *)anim + 0x90);
                {
                register int type REGPIN("$4");
                ASM_BARRIER("" ::: "memory");
                type = *(int *)(s + 0x64);
                if (type == 2)
                    rate = GetRateInOutEllipticalSphereVolume(m, pos, &lo, &hi);
                else if (type == 3)
                    rate = GetRateInOutCubeVolume(m, pos, &lo, &hi);
                }
                }
                }
            }
            if (rate < 0.0f)
                rate = 0.0f;
            scale *= rate;
        }
    }
    return scale;
}

static void func_000E6100(ShapeSlot *s)
{
    ShapeObj *o = s->obj;
    int on;
    Color red, blue;
    union { s128 q; float f[4]; } pos;
    float q[4] __attribute__((aligned(16)));

    if (o == 0) {
        return;
    }
    on = 0;
    if (o->type != 0) {
        on = 1;
        if (!(o->in[0] >= 0.0f)) {
            on = 0;
        }
    }
    if (on != 1) {
        return;
    }
    {
        static const Color r = { 1.0f, 0.0999999940395355224609375f, 0.0999999940395355224609375f, 1.0f };
        static const Color b = { 0.0999999940395355224609375f, 0.0999999940395355224609375f, 1.0f, 1.0f };
        red = r;
        blue = b;
    }
    GetGeometryPointerQuaternion(q, s->geo);
    pos.q = s->pos;
    switch (o->type) {
    case 1: {
        void *p = &pos;
        DEBUG_disp_sphere_object(p, q, &red, o->in[0], o->in[0], o->in[0], 1);
        DEBUG_disp_sphere_object(p, q, &blue, o->out[0], o->out[0], o->out[0], 1);
        break;
    }
    case 2: {
        void *p = &pos;
        DEBUG_disp_sphere_object(p, q, &red, o->in[0], o->in[1], o->in[2], 1);
        DEBUG_disp_sphere_object(p, q, &blue, o->out[0], o->out[1], o->out[2], 1);
        break;
    }
    case 3: {
        void *p = &pos;
        DEBUG_disp_box_object(p, q, &red, o->in[0], o->in[1], o->in[2], 1);
        DEBUG_disp_box_object(p, q, &blue, o->out[0], o->out[1], o->out[2], 1);
        break;
    }
    }
}

static inline void fill(CameraLwsAnimeData *out, int *anim, char *base, int a, int b, int frame, const Vector *ref, int unk50)
{
    V off;
    V t;

    {
        register float x REGPIN("$f0") = *(float *)(base + 0xBC);
        t.x = x;
    }
    {
        register float y REGPIN("$f1") = *(float *)(base + 0xC0);
        t.y = y;
    }
    {
        register float z REGPIN("$f0") = *(float *)(base + 0xC4);
        t.z = z;
    }
    t.w = 0;
    off = t;
    out->frame = frame;
    out->unk50 = unk50;
    {
        int v = *(int *)(anim[0x11] + 0x14);
        if (v == 1) out->id = 0; else out->id = 1;
    }
    func_000E74B8((char *)out, (int **)anim, a, b);
    if (out->id == 1)
        func_000E75F8(out, anim, ref);
    out->rot_speed = out->rot;
    func_000E7688(&out->pos_speed, &out->pos, base, (unsigned char *)out->frame, *(int *)(base + 0x3C), (Vector *)&off);
    func_000E7688(&out->target_speed, &out->target, base, (unsigned char *)out->unk50, *(int *)(base + 0x4C), (Vector *)&off);
}

static inline int isActive(CameraAnimation *e)
{
    return e->id != 0;
}

static inline int isSubType(void *a)
{
    if (((*(unsigned int *)((char *)a + 0x10) >> 3) & 7) == 1)
        return 1;
    return 0;
}

int get_blend_sub_camera_lws_animation(CameraLwsAnimeData *out, int a, int b, const Vector *ref)
{
    CameraLwsAnimeData d;
    int found;
    int i;

    initAnimeData(out);
    found = 0;
    for (i = 0; i < 10; i++) {
        CameraAnimation *e = &B_0015DBD0[i];
        char *base = (char *)e->id;
        if (isActive(e) == 1 && isSubType(base) == 1) {
            initAnimeData(&d);
            fill(&d, (int *)e, base, a, b, 0, ref, 0);
            vu0_add3(&out->rot, &out->rot, &d.rot);
            vu0_add3(&out->rot_speed, &out->rot_speed, &d.rot_speed);
            vu0_add3(&out->pos, &out->pos, &d.pos);
            vu0_add3(&out->pos_speed, &out->pos_speed, &d.pos_speed);
            vu0_add3(&out->target, &out->target, &d.target);
            vu0_add3(&out->target_speed, &out->target_speed, &d.target_speed);
            found = 1;
        }
    }
    return found;
}

static int boot_camera_lws_animation(AnimObj *anim, void *geo, void (*cb)(void *), void *arg, int ac, float frame)
{
    CameraAnimation *e;
    char *res;
    int isMain;
    int i;

    if (anim == 0)
        return -1;
    isMain = anim->type == 0;
    if (anim->type == 0 && func_000E7758(0))
        return -1;
    if ((anim->type ^ 2) == 0 && func_000E7758(2))
        return -1;
    if ((anim->type ^ 3) == 0 && func_000E7758(3))
        return -1;
    for (i = 0, e = B_0015DBD0; i < 10; i++, e++) {
        if (e->id == 0) {
            if (isMain == 1) D_00139F40 = isMain;
            res = initAnimationObjResource((char *)anim + 4);
            if (res != 0) {
                e->id = (int)anim;
                InitAnimationClassWithFrame(&e->animation, 0, frame);
                e->field44 = *(int *)(res + 0x20);
                CopyGeometryPointer(e->geometry, geo);
                e->geometryReference = 1;
                GetGeometryPointerPosition(&e->position, e->geometry);
                e->callbackActive = 1;
                e->callback = cb;
                e->callbackArg = arg;
                e->fieldAC = ac;
                e->fieldB0 = 0;
                e->fieldB4 = 0;
            }
            return i;
        }
    }
    return -1;
}

/* The mask goes through an empty asm so it stays in a register. */
static inline char *debugResourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int mask = 0x3FFFF;
    unsigned int offset;
    char *module;
    ASM_BARRIER_VOLATILE("" : "+r"(mask));
    offset = encoded & mask;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

void disp_camera_lws_animation_debug_info(void)
{
    Ctx ctx;
    Pair color;
    int i, off;
    float x, y;
    Pair *cp;

    x = (float)getDrawScreenWidth() * -0.16f;
    y = (float)getDrawScreenHeight() * 0.32f;
    iosDlPushLayer(0x18);
    iosInitKPrintfContext(&ctx, 0, 1, x, y, 1.0f, 0.6f, 0.6f, 1.0f);
    { register Ctx *c REGPIN("$4"); int n = func_000E77A8(); c = &ctx; kprintfContext(c, RO_00141E00, n, 10); }
    iosDlPopLayer();
    iosDlPushLayer(0x17);
    cp = &RO_00141DF0;
    for (off = 0, i = 9; i >= 0; i--, off += 0xC0) {
        DebugSlot *s = (DebugSlot *)((char *)B_0015DBD0 + off);
        DebugObj *o;
        func_000E6100((ShapeSlot *)s);
        o = s->obj;
        if ((o != 0) == 1 && debugResourceData(&o->ref) != 0) {
            float r = o->radius;
            float zz = 0.0f;
            ASM_BARRIER_VOLATILE("" : "+f"(zz) : : "memory");
            if (r > zz) {
            color = *cp;
            /* The int mode comes first here, as the Original loads it. */
            ((void (*)(void *, void *, void *, int, float, float, float))DEBUG_disp_sphere_object)(
                s->xform, IdentityQuaternion, &color, 1, o->radius, o->radius, o->radius);
            }
        }
    }
    iosDlPopLayer();
}

void constructor_camera_lws_anime_data(CameraLwsAnimeData *d)
{
    d->id = -1;
    d->frame = 0;
    d->next = -1;
    d->rot = ZeroVector;
    d->rot_speed = ZeroVector;
    d->pos = ZeroPoint;
    d->pos_speed = ZeroPoint;
    d->unk50 = 0;
    d->unk54 = -1;
    d->target = ZeroPoint;
    d->target_speed = ZeroPoint;
    d->unk80 = 0;
    d->unk84 = 0;
    d->unk88 = 0;
    d->scale = 1.0f;
}

int get_camera_lws_animation_param(int *arg0)
{
    return *arg0;
}

int is_camera_lws_animation_using(int *arg0)
{
    return *arg0 != 0;
}

int get_camera_lws_animation_data(CameraLwsAnimeData *out, int *anim, int a, int b, int frame, const Vector *ref, int unk50)
{
    char *base;
    V off;
    V t;
    int one;

    initAnimeData(out);
    base = (char *)anim[0];
    if (base != 0) {
        one = 1;
        {
            register float x REGPIN("$f0") = *(float *)(base + 0xBC);
            t.x = x;
        }
        {
            register float y REGPIN("$f1") = *(float *)(base + 0xC0);
            t.y = y;
        }
        {
            register float z REGPIN("$f0") = *(float *)(base + 0xC4);
            t.z = z;
        }
        t.w = 0;
        off = t;
        out->frame = frame;
        out->unk50 = unk50;
        out->id = *(int *)(anim[0x11] + 0x14) != one;
        func_000E74B8((char *)out, (int **)anim, a, b);
        if (out->id == one)
            func_000E75F8(out, anim, ref);
        out->rot_speed = out->rot;
        func_000E7688(&out->pos_speed, &out->pos, base, (unsigned char *)out->frame, *(int *)(base + 0x3C), (Vector *)&off);
        func_000E7688(&out->target_speed, &out->target, base, (unsigned char *)out->unk50, *(int *)(base + 0x4C), (Vector *)&off);
        return 1;
    }
    return 0;
}

int get_interest_type_camera_lws_animation_data(CameraLwsAnimeData *out, int *anim, int param)
{
    void *base = (void *)anim[0];
    initAnimeData(out);
    if (anim[0] != 0 && is_interest_type_camera_lws_animation(base) == 1) {
        out->unk50 = param;
        if (*(int *)(anim[0x11] + 0x14) == 1) {
#ifdef TARGET_PC
            {
                __builtin_trap(); /* break 0 */
            }
#else
            __asm__ __volatile__("break 0");
#endif
        }
        out->id = 1;
        func_000E75F8(out, anim, &ZeroPoint);
        func_000E7688(&out->target_speed, &out->target, base, (void *)out->unk50, *(int *)((char *)base + 0x4C), &ZeroPoint);
        return 1;
    }
    return 0;
}

int get_motion_data_camera_lws_animation(char *p)
{
    if (p == 0) {
        return 0;
    }
    return *(int *)(p + 0x44);
}

int get_animation_class_camera_lws_animation(int arg0)
{
    return arg0 + 4;
}

int get_boot_obj_camera_lws_animation(void *arg0)
{
    return (*(int *)((char *)(arg0) + 0xAC));
}

int is_loop_camera_lws_animation(void *arg0)
{
    return ((*(int *)((char *)(arg0) + 0x10)) & 7) != 0;
}

int is_main_type_camera_lws_animation(void *arg0)
{
    return (((unsigned int) (*(unsigned int *)((char *)(arg0) + 0x10)) >> 3) & 7) == 0;
}

int is_sub_type_camera_lws_animation(void *arg0)
{
    return (((unsigned int) (*(unsigned int *)((char *)(arg0) + 0x10)) >> 3) & 7) == 1;
}

int is_interest_type_camera_lws_animation(void *arg0)
{
    return (((unsigned int) (*(unsigned int *)((char *)(arg0) + 0x10)) >> 3) & 7) == 2;
}

int is_fixed_point_type_camera_lws_animation(void *arg0)
{
    return (((unsigned int) (*(unsigned int *)((char *)(arg0) + 0x10)) >> 3) & 7) == 3;
}

int is_main_type_camera_lws_animation_update(void)
{
    if (get_main_type_camera_lws_animation() == 0) {
        D_00139F40 = 0;
    }
    return D_00139F40;
}

void reset_main_type_camera_lws_animation_update_flag(void)
{
    D_00139F40 = 0;
}

static inline int paramCount(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? t[3] : 0;
}

static inline void *paramData(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (void *)t[4] : 0;
}

CameraLwsParam *get_camera_lws_animation_parameter_by_name(unsigned int *resource, const char *name)
{
    if (resource != 0) {
        CameraLwsParam *effect = paramData(resource);
        int i;
        for (i = 0; i < paramCount(resource); i++) {
            if (strcmp(effect[i].name, name) == 0)
                return &effect[i];
        }
    }
    return 0;
}

int is_same_camera_lws_animation(unsigned int i, int anim)
{
    if (i < 10 && anim != 0 && B_0015DBD0[i].id == anim)
        return 1;
    return 0;
}

void *get_main_type_camera_lws_animation(void)
{
    return func_000E7758(0);
}

void *get_interest_type_camera_lws_animation(void)
{
    return func_000E7758(2);
}

void *get_fixed_point_type_camera_lws_animation(void)
{
    return func_000E7758(3);
}

int boot_camera_lws_animation_by_script(void *anim)
{
    return boot_camera_lws_animation(anim, InitialGeometryPointer, 0, 0, 0, 0.0f);
}

int stop_camera_lws_animation_geometry_pointer_reference(unsigned int i)
{
    if (i < 10) {
        B_0015DC18[i].ref = 0;
        return 1;
    }
    return 0;
}

int stop_camera_lws_animation_callback(unsigned int i)
{
    if (i < 10) {
        B_0015DC70[i].ref = 0;
        return 1;
    }
    return 0;
}

static inline void resetCameraAnimation(CameraAnimation *entry)
{
    entry->id = 0;
    InitAnimationClass(&entry->animation, 0);
    entry->field44 = 0;
    entry->geometryReference = 0;
    CopyGeometryPointer(entry->geometry, InitialGeometryPointer);
    entry->position = ZeroPoint;
    entry->callbackActive = 0;
    entry->callback = 0;
    entry->callbackArg = 0;
    entry->fieldAC = 0;
    entry->fieldB0 = 0;
    entry->fieldB4 = 0;
}

static inline void stopCameraAnimation(CameraAnimation *entry)
{
    if (entry->callbackActive && entry->callback)
        entry->callback(entry->callbackArg);
    resetCameraAnimation(entry);
}

int end_camera_lws_animation(unsigned int index)
{
    if (index < 10) {
        stopCameraAnimation(&B_0015DBD0[index]);
        return 1;
    }
    return 0;
}

int end_camera_lws_animation_by_paramID(int id)
{
    int i;
    for (i = 0; i < 10; i++) {
        CameraAnimation *entry = &B_0015DBD0[i];
        if (entry->id == id) {
            stopCameraAnimation(entry);
            return 1;
        }
    }
    return 0;
}

void init_camera_lws_animation_manager(void)
{
    int i;
    for (i = 0; i < 10; i++)
        resetCameraAnimation(&B_0015DBD0[i]);
}

void doit_camera_lws_animation_manager(int arg0, int arg1, float time)
{
    int i;

    for (i = 0; i < 10; i++) {
        func_000E5CF8((CameraLwsAnime *)&B_0015DBD0[i], arg0, arg1, time);
    }
}

void add_camera_lws_animation_segment(void)
{
}

void free_camera_lws_animation_segment(CameraLwsSegment *seg)
{
    if (seg != 0) {
        int n = seg->count;
        CameraLwsAnimation *anim = seg->animations;

        if (n > 0) {
            CameraLwsAnimation *p = anim;
            int i = n;

            do {
                (void)end_camera_lws_animation_by_paramID((int)p);
                p++;
            } while (--i);
        }
    }
}

static float func_000E72E0(char *p, void *a, void *b)
{
    float rate = 30.0f;
    void *obj = 0;
    int k = *(int *)(p + 0xC);
    float fk = k;

    if (0.0f < fk) {
        rate = fk;
    } else if (k == -1) {
        obj = a;
    } else if (k == -2) {
        obj = b;
    }
    if (obj != 0) {
        rate = GetCharacterClassCurAnimationFrameRate(GetCharacterClass(obj));
        rate *= *(float *)((char *)GetCharacterClass(obj) + 0x524);
    }
    return rate;
}

static inline void *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

static void func_000E7388(EffectObj *obj, EffectDef *def, void *layout)
{
    void *data = resourceData(&def->ref);
    int active;

    if (!data)
        return;
    active = obj->active;
    if (active == 0) {
        float r = def->radius;

        if (r < 0.0f) {
            obj->active = 1;
            active = 1;
        } else if (layout) {
            LayoutClass *cls;
            int one;

            r = r * r;
            cls = (LayoutClass *)GetLayoutClass(layout);
            one = 1;
            if (vu0_distSq(obj->pos.f, cls->pos) <= r) {
                obj->active = 1;
                active = one;
            } else {
                active = obj->active;
            }
        }
    }
    if (active == 1)
        return fsEffectSetParam(data);
}

static inline int flagBit(int *p)
{
    return ((unsigned int *)p)[4] >> 11 & 1;
}

static void func_000E74B8(char *out, int **anim, int a, int b)
{
    char buf[0x60] __attribute__((aligned(16)));
    s128 quat;

    float scale;
    register char *o10 REGPIN("$17") = out + 0x10;

    {
        /* Pinned so the first call's argument copy fills the branch delay slot. */
        register int arg REGPIN("$5") = a;
        register int t REGPIN("$3") = (*anim)[0x17];

        if (t == 0)
            scale = func_000E5EA0(anim, (const Vector *)arg);
        else
            scale = func_000E5EA0(anim, (const Vector *)b);
    }
    GetAnimationClassObjectAnimation(buf, (float *)(anim + 1), (void *)anim[0x11], 0);
    *(int *)(out + 8) = *(int *)(buf + 0x40);
    quat = *(s128 *)(buf + 0x20);
    GetEulerYXZFromQuaternion(o10, &quat);
    *(s128 *)(out + 0x30) = *(s128 *)(buf + 0x10);
    if (scale != 1.0f) {
        vu0_mulBy3(o10, scale);
        vu0_mulBy3(out + 0x30, scale);
    }
    { register int w REGPIN("$2") = *(int *)(buf + 0x48);
    *(int *)(out + 0x80) = w; }
    { register int one REGPIN("$4") = 1; do { } while (0);
    if (flagBit(*anim) == one) {
        *(float *)(out + 0x84) = *(float *)(buf + 0x30);
        *(float *)(out + 0x88) = *(float *)(buf + 0x34);
    } else {
        *(float *)(out + 0x84) = *(float *)(buf + 0x34);
        *(float *)(out + 0x88) = *(float *)(buf + 0x30) / *(float *)(buf + 0x34);
    }
    }
    *(float *)(out + 0x8C) = *(float *)(buf + 0x38);
}

static void func_000E75F8(CameraLwsAnimeData *out, void *animation, const Vector *reference)
{
    AnimationSample sample;
    float scale = func_000E5EA0(animation, reference);
    (void)GetAnimationClassObjectAnimation(&sample, (float *)((char *)animation + 4),
        (void *)*(int *)((char *)animation + 0x44), 1);
    out->unk54 = sample.auxiliary;
    out->target = sample.position;
    if (scale != 1.0f)
        vu0_mulBy3(&out->target, scale);
}

static void func_000E7688(Vector *out, const Vector *input, void *parameter, unsigned char *object, int mode, const Vector *offset)
{
    *out = *input;
    if (!is_sub_type_camera_lws_animation(parameter)) {
        if (object)
            multiplyXYZ(out, (Vector *)(GetLayoutClass(object)->scale));
        if (mode == 1)
            addXYZ(out, offset);
    }
}

static int func_000E7728(char *p)
{
    if (*(void **)(p + 0x64) != 0 && 0.0f <= *(float *)(p + 0x68))
        return 1;
    return 0;
}

static void *func_000E7758(int mode)
{
    CameraAnimation *entry = B_0015DBD0;
    int i;
    for (i = 0; i < 10; i++, entry++) {
        if (entry->id != 0 && ((*(unsigned int *)((char *)entry->id + 0x10) >> 3) & 7) == mode)
            return entry;
    }
    return 0;
}

static int func_000E77A8(void)
{
    int count = 0;
    int i;
    for (i = 0; i < 10; i++) {
        if (B_0015DBD0[i].id != 0)
            count++;
    }
    return count;
}
