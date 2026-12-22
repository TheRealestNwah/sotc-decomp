/* Parked: 1 of 554 words differs, with -fno-strict-aliasing. The copy of to into to4 is stored
 * through the held address ($v1) here and as 0x70($sp) in the Original. Without q that store is
 * right, but the load of from then comes one instruction late. */
#ifdef NONMATCHING
#define FIELD(p, type, offset) (*(type *)((char *)(p) + (offset)))

typedef int s128 __attribute__((mode(TI)));

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef union {
    s128 q;
    Vec4 v;
} QVec;

#define QWORD(p) (((QVec *)(p))->q)

typedef struct {
    int object;
    int index;
} Layout;

typedef struct {
    Vec4 position;
    Vec4 normal;
    Layout layout;
    int pad28[2];
} Hit;

typedef struct {
    Hit hit;
    char pad30[0x20];
} Hit4D;

typedef struct {
    Vec4 position;
    Vec4 moved;
    Layout layout;
    char pad28[8];
    Vec4 normal;
    char bossInfo[0x30];
    int hasBossInfo;
    char pad74[0xC];
    int highest;
    int lowest;
} SlideResult;

extern int ClipCollisionFinderWithKeep4DSlopeLimit(void *, Vec4 *, Vec4 *, void *, void *);
extern int ClipCollisionFinderWithKeep4DSlopeLimitCB(void *, Vec4 *, Vec4 *, void *, void *);
extern int ClipCollisionFinderWithKeepSlopeLimit(Hit *, Vec4 *, Vec4 *, void *, float, void *);
extern int ClipCollisionFinderWithKeepSlopeLimitCB(Hit *, Vec4 *, Vec4 *, void *, float, void *,
                                                   void *, void *, void *);
extern void GetNormalPlane(Vec4 *, Vec4 *);
extern float GetPointDistanceFromPlane(Vec4 *, Vec4 *);
extern void GetPlaneFittingPoint(Vec4 *, Vec4 *, Vec4 *);
extern void GetPlaneFittingPointForUnnormalizedPlane(Vec4 *, Vec4 *, Vec4 *);
extern int GetVirtualVerticalPlane(Vec4 *, Vec4 *, Vec4 *, Vec4 *, int);
extern char *GetLayoutClass(int);
extern void getBossDBInfo(void *, void *);

static inline void add3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vadd.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void sub3(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void sub4(void *out, void *a, void *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(a), "r"(b)
                         : "memory");
}

static inline void scale4(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline void scale3(void *out, void *in, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(out), "r"(in), "r"(s)
                         : "memory");
}

static inline float lengthSquared(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(v)
                         : "$2");
    return r;
}

static inline float lengthSquaredXZ(void *v)
{
    float r;

    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xz vf7, vf7, vf7\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(v)
                         : "$2");
    return r;
}

static inline float dot3(void *a, void *b)
{
    float r;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(r)
                         : "r"(a), "r"(b)
                         : "$2");
    return r;
}

static inline void normalize3(void *output, void *input)
{
    __asm__ __volatile__(".set noreorder\n"
                         "lqc2 vf5, 0x0(%1)\n"
                         "vmul.xyz vf7, vf5, vf5\n"
                         "vmulax.w ACC, vf0, vf7x\n"
                         "vmadday.w ACC, vf0, vf7y\n"
                         "vmaddz.w vf7, vf0, vf7z\n"
                         "vrsqrt Q, vf0w, vf7w\n"
                         "vwaitq\n"
                         "vmulq.xyz vf5, vf5, Q\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         ".set reorder\n"
                         :
                         : "r"(output), "r"(input)
                         : "memory");
}

/* How steep a plane is: the square of its normal's height over its horizontal length. */
static inline float slopeSquared(Vec4 *normal, float y)
{
    float across = lengthSquaredXZ(normal);

    return across != 0.0f ? y * y / across : 3.40282347e+38f;
}

#define isWall(y, slope) \
    (((y) >= 0.0f && (slope) < 2.7888998f) || ((y) < 0.0f && (slope) < 1.7423999f))

/* Moves point horizontally onto a steep plane, and past it by keep. push is the part for keep
 * alone. */
static inline void followWall(Vec4 *out, Vec4 *push, Vec4 *point, Vec4 *plane, float keep)
{
    Vec4 across;
    Vec4 move;
    float inverse;

    QWORD(&across) = QWORD(plane);
    across.y = 0.0f;
    normalize3(&across, &across);
    inverse = 1.0f / dot3(&across, plane);
    scale4(push, &across, keep * inverse);
    scale4(&move, &across, -GetPointDistanceFromPlane(plane, point) * inverse);
    add3(&move, &move, push);
    add3(out, point, &move);
}

static inline int layoutLevel(int object)
{
    return FIELD(FIELD(GetLayoutClass(object), char *, 0x174), int, 0x20);
}

static inline void noteHit(SlideResult *out, void *bossInfo, Hit *hit)
{
    int level = layoutLevel(hit->layout.object);

    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
    getBossDBInfo(bossInfo, hit);
}

static inline void copyLayout(Layout *to, Layout *from)
{
    to->object = from->object;
    to->index = from->index;
}

