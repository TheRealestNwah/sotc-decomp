/* MANAGER DEBUG Source group: debug overlays, debug camera hooks and debug shape drawing.
 *
 *   DEBUG_get_cur_using_anb_file_name       base name of the character's current anb file
 *   DEBUG_disp_object_info                  status lines of a layout/character object
 *   DEBUG_disp_ray                          a ray as markers and lines
 *   DEBUG_disp_cylinder_object              a wire cylinder (lazily created GLU object)
 *   DEBUG_disp_collision_attribute_info     collision attribute bits, one field per line
 *   DEBUG_disp_center_collision_attribute_info  the same, centered in three lines
 *   doit_debug_utility                      per-frame update, toggles the debug camera lock
 *   disp_debug_utility                      draws the debug utility overlay while it's shown
 *   DEBUG_set_update_position_method_pointer  sets the debug position update hook
 *   DEBUG_is_locking_debug_camera           whether the debug camera is locked
 *   DEBUG_update_position                   runs the hook while locked, else copies the position
 *   DEBUG_get_2d_font_disp_position         screen-relative 2D font position
 *   DEBUG_get_2d_font_default_height_offset  default 2D font line height
 *   DEBUG_get_cntrl_mode_name               name of the character's control mode
 *   DEBUG_get_latest_motion_name            name of the character's latest motion
 *   DEBUG_get_base_name                     part of a path after the last '/'
 *   DEBUG_get_base_name_extention_cut       the same, extension cut off
 *   DEBUG_get_parent_layout_name            name of the parent layout object
 *   DEBUG_disp_region_object                dispatches to the sphere/cylinder/box drawers
 *   DEBUG_disp_sphere_object                a wire sphere (lazily created GLU object)
 *   DEBUG_disp_box_object                   a box
 *   DEBUG_disp_collision_attribute_info_extend  parent name, then the collision attributes
 *
 * Notes:
 * - String literals go to .rodata in order of first use. A static inline function's literals
 *   are emitted where it is defined, so the "unknown" (not-found) and "-----" defaults sit in
 *   small wrappers defined ahead of their users, which puts them where the Original has them.
 * - The collision name tables' strings are emitted in reverse entry order when each table is
 *   defined, between DEBUG_disp_object_info's strings and DEBUG_disp_collision_attribute_info's.
 * - DEBUG_disp_object_info inlines the control-mode and latest-motion name lookups. Floats go
 *   straight to the variadic kprintfContext, so gcc emits the fptodp conversions itself; the
 *   TotalFrame line is wrapped in do { } while (0), like a DPRINT-style macro, whose loop notes
 *   keep the next locate call's argument order.
 * - DEBUG_disp_region_object calls the cylinder drawer through disp_cylinder, defined ahead of
 *   DEBUG_disp_cylinder_object: a direct call to the already-defined cylinder body makes gcc fill
 *   the type == 2 test's delay slot with bne instead of the Original's bnel.
 * - The Original source file also holds func_00000038 and DEBUG_update_direction (ahead of this
 *   group: they share .data and the "%s" literal) and DEBUG_disp_collision_name (after it: it
 *   shares "%s" and "-----"). D_0012FDE0..D_0012FDEC stay extern until those join the file.
 */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
/* dst = a * b */
#define VU_MUL_MATRIX(dst, a, b) \
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)\n" \
                         "lqc2 vf15, 0x10(%1)\n" \
                         "lqc2 vf16, 0x20(%1)\n" \
                         "lqc2 vf17, 0x30(%1)\n" \
                         "lqc2 vf24, 0x0(%2)\n" \
                         "lqc2 vf25, 0x10(%2)\n" \
                         "lqc2 vf26, 0x20(%2)\n" \
                         "lqc2 vf27, 0x30(%2)\n" \
                         "vmulax.xyzw ACC, vf14, vf24x\n" \
                         "vmadday.xyzw ACC, vf15, vf24y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf24z\n" \
                         "vmaddw.xyzw vf24, vf17, vf24w\n" \
                         "vmulax.xyzw ACC, vf14, vf25x\n" \
                         "vmadday.xyzw ACC, vf15, vf25y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf25z\n" \
                         "vmaddw.xyzw vf25, vf17, vf25w\n" \
                         "vmulax.xyzw ACC, vf14, vf26x\n" \
                         "vmadday.xyzw ACC, vf15, vf26y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf26z\n" \
                         "vmaddw.xyzw vf26, vf17, vf26w\n" \
                         "vmulax.xyzw ACC, vf14, vf27x\n" \
                         "vmadday.xyzw ACC, vf15, vf27y\n" \
                         "vmaddaz.xyzw ACC, vf16, vf27z\n" \
                         "vmaddw.xyzw vf27, vf17, vf27w\n" \
                         "sqc2 vf24, 0x0(%0)\n" \
                         "sqc2 vf25, 0x10(%0)\n" \
                         "sqc2 vf26, 0x20(%0)\n" \
                         "sqc2 vf27, 0x30(%0)\n" \
                         : : "r"(dst), "r"(a), "r"(b) : "memory")

