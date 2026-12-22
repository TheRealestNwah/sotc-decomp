/* Clips a target position into the judge volumes of the group ref names: a position already inside one is
 * kept, otherwise the closest clipped position is used. The two call wrappers and the pointer to best give
 * the Original's address handling (info's is rebuilt at each use, best's stays in a register). */
typedef int s128 __attribute__((mode(TI)));

typedef struct {
    long b[0xC];
} VolInfo;

extern char *GetCharacterClass(int);
extern void *GetJudgeVolumeClassObjectGroupById(void *, int);
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern int ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(VolInfo *, void *, s128 *);
extern float ClipJudgeVolumeInfo(s128 *, VolInfo *, s128 *);

static inline int isInside(void *vol, s128 *pos, VolInfo *info)
{
    return ScriptAnimationObjCheckPositionInsideOfJudgeVolumeObject(info, vol, pos);
}

static inline float clipToVolume(s128 *clip, VolInfo *info, s128 *pos)
{
    return ClipJudgeVolumeInfo(clip, info, pos);
}

void GetVolumeClippedTargetPos(s128 *out, int obj, unsigned int *ref, s128 *pos)
{
    VolInfo best;
    VolInfo info;
    s128 clip[1];
    VolInfo *pBest;
    char *chr = GetCharacterClass(obj);
    int id = (*ref >> 18) & 0xFFF;
    void **it;
    void *vol;
    float bestDist;
    float dist;
    int first;
    int take;

    pBest = &best;
    if (id < 0) {
        *out = *pos;
        return;
    }
    bestDist = 0.0f;
    it = isysGroupForFirst(GetJudgeVolumeClassObjectGroupById(chr + 0x2A0, id), 0);
    first = 1;
    vol = 0;
    for (; it != 0; it = isysGroupForNext(it, 0)) {
        vol = *it;
        if (isInside(vol, pos, &info)) {
            *out = *pos;
            *pBest = info;
            break;
        }
        take = 0;
        dist = clipToVolume(clip, &info, pos);
        if (first) {
            first = 0;
            take = 1;
        } else if (dist < bestDist) {
            take = 1;
        }
        if (take) {
            bestDist = dist;
            *out = clip[0];
            *pBest = info;
        }
    }
    if (vol)
        isysGroupForExit(vol, 0);
}
