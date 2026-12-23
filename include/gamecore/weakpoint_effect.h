#ifndef GAMECORE_WEAKPOINT_EFFECT_H
#define GAMECORE_WEAKPOINT_EFFECT_H

#include "port.h"
#include "dld.h"
#include "damage_class.h"
#include "game_object.h"
#include "object_class.h"
#include "script_class.h"
#include "gc_global.h"
#include "common.h"

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

typedef struct {
    float x, y, z;
} Vec3;

/* Skinning weights of one vertex: three fractions with the bone numbers in their integer parts, and the count. */
typedef struct {
    float x, y, z;
    int n;
} Weight;

typedef struct {
    char pad0[0x18];
    union {
        EE_LONG flags;
        struct {
            int lo;
            unsigned int n;
        } w;
    } u;
    char pad20[0x100];
} Mat;

typedef struct {
    unsigned int size;
    int pad4;
    int mat;
    int padC;
    unsigned int *data;
    char pad14[0xC];
} Mesh;

typedef struct {
    char pad0[0x18];
    int flags;
    char pad1C[0x34];
    Mat *mat;
    char pad54[0xC];
    Mesh *mesh;
} Model;

typedef struct {
    char pad0[0x144];
    char **res;
    char pad148[0x18];
    float (*mtx)[4][4];
} Layout;

/* One blood drop: colour, velocity, frames left and the vertex colour it writes to. */
typedef struct {
    Vec4 col;
    Vec4 vel;
    int life;
    int offset;
    int pad28[2];
} BloodWork;

typedef struct {
    float pos[10][16];
    float val[10];
    int count;
} DamageWork;

/* Same layout as DamageWork; the store through it forces count to be reloaded. */
typedef union {
    DamageWork s;
    char raw[0x2AC];
} DamageWorkAlias;

/* The film burn texture, whose palette scrolls. MANAGER texture.h has these in full. */
typedef struct {
    char pad0[0x8];
    short clutScroll;
    short clutTimer;
} FilmTexWork;

/* Drawing settings, which end in the palette scroll. */
typedef struct {
    char pad0[0x40];
    unsigned int start; /* 0x40 */
    unsigned int end;
    int period;
    int step;
    int interpolate;
} FilmTexParam;

typedef struct {
    char pad0[0xC];
    FilmTexWork *work;
    char pad10[0x10];
    FilmTexParam param; /* 0x20 */
} FilmTex;

/* One particle emitter of a weak-point effect. */
typedef struct {
    int id;
    char *emitter;
    int state;
    void *self;
} EffectSlot;

/* The glow on one weak point (kind 0) or trigger point (kind 1). */
typedef struct {
    int kind;
    int state;
    int index;
    int active;
    float target;
    float level;
    float time;
    EffectSlot slot[4];
    EffectSlot contact;
    void *lws;
    float b;
    float c;
} WeakPointEffect;

typedef struct {
    int kind;
    int slot;
    char pad8[0x8];
    char param[0x10];
} WeakHit;

typedef struct {
    float v;
    char pad4[0x74];
} WeakPointLevel;

typedef struct {
    int values[2];
} SheetList;

typedef union {
    float f;
    int i;
} FloatOrInt;

typedef struct {
    int frame;
    int vol;
    int seq;
} SeqEnt;

extern char rootPtn[];
extern char ZeroPoint[];
extern char IdentityQuaternion[];
extern char InitialGeometryPointer[];
extern char RO_0017D2C8[];
extern char RO_0017D2F0[];
extern char RO_0017D300[];

extern WeakPointEffect B_0018A9B0[8];
extern WeakPointLevel B_0018A9C4[];
extern DamageWork B_0018A6C0;
extern char B_0018A970[];
extern int B_0018A968;
extern float D_0017A9D0;
extern float D_0017A9D4;
extern float D_0017A9D8;
extern int D_0017A9DC;
extern Vec4 D_0017A9E0;
extern char D_0017A9E4[];
extern char D_0017A9E8[];
extern int D_0017A9F0;
extern unsigned char D_0017A9F4[];
extern int D_0017AB70[];
extern float D_0017ABA4;
extern float D_0017ABA8;
extern float D_0017ABAC;
extern int D_0017ABB0;

