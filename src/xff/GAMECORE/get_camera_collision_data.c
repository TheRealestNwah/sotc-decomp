/* The result is written through a struct pointer (res->col, res->leave, ...) so loop-invariant
 * hoisting gives the Original's $fp/$s3/$s4/$s6 copies; range is a float[2] reached through rp
 * only in the first Keep4DCB call; the 0.1f/0.4f literals are rebuilt in the loop as in the
 * Original. The stack-passed mode is const: its incoming slot is then read-only, so its load
 * doesn't depend on the stores through res and is scheduled where the Original has it. The
 * float parameters' position orders the parameter copies, which sets how sched1 interleaves
 * the spills with the zero stores (EABI assigns $f12/$f13 in order either way). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;
typedef struct { float ordinary, boss; } CameraKeepParameters;
typedef struct { Vec4 pos; Vec4 n; Vec4 c; } Dyn;
typedef struct { int result; int pad; int leave; int warp; Dyn col; } Res;

extern void ConstructorCollisionDynamics(void *);
extern void FilterCopyCollisionDynamics(void *, void *);
extern int func_000D5CA8();
extern int ClipCollisionFinderWithVariableKeep4DCB(void *, void *, void *, int, int (*)(), int, int, CameraKeepParameters *);
extern int ClipCollisionFinderWithVariableKeepCB(void *, void *, void *, int, int (*)(), int, int, CameraKeepParameters *);
extern int func_000D5CF0(Res *, char *, float *, int, int, float, float, float);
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

int get_camera_collision_data(Res *res, char *cam, Vec4 *from, Vec4 *to, int db, void *t1, float r, float *t2, float dist, int t3, int a8, const int mode, int arg9)
{
    float range[2];
    Vec4 start;
    Vec4 end;
    Vec4 ofs;
    Vec4 cur;
    Dyn hitd;
    Vec4 p;
    Vec4 q;
    Vec4 s;
    int hit;
    int i;
    int ok;
    int r2;
    float *rp = range;

    start.q = from->q;
    end.q = to->q;
    res->result = 0;
    res->pad = 0;
    res->leave = 0;
    res->warp = 0;
    rp[0] = 0.1f;
    rp[1] = 0.4f;
    ConstructorCollisionDynamics(&res->col);
    res->result = ClipCollisionFinderWithVariableKeep4DCB(&res->col, &start, &end, db, func_000D5CA8, 0, 0, (CameraKeepParameters *)rp);
    if (res->result == 1) {
        FilterCopyCollisionDynamics(&res->col, &res->col);
        if (mode == 1) {
            func_000D5CF0(res, cam, t2, t3, arg9, dist, 0.1f, 0.4f);
        } else if (is_leave_camera_dist_to_look_at(cam) == 1) {
            func_000D5E80(&res->leave, &ofs, &res->col, t2, &end);
        } else {
            cur.q = end.q;
            ok = 1;
            r2 = 0;
            for (i = 0; i < 2; i++) {
                hit = 0;
                vecScale(&ofs, &res->col.n, 0.01f);
                vecAdd(&p, &res->col.pos, &ofs);
                if (func_000D5E80(&hit, &q, &res->col, t2, &cur) == 0 || (i != 0 && res->leave != hit)) {
                    func_000D5CF0(res, cam, t2, t3, arg9, dist, 0.1f, 0.4f);
                    ok = 0;
                    break;
                }
                res->leave = hit;
                if (func_000D4DA0(&q, &p, &q, t1, r) == 1) {
                    r2 = ClipCollisionFinderWithVariableKeepCB(&hitd, &p, &q, db, func_000D5CA8, 0, 0, (CameraKeepParameters *)range);
                    if (r2 == 1) {
                        FilterCopyCollisionDynamics(&res->col, &hitd);
                    } else {
                        res->col.pos.q = q.q;
                        break;
                    }
                } else {
                    if (i == 0)
                        ok = 0;
                    break;
                }
                cur.q = q.q;
            }
            if (ok == 1) {
                if (r2 == 1) {
                    vecScale(&ofs, &res->col.n, 0.01f);
                    vecAdd(&s, &res->col.pos, &ofs);
                } else {
                    s.q = res->col.pos.q;
                }
                if (ClipCollisionFinderWithVariableKeepCB(&hitd, &s, &end, db, func_000D5CA8, 0, 0, (CameraKeepParameters *)range) == 1)
                    FilterCopyCollisionDynamics(&res->col, &hitd);
                else
                    res->col.pos.q = end.q;
            }
        }
    } else if (mode == 1) {
        CAM_get_warp_position(&res->col, &res->col, &end, t2, t3, arg9, 0.1f, 0.4f, CAM_get_target_riding_obj(cam + 0x23C), cam + 0x1814, 1);
        res->result = 1;
        res->leave = 1;
        res->warp = 1;
    }
    return res->result;
}