static inline void noteHit2(SlideResult *out, void *bossInfo, int object, Hit *hit)
{
    int level = layoutLevel(object);

    out->lowest = level < out->lowest ? level : out->lowest;
    out->highest = out->highest < level ? level : out->highest;
    getBossDBInfo(bossInfo, hit);
}

/* Slides the segment from to to along delta, following walls. Returns whether anything was hit. */
int charrootdyn_HslidecollisionCB(SlideResult *out, Vec4 *from, Vec4 *to, Vec4 *delta, float limit,
                                  float keep, void *finder, void *callback, void *argument,
                                  void *argument2, int (*ignore)(Layout *, Layout *))
{
    Vec4 end;
    Hit4D first;
    Vec4 start4;
    Vec4 to4;
    Vec4 moved;
    Vec4 target;
    Vec4 start;
    int found;
    Vec4 *p;
    Vec4 *q;
    char *bossInfo = out->bossInfo;

    FIELD(bossInfo, int, 0x30) = 0;
    q = &to4;
    QWORD(&start4) = QWORD(from);
    QWORD(q) = QWORD(to);
    sub4(&moved, &to4, &start4);
    add3(&end, &to4, delta);
    end.y = to4.y;
    if (callback != 0)
        found = ClipCollisionFinderWithKeep4DSlopeLimitCB(&first, &start4, &end, finder, 0);
    else
        found = ClipCollisionFinderWithKeep4DSlopeLimit(&first, &start4, &end, finder, 0);
    if (found != 0) {
        Vec4 *normal = &first.hit.normal;
        float distance;
        int level;
        int hit;

        {
            {
                Vec4 push;

                GetNormalPlane(normal, normal);
                distance = GetPointDistanceFromPlane(normal, &start4);
                if (distance < 0.0f) {
                    scale3(&push, normal, -(distance / lengthSquared(normal)));
                    add3(&moved, &moved, &push);
                }
                copyLayout(&out->layout, &first.hit.layout);
                QWORD(&out->normal) = QWORD(&first.hit.normal);
                level = layoutLevel(out->layout.object);
                out->highest = level;
                out->lowest = level;
                getBossDBInfo(bossInfo, &first);
                {
                    Vec4 *plane = normal;
                    float y = first.hit.normal.y;
                    float slope = slopeSquared(plane, y);

                    if (isWall(y, slope)) {
                        followWall(&target, &push, &end, plane, keep);
                        add3(&start, &first.hit.position, &push);
                    } else {
                        GetPlaneFittingPointForUnnormalizedPlane(&target, normal, &end);
                        QWORD(&start) = QWORD(&first.hit.position);
                    }
                }
            }
        }
        {
            Hit next;

            if (callback != 0)
                hit = ClipCollisionFinderWithKeepSlopeLimitCB(&next, &start, &target, finder, limit,
                                                              0, callback, argument, argument2);
            else
                hit =
                    ClipCollisionFinderWithKeepSlopeLimit(&next, &start, &target, finder, limit, 0);
            if (hit != 0) {
                Vec4 *nextNormal = &next.normal;
                Vec4 *plane;
                Hit *again;
                Vec4 push;
                Vec4 corner;
                Vec4 wall;
                float y;
                float slope;

                GetNormalPlane(nextNormal, nextNormal);
                plane = nextNormal;
                noteHit(out, bossInfo, &next);
                y = next.normal.y;
                slope = slopeSquared(plane, y);
                if (ignore != 0 && ignore(&out->layout, &next.layout) != 0)
                    goto fit;
                if (!isWall(y, slope))
                    goto fit;
                if (GetVirtualVerticalPlane(&wall, &out->normal, nextNormal, &next.position, 0) !=
                    0) {
                    QWORD(&start) = QWORD(&first.hit.position);
                    QWORD(&target) = QWORD(&first.hit.position);
                    goto fit;
                }
                if (wall.y > 0.95f)
                    goto fit;
                GetVirtualVerticalPlane(&corner, &out->normal, nextNormal, &next.position, 1);
                if (corner.y > 0.95f)
                    goto fit;
                if (out->normal.y >= 0.0f && next.normal.y >= 0.0f) {
                    followWall(&target, &push, &target, &corner, 0.0f);
                }
                followWall(&target, &push, &target, &wall, keep);
                add3(&start, &next.position, &push);
                goto again;
            fit:
                GetNormalPlane(nextNormal, nextNormal);
                GetPlaneFittingPoint(&target, nextNormal, &target);
                scale3(&push, plane, keep);
                add3(&target, &target, &push);
                add3(&start, &start, &push);
            again:
                again = &next;
                if (callback != 0)
                    hit = ClipCollisionFinderWithKeepSlopeLimitCB(
                        again, &start, &target, finder, limit, 0, callback, argument, argument2);
                else
                    hit = ClipCollisionFinderWithKeepSlopeLimit(again, &start, &target, finder,
                                                                limit, 0);
                if (hit != 0) {
                    noteHit2(out, bossInfo, next.layout.object, again);
                    QWORD(&out->position) = QWORD(&next.position);
                } else {
                    QWORD(&out->position) = QWORD(&target);
                }
            } else {
                QWORD(&out->position) = QWORD(&target);
            }
        }
    } else {
        QWORD(&out->position) = QWORD(&end);
    }
    sub3(&out->moved, &out->position, &moved);
    return found;
}
#endif
