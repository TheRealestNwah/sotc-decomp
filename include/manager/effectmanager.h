#ifndef MANAGER_EFFECTMANAGER_H
#define MANAGER_EFFECTMANAGER_H

typedef struct Ptn Ptn;
typedef struct {
    int unknown;
    signed int priority : 28;
    unsigned int flags : 4;
    char rest[88];
} FsEffect;
typedef struct {
    char bytes[96];
} FsEffectBytes;
typedef struct {
    FsEffect *effect;
    const signed char *playMode;
} EffectStart;
typedef struct FsEffectDemoParam {
    int pad0;
    unsigned int effect;
    unsigned int sub;
} FsEffectDemoParam;
typedef struct FsEffectState {
    FsEffect *effect;
    void *sub;
} FsEffectState;
typedef struct {
    char pad0[0x10];
    FsEffect *effect;
} FsEffectOwner;
typedef struct {
    int enabled;
    float nearDist;
    float farDist;
    float nearRate;
    float farRate;
    int r;
    int g;
    int b;
    int offset;
} FogParam;
typedef struct {
    char pad[0x10];
    FogParam *fog;
} FogEffect;

void fsEffectSetParamSheetSeg(unsigned int *reference);
void fogEffectSetParam(int arg0);
void effectReset(void);
void *fsEffectCreateSetScript(int a, int b, int c);
void *fsEffectCreateSetScriptSheetSeg(int unused, int b, unsigned int *reference);
void *fsEffectCreateSetScriptWithPlayMode(int unused, int priority, FsEffect *effect, const signed char *playMode);
void fsEffectManagerSetDemoParam(FsEffectDemoParam *param);
int fsEffectReset(void);
void fsEffectDefault(void);
void fsEffectManagerInit(void);
void initFsEffect(FsEffectOwner *owner);
void deleteFsEffect(void);
void initFogEffect(FogEffect *effect);
void deleteFogEffect(void);
int getCurrentFsEffect(void);

#endif /* MANAGER_EFFECTMANAGER_H */
