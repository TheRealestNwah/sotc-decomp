/* get_base_default_direction: Parked attempt, 86 diffs, same size. The archived draft (278) compiled 17 words long; pinning obj to $5 (sweep), where it is passed to the lookup calls, brings it to full length. Remaining: register allocation and scheduling. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern int get_place_status_camera_place_status(void *);
extern int GetSkeletonFocusNode(int);
extern int GAMEUTIL_get_node_quaternion_posi_by_id_extend(Vec4 *, Vec4 *, void *, int, int, int);
extern void *GetCharacterClass(void *);
extern void GetCharacterClassControlFrontDirection(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionX(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionY(Vec4 *, void *);
extern void GAMEUTIL_get_local_directionZ(Vec4 *, void *);
extern void nico_playerSightOnDirection(Vec4 *, void *);
extern void GAMEUTIL_get_local_quaternion(Vec4 *, void *);
extern void iosGetInverseVectorXYZ(Vec4 *, Vec4 *);
extern void GAMEUTIL_get_yaw_pitch_by_direction(float *, float *, Vec4 *);
extern float GAMEUTIL_get_dist_ratio(float, float, float);
extern int GAMEUTIL_check_and_get_normalize_vector(Vec4 *, int, Vec4 *);
extern float GAMEUTIL_get_yaw_by_direction(Vec4 *);
extern void GAMEUTIL_get_direction_by_yaw_pitch(Vec4 *, float, float);
extern void *func_000D6FF0(int, char *);
extern int func_000D6A98(Vec4 *, int, int, char *);

static inline void vscale(Vec4 *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vadd(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void vsub(Vec4 *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

static inline void quatAxisZ(Vec4 *out, Vec4 *q)
{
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
                         : : "r"(out), "r"(q) : "memory");
}

static inline void quatAxisY(Vec4 *out, Vec4 *q)
{
    __asm__ __volatile__("lqc2 vf4, 0x0(%1)\n"
                         "vmul.xyzw vf5, vf4, vf4\n"
                         "vmr32.xyzw vf6, vf4\n"
                         "vmul.xyzw vf7, vf6, vf4\n"
                         "vaddy.z vf6, vf0, vf7y\n"
                         "vsubw.z vf6, vf6, vf7w\n"
                         "vsubx.y vf6, vf0, vf5x\n"
                         "vsubz.y vf6, vf6, vf5z\n"
                         "vaddz.x vf6, vf7, vf7z\n"
                         "vsub.w vf6, vf0, vf0\n"
                         "vadd.w vf5, vf0, vf0\n"
                         "vmulw.xyz vf6, vf6, vf5w\n"
                         "vaddw.y vf6, vf6, vf0w\n"
                         "sqc2 vf6, 0x0(%0)\n"
                         : : "r"(out), "r"(q) : "memory");
}

int get_base_default_direction(Vec4 *out, int *r1, void *u2, void *u3, int *r4, void *u5, void *u6, char *prm, char *cam)
{
    struct {
        Vec4 q;
        Vec4 y;
        Vec4 z;
        Vec4 t;
        Vec4 u;
        float yaw;
        float pitch;
    } L __attribute__((aligned(16)));
    int ret = 0;
    int mode = *(int *)(prm + 0x8C);
    int id = *(int *)(prm + 0x90);
    int skel = *(int *)(prm + 0x98);
    int id2 = *(int *)(prm + 0x9C);
    int skel2 = *(int *)(prm + 0xA4);
    register void * obj asm("$5");
    char *p;
    float f;
    float p0;
    int r;
    int r2;

    if (r1)
        *r1 = 0;
    if (r4)
        *r4 = 0;
    if (mode == 1) {
        p = cam + 0x1440;
        if (get_place_status_camera_place_status(cam + 0x1270) == 2)
            p = cam + 0x13C0;
        if (*(int *)(p + 8)) {
            vscale(out, p + 0x20, -1.0f);
            out->f[3] = 0.0f;
            ret = 1;
        }
    } else if (mode == 2) {
        obj = func_000D6FF0(id, cam);
        if (GAMEUTIL_get_node_quaternion_posi_by_id_extend(&L.q, &L.y, obj, GetSkeletonFocusNode(skel), 1, 1) != 1)
            return ret;
        quatAxisZ(out, &L.q);
        ret = 1;
    } else if (mode == 3) {
        r = func_000D6A98(&L.q, id, skel, cam);
        if (r != 1)
            return ret;
        r2 = func_000D6A98(&L.y, id2, skel2, cam);
        if (r2 != r)
            return ret;
        vsub(out, &L.y, &L.q);
        if (GAMEUTIL_check_and_get_normalize_vector(out, 0, out) == r2)
            ret = 1;
        else
            return ret;
    } else {
        obj = func_000D6FF0(id, cam);
        if (obj) {
            ret = 1;
            switch (mode) {
            case 0:
                if ((obj = GetCharacterClass(obj)) != 0) {
                    GetCharacterClassControlFrontDirection(out, obj);
                    return ret;
                }
                ret = 0;
                break;
            case 4:
                GAMEUTIL_get_local_directionX(out, obj);
                return ret;
            case 5:
                GAMEUTIL_get_local_directionY(out, obj);
                return ret;
            case 6:
                GAMEUTIL_get_local_directionZ(out, obj);
                return ret;
            case 7:
                nico_playerSightOnDirection(out, obj);
                return ret;
            case 8:
                GAMEUTIL_get_local_quaternion(&L.q, obj);
                quatAxisY(&L.y, &L.q);
                iosGetInverseVectorXYZ(&L.y, &L.y);
                quatAxisZ(&L.z, &L.q);
                GAMEUTIL_get_yaw_pitch_by_direction(&L.yaw, &L.pitch, &L.y);
                p0 = L.pitch;
                if (p0 < 0.0f)
                    p0 = -p0;
                f = GAMEUTIL_get_dist_ratio(p0, 0.87266463f, 1.3962634f);
                if (0.0f < f) {
                    vscale(&L.t, &L.y, (float)(1.0 - f));
                    vscale(&L.u, &L.z, f);
                    vadd(&L.t, &L.t, &L.u);
                    L.t.f[1] = 0.0f;
                    if (GAMEUTIL_check_and_get_normalize_vector(&L.t, 0, &L.t) == 1)
                        L.yaw = GAMEUTIL_get_yaw_by_direction(&L.t);
                    else
                        ret = 0;
                }
                if (L.pitch > 1.4835298f)
                    L.pitch = 1.4835298f;
                if (L.pitch < -1.4835298f)
                    L.pitch = -1.4835298f;
                GAMEUTIL_get_direction_by_yaw_pitch(out, L.yaw, L.pitch);
                return ret;
            default:
                __asm__ __volatile__("break 0");
                break;
            }
        }
    }
    return ret;
}

#endif
