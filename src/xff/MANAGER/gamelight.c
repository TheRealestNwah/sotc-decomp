/* Game lights (point and spot lights in the stage), and the setup of global lights by type
 * (func_0007C670, AddGlLightMan). The Original file name is unknown. */

#include "manager/gamelight.h"

extern int D_00136C04;
extern s128 IdentityQuaternion[];

extern float iosCalcFColorToBrightness(float *);
extern unsigned char iosCalcIcolorToBrightness(int);
extern void iosIColToFvec(void *, int);
extern int IsFullFixFormat(int);
extern void gluGetLookAtPosition(s128 *, float);
extern WorkLight *GetImpactWorstWorkLightClass(void *);
extern char *GetLightColMan();
extern void **isysGroupForFirst(void *, int);
extern void **isysGroupForNext(void **, int);
extern void isysGroupForExit(void *, int);
extern void isysAddGroupWithLinkParam(void *, void *, int, int);
extern void _isysDeleteGroup(void *, void *, int);
extern int strcmp(const char *, const char *);

/* Object type of a game light, at offset 8 of its object. */
#define OBJ_GAME_LIGHT 0x1A

/* Offsets in the light collection manager's work. */
#define MAN_GROUP_FREE 0x524
#define MAN_GROUP_ACTIVE 0x528
#define MAN_FLAGS 0x52C

/* The parameters behind the header of a light update. */
#define LIGHT_UPDATE_PARAM(update) ((GameLightParam *)((update) + 0x10))

static inline GameLight *getObjWork(unsigned char *obj, int type)
{
    if (obj[8] == type) {
        return (GameLight *)(obj + 0x20);
    }
    return 0;
}

static inline void calcColorParam(GameLight *light)
{
    float f;

    light->savedColor = light->color.word;
    light->brightness = iosCalcIcolorToBrightness(light->color.word);
    f = light->brightness * light->power;
    if (f < 0.0f) {
        f = -f;
    }
    light->impact = f;
}

static inline void calcOutSideParam(GameLight *light)
{
    float range = light->range;

    light->distanceLimit = range * range;
}

/* The parameters point and spot lights share. */
static inline void setBaseParam(GameLight *light, GameLightParam *p)
{
    light->pos.q = p->pos.q;
    light->rot.q = p->rot.q;
    light->color.rgba[0] = (unsigned int)p->color[0];
    light->color.rgba[1] = (unsigned int)p->color[1];
    light->color.rgba[2] = (unsigned int)p->color[2];
    light->color.rgba[3] = 0xFF;
    light->power = p->power;
    light->range = p->range;
}

static inline float distSq(s128 *a, s128 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni $2, vf7\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

static inline void quatToDir(s128 *dir, s128 *q)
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
                         :
                         : "r"(dir), "r"(q)
                         : "memory");
}

static inline void vecSub4(s128 *d, s128 *a, s128 *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyzw vf7, vf5, vf6\n"
                         "sqc2 vf7, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(b)
                         : "memory");
}

static inline void normalize(s128 *d, s128 *a)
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
                         :
                         : "r"(d), "r"(a)
                         : "memory");
}

static inline float dot3(s128 *a, s128 *b)
{
    float d;

    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vaddw.x vf7, vf0, vf0w\n"
                         "vmul.xyz vf6, vf5, vf6\n"
                         "vaddax.x ACC, vf0, vf6x\n"
                         "vmadday.x ACC, vf7, vf6y\n"
                         "vmaddz.x vf6, vf7, vf6z\n"
                         "qmfc2.ni $2, vf6\n"
                         "mtc1 $2, %0\n"
                         : "=f"(d)
                         : "r"(a), "r"(b)
                         : "$2");
    return d;
}

static inline void scale3(s128 *d, s128 *a, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyz vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         :
                         : "r"(d), "r"(a), "r"(s)
                         : "memory");
}