extern int DldSysUndefSymbol;
extern int _AnimObjDef;
extern void *rootPtn;
extern char UnitMatrix[];
extern unsigned char padManagerData[];
extern char *GetCharacterClass(void *);
extern char *GetLayoutClass(void *);
extern void *GetLayoutParentObj(void *);
extern void iosSetKPrintfLocateContext(void *, float, float);
extern void kprintfContext(void *, const char *, ...);
extern void kprintfContextCentering(void *, const char *, ...);
extern int GetCharacterClassCurAnimationTotalFrame(char *);
extern float GetCharacterClassCurAnimationCurFrame(char *);
extern const char *DebugGetAnimObjName(char *);
extern int DebugGetParentCharColAttr(long *, void *);
extern void glDrawLineStrip(s128 *, int, void *, float *, int);
extern void glDrawNull(float, s128 *, float *, int);
extern void *iosgluCreateObject(void *);
extern void iosgluAddLineCylinderObject(void *, float, float, int, int, float);
extern void iosgluAddSphereObject(void *, float, int, int, int);
extern void iosUnitMatrix(float *);
extern void iosScaleMatrix(float *, float, float, float);
extern void iosRotMatrixX(float *, float);
extern void iosRotMatrixY(float *, float);
extern void glDrawGLUObj(void *, float *, void *, void *);
extern void glDrawBox(float *, float *, float *);
extern int getDrawScreenHeight(void);
extern int getDrawScreenWidth(void);
extern void iosSPrintf(char *, const char *, ...);
extern void kColor(int, float, float, float, float);
extern void kPrintf(int, int, const char *, ...);
extern float YUnitVector[];
extern char *iosgluGetCameraContext(void);
extern void iosRotMatrixAxis(void *, void *, int, float);
extern int strlen(const char *);
extern char *strrchr(const char *, int);

static float D_0012FDE0 = 1.0f;
static int D_0012FDE4 = 0;
static float D_0012FDE8 = 0;
static int (*D_0012FDEC)(s128 *, s128 *) = 0;
static void *D_0012FDF0 = 0;
static void *D_0012FDF4 = 0;

char *DEBUG_get_base_name(char *s);
void DEBUG_disp_cylinder_object(float *pos, float *quat, void *color, void *mode, float axis, float radius, float height);
void DEBUG_disp_sphere_object(float *pos, float *quat, void *color, void *mode, float sx, float sy, float sz);
void DEBUG_disp_box_object(float *pos, float *quat, float *size, float *color);

static inline char *cntrl_mode_name(void *actor, char *def)
{
    char *c = GetCharacterClass(actor);
    if (c != 0)
        return *(char **)(*(char **)(c + 0x750) + 8);
    return def;
}

static inline char *latest_motion_name(void *actor, char *def)
{
    char *c = GetCharacterClass(actor);
    char **m;
    if (c == 0)
        goto no;
    m = *(char ***)(c + 0x578);
    if (m == 0)
        goto no;
    return *m;
no:
    return def;
}

/* "unknown" */
static inline char *cntrl_mode_name_or_unknown(void *actor)
{
    return cntrl_mode_name(actor, "\xCC\xA4\xC5\xD0\xCF\xBF");
}

static inline char *latest_motion_name_or_unknown(void *actor)
{
    return latest_motion_name(actor, "\xCC\xA4\xC5\xD0\xCF\xBF");
}

static inline int *dldObj(unsigned int *h)
{
    unsigned int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return (t != 0 && t != (int *)DldSysUndefSymbol) ? t : 0;
}

static inline void *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    unsigned int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    if (t != 0 && t != (int *)DldSysUndefSymbol)
        return (void *)(t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3]);
    return 0;
}

/* Debug overlay line: debug camera lock state and the 2P Start hint. */
static void func_00000038(void)
{
    int w;
    int h;
    float x;
    float y;

    w = -getDrawScreenWidth() * 0.5f;
    h = -getDrawScreenHeight() * 0.5f;
    y = h + getDrawScreenHeight() * 0.45f;
    {
    char str[] = "(2P\xA5\xB9\xA5\xBF\xA1\xBC\xA5\xC8)";
    char buf[128];
    if (D_0012FDE4 != 0) {
        x = w + getDrawScreenWidth() * 0.16f;
        iosSPrintf(buf, "\xA5\xC7\xA5\xD0\xA5\xC3\xA5\xB0\xA5\xAB\xA5\xE1\xA5\xE9\xA5\xED\xA5\xC3\xA5\xAF,\xA5\xC4\xA1\xBC\xA5\xEB\xB0\xDC\xC6\xB0\xB3\xAB\xBB\xCF%s", str);
    } else {
        x = w + getDrawScreenWidth() * 0.13f;
        iosSPrintf(buf, "\xA5\xC4\xA1\xBC\xA5\xEB\xB0\xDC\xC6\xB0\xBD\xAA\xCE\xBB,\xA5\xC7\xA5\xD0\xA5\xC3\xA5\xB0\xA5\xAB\xA5\xE1\xA5\xE9\xA5\xA2\xA5\xF3\xA5\xED\xA5\xC3\xA5\xAF%s", str);
    }
    kColor(0, 1.0f, 0.4f, 0.4f, 1.0f);
    kPrintf(x, y, "%s", buf);
    { register float r __asm__("$f12") = 1.0f; register float g __asm__("$f13") = r; register float b __asm__("$f14") = r; register float a __asm__("$f15") = r; kColor(0, r, g, b, a); }
    }
}