extern int SParticleSheetData_S_WEAKNESS_BASE;
extern int SParticleSheetData_S_WEAKNESS_PARTICLE;
extern int SParticleSheetData_S_WEAKNESS_FLARE;
extern int SParticleSheetData_S_WEAKNESS;
extern int SParticleSheetData_S_WEAKNESS_CONTACT;
extern int SParticleSheetData_S_TRIGGER_BASE;
extern int SParticleSheetData_S_TRIGGER_PARTICLE;
extern int SParticleSheetData_S_TRIGGER_FLARE;
extern int SParticleSheetData_S_TRIGGER;
extern int SParticleSheetData_S_TRIGGER_CONTACT;
extern void *ScriptAnimationObjDef_BOSS_WEAKNESS_LIGHT;
extern void *ScriptAnimationObjDef_FILM_BURN_TEST;
extern int FsEffect_FILM_BURN;
extern int SeList_film_burn;
extern int AdpcmSeq_DEMO_ED1_C0, AdpcmSeq_DEMO_ED1_C12, AdpcmSeq_DEMO_ED2_C17;
extern GameObject *GameObject_DEMO_END_STARTER;
extern GameObject *GameObject_DORMIN_MORPH;
extern GameObject *GameObject_GIRL_END;
extern GameObject *GameObject_GUARD_A;
extern GameObject *GameObject_GUARD_B;
extern GameObject *GameObject_GUARD_C;
extern GameObject *GameObject_GUARD_D;
extern GameObject *GameObject_GUARD_E;
extern GameObject *GameObject_HORSE_B;
extern GameObject *GameObject_HORSE_C;
extern GameObject *GameObject_HORSE_D;
extern GameObject *GameObject_HORSE_E;
extern GameObject *GameObject_HORSE_F;
extern GameObject *GameObject_HORSE_G;
extern GameObject *GameObject_PLAYER_A_DEMO;
extern GameObject *GameObject_PLAYER_A_DEMO_BLACK;
extern GameObject *GameObject_SHARMAN;
extern GameObject *GameObject_SMOKE_MAN;
extern GameObject *GameObject_SMOKE_MAN_B;
extern GameObject *GameObject_SMOKE_MAN_C;
extern GameObject *GameObject_SMOKE_MAN_D;
extern GameObject *GameObject_SMOKE_MAN_E;
extern char *SDemoStationedMotOriData_ENDDEMO_CAMERA, *SDemoStationedMotOriData_ENDDEMO_PLAYER,
    *SDemoStationedMotOriData_ENDDEMO_PLAYER_BLACK, *SDemoStationedMotOriData_ENDDEMO_GIRL,
    *SDemoStationedMotOriData_ENDDEMO_DORMIN, *SDemoStationedMotOriData_ENDDEMO_SMOKE_MAN_A,
    *SDemoStationedMotOriData_ENDDEMO_SMOKE_MAN_B, *SDemoStationedMotOriData_ENDDEMO_SMOKE_MAN_C,
    *SDemoStationedMotOriData_ENDDEMO_SMOKE_MAN_D, *SDemoStationedMotOriData_ENDDEMO_SMOKE_MAN_E,
    *SDemoStationedMotOriData_ENDDEMO_SHARMAN, *SDemoStationedMotOriData_ENDDEMO_GUARD_A,
    *SDemoStationedMotOriData_ENDDEMO_GUARD_B, *SDemoStationedMotOriData_ENDDEMO_GUARD_C,
    *SDemoStationedMotOriData_ENDDEMO_GUARD_D, *SDemoStationedMotOriData_ENDDEMO_GUARD_E,
    *SDemoStationedMotOriData_ENDDEMO_HORSE_B, *SDemoStationedMotOriData_ENDDEMO_HORSE_C,
    *SDemoStationedMotOriData_ENDDEMO_HORSE_D, *SDemoStationedMotOriData_ENDDEMO_HORSE_E,
    *SDemoStationedMotOriData_ENDDEMO_HORSE_F, *SDemoStationedMotOriData_ENDDEMO_HORSE_G,
    *SDemoStationedMotOriData_ENDDEMO_LWS;