static inline float sqrtDistance(float x)
{
    float r;

    __asm__ __volatile__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline float calcImpact(GameLight *l, float distance)
{
    float r;

    r = l->impact * (1.0f - distance / l->range);
    if (r < 0.0f) {
        r = -r;
    }
    return r;
}

int *getColLightDebugSts(void)
{
    return &D_00136C04;
}

int GetColLightDebugSts(void)
{
    return D_00136C04;
}

/* Sets up a light by its definition's type: 27 and 28 are point lights, 33 to 35 spot lights. */
static int func_0007B300(GameLight *light, GameLightDef *def, char *update)
{
    GameLightParam *spot = 0;
    GameLightParam *point = 0;

    light->flags = 0;
    switch (def->type) {
    case 27:
        point = LIGHT_UPDATE_PARAM(update);
        light->flags |= 2;
        break;
    case 28:
        point = LIGHT_UPDATE_PARAM(update);
        light->flags |= 1;
        break;
    case 33:
        spot = LIGHT_UPDATE_PARAM(update);
        light->flags |= 4;
        break;
    case 34:
        spot = LIGHT_UPDATE_PARAM(update);
        light->flags |= 8;
        break;
    case 35:
        spot = LIGHT_UPDATE_PARAM(update);
        light->flags |= 0x10;
        break;
    }
    light->id = def->id;
    if (spot != 0) {
        setBaseParam(light, spot);
        light->cosOuter = spot->cosOuter;
        light->cosInner = spot->cosInner;
        light->nearLimit = spot->nearLimit * spot->nearLimit;
    } else {
        setBaseParam(light, point);
    }
    if (light->userFunc != 0) {
        light->userFunc(light);
    }
    calcColorParam(light);
    calcOutSideParam(light);
    if (spot != 0) {
        if (spot->unk34) {
            light->flags |= 0x100;
        }
        if (!IsFullFixFormat(*def->res)) {
            light->flags |= GAME_LIGHT_ENVELOPE;
        } else {
            light->flags |= GAME_LIGHT_UPDATED;
        }
    } else {
        if (point->unk34) {
            light->flags |= 0x100;
        }
        if (!IsFullFixFormat(*def->res)) {
            light->flags |= GAME_LIGHT_ENVELOPE;
        } else {
            light->flags |= GAME_LIGHT_UPDATED;
        }
    }
    return 1;
}

void DeleteGameLight(GameLight *target)
{
    unsigned char *last = 0;
    char *man = GetLightColMan();
    void **node;

    for (node = isysGroupForFirst(man + MAN_GROUP_ACTIVE, 0); node != 0 && (last = *node,
            1); node = isysGroupForNext(node, 0)) {
        GameLight *w = getObjWork(last, OBJ_GAME_LIGHT);

        if (w && w == target) {
            char *m = GetLightColMan();

            *(int *)((char *)w + 0x2C) = 0;
            isysAddGroupWithLinkParam(last, m + MAN_GROUP_FREE, 0, 0);
            _isysDeleteGroup(last, m + MAN_GROUP_ACTIVE, 0);
            break;
        }
    }
    if (last != 0) {
        isysGroupForExit(last, 0);
    }
    *(int *)(man + MAN_FLAGS) |= 2;
}

void UpdateClipGameLight(GameLight *light, char *update)
{
    GameLightParam *p = LIGHT_UPDATE_PARAM(update);

    setBaseParam(light, p);
    if (light->userFunc != 0) {
        light->userFunc(light);
    }
    calcColorParam(light);
    calcOutSideParam(light);
    light->cosOuter = p->cosOuter;
    light->cosInner = p->cosInner;
    light->nearLimit = p->nearLimit * p->nearLimit;
}

/* Sets a work light from a spot light. */
static int func_0007B8D0(WorkLight *out, GameLight *l, LightHit *hit)
{
    LightVec toObj;
    LightVec dir;

    if (out != 0) {
        out->flags = 0;
        if (l->flags & 0x12) {
            out->flags = 8;
        } else if (l->flags & GAME_LIGHT_USES_DIR) {
            out->flags = 8;
        } else if (hit->isSide != 0) {
            out->flags = 4;
            out->pos.q = l->pos.q;
            out->range = l->range;
        } else {
            out->flags = 8;
        }
        if (l->flags & 0x100) {
            out->flags |= 0x100;
        }
        if (l->flags & GAME_LIGHT_SPOT_MASK) {
            quatToDir(&dir.q, &l->rot.q);
        }
        vecSub4(&toObj.q, &hit->pos.q, &l->pos.q);
        toObj.i[3] = 0;
        normalize(&toObj.q, &toObj.q);
        if (l->flags & GAME_LIGHT_USES_DIR) {
            out->dir.q = dir.q;
        } else {
            out->dir.q = toObj.q;
        }
        out->id = l->id;
        iosIColToFvec(&out->color, l->savedColor);
        scale3(&out->color.q, &out->color.q, l->power * (1.0f - hit->distance / l->range));
        out->impact = hit->impact;
        if (hit->cosine < l->cosInner) {
            scale3(&out->color.q, &out->color.q, hit->fade);
        }
        return 1;
    }
    return 0;
}

/* Sets a work light from a point light; like func_0007B8D0, without the cone. */
#define SET_POINT(out, l, hit) \
    if (out != 0) { \
        s128 *v; \
        LightVec dir; \
\
        out->flags = 0; \
        if (l->flags & 0x12) { \
            out->flags = 8; \
        } else if (hit->isSide != 0) { \
            out->flags = 4; \
            out->pos.q = l->pos.q; \
            out->range = l->range; \
        } else { \
            out->flags = 8; \
        } \
        if (l->flags & 0x100) { \
            out->flags |= 0x100; \
        } \
        if (l->flags & GAME_LIGHT_SPOT_MASK) { \
            quatToDir(&dir.q, &l->rot.q); \
        } \
        vecSub4(&p->q, &hit->pos.q, &l->pos.q); \
        toLight.i[3] = 0; \
        normalize(&p->q, &p->q); \
        if (l->flags & GAME_LIGHT_USES_DIR) { \
            out->dir.q = dir.q; \
        } else { \
            out->dir.q = toLight.q; \
        } \
        out->id = l->id; \
        v = &out->color.q; \
        iosIColToFvec(v, l->savedColor); \
        scale3(v, v, l->power * (1.0f - hit->distance / l->range)); \
        out->impact = hit->impact; \
    }

/* Lights the object with the game lights in range: the side slot, or the work light with the
 * least impact. */
void ExecGameLight(LitObject *obj, int isSide, GameLightContext *work)
{
    LightHit *hit = &work->hit;
    LightVec toObj;
    LightVec dir;
    int i;

    hit->isSide = isSide;
    for (i = 0; i < work->count; i++) {
        GameLight *l = work->list[i];

        if (l->available == 0) {
            continue;
        }
        hit->distance = distSq(&l->pos.q, &obj->pos.q) - obj->radius;
        if (hit->distance < 0.0f) {
            hit->distance = 0.0f;
        }
        if (hit->distance < l->distanceLimit) {
            hit->pos.q = obj->pos.q;
            if (l->flags & GAME_LIGHT_SPOT_MASK) {
                if (hit->distance >= l->nearLimit) {
                    quatToDir(&dir.q, &l->rot.q);
                    vecSub4(&toObj.q, &obj->pos.q, &l->pos.q);
                    toObj.f[3] = 0.0f;
                    normalize(&toObj.q, &toObj.q);
                    hit->cosine = dot3(&dir.q, &toObj.q);
                    if (hit->cosine >= l->cosOuter) {
                        WorkLight *out;

                        if (hit->cosine < l->cosInner) {
                            hit->fade =
                                1.0f - (hit->cosine - l->cosInner) / (l->cosOuter - l->cosInner);
                        } else {
                            hit->fade = 1.0f;
                        }
                        hit->distance = sqrtDistance(hit->distance);
                        hit->impact = calcImpact(l, hit->distance) * hit->fade;
                        if (hit->isSide != 0) {
                            out = &work->side;
                            if (!(out->flags & 4) || out->impact < hit->impact) {
                                func_0007B8D0(out, l, hit);
                            }
                        } else {
                            out = GetImpactWorstWorkLightClass(work);
                            if (out->impact < hit->impact) {
                                func_0007B8D0(out, l, hit);
                            }
                        }
                    }
                }
            } else {
                LightVec toLight;
                LightVec *p = &toLight;

                hit->distance = sqrtDistance(hit->distance);
                hit->impact = calcImpact(l, hit->distance);
                if (hit->isSide != 0) {
                    WorkLight *out = &work->side;

                    if (!(out->flags & 4) || out->impact < hit->impact) {
                        SET_POINT(out, l, hit)
                    }
                } else {
                    WorkLight *out = GetImpactWorstWorkLightClass(work);

                    if (out->impact < hit->impact) {
                        SET_POINT(out, l, hit)
                    }
                }
            }
        }
    }
}

/* Takes a light from the free group, moves it to the active group and sets
 * its defaults. IdentityQuaternion is an extern s128 array read as [0] (an
 * array access counts as in-struct for alias analysis, so the load stays after
 * the position store); the colour bytes are stored in order and read back as
 * one word, shared by savedColor and the brightness call; result = 1 comes
 * after available and an empty asm after cosInner keeps the last stores in the
 * Original's order. The zero third argument of isysAddGroupWithLinkParam is
 * pinned to $a2 so it is set up before the group pointer, as in the
 * Original. */
int NewCreateGameLightClass(int flags, int id)
{
    GameLight *light = 0;
    unsigned char *obj = 0;
    int result = 0;
    char *man = GetLightColMan();
    void **group;

    for (group = isysGroupForFirst(man + MAN_GROUP_FREE, 0); group != 0; ) {
        register int zero asm("$6") = 0;

        obj = *group;
        light = getObjWork(obj, OBJ_GAME_LIGHT);
        isysAddGroupWithLinkParam(obj, man + MAN_GROUP_ACTIVE, zero, 0);
        _isysDeleteGroup(obj, man + MAN_GROUP_FREE, 0);
        *(int *)(man + MAN_FLAGS) |= 4;
        break;
    }
    if (obj != 0)
        isysGroupForExit(obj, 0);
    if (light != 0) {
        s128 pos;
        float f;
        int c;
        light->flags = flags | 0x90101;
        gluGetLookAtPosition(&pos, 8.0f);
        light->pos.q = pos;
        light->rot.q = IdentityQuaternion[0];
        light->power = 1.0f;
        light->color.rgba[0] = 0xFF;
        light->color.rgba[1] = 0xFF;
        light->color.rgba[2] = 0xFF;
        light->color.rgba[3] = 0xFF;
        c = light->color.word;
        light->savedColor = c;
        light->brightness = iosCalcIcolorToBrightness(c);
        f = light->brightness * light->power;
        if (f < 0.0f)
            f = -f;
        light->impact = f;
        light->available = 1;
        result = 1;
        light->range = 10.0f;
        light->distanceLimit = 100.0f;
        light->id = id;
        light->cosInner = -1.0f;
        __asm__ __volatile__("");
        light->nearLimit = 0.0f;
        light->cosOuter = -1.0f;
        light->userFunc = 0;
        light->userParam = 0;
    }
    return result;
}

void deleteGameLightObj(void)
{
}

GameLight *GetGameLightClass(unsigned char *obj)
{
    if (obj[8] != OBJ_GAME_LIGHT) {
        return 0;
    }
    return (GameLight *)(obj + 0x20);
}

void SetGameLightAvailable(GameLight *light, signed char available)
{
    light->available = available;
}

/* A goto loop and a local int type = 0x1A give the Original's loop shape; node is
 * pinned to $s0 (11 diffs without), and match is set after the two group calls. */
void *AddGaLightMan(GameLightDef *def, void *arg)
{
    char *man;
    GameLight *w = 0;
    int found;
    register void **node asm("$16");
    unsigned char *last;
    char *lman;
    int match;
    int type = OBJ_GAME_LIGHT;

    man = GetLightColMan();
    found = 0;
    last = 0;
    node = isysGroupForFirst(man + MAN_GROUP_FREE, 0);
    goto test;
next:
    node = isysGroupForNext(node, 0);
test:
    if (node != 0) {
        last = *node;
        w = getObjWork(last, type);
        if (w == 0) {
            goto next;
        }
        match = 0;
        lman = GetLightColMan();
        if (func_0007B300(w, def, arg) != 0) {
            isysAddGroupWithLinkParam(last, lman + MAN_GROUP_ACTIVE, 0, 0);
            _isysDeleteGroup(last, lman + MAN_GROUP_FREE, 0);
            match = 1;
        }
        if (match) {
            found = 1;
            goto done;
        }
        goto next;
    }
done:
    if (last != 0) {
        isysGroupForExit(last, 0);
    }
    *(int *)(man + MAN_FLAGS) |= 4;
    return found ? w : 0;
}

void ForceGameLightFlagEnvelope(GameLight *light)
{
    light->flags = (light->flags | GAME_LIGHT_ENVELOPE) & ~GAME_LIGHT_UPDATED;
}

int IsEnvelopeGameLightType(GameLight *light)
{
    if (light->flags & GAME_LIGHT_ENVELOPE) {
        return 1;
    }
    return 0;
}

void UpdateGameLight(GameLight *light, char *update)
{
    GameLightParam *p = LIGHT_UPDATE_PARAM(update);

    setBaseParam(light, p);
    if (light->userFunc != 0) {
        light->userFunc(light);
    }
    calcColorParam(light);
    calcOutSideParam(light);
}

void CalcColorParamGameLight(GameLight *light)
{
    calcColorParam(light);
}

void GameLightCalcOutSideParam(GameLight *light)
{
    calcOutSideParam(light);
}

void ForceDelGameLighObj(unsigned char *obj)
{
    char *man = GetLightColMan(obj);
    GameLight *light = (GameLight *)(obj[8] != OBJ_GAME_LIGHT ? 0 : obj + 0x20);

    light->flags = 0;
    isysAddGroupWithLinkParam(obj, man + MAN_GROUP_FREE, 0, 0);
    _isysDeleteGroup(obj, man + MAN_GROUP_ACTIVE, 0);
}

void SetGameLightUserParam(GameLight *light, int param)
{
    light->userParam = param;
}

void SetGameLightUserFunc(GameLight *light, void (*func)(GameLight *))
{
    light->userFunc = func;
}

void InitGameLightClass(void)
{
}

/* The light's impact at a distance. */
float GameLightCalcImpact(GameLight *light, float distance)
{
    return calcImpact(light, distance);
}

static inline int globalLightCalcLightNum(char *light, int type)
{
    int slot = 4;
    switch (type) {
    case 0x19:
        slot = 3;
        *(unsigned int *)(light + 0x110) |= 4;
        *(int *)(light + 0x124) = *(int *)(light + 0x120) + 1;
        break;
    case 0x1A:
        switch (*(int *)(light + 0x120)) {
        case 0: slot = 0; *(unsigned int *)(light + 0x110) |= 8; break;
        case 1: slot = 1; *(unsigned int *)(light + 0x110) |= 0x10; break;
        case 2: slot = 2; *(unsigned int *)(light + 0x110) |= 0x20; break;
        }
        if (slot != 4) {
            (*(int *)(light + 0x120))++;
            (*(int *)(light + 0x124))++;
        }
        break;
    }
    return slot;
}

static inline void CalcColorParamDistantLight(void *arg0)
{
    float temp_f0;
    float var_f1;

    temp_f0 = iosCalcFColorToBrightness((float *)((char *)arg0 + 0x10));
    var_f1 = temp_f0 * (*(float *)((char *)(arg0) + 0x24));
    (*(float *)((char *)(arg0) + 0x20)) = temp_f0;
    if (var_f1 < 0.0f) {
        var_f1 = -var_f1;
    }
    (*(float *)((char *)(arg0) + 0x28)) = var_f1;
}

static inline void CalcColorParamAmbientLight(void *arg0)
{
    float temp_f0;
    float temp_f1;
    float var_f0;

    temp_f0 = iosCalcFColorToBrightness((float *)((char *)arg0 + 0x100));
    temp_f1 = (*(float *)((char *)(arg0) + 0x12C));
    (*(float *)((char *)(arg0) + 0x140)) = temp_f0;
    if (temp_f1 < 0.0f) {
        var_f0 = -temp_f1 * temp_f0;
    } else {
        var_f0 = temp_f1 * temp_f0;
    }
    (*(float *)((char *)(arg0) + 0x130)) = var_f0;
}

static inline void vecScale(float *dst, float *src, float s)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "qmtc2.ni %2, vf6\n"
                         "vmulx.xyzw vf5, vf5, vf6x\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(src), "r"(s) : "memory");
}