/* Debug camera direction update from the pad sticks: dead-zoned, squared and scaled stick values rotate the camera. */
static inline float sqrtF(float x)
{
    float r;
    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

#define deadzone(v, an, d) ((v < 0.0f ? -1.0f : 1.0f) * (((v < 0.0f ? -v : v) - d) * (an / (an - d))))

int DEBUG_update_direction(s128 *out, s128 *in, int pad2)
{
    float x;
    float y;
    float mag;
    float inv;
    float tx;
    float ty;
    float atx;
    float aty;
    float dy;
    float scale;
    unsigned char *p;
    char *cam;
    s128 axis0[1];
    s128 axis1[1];
    float mat[16] __attribute__((aligned(16)));
    float rot1[16] __attribute__((aligned(16)));
    float neg;
    s128 *axis0p;
    float dx;
    float rot2[16] __attribute__((aligned(16)));

    *out = *in;
    if (D_0012FDE4 != 0) {
    p = padManagerData;
    axis0p = axis0;
    if ((*(int *)p & 3) || (*(int *)(p + 0xF98) & 3)) {
        return 0;
    }
    if (pad2 != 0) {
        neg = p[0x57] / 127.5f - 1.0f;
        x = -neg;
        y = p[0x56] / 127.5f - 1.0f;
    } else {
        x = -(p[0xFEF] / 127.5f - 1.0f);
        y = p[0xFEE] / 127.5f - 1.0f;
    }
    if (y * y + x * x < 0.15999997f) {
        x = 0.0f;
        y = x;
    } else {
        mag = sqrtF(y * y + x * x);
        inv = 1.0f / mag;
        tx = x * inv;
        ty = y * inv;
        if (1.0f < mag) {
            y = ty;
            x = tx;
        } else {
            aty = ty < 0.0f ? -ty : ty;
            atx = tx < 0.0f ? -tx : tx;
            dy = aty * 0.4f;
            dx = atx * 0.4f;
            y = (y < 0.0f ? -y : y) < dy ? 0.0f : deadzone(y, aty, dy);
            x = (x < 0.0f ? -x : x) < dx ? 0.0f : deadzone(x, atx, dx);
        }
    }
    {float ys = y < 0.0f ? y * -y : y * y;
    register float xs __asm__("$f12"); if (x < 0.0f) { register float n __asm__("$f0") = -x; xs = x * n; } else xs = x * x;
    x = xs;
    if (ys == 0.0f && x == 0.0f) {
        return 0;
    }
    scale = D_0012FDE0 * 6.5f;
    x = x * scale;
    y = ys * scale;}
    cam = iosgluGetCameraContext() + 0x150;
    __asm__ __volatile__("lqc2 vf05, 0(%1)
"
                         "lqc2 vf06, 0(%2)
"
                         "vopmula.xyz ACC, vf05, vf06
"
                         "vopmsub.xyz vf07, vf06, vf05
"
                         "vsub.w vf07, vf07, vf07
"
                         "sqc2 vf07, 0(%0)
"
                         : : "r"(axis0), "r"(cam), "r"(YUnitVector) : "memory");
    cam = iosgluGetCameraContext() + 0x150;
    __asm__ __volatile__("lqc2 vf05, 0(%1)
"
                         "lqc2 vf06, 0(%2)
"
                         "vopmula.xyz ACC, vf05, vf06
"
                         "vopmsub.xyz vf07, vf06, vf05
"
                         "vsub.w vf07, vf07, vf07
"
                         "sqc2 vf07, 0(%0)
"
                         : : "r"(axis1), "r"(cam), "r"(axis0) : "memory");
    iosRotMatrixAxis(rot1, axis1, 0, y);
    iosRotMatrixAxis(rot2, axis0p, 0, x);
    __asm__ __volatile__("lqc2 vf14, 0x0(%1)
"
                         "lqc2 vf15, 0x10(%1)
"
                         "lqc2 vf16, 0x20(%1)
"
                         "lqc2 vf17, 0x30(%1)
"
                         "lqc2 vf24, 0x0(%2)
"
                         "lqc2 vf25, 0x10(%2)
"
                         "lqc2 vf26, 0x20(%2)
"
                         "lqc2 vf27, 0x30(%2)
"
                         "vmulax.xyzw ACC, vf14, vf24x
"
                         "vmadday.xyzw ACC, vf15, vf24y
"
                         "vmaddaz.xyzw ACC, vf16, vf24z
"
                         "vmaddw.xyzw vf24, vf17, vf24w
"
                         "vmulax.xyzw ACC, vf14, vf25x
"
                         "vmadday.xyzw ACC, vf15, vf25y
"
                         "vmaddaz.xyzw ACC, vf16, vf25z
"
                         "vmaddw.xyzw vf25, vf17, vf25w
"
                         "vmulax.xyzw ACC, vf14, vf26x
"
                         "vmadday.xyzw ACC, vf15, vf26y
"
                         "vmaddaz.xyzw ACC, vf16, vf26z
"
                         "vmaddw.xyzw vf26, vf17, vf26w
"
                         "vmulax.xyzw ACC, vf14, vf27x
"
                         "vmadday.xyzw ACC, vf15, vf27y
"
                         "vmaddaz.xyzw ACC, vf16, vf27z
"
                         "vmaddw.xyzw vf27, vf17, vf27w
"
                         "sqc2 vf24, 0x0(%0)
"
                         "sqc2 vf25, 0x10(%0)
"
                         "sqc2 vf26, 0x20(%0)
"
                         "sqc2 vf27, 0x30(%0)
"
                         : : "r"(mat), "r"(rot2), "r"(rot1) : "memory");
    __asm__ __volatile__("lqc2 vf8, 0x0(%2)
"
                         "lqc2 vf14, 0x0(%1)
"
                         "lqc2 vf15, 0x10(%1)
"
                         "lqc2 vf16, 0x20(%1)
"
                         "lqc2 vf17, 0x30(%1)
"
                         "vmulax.xyzw ACC, vf14, vf8x
"
                         "vmadday.xyzw ACC, vf15, vf8y
"
                         "vmaddaz.xyzw ACC, vf16, vf8z
"
                         "vmaddw.xyzw vf10, vf17, vf8w
"
                         "sqc2 vf10, 0x0(%0)
"
                         : : "r"(out), "r"(mat), "r"(in) : "memory");
    return 1;
    }
    return 0;
}

char *DEBUG_get_cur_using_anb_file_name(void *chr, char *dflt)
{
    if (chr != 0) {
        char *cls = GetCharacterClass(chr);
        if (cls != 0) {
            char **pp = (char **)(cls + 0x1C0);
            if (pp == 0) return 0;
            if (*pp == 0) return 0;
            if ((int *)dldObj((unsigned int *)(*pp + 0x50))[2] == &_AnimObjDef)
                return DEBUG_get_base_name(*(char **)dldElem((unsigned int *)(*pp + 0x50)));
            return dflt;
        }
    }
    return 0;
}

float DEBUG_disp_object_info(void *obj, void *ctx, float x, float y, float dy)
{
    char *layout;
    char *chara;
    float *pos;
    char *e;
    int n;
    int shown;
    int i;

    if (obj != 0 && (layout = GetLayoutClass(obj)) != 0) {
        chara = GetCharacterClass(obj);
        iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "%s", *(int *)(layout + 0x130)); y += dy;
        iosSetKPrintfLocateContext(ctx, x, y); pos = *(float **)(layout + 0x134); kprintfContext(ctx, "\xB0\xCC\xC3\xD6 %.1f %.1f %.1f", pos[0], pos[1], pos[2]); y += dy;
        if (chara != 0) {
            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "\xC0\xA9\xB8\xE6\xA5\xE2\xA5\xC9 %s", cntrl_mode_name_or_unknown(obj)); y += dy;
            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "\xC6\xB0\xA4\xAD %s", latest_motion_name_or_unknown(obj)); y += dy;
            shown = 0;
            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "anb %s", DEBUG_get_cur_using_anb_file_name(obj, "\xA4\xBF\xA4\xAF\xA4\xB5\xA4\xF3")); y += dy;
            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "\xCA\xE4\xA5\xD5\xA5\xEC\xBF\xF4 %3d", (int)*(float *)(chara + 0x720)); y += dy;
            do { iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "\xC1\xED\xA5\xD5\xA5\xEC\xBF\xF4 %3d", GetCharacterClassCurAnimationTotalFrame(chara)); y += dy; } while (0);
            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "\xB8\xBD\xA5\xD5\xA5\xEC\xBF\xF4 %.2f", GetCharacterClassCurAnimationCurFrame(chara)); y += dy;
            n = *(int *)(chara + 0x3FC);
            e = *(char **)(chara + 0x30C);
            x -= 100.0f;
            if (n > 0) {
                i = n;
                do {
                    if (*(int *)(e + 0x44) != -2) {
                        char **pp = (char **)(e + 4);
                        if (shown == 0) {
                            iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "              \xB2\xC3\xBB\xBB\xA5\xE2\xA1\xBC\xA5\xB7\xA5\xE7\xA5\xF3"); y += dy;
                        }
                        iosSetKPrintfLocateContext(ctx, x, y);
                        shown++;
                        kprintfContext(ctx, "%42s", DebugGetAnimObjName(*pp + 0x50));
                        y += dy;
                    }
                    i--;
                    e += 0x80;
                } while (i != 0);
            }
            if (shown == 0) {
                iosSetKPrintfLocateContext(ctx, x, y); kprintfContext(ctx, "              \xB2\xC3\xBB\xBB\xA5\xE2\xA1\xBC\xA5\xB7\xA5\xE7\xA5\xF3 \xA4\xCA\xA4\xB7"); y += dy;
            }
        }
    }
    return y;
}