extern void *_SCRSetupLWS(void *, int, void *, void *, void *);
extern void _SCRStartLWS(void *, int, int, int);
extern void *_SCRSetupLWSIgnorePause(void *, int, void *, void *, void *);
extern void _SCRStartLWSIgnorePause(void *, int, int, int);
extern int *_SCRMallocAlign(void *, int, int);
extern int _SCRStartLwsDemoOrient(int, char *, int, int);
extern ScriptAnimation *GetScriptAnimationClass(void *);
extern void SetGameLightUserParam(void *, void *);
extern void SetGameLightUserFunc(void *, void *);
extern int chkBossWeakTexExist(int);
extern int chkBossTrigTexExist(int);
extern int get_particle_effect_id_from_sheet(int sheet);
extern int boot_particle_emitter(int effect, void *param, void *onEnd, void *idOut);
extern void *get_particle_emitter_from_emitter_id(int id);
extern void set_npe_blend_ratio_particle_emitter(int sheet, int emitter, float ratio);
extern int stop_particle_emitter_geometry_pointer_reference(int id, int emitter);
extern int end_particle_emitter(int id, int emitter, int flag);
extern void SetGeometryPointerGlobalState(void *, void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern void CopyGeometryPointer(void *dst, void *src);
extern void *gcCreateScriptObj(void *, void *, void *, int, int, int, char *);
extern void isysRequestDeleteObj(void *);
extern int isysGetThisSubThread(void);
extern void isysAddGroupWithLinkParam(int, int, int, int);
extern void iosFree(void *);
extern void *iosMallocAlign(void *, int, int);
extern void *iosCreatePartition(void *, int);
extern void createParamMenu(void *, int);
extern DamageClass *GetDamageClass(void *);
extern char *GetCharacterClass(void *);
extern ObjLayout *GetLayoutClass(void *);
extern ScriptLayout *GetScriptLayoutClass(int);
extern ScriptCharacter *GetScriptCharacterClass(int);
extern char *bossStatGetActiveBoss(void);
extern void setBossDeathEffect(int, int, float);
extern void fsEffectCreateSetScriptSheetSeg(void *, void *, char *);
extern void fsEffectSetParam(int);
extern char *texSearchMopByName(char *);
extern void texClutReset(char *);
extern int texClutScrollOne(char *, char *, char *, char *, int, int);
extern void PauseGame(int);
extern void ReleaseGame(int);
extern void sePlaySystemSound(int);
extern void fadeOut(int wait, int pause, float t);
extern void fadeIn(int wait, int release, float t);
extern int fadeCheck(void);
extern void scrRun(void);
extern void scrRunM(int);
extern void FinishDemoCameraOrient(int);
extern int SetCharacterObjDemoMotionMode(int, int, int, float);
extern void SetScriptLayoutObjLetterProcMode(int, int);
extern void SetScriptObjDeleteCallBackFunc(int, void *, void *);
extern int PlayDemoCameraOrient(int, char *, int, int, int, float);
extern int CheckDemoCameraOrientFinished(int);
extern int demoscrCheckDemoFinish(void);
extern int demoscrCheckDemoCutSkip(void);
extern void demoManBootRequest(int);
extern int demoManBootChk(int);
extern int demoManChkLoadFinish(int);
extern void demoManStart(int, int);
extern void demoManSkip(int, int);
extern void demoManEnd(int);
extern int get_game_camera(int);
extern int get_main_cameraman(void);
extern int get_main_cameraman_camera_obj(void);
extern void begin_stream_lws_movie_playing_game_camera(int);
extern void end_stream_lws_movie_playing_game_camera(int);
extern void endingflowStartAdpcmSeq(SeqEnt *);
extern void endingflowTickAdpcmSeq(int);
extern void endingflowEndAdpcmSeq(int);
extern void endingflowDemoEnd(void);
extern void setNowLoadingMessageDisplayFlag(int);

void dynamicstest(void);
void effectSetDamageWork(void *obj, float v);
void effect_blood_free(void *allocation);
BloodWork *effect_blood_init(void *heap, int n, float x, float y, float z, float a, float b, float c);
void effect_blood_frame(BloodWork *w, int base);
void effect_blood_set(void *obj, void *target, float scale);
void createBossBloodParamMenu(void);
int getEffectBloodWorkSize(int n);
float getWeakPointEffectIntensity(int i);
float getTriggerPointEffectIntensity(int index);
void boot_weakpoint_effect(WeakHit *hit, float a, float b, float c);
void boot_weakpoint_hit_effect(WeakHit *hit);
void init_weakpoint_effect(void);
void fadeout_weakpoint_effect(void);
void cancel_fadeout_weakpoint_effect(void);
void end_weakpoint_effect(void);
void effect_death(void *o);
void effectClearDamageWork(void);
int effectGetDamageWork(void **out);
void *getBloodEffectEnableFlag(void);
void *getWeakGlowSpeed(void);
void *getWeakGlowTime(void);
void *getTrigGlowTime(void);
void *StartFilmBurn(void);
void demo_end(void);

#endif