static inline float vecLengthSq(float *v)
{
    float d;
    __asm__ __volatile__("lqc2 vf7, 0x0(%1)\n"
                         "vmul.xyz vf7, vf7, vf7\n"
                         "vaddy.x vf7, vf7, vf7y\n"
                         "vaddz.x vf7, vf7, vf7z\n"
                         "qmfc2.ni %0, vf7\n"
                         : "=r"(d) : "r"(v));
    return d;
}

static inline void vecSub(float *dst, float *a, float *b)
{
    __asm__ __volatile__("lqc2 vf5, 0x0(%1)\n"
                         "lqc2 vf6, 0x0(%2)\n"
                         "vsub.xyz vf5, vf5, vf6\n"
                         "sqc2 vf5, 0x0(%0)\n"
                         : : "r"(dst), "r"(a), "r"(b) : "memory");
}

static inline float fsqrt(float x)
{
    float r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}

static inline void setPointLight(char *w, int type, char *src)
{
    switch (type) {
    case 0x16:
        *(unsigned int *)(w + 0x110) |= 0x401;
        vecScale((float *)(w + 0xE0), (float *)(src + 0x30), 0.5f);
        break;
    case 0x17:
        *(unsigned int *)(w + 0x110) |= 0x402;
        vecScale((float *)(w + 0xE0), (float *)(src + 0x30), 0.5f);
        break;
    }
}