void DEBUG_disp_ray(s128 *a, s128 *b, int mode, s128 *c, float alpha, int t0)
{
    s128 pts[2];
    float c0[4] = { 1.0f, 0.2f, 0.2f, alpha };
    float c1[4] = { 0.2f, 0.2f, 1.0f, alpha };
    if (mode != 0) {
        float c2[4] = { 1.0f, 1.0f, 0.2f, alpha };
        float z[4] = { 0.0f, 0.0f, 0.0f, alpha };
        float c3[4] = { 0.2f, 1.0f, 1.0f, alpha };
        pts[0] = *a;
        pts[1] = *c;
        glDrawLineStrip(pts, 2, UnitMatrix, c2, t0);
        pts[0] = *c;
        pts[1] = *b;
        glDrawLineStrip(pts, 2, UnitMatrix, z, t0);
        glDrawNull(1.0f, c, c3, t0);
    } else {
        float c4[4] = { 0.2f, 1.0f, 0.2f, alpha };
        pts[0] = *a;
        pts[1] = *b;
        glDrawLineStrip(pts, 2, UnitMatrix, c4, t0);
    }
    glDrawNull(1.0f, a, c0, t0);
    glDrawNull(1.0f, b, c1, t0);
}

static inline void disp_cylinder(float *pos, float *quat, void *color, void *mode, float x, float y, float z)
{
    DEBUG_disp_cylinder_object(pos, quat, color, mode, x, y, z);
}

