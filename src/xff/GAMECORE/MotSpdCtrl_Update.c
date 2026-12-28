#include "gc_global.h"
#include "object_class.h"

typedef struct {
    float rot;
    float start;
    float end;
    float spd;
    unsigned char active;
    unsigned char dir;
    char pad[2];
    float *rate;
} MotSpd;

extern char *GetCharacterClass(void *);
extern float iosGetCosf(float);

void MotSpdCtrl_Update(MotSpd *m, void *obj)
{
    float *rate;
    float rot;
    float v;
    float t;
    float d;
    float r;

    rate = m->rate;
    if (rate == 0)
        return;
    rot = m->rot;
    if (rot > 0.0f) {
        d = 3.1415926f / (rot >= 3.1415926f ? rate[1] : rate[2]);
        r = rot - d * gcGlobalVar.gameDelta;
#ifdef TARGET_PC
        /* A motion with zero durations: the PS2's pi / 0 is its largest float and the cosine of the result stays
         * finite, so the speed recovers on the next frame. Here it is infinite, and NaN ever after. */
        if (d > 1.0e37f)
            r = -1.0f;
#endif
        m->rot = r;
        if (m->dir == 0 || r >= 3.1415926f) {
            v = iosGetCosf((r + 1.0f) * 0.5f * m->start);
#ifdef TARGET_PC
            /* A motion with a zero duration makes r infinite and the cosine NaN; the PS2 has
             * neither, so take the floor. */
            if (!(v >= m->rate[0]))
#else
            if (v < m->rate[0])
#endif
                v = m->rate[0];
            m->dir = 0;
        } else {
            t = 6.2831852f - r;
            v = (m->end * (3.1415926f - t) + rate[0] * t) * 0.318309886f;
        }
        v = m->spd * (v * v);
        ((ObjCharacter *)GetCharacterClass(obj))->motionSpeed = v * v;
    } else if (rot < 0.0f) {
        m->rot = 0.0f;
        ((ObjCharacter *)GetCharacterClass(obj))->motionSpeed = m->start;
        m->active = 0;
        m->dir = 0;
    }
}