static inline void setSpotLight(char *w, char *src)
{
    char *s = src + 0x10;
    float *p = (float *)(w + 0xF0);
    Vec4 v;
    Vec4 t;
    register float m asm("$f1");
    float r;
    float len;

    *(unsigned int *)(w + 0x110) |= 0x200;
    *(s128 *)(w + 0xC0) = *(s128 *)s;
    *(s128 *)(w + 0xD0) = *(s128 *)(s + 0x10);
    vecScale(p, (float *)(src + 0x30), 0.5f);
    m = p[0];
    if (m < *(float *)(w + 0xF4))
        m = *(float *)(w + 0xF4);
    if (m < *(float *)(w + 0xF8))
        m = *(float *)(w + 0xF8);
    v[0] = m;
    v[1] = m;
    v[2] = m;
    r = vecLengthSq(v);
{ float *d = t; float *e; __asm__ __volatile__(""); e = (float*)(w+0xE0); vecSub(d, p, e); }
    vecSub(v, v, t);
    __asm__ __volatile__("");
    len = fsqrt(vecLengthSq(p));
    *(float *)(w + 0x134) = len;
    *(float *)(w + 0x118) = r;
    *(float *)(w + 0x13C) = *(float *)(s + 0x30);
}

static inline void setAmbientLight(char *w, int type, char *src)
{
    char *s = src + 0x10;

    globalLightCalcLightNum(w, type);
    *(s128 *)(w + 0x100) = *(s128 *)s;
    *(float *)(w + 0x12C) = *(float *)(s + 0x24);
    CalcColorParamAmbientLight(w);
}