void DEBUG_disp_cylinder_object(float *pos, float *quat, void *color, void *mode, float axis, float radius, float height)
{
    Vec4 matrix[4];
    Vec4 offset[4];
    Vec4 scale[4];
    Vec4 rotation[4];
    Vec4 placement[4];
    float *out;
    if (D_0012FDF4 == 0) {
        D_0012FDF4 = iosgluCreateObject(&rootPtn);
        iosgluAddLineCylinderObject(D_0012FDF4, 1.0f, 1.0f, 10, 10, 2.0f);
    }
    iosUnitMatrix(offset[0].f);
    offset[3].f[2] = -1.0f;
    iosScaleMatrix(scale[0].f, radius, radius, height);
    if (axis <= 1.0f) {
        iosRotMatrixY(rotation[0].f, 1.5707963f);
    } else if (axis <= 2.0f) {
        iosRotMatrixX(rotation[0].f, 1.5707963f);
    } else if (axis <= 3.0f) {
        iosUnitMatrix(rotation[0].f);
    }
    out = placement[0].f;
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        ".set reorder\n"
        : : "r"(quat), "r"(out));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
    VU_MUL_MATRIX(matrix, scale, offset);
    VU_MUL_MATRIX(matrix, rotation, matrix);
    VU_MUL_MATRIX(matrix, placement, matrix);
    glDrawGLUObj(D_0012FDF4, matrix[0].f, color, mode);
}

