#ifndef GAMECORE_DEMO_CAMERA_H
#define GAMECORE_DEMO_CAMERA_H

#include "common.h"

typedef struct {
    long v[6];
} CamFinBase;

typedef struct {
    char pad0[0x180];
    float dt;
    char pad184[0x1AC - 0x184];
    int demoSync;
    char pad1B0[0x340 - 0x1B0];
    union {
        CamFinBase base;
        s128 vectors[3];
    } camera;
    s128 current;
} DemoGlobals;

typedef union {
    float f[3];
    int i[3];
} Vec3U;

typedef struct {
    float arg;
    void (*func)(float);
} DemoCallback;

typedef struct {
    float arg;
    void (*func)(float);
    int done;
} DemoCutCallback;

typedef struct {
    unsigned int pad0;
    unsigned int lws;
    unsigned int caption;
    unsigned int effect;
    DemoCallback callbacks[2];
    DemoCutCallback cut;
} DemoCameraRes;

typedef struct {
    char pad0[0x14];
    unsigned int *handle;
    char pad18[8];
} OrientInfo;

typedef struct {
    char pad0[0x10];
    s128 dir;
    int f20;
    int f24;
    int *obj;
    int anim;
    int forward;
    int demo;
    int finished;
    float time;
    int cut;
    float speed;
} DemoCamObj;

typedef struct {
    int tex;
    int *hidden;
    int state;
    int style;
    int pos;
    int layer;
    float len;
    float fadeIn;
    float fadeOut;
    float alpha;
    float time;
    void (*onFinish)(void);
    int *count;
} CaptionJob;

typedef union {
    struct { int x, y, w, h; };
    float f[4];
    long long d[2];
} CaptionRect;

typedef struct {
    unsigned int h;
    char pad4;
    unsigned char style;
    unsigned short pos;
    float start;
    float end;
    float fadeIn;
    float fadeOut;
} CaptionEnt;

typedef struct CaptionCtx {
    unsigned int *table;
    int parent;
    int *done;
    int prio;
    int time;
    int hidden;
    struct CaptionCtx *next;
} CaptionCtx;

extern DemoGlobals gcGlobalVar;
extern int rootPtn;
extern void *iosMallocAlign(void *, int, int);
extern int *_gcCreateChildScriptObj(void *, void *, void *, int, int, int, void *, int);
extern void SetScriptObjDeleteCallBackFunc(void *, void *, void *);
extern void scrRun(void);
extern int *DldSysUndefSymbol;

static inline char *dldResolve(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;
    return t != 0 && t != DldSysUndefSymbol ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

void st_camfinalizer(void);
DemoCamObj *PlayDemoCameraOrient(int a, int b, s128 *dir, void *parent, int e, float f);
void FinishDemoCameraOrient(DemoCamObj *d);
void SkipCutDemoCameraOrient(DemoCamObj *obj);
int CheckDemoCameraOrientFinished(DemoCamObj *obj);
void *getDemoEnableFlag(void);
void SetCaptionPauseFlag(int arg0);
int DisplayCaptionTable(int table, int arg1);
int DisplayCaptionTableChild(int table, int parent, int arg1);
int DisplayCaptionTableBlock(int table, int parent, int a2, int *layer);
int DisplayCaptionTableBlockWithDlLayer(int table, int a1, int a2, int a3, int *layer);
void CancelCaptionSubThreadAll(void);
void QuitCaptionSubThreadAll(void);

#endif