/* Global light setup by type. In the spot-light case the vecSub temp is computed before w+0xE0, and
 * an empty asm after vecSub(v, v, t) keeps the 0x134 store ahead of the 0x118 store. */
static int func_0007C670(GlobalLightWork *w, GlobalLightDef *def, char *src)
{
    char *s;
    char *light;
    int ret = 0;

    switch (def->type) {
    case 0x1A:
        s = src + 0x10;
        globalLightCalcLightNum((char *)w, def->type);
        light = (char *)w + *(int *)(s + 0x14) * 0x40;
        *(s128 *)light = *(s128 *)s;
        *(float *)(light + 0x24) = 1.0f;
        *(float *)(light + 0x10) = *(float *)(s + 0x18) * *(float *)(s + 0x10);
        *(float *)(light + 0x14) = *(float *)(s + 0x1C) * *(float *)(s + 0x10);
        *(float *)(light + 0x18) = *(float *)(s + 0x20) * *(float *)(s + 0x10);
        CalcColorParamDistantLight(light);
        if (*(signed char *)(s + 0x24) != 0)
            *(unsigned int *)(light + 0x2C) |= 0x1000;
        *(unsigned char *)(light + 0x30) = *(unsigned char *)(s + 0x14);
        if (IsFullFixFormat(*def->res) == 0)
            *(unsigned int *)(light + 0x2C) |= 0x20000;
        else
            *(unsigned int *)(light + 0x2C) |= 0x10000;
        ret = 1;
        goto end;
    case 0x19:
        setAmbientLight((char *)w, def->type, src);
        break;
    case 0x16:
    case 0x17:
        setPointLight((char *)w, def->type, src);
        break;
    case 0x18:
        setSpotLight((char *)w, src);
        break;
    default:
        goto end;
    }
    if (!IsFullFixFormat(*def->res))
        w->flags |= 0x20000;
    ret = 1;
end:
    return ret;
}

