/* Parked: 181 differing words, same size (273 words). Camera collision: clips the segment
   from the look-at point to the camera, then either takes the leave-camera result, steps the
   hit point out along the normal up to twice, or warps the camera (mode 1). From an archived
   draft at 235: the r2 == 1 branch comes first, as in the Original (the Original's jal; nop;
   b order), and the CameraKeepParameters pointer is pinned to $s0 as the Original keeps it
   across ConstructorCollisionDynamics. Remaining: the frame is 0x10 larger from one spill,
   0.1/0.4 sit in $f20/$f21 swapped, and d/mode take other saved registers. */
#ifdef NONMATCHING
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float ordinary, boss; } CameraKeepParameters;
typedef struct { Vec4 pos; Vec4 n; Vec4 c; } Dyn;

extern void ConstructorCollisionDynamics(void *);
extern void FilterCopyCollisionDynamics(void *, void *);
extern int func_000D5CA8();
extern int ClipCollisionFinderWithVariableKeep4DCB(void *, void *, void *, int, int (*)(), int, int, CameraKeepParameters *);
extern int ClipCollisionFinderWithVariableKeepCB(void *, void *, void *, int, int (*)(), int, int, CameraKeepParameters *);
extern int func_000D5CF0(void *, char *, float *, int, int, float, float, float);
extern int func_000D5E80(int *, void *, void *, float *, void *);
extern int func_000D4DA0(void *, void *, void *, void *, float);
extern int is_leave_camera_dist_to_look_at(char *);
extern int CAM_get_target_riding_obj(void *);
extern int CAM_get_warp_position(void *, void *, void *, float *, int, int, float, float, int, void *, int);

static inline void vecScale(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(in), "r"(s) : "memory");
}

static inline void vecAdd(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(out), "r"(a), "r"(b) : "memory");
}

int get_camera_collision_data(int *res, char *cam, Vec4 *from, Vec4 *to, int db, void *t1, float *t2, int t3, float r, float dist, int a8, int mode, int arg9)
{
    struct {
        CameraKeepParameters prm;
        Vec4 start;
        Vec4 end;
        Vec4 ofs;
        Vec4 cur;
        Dyn hitd;
        Vec4 p;
        Vec4 q;
        Vec4 s;
    } L __attribute__((aligned(16)));
    int hit;
#define d ((Dyn *)(res + 4))
    int i;
    int ok;
    int r2;
    Vec4 *n;
    Vec4 *ofs;
    Vec4 *pp;
    Dyn *dd;
    register CameraKeepParameters *prm asm("$16") = &L.prm;
    float k1 = 0.1f;
    float k4 = 0.4f;

    prm->ordinary = k1;
    prm->boss = k4;
    L.start.q = from->q;
    L.end.q = to->q;
    res[0] = 0;
    res[1] = 0;
    res[2] = 0;
    res[3] = 0;
    ConstructorCollisionDynamics(d);
    res[0] = ClipCollisionFinderWithVariableKeep4DCB(d, &L.start, &L.end, db, func_000D5CA8, 0, 0, prm);
    if (res[0] == 1) {
        FilterCopyCollisionDynamics(d, d);
        if (mode == 1) {
            func_000D5CF0(res, cam, t2, t3, arg9, dist, k1, k4);
        } else if (is_leave_camera_dist_to_look_at(cam) == 1) {
            func_000D5E80(res + 2, &L.ofs, d, t2, &L.end);
        } else {
            L.cur.q = L.end.q;
            ok = 1;
            r2 = 0;
            n = &d->n;
            ofs = &L.ofs;
            pp = &L.p;
            dd = d;
            for (i = 0; i < 2; i++) {
                hit = 0;
                vecScale(ofs, n, 0.01f);
                vecAdd(pp, &dd->pos, ofs);
                if (func_000D5E80(&hit, &L.q, dd, t2, &L.cur) == 0 || (i != 0 && res[2] != hit)) {
                    func_000D5CF0(res, cam, t2, t3, arg9, dist, k1, k4);
                    ok = 0;
                    break;
                }
                res[2] = hit;
                if (func_000D4DA0(&L.q, pp, &L.q, t1, r) == 1) {
                    r2 = ClipCollisionFinderWithVariableKeepCB(&L.hitd, pp, &L.q, db, func_000D5CA8, 0, 0, prm);
                    if (r2 == 1) {
                        FilterCopyCollisionDynamics(d, &L.hitd);
                        L.cur.q = L.q.q;
                    } else {
                        d->pos.q = L.q.q;
                        break;
                    }
                } else {
                    if (i == 0)
                        ok = 0;
                    break;
                }
            }
            if (ok == 1) {
                if (r2 == 1) {
                    vecScale(&L.ofs, &d->n, 0.01f);
                    vecAdd(&L.s, &d->pos, &L.ofs);
                } else {
                    L.s.q = d->pos.q;
                }
                if (ClipCollisionFinderWithVariableKeepCB(&L.hitd, &L.s, &L.end, db, func_000D5CA8, 0, 0, prm) == 1)
                    FilterCopyCollisionDynamics(d, &L.hitd);
                else
                    d->pos.q = L.end.q;
            }
        }
    } else if (mode == 1) {
        CAM_get_warp_position(d, d, &L.end, t2, t3, arg9, k1, k4, CAM_get_target_riding_obj(cam + 0x23C), cam + 0x1814, 1);
        res[3] = 1;
        res[0] = 1;
        res[2] = 1;
    }
    return res[0];
}
#endif
