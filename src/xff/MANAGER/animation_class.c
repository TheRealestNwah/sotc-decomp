/* The animation state shared by characters, script animations and LWS orient objects. */
#include "kernel/ps2_v0.h"
typedef struct {
    int x0;
    unsigned int x4; /* the upper 12 bits hold the stretch, 0x1000 for 1.0 */
} MotionRes;

typedef struct {
    char *motion;
    int x4;
    float frame;
    float lastFrame;
    int x10;
    int x14;
    float x18; /* set by the frame functions */
    float rate;
    int state; /* the frame function's result */
    int x24;
    float stretch;
    float invStretch;
    char table[1]; /* 0x30 */
} AnimClass;

extern char *GetCharacterClass(unsigned char *);
extern char *GetScriptAnimationClass(unsigned char *);
extern float GetMotionStretchRatio(void *);
extern void ResetAnimeFrameTableInfo(void *, int, int);
extern int GetMotionFrame(float *, float *, int, float, float);
extern int GetMotionFrameWithOutsideLimit(float *, float *, int, float, float);
extern int GetMotionFrameDirectResource(float *, float *, MotionRes *, float);
extern int GetObjectAnimationFloatFrame(void *, void *, int, float, float);

static inline float stretchRatio(char *motion)
{
    if (motion != 0)
        return GetMotionStretchRatio(motion + 0x50);
    return 1.0f;
}

AnimClass *GetAnimationClass(unsigned char *object)
{
    switch (object[8]) {
    case 9:
        return (AnimClass *)(GetCharacterClass(object) + 0x1C0);
    case 0xD:
        return (AnimClass *)(GetScriptAnimationClass(object) + 0x2E0);
    case 0x16:
        return (AnimClass *)(object + 0x250);
    }
    return 0;
}

void InitAnimationClassWithFrame(AnimClass *anim, char *motion, float frame)
{
    float stretch;

    anim->motion = motion;
    anim->x4 = 0;
    anim->frame = frame;
    anim->lastFrame = frame;
    anim->x18 = 0.0f;
    anim->rate = 1.0f;
    anim->state = 0;
    anim->x24 = 0;
    stretch = stretchRatio(motion);
    anim->stretch = stretch;
    anim->invStretch = 1.0f / stretch;
    ResetAnimeFrameTableInfo(anim->table, 0, 0);
}

void InitAnimationClass(AnimClass *anim, char *motion)
{
    float stretch;

    anim->motion = motion;
    anim->x4 = 0;
    anim->frame = 0.0f;
    anim->lastFrame = 0.0f;
    anim->x18 = 0.0f;
    anim->rate = 1.0f;
    anim->state = 0;
    anim->x24 = 0;
    stretch = stretchRatio(motion);
    anim->stretch = stretch;
    anim->invStretch = 1.0f / stretch;
    ResetAnimeFrameTableInfo(anim->table, 0, 0);
}

V0_RESULT GetAnimationClassCurrentInfo(AnimClass *anim, int motion, float rate, float dt)
{
    V0_RETURN anim->state =
        GetMotionFrame(&anim->frame, &anim->x18, motion, rate * anim->rate * anim->stretch, dt);
}

void GetAnimationClassCurrentInfoWithOutsideLimit(AnimClass *anim, int motion, float rate, float dt)
{
    anim->state =
        GetMotionFrameWithOutsideLimit(&anim->frame, &anim->x18, motion, rate * anim->rate, dt);
}

int GetAnimationClassObjectAnimation(void *out, AnimClass *anim, void *animation, int index)
{
    return GetObjectAnimationFloatFrame(out, animation, index, anim->frame, anim->lastFrame);
}

void UpdateAnimationClassPastSimpleInfo(AnimClass *anim)
{
    anim->lastFrame = anim->frame;
}

#ifdef TARGET_PC
int GetAnimationClassCurrentInfoDirectResource(AnimClass *anim, MotionRes *res, float rate, float dt)
#else
void GetAnimationClassCurrentInfoDirectResource(AnimClass *anim, MotionRes *res, float rate)
#endif
{
    float scale;
    unsigned int stretch;
    float *x18;

    scale = 1.0f;
    stretch = res->x4;
    stretch >>= 20;
    x18 = &anim->x18;
    if (stretch != 0)
        scale = (float)stretch * 0.000244140625f;
#ifdef TARGET_PC
    return anim->state = ((int (*)(float *, float *, void *, float, float))GetMotionFrameDirectResource)(
        &anim->frame, x18, res, rate * anim->rate * scale, dt);
#else
    anim->state = GetMotionFrameDirectResource(&anim->frame, x18, res, rate * anim->rate * scale);
#endif
}
