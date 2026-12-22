#ifndef MANAGER_WINDMANAGER_H
#define MANAGER_WINDMANAGER_H

#include "common.h"

/* MANAGER wind manager (src/xff/MANAGER/windmanager.c): the wind emitters
 * and the wind they add up to at a point. */

typedef union {
    s128 q;
    float f[4];
} WindVec;

/* A wind definition from a script resource (0x18 bytes). */
typedef struct {
    int priority;
    int type;
    int followPos; /* 1: the emitter follows its geometry's position */
    float life;    /* seconds; negative lasts forever */
    float power;
    char *name;
} WindEffectData;

/* WindEffectData.type */
#define WIND_AMBIENT 0
#define WIND_DIRECTIONAL 1
#define WIND_RADIAL 2
#define WIND_NONE 4

typedef struct {
    int unk0;
    float power;
    float radius; /* sphere: full strength inside; box: near scale */
    float range;  /* sphere: no wind outside; box: far scale */
    WindVec pos;
    WindVec rot;
    WindVec size;
} WindParam;

/* WindEmitter.shape */
#define WIND_EMITTER_SPHERE 0
#define WIND_EMITTER_BOX 1
#define WIND_EMITTER_JUDGE_VOLUME 2

typedef struct {
    int shape;
    WindEffectData *data;
    int hasGeometry;
    int padC;
    char geometry[0x10]; /* script animation wind geometry pointer */
    char geometry2[0x40];
    WindParam param;
    int active;
    float time;
    int padA8[2];
    WindVec pos;
    WindVec dir;
    float power;
    int padD4[3];
    WindVec wind; /* ambient wind, or dir * power */
    int hasCallback;
    void (*callback)(void *);
    void *callbackArg;
    int padFC;
} WindEmitter;

typedef struct {
    WindEmitter base;
    float radiusSq;
    float rangeSq;
} WindEmitterSphere;

typedef struct {
    WindEmitter base;
    float inverse[16];
    WindVec nearSize;
    WindVec farSize;
    float rangeSq;
} WindEmitterBox;

typedef struct {
    WindEmitter base;
    void *volume;
} WindEmitterJudgeVolume;

typedef struct {
    char pad0[0xC];
    int count;
    WindEffectData *segments;
} WindSegmentSet;

WindEmitterSphere *dynamic_cast_to_wind_emitter_sphere(WindEmitter *e);
WindEmitterBox *dynamic_cast_to_wind_emitter_box(WindEmitter *e);
WindEmitterJudgeVolume *dynamic_cast_to_wind_emitter_judge_volume(WindEmitter *e);
void init_wind_manager(void);
void doit_wind_manager(float dt);
WindEffectData *get_wind_effect_data(unsigned int *resource, const char *name);
int is_eternal_wind(WindEffectData *data);
int boot_wind_emitter(WindEffectData *data, void *geometry, void (*callback)(void *), void *arg);
int boot_wind_emitter_by_box(WindEffectData *data, void *geometry, void (*callback)(void *),
                             void *arg);
int boot_wind_emitter_by_judge_volume(WindEffectData *data, void *volume,
                                      void (*callback)(void *), void *arg);
int stop_wind_emitter_geometry_pointer_reference(unsigned int i);
int stop_wind_emitter_callback(unsigned int i);
int end_wind_emitter(unsigned int i);
float *GetWindVector(float *length, void *pos);
void constructor_wind_effect_data(WindEffectData *data);
int is_ambient_directional_wind_emitter(WindEmitter *e);
WindEmitter *get_wind_emitter_direct(int i);
WindEffectData *get_wind_effect_data_direct(int i);
void add_wind_segment(void);
void free_wind_segment(WindSegmentSet *set);

#endif /* MANAGER_WINDMANAGER_H */