static char *D_0012FDF8[60] = {
    "NOTHING",
    "HEAD1",
    "HEAD2",
    "EYE",
    "EAR",
    "MOUTH",
    "SHOULDER_R1",
    "SHOULDER_R2",
    "SHOULDER_L1",
    "SHOULDER_L2",
    "ARM_R1",
    "ARM_R2",
    "ARM_L1",
    "ARM_L2",
    "THIGH_R1",
    "THIGH_R2",
    "THIGH_L1",
    "THIGH_L2",
    "LEG_R1",
    "LEG_R2",
    "LEG_L1",
    "LEG_L2",
    "BREAST_R",
    "BREAST_L",
    "BELLY_R",
    "BELLY_L",
    "BACK_R1",
    "BACK_R2",
    "BACK_L1",
    "BACK_L2",
    "HIP1",
    "HIP2",
    "TALE_R1",
    "TALE_R2",
    "TALE_L1",
    "TALE_L2",
    "SUNE_R1",
    "SUNE_R2",
    "SUNE_L1",
    "SUNE_L2",
    "ELBOW_R1",
    "ELBOW_R2",
    "ELBOW_L1",
    "ELBOW_L2",
    "NECK_R1",
    "NECK_R2",
    "NECK_L1",
    "NECK_L2",
    "KNEE_R1",
    "KNEE_R2",
    "KNEE_L1",
    "KNEE_L2",
    "FOOT_R1",
    "FOOT_R2",
    "FOOT_L1",
    "FOOT_L2",
    "CHEEK_R1",
    "CHEEK_R2",
    "CHEEK_L1",
    "CHEEK_L2",
};
static char *D_0012FEE8[32] = {
    "NOTHING",
    "STONE",
    "GRASS",
    "METAL",
    "ROCK",
    "GRAVEL",
    "SOIL",
    "WOOD",
    "SAND",
    "WATER8_BOTTOM",
    "LEAF",
    "SKIN",
    "FUR",
    "BONE",
    "SWAMP",
    "WATER_LOW",
    "GRASS_LONG",
    "WATER1_TOP",
    "WATER1_BOTTOM",
    "WATER2_TOP",
    "WATER2_BOTTOM",
    "WATER3_TOP",
    "WATER3_BOTTOM",
    "WATER4_TOP",
    "WATER4_BOTTOM",
    "WATER5_TOP",
    "WATER5_BOTTOM",
    "WATER6_TOP",
    "WATER6_BOTTOM",
    "WATER7_TOP",
    "WATER7_BOTTOM",
    "WATER8_TOP",
};
static char *D_0012FF68[32] = {
    "ACT_NOTHING",
    "ACT_HORSE_JUMP",
    "ACT_HORSE_SPEED_LOW",
    "ACT_HORSE_SPEED_MID",
    "ACT_HORSE_SPEED_HIGH",
    "ACT_ONEHAND_EDGE",
    "ACT_EDGE_NO_HANG",
    "ACT_HORSE_R",
    "ACT_HORSE_L",
    "ACT_THRU_BY_ROLLING",
    "ACT_AIRRESIST_MOVE",
    "ACT_BOSS_DEAD_BODY",
    "ACT_GRIP_WALL",
    "ACT_JUMP_WALL",
    "ACT_ANIMAL_MOVE",
    "ACT_BIRD_MOVE",
    "ACT_HORSE_NON_STOP",
    "ACT_EDGE_JUMP",
    "ACT_NO_REACTION_WALL",
    "ACT_NO_JUMP_FLOOR",
    "ACT_PRAY",
    "ACT_ABSOLUTE_SLIP",
    "ACT_ABSOLUTE_SLIP2",
    "ACT_BOUND_DEATH",
    "ACT_DEATH_WATER",
    "ACT_FALL_WALL",
    "ACT_FLY_WALL",
    "ACT_BIRD_WALL",
    "ACT_HORSE_ABSOLUTE_SLIP",
    "ACT_DOUBLEHAND_EDGE",
    "ACT_HORSE_STANDBY_OFF",
    "ACT_HORSE_STANDBY_ON",
};
static char *D_0012FFE8[42] = {
    "NOTHING",
    "CAM_LARGE_HILL",
    "CAM_MIDDLE_HILL",
    "CAM_SMALL_HILL",
    "CAM_WIDE_CAVE",
    "CAM_MIDDLE_CAVE",
    "CAM_NARROW_CAVE",
    "CAM_HIGH_EDGE",
    "CAM_MIDDLE_EDGE",
    "CAM_LOW_EDGE",
    "CAM_HIGH_UP_SLOPE",
    "CAM_MIDDLE_UP_SLOPE",
    "CAM_LOW_UP_SLOPE",
    "CAM_HIGH_DOWN_SLOPE",
    "CAM_MIDDLE_DOWN_SLOPE",
    "CAM_LOW_DOWN_SLOPE",
    "CAM_TIGHT_PLACE",
    "CAM_LARGE_MIZO",
    "CAM_MIDDLE_MIZO",
    "CAM_SMALL_MIZO",
    "CAM_BRIDGE",
    "CAM_UN_SLOPE",
    "CAM_SPL_HILL",
    "CAM_ALL_LARGE_HILL",
    "CAM_ALL_MIDDLE_HILL",
    "CAM_ALL_SMALL_HILL",
    "CAM_ALL_HIGH_EDGE",
    "CAM_ALL_MIDDLE_EDGE",
    "CAM_ALL_LOW_EDGE",
    "CAM_ALL_SPL_HILL",
    "CAM_ALL_MH_NO_LOOKDOWN",
    "CAM_NORMAL",
    "CAM_SMALLEST_HILL",
    "CAM_LOOK_UP_LONG",
    "CAM_LOOK_UP_MIDDLE",
    "CAM_LOOK_UP_SHORT",
    "CAM_LOOK_DOWN1_LONG",
    "CAM_LOOK_DOWN1_MIDDLE",
    "CAM_LOOK_DOWN1_SHORT",
    "CAM_LOOK_DOWN1_LONG",
    "CAM_LOOK_DOWN2_MIDDLE",
    "CAM_LOOK_DOWN2_SHORT",
};
static char *D_00130090[12] = {
    "NOTHING",
    "RAY_THROUGH",
    "LEAVE",
    "NO_NEAR_UP",
    "NO_EDGE_CAM_UP",
    "LOCAL_VS_OFST",
    "NO_NEAR_EDGE_UP",
    "ABSOLUTE_WIND_FLOAT",
    "CAMERA_ONLY_THROUGH",
    "HORSE_LOOK_AT_OFST_DEC",
    "DELAY_EDGE_CAM_UP",
    "LOOK_AT_OFST_CUT",
};
static char *D_001300C0[32] = {
    "ETC_NOTHING",
    "ETC_MIZO",
    "ETC_EXPLODE_THROUGH",
    "ETC_ANIMAL_NOT_ENTER",
    "ETC_HORSE_ONLY_STOP",
    "ETC_CAMERA_ONLY_STOP",
    "ETC_HORSE_AT",
    "ETC_ARROW_THROUGH",
    "ETC_TIME_ATTACK_QUIT",
    "ETC_EDGEPOINT_ONLY_COL",
    "ETC_HORSE_AT2",
    "ETC_ARROW_NO_DAMAGE",
    "ETC_BOSS_ATTACK_WALL",
    "ETC_HORSE_REACTION_WALL",
    "ETC_PLAYER_ATTACK_FAIL2",
    "ETC_VR_WALL",
    "ETC_IK_AND_EFF_THROUGH",
    "ETC_DEMO_START",
    "ETC_DEMO_STANDBY",
    "ETC_DEMO_CANSEL",
    "ETC_DANGER_FLOOR",
    "ETC_HELL_DANGER_WALL",
    "ETC_EDGE_ABSOLUTE_GRIP",
    "ETC_HORSE_STOP_PAS_THROUGH",
    "ETC_BOSS_STATUE",
    "ETC_HANDSLIP",
    "ETC_SE_COL_IGNORE",
    "ETC_TRIG_1",
    "ETC_TRIG_2",
    "ETC_TRIG_3",
    "ETC_TRIG_4",
    "ETC_TRIG_5",
};
static char *D_00130140[128] = {
    "NOTHING",
    "0",
    "1",
    "2",
    "3",
    "4",
    "5",
    "6",
    "7",
    "8",
    "9",
    "10",
    "11",
    "12",
    "13",
    "14",
    "15",
    "16",
    "17",
    "18",
    "19",
    "20",
    "21",
    "22",
    "23",
    "24",
    "25",
    "26",
    "27",
    "28",
    "29",
    "30",
    "31",
    "32",
    "33",
    "34",
    "35",
    "36",
    "37",
    "38",
    "39",
    "40",
    "41",
    "42",
    "43",
    "44",
    "45",
    "46",
    "47",
    "48",
    "49",
    "50",
    "51",
    "52",
    "53",
    "54",
    "55",
    "56",
    "57",
    "58",
    "59",
    "60",
    "61",
    "62",
    "63",
    "64",
    "SPL_HORSE_RUN_STOP",
    "SPL_HORSE_NEAR_EVENT_NO",
    "SPL_END_PLAYABLE_EDGE",
    "SPL_ABSOLUTE_SLIP",
    "SPL_DANGER_FLOOR",
    "SPL_ABSOLUTE_SWORD_LIGHT_HIT",
    "SWORD_HIT_ONLY",
    "SPL_BGM_ORIENT",
    "SPL_SWORD_THROUGH",
    "SPL_GERDEN",
    "SPL_GERDEN_OUT_LOAD_F1_5",
    "SPL_GERDEN_LOAD_F1_5",
    "SPL_GERDEN_LOAD_F2",
    "SPL_EDGE_NO_HANG",
    "SPL_NOT_USE79",
    "SPL_NOT_USE80",
    "SPL_NOT_USE81",
    "SPL_NOT_USE82",
    "SPL_NOT_USE83",
    "SPL_NOT_USE84",
    "SPL_NOT_USE85",
    "SPL_NOT_USE86",
    "SPL_NOT_USE87",
    "SPL_NOT_USE88",
    "SPL_NOT_USE89",
    "SPL_NOT_USE90",
    "SPL_NOT_USE91",
    "SPL_NOT_USE92",
    "SPL_NOT_USE93",
    "SPL_NOT_USE94",
    "SPL_NOT_USE95",
    "SPL_NOT_USE96",
    "SPL_NOT_USE97",
    "SPL_NOT_USE98",
    "SPL_NOT_USE99",
    "SPL_NOT_USE100",
    "SPL_NOT_USE101",
    "SPL_NOT_USE102",
    "SPL_NOT_USE103",
    "SPL_NOT_USE104",
    "SPL_NOT_USE105",
    "SPL_NOT_USE106",
    "SPL_NOT_USE107",
    "SPL_NOT_USE108",
    "SPL_NOT_USE109",
    "SPL_NOT_USE110",
    "SPL_NOT_USE111",
    "SPL_NOT_USE112",
    "SPL_NOT_USE113",
    "SPL_NOT_USE114",
    "SPL_NOT_USE115",
    "SPL_NOT_USE116",
    "SPL_NOT_USE117",
    "SPL_NOT_USE118",
    "SPL_NOT_USE119",
    "SPL_NOT_USE120",
    "SPL_NOT_USE121",
    "SPL_NOT_USE122",
    "SPL_NOT_USE123",
    "SPL_NOT_USE124",
    "SPL_NOT_USE125",
    "SPL_NOT_USE126",
};