GlobalLightWork *AddGlLightMan(GlobalLightDef *def, int arg)
{
    char *man;
    GlobalLightWork *w = 0;
    int found;
    int pass;

    man = GetLightColMan(def);
    found = 0;
    for (pass = 0; pass < 2; pass++) {
        void **node;
        unsigned char *last;

        if (found) {
            continue;
        }
        last = 0;
        for (node = isysGroupForFirst(pass == 0 ? man + 0x518 : man + 0x514, 0); node != 0;
             node = isysGroupForNext(node, 0)) {
            char *lman;
            int match;
            int i;
            LightSlot *slot;

            last = *node;
            w = (GlobalLightWork *)(last[8] == 0x19 ? last + 0x20 : 0);
            match = 0;
            lman = GetLightColMan();
            if (pass == 1) {
                for (i = 0; i < 3; i++) {
                    slot = &w->slots[i];
                    slot->enable = 0;
                    slot->mode = 3;
                }
                w->flags = 0;
                w->name = (char *)def->name;
                w->p124 = 0;
                w->p120 = 0;
                w->p144 = 1;
                isysAddGroupWithLinkParam(last, lman + 0x518, 0, 0);
                _isysDeleteGroup(last, lman + 0x514, 0);
                w->flags |= 0x1000;
            }
            if (strcmp(w->name, (char *)def->name) == 0 &&
                func_0007C670(w, def, (char *)arg) != 0) {
                match = 1;
            }
            if (match) {
                found = 1;
                break;
            }
        }
        if (last != 0) {
            isysGroupForExit(last, 0);
        }
    }
    *(int *)(man + 0x52C) |= 1;
    return found ? w : 0;
}
