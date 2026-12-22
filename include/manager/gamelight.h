#ifndef MANAGER_GAMELIGHT_H
#define MANAGER_GAMELIGHT_H

typedef int s128 __attribute__((mode(TI)));
typedef float Vec4[4] __attribute__((aligned(16)));

typedef union {
    s128 q;
    float f[4];
    int i[4];
} LightVec;

/* GameLight.flags */
#define GAME_LIGHT_POINT_MASK 0x3
#define GAME_LIGHT_USES_DIR 0x4 /* lights along its own direction */
#define GAME_LIGHT_SPOT_MASK 0x1C
#define GAME_LIGHT_UPDATED 0x10000
#define GAME_LIGHT_ENVELOPE 0x20000

/* A point or spot light in the stage, behind its 0x20-byte object header. */
typedef struct GameLight {
    LightVec pos;
    LightVec rot;
    union {
        unsigned char rgba[4];
        int word;
    } color;
    float power;
    float range;
    unsigned int flags;
    int id;
    float distanceLimit; /* range squared */
    unsigned char brightness;
    unsigned char available;
    char pad3A[2];
    int savedColor;
    float impact; /* |brightness * power|, before distance falloff */
    float cosOuter;
    float cosInner;
    float nearLimit; /* squared; a spot light has no effect closer than this */
    int userParam;
    void (*userFunc)(struct GameLight *);
} GameLight;

/* A light update's parameters; they follow a 0x10-byte header. */
typedef struct {
    LightVec pos;
    LightVec rot;
    float power;
    float range;
    float color[3];
    signed char unk34;
    char pad35[3];
    float cosInner;
    float cosOuter;
    float nearLimit;
} GameLightParam;

typedef struct {
    int type;
    int id;
    int *res;
} GameLightDef;

/* A light picked for one lit object. */
typedef struct {
    LightVec pos;
    LightVec dir;
    LightVec color;
    int flags;
    int id;
    float impact;
    float range;
} WorkLight;

/* How a light reaches the lit object. */
typedef struct {
    LightVec pos;
    float distance;
    float impact;
    int isSide;
    float cosine;
    float fade;
} LightHit;

/* The part of the light collection's work that ExecGameLight uses. */
typedef struct {
    char pad0[0x20];
    LightHit hit;
    char pad50[0x400];
    WorkLight side;
    char pad490[0x90];
    int count;
    char pad524[0x2A0];
    GameLight *list[1];
} GameLightContext;

typedef struct {
    LightVec pos;
    float unk10;
    float radius;
} LitObject;

typedef struct {
    char p0[0x2C];
    int enable;
    unsigned char mode;
    char p31[0xF];
} LightSlot;
typedef struct {
    LightSlot slots[3];
    char pC0[0x50];
    int flags;
    char *name;
    char p118[8];
    int p120;
    int p124;
    char p128[0x1C];
    int p144;
} GlobalLightWork;
typedef struct {
    int type;
    int name;
    int *res;
} GlobalLightDef;

int *getColLightDebugSts(void);
int GetColLightDebugSts(void);
void UpdateClipGameLight(GameLight *light, char *update);
void ExecGameLight(LitObject *obj, int isSide, GameLightContext *work);
int NewCreateGameLightClass(int flags, int id);
void deleteGameLightObj(void);
GameLight *GetGameLightClass(unsigned char *obj);
void SetGameLightAvailable(GameLight *light, signed char available);
void *AddGaLightMan(GameLightDef *def, void *arg);
void ForceGameLightFlagEnvelope(GameLight *light);
int IsEnvelopeGameLightType(GameLight *light);
void UpdateGameLight(GameLight *light, char *update);
void CalcColorParamGameLight(GameLight *light);
void GameLightCalcOutSideParam(GameLight *light);
void ForceDelGameLighObj(unsigned char *obj);
void SetGameLightUserParam(GameLight *light, int param);
void SetGameLightUserFunc(GameLight *light, void (*func)(GameLight *));
void InitGameLightClass(void);
float GameLightCalcImpact(GameLight *light, float distance);
GlobalLightWork *AddGlLightMan(GlobalLightDef *def, int arg);

#endif /* MANAGER_GAMELIGHT_H */