float DEBUG_disp_collision_attribute_info(unsigned long a, void *ctx, float x, float y, float h)
{
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "BOSS   : %d  SLIP   : %d", a & 1, (a & 2) >> 1);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "GRIP   : %d  DAMAGE : %d", (a & 4) >> 2, (a & 8) >> 3);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "CAMERA : %d  EVENT  : %d", (a >> 15) & 0x3F, (a >> 21) & 0xF);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "PATH   : %d", (a & 0x2000000000000000UL) >> 61);
    y += h;
    y += h * 0.3f;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "PARTS  : %s", D_0012FDF8[(int)((a & 0x3F0) >> 4)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "MATERI : %s", D_0012FEE8[(int)((a & 0x7C00) >> 10)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "ACTION : %s", D_0012FF68[(int)((a >> 26) & 0x1F)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "ETC    : %s", D_001300C0[(int)((a & 0xF80000000UL) >> 31)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "CAM_PLACE : %s", D_0012FFE8[(int)((a & 0x3F000000000UL) >> 36)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "CAM_OPT   : %s", D_00130090[(int)((a & 0x3C0000000000UL) >> 42)]);
    y += h;
    iosSetKPrintfLocateContext(ctx, x, y);
    kprintfContext(ctx, "DP        : %s", D_00130140[(int)((a >> 47) & 0x7F)]);
    return y + h;
}

static inline const char *parent_layout_name(void *obj, const char *def)
{
    void *parent = GetLayoutParentObj(GetLayoutClass(obj));
    if (parent == 0)
        return def;
    return *(const char **)(GetLayoutClass(parent) + 0x130);
}

static inline const char *parent_layout_name_or_dashes(void *obj)
{
    return parent_layout_name(obj, "-----");
}

void DEBUG_disp_center_collision_attribute_info(unsigned long a, void *ctx)
{
    kprintfContextCentering(ctx, "BOSS:%d SLIP:%d GRIP:%d EVENT:%d DAMAGE %d PATH:%d \n", a & 1, (a & 2) >> 1, (a & 4) >> 2, (a >> 21) & 0xF, (a & 8) >> 3,
                            (a & 0x2000000000000000UL) >> 61);
    kprintfContextCentering(ctx, "PARTS:%s MATERIAL:%s ACTION:%s ETC:%s DP:%s \n", D_0012FDF8[(int)((a & 0x3F0) >> 4)], D_0012FEE8[(int)((a & 0x7C00) >> 10)],
                            D_0012FF68[(int)((a >> 26) & 0x1F)], D_001300C0[(int)((a & 0xF80000000UL) >> 31)],
                            D_00130140[(int)((a >> 47) & 0x7F)]);
    kprintfContextCentering(ctx, "CAMERA %d CAM_PLACE:%s CAM_OPT:%s\n", (a >> 15) & 0x3F, D_0012FFE8[(int)((a & 0x3F000000000UL) >> 36)],
                            D_00130090[(int)((a & 0x3C0000000000UL) >> 42)]);
}

void doit_debug_utility(float fparg0)
{
    D_0012FDE0 = fparg0;
    if ((*(int *)((char *)(padManagerData) + 0xFA0)) & 0x800) {
        D_0012FDE8 = 2.0f;
        D_0012FDE4 = D_0012FDE4 == 0;
        return;
    }
    D_0012FDE8 -= fparg0;
}

void disp_debug_utility(void)
{
    if (D_0012FDE8 > 0.0f) {
        func_00000038();
    }
}

void DEBUG_set_update_position_method_pointer(int (*arg0)(s128 *, s128 *))
{
    D_0012FDEC = arg0;
}

int DEBUG_is_locking_debug_camera(void)
{
    return D_0012FDE4;
}

int DEBUG_update_position(s128 *out, s128 *in)
{
    if (D_0012FDE4 != 0 && D_0012FDEC != 0)
        return D_0012FDEC(out, in);
    *out = *in;
    return 0;
}

void DEBUG_get_2d_font_disp_position(float *arg0, float *arg1, float fparg0, float fparg1) {
    int temp_s0;
    int temp_s0_2;

    temp_s0 = getDrawScreenWidth();
    *arg0 = ((float) -temp_s0 * 0.5f) + ((float) getDrawScreenWidth() * fparg0);
    temp_s0_2 = getDrawScreenHeight();
    *arg1 = ((float) -temp_s0_2 * 0.5f) + ((float) getDrawScreenHeight() * fparg1);
}

float DEBUG_get_2d_font_default_height_offset(void)
{
    return (float) getDrawScreenHeight() * 0.04f;
}

char *DEBUG_get_cntrl_mode_name(void *actor, char *def)
{
    char *c = GetCharacterClass(actor);
    if (c != 0)
        return *(char **)(*(char **)(c + 0x750) + 8);
    return def;
}

char *DEBUG_get_latest_motion_name(void *actor, char *def)
{
    char *c = GetCharacterClass(actor);
    char **m;
    if (c == 0)
        goto no;
    m = *(char ***)(c + 0x578);
    if (m == 0)
        goto no;
    return *m;
no:
    return def;
}

char *DEBUG_get_base_name(char *s)
{
    int i;
    for (i = strlen(s) - 2; i != -1; i--) {
        if (s[i] == '/')
            return s + i + 1;
    }
    return s;
}

char *DEBUG_get_base_name_extention_cut(char *path)
{
    char *extension = strrchr(path, '.');
    int index;
    if (extension)
        *extension = 0;
    for (index = strlen(path) - 2; index != -1; index--) {
        if (path[index] == '/')
            return path + index + 1;
    }
    return path;
}

char *DEBUG_get_parent_layout_name(void *actor, char *def)
{
    void *p = GetLayoutParentObj(GetLayoutClass(actor));
    if (p == 0)
        return def;
    return *(char **)((char *)GetLayoutClass(p) + 0x130);
}

void DEBUG_disp_region_object(int type, float *pos, float *quat, void *color, void *mode, float x, float y, float z)
{
    if (type == 0) {
        DEBUG_disp_sphere_object(pos, quat, color, mode, x, x, x);
    } else if (type == 1) {
        DEBUG_disp_sphere_object(pos, quat, color, mode, x, y, z);
    } else if (type == 2) {
        disp_cylinder(pos, quat, color, mode, x, y, z);
    } else if (type == 3) {
        DEBUG_disp_box_object(pos, quat, color, mode);
    }
}

void DEBUG_disp_sphere_object(float *pos, float *quat, void *color, void *mode, float sx, float sy, float sz)
{
    Vec4 matrix[4];
    Vec4 scale[4];
    float *out;
    if (D_0012FDF0 == 0) {
        D_0012FDF0 = iosgluCreateObject(&rootPtn);
        iosgluAddSphereObject(D_0012FDF0, 1.0f, 10, 10, 0);
    }
    iosScaleMatrix(scale[0].f, sx, sy, sz);
    out = matrix[0].f;
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        ".set reorder\n"
        : : "r"(quat), "r"(out));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
    VU_MUL_MATRIX(matrix, matrix, scale);
    glDrawGLUObj(D_0012FDF0, matrix[0].f, color, mode);
}

void DEBUG_disp_box_object(float *pos, float *quat, float *size, float *color)
{
    Vec4 matrix[4];
    float *out = matrix[0].f;
    __asm__ __volatile__(".set noreorder\n"
        "vaddw.xyz vf12, vf0, vf0w\n"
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
        ".set reorder\n"
        : : "r"(quat), "r"(out));
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmove.w vf4, vf0\n"
                         "sqc2 vf4, 0x30(%0)\n"
                         : : "r"(out), "r"(pos) : "memory");
    glDrawBox(matrix[0].f, size, color);
}

float DEBUG_disp_collision_attribute_info_extend(void *obj, void *ctx, float x, float y, float lineHeight)
{
    long attr = 0;

    if (DebugGetParentCharColAttr(&attr, obj) == 1) {
        iosSetKPrintfLocateContext(ctx, x, y);
        kprintfContext(ctx, "%s", parent_layout_name_or_dashes(obj));
        y = DEBUG_disp_collision_attribute_info(attr, ctx, x, y + lineHeight * 1.2f, lineHeight);
    }
    return y;
}

float DEBUG_disp_collision_name(void *obj, void *ctx, float x, float y, float lineHeight)
{
    long attr = 0;

    if (DebugGetParentCharColAttr(&attr, obj) == 1) {
        iosSetKPrintfLocateContext(ctx, x, y);
        kprintfContext(ctx, "%s", parent_layout_name_or_dashes(obj));
        y += lineHeight * 1.2f;
    }
    return y;
}
