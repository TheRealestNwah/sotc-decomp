/* The MANAGER sound effect Source group (func_000DCEF0 .. func_000DDDE0), in
 * Original order: the sound manager, the se* play/stop/load
 * entry points, and the file's statics. The static functions after
 * seUnloadBDFile are the sepReq callbacks; they are declared up front for
 * their callers. sePlay3D's callback defaults to func_000DDA00 and a switch
 * on cbMode replaces it; __builtin_expect(cbMode, 0) gives the Original's
 * branch layout. sound3DCalc stays in sound3DCalc.c: the Original calls it by
 * name, so it is another source file. */

#include "port.h"

typedef struct Partition Partition;

typedef struct {
    char unknown00[8];
    unsigned int unknown08_0 : 18;
    unsigned int param : 10;
    unsigned int underWater : 1;
    unsigned int unknown08_29 : 3;
} SoundSource;

typedef struct {
    char unknown00[8];
    unsigned EE_LONG unknown08_0 : 37;
    unsigned int followGeometry : 1;
    unsigned EE_LONG unknown08_38 : 26;
    char unknown10[8];
    float volume;
    float currentVolume;
    char unknown20[0x24];
    SoundSource *source;
    void *geometry;
    char unknown4C[4];
    char position[0x10];
} Sound3D;

typedef struct {
    int start;
    int size;
} SoundDefinition;

typedef struct {
    void *owner;
    int definition;
} SoundEntry;

typedef struct {
    char unknown[0xC];
    int count;
    SoundDefinition *definitions;
} SoundLayout;

typedef struct {
    unsigned int ch : 5;
    unsigned int prog : 7;
    unsigned int pad12 : 2;
    unsigned int cbMode : 2;
    unsigned int kind : 2;
    unsigned int pad18 : 14;
} SeFlags;

typedef struct Se3D {
    char pad0[4];
    unsigned int link;
    SeFlags f;
} Se3D;

typedef struct {
    char pad0[0xC];
    int size;
} DldType;

typedef struct {
    char pad0[8];
    DldType *type;
    char padC[4];
    char *data;
} DldTable;

typedef struct {
    char pad0[0x1C];
    int bank;
} SepDef;

typedef struct {
    char pad0[4];
    int bank;
} SndBank;

typedef struct {
    char pad0[0x1C];
    SndBank *snd;
} SymObj;

typedef struct {
    int pad0;
    unsigned int handle;
    unsigned int a : 5;
    unsigned int b : 7;
    float volume;
} SepSource;

typedef struct {
    char pad0[0x10];
    int bank;
    union {
        struct {
            short a;
            short b;
        } s;
        int i;
        float f;
    } p;
    float vol0;
    float vol1;
    char pad20[0x24];
    SepSource *source;
} SepWork;

typedef struct SndSep {
    char pad0[0x18];
    float vol;
    float curVol;
    char pad20[0x3C - 0x20];
    void (*onStop)(struct SndSep *);
} SndSep;

typedef struct {
    EE_LONG words[8];
} Block64;

typedef struct {
    Block64 block;
    int a;
    int b;
} Snapshot;

typedef struct {
    char pad0[8];
    unsigned int flags;
} Info;

typedef struct Obj {
    char pad0[0x40];
    void (*fn)(void *);
    Info *info;
} Obj;

typedef struct {
    char pad0[0x44];
    Info *info;
    Obj *obj;
} Self;

typedef struct {
    int pad[2];
    unsigned int pad0 : 12;
    unsigned int loop : 1;
} SeInfo;

typedef struct {
    char pad[8];
    unsigned EE_LONG pad0 : 37;
    unsigned EE_LONG playing : 1;
    char pad10[0x30];
    int state;
    SeInfo *info;
} Se;

extern SoundLayout SH_SpuLayoutDEFAULT;
extern Partition rootPtn;
extern int *DldSysUndefSymbol;
extern SoundEntry *B_001502C0;
extern int B_001502C4;
extern char B_0014F8C0[];
extern int B_001502C8;
extern int B_001502CC;
extern int B_001502D0;
extern int B_001502D4;
extern void *B_001502D8;
extern void *B_001502DC;
extern Block64 *B_001502E0;
extern int B_001502E4;
extern int B_001502E8;
extern void (*D_00139E6C)(char *);

extern void iosJumpRecoverPoint(const void *, ...);
extern void *iosMallocAlign(Partition *, int, int);
extern void iosFree(void *);
extern void *memset(void *, int, unsigned int);
extern void sndSepSetVol(void *, float);
extern void sndSepInitTickParam(char *, int, int);
extern char *sndSepReq(void *, void *, void *, void *, void *, int, int);
extern void *sndSepPlayerSrh(int, int, int);
extern void *sndSepPlayerSrh2(int, int);
extern void sndSepStopReq(void *);
extern void sndSepStopTypeAll(int);
extern void sndSepSetDefaultParam(SepWork *);
extern char *sheetFileGetDataAdrs(void *);
extern void sheetFileRead(int, void *, int);
extern void sheetMgrDirectFileLoad(int, int, void *, int, int *);
extern int sndVabCreate(void);
extern void sndVabHDOpen(int, void *, int);
extern void sndVabHDClose(void *);
extern void sndVabDelete(void *);
extern void sndBDOpen(void *, void *, void *, int, int);
extern void sndBDClose(void *);
extern void testGetCamPos(void *, void *);
extern void GetGeometryPointerPosition(void *, void *);
extern int *getFogUnderWater(void);
extern void sound3DCalc(Sound3D *, void *, void *, void *);

static void *func_000DCEF0(char *, SoundDefinition *, int, void *, int, int);
static int func_000DD6C0(void);
static int T_000DD730(void);
static int func_000DD938(SepWork *);
static int func_000DDA00(Sound3D *);
static int func_000DDB08(Sound3D *);
static int func_000DDC08(Sound3D *);
static int func_000DDD28(SndSep *);
static void func_000DDD78(char *);
static void func_000DDDE0(Self *);

static inline int allocSpu(SoundDefinition *bd, int *slot, void *hd)
{
    SoundEntry *e = 0;
    SoundEntry *f;
    int start;
    int end;
    int i;

    for (i = 0; i < B_001502C4; i++) {
        e = &B_001502C0[i];
        *slot = (int)e;
        if (e->definition == (int)bd)
            goto found;
    }
    iosJumpRecoverPoint("chkAllocSpuAdrs: layout info\244\254\270\253\311\325\244\253\244\352\244\336\244\273\244\363\244\307\244\267\244\277 %p\n", bd);
found:
    if (e->owner != 0)
        return 1;
    start = ((SoundDefinition *)e->definition)->start;
    end = start + (((SoundDefinition *)e->definition)->size << 10);
    for (i = 0; i < B_001502C4; i++) {
        f = &B_001502C0[i];
        if (f->owner != 0 && ((SoundDefinition *)f->definition)->start < end
            && start < ((SoundDefinition *)f->definition)->start + (((SoundDefinition *)f->definition)->size << 10))
            return 1;
    }
    e->owner = hd;
    return 0;
}

static void *func_000DCEF0(char *hd, SoundDefinition *bd, int size, void *flag, int t0, int t1)
{
    char *snd = *(char **)(hd + 0x1C);
    int *slot;
    int data;
    int addr;

    if (snd == 0)
        iosJumpRecoverPoint("_seLoadBDFile: hd file\244\254\300\350\244\313\275\351\264\374\262\275\244\265\244\354\244\306\244\244\244\336\244\273\244\363\n");
    if (flag != 0) {
        B_001502D8 = flag;
    } else {
        B_001502CC = t0;
        B_001502D0 = 0;
        B_001502D4 = t1;
    }
    B_001502C8 = size;
    slot = (int *)(snd + 0x18);
    data = bd->start;
    *slot = 0;
    if ((bd->size << 10) < size)
        addr = 0;
    else
        addr = allocSpu(bd, slot, hd) == 0 ? data : 0;
    if (addr != 0) {
        *(int *)(snd + 0x10) = addr;
        *(int *)(snd + 0x14) = size;
        B_001502DC = iosMallocAlign(&rootPtn, 0x10000, 0x40);
        if (B_001502DC == 0)
            iosJumpRecoverPoint("_seLoadBDFile: ee\244\313\305\276\301\367\316\316\260\350\244\254\263\316\312\335\244\307\244\255\244\336\244\273\244\363\244\307\244\267\244\277.\n");
        {
            /* The Original forms &B_001502DC, then sets $a0, loads $a2 and sets $t0 in that order. */
            void *fn = flag != 0 ? (void *)func_000DD6C0 : (void *)T_000DD730;
            register char *s REGPIN("$4") = snd;
            register void *bb REGPIN("$6");
            register int tt REGPIN("$8");
            ASM_BARRIER_VOLATILE("" : "+r"(s) : "r"(&B_001502DC));
            bb = B_001502DC;
            ASM_BARRIER_VOLATILE("" : "+r"(bb));
            tt = t1;
            sndBDOpen(s, fn, bb, 0x10000, tt);
        }
        iosFree(B_001502DC);
        return snd;
    } else {
        void *p = *(void **)(snd + 0xC);
        sndVabHDClose(snd);
        iosFree(p);
        sndVabDelete(snd);
        return 0;
    }
}

static inline char *sepReq3D(void *f1, void *f2, void *f3, void *f4, int u, Se3D *id)
{
    if ((int)id == u)
        return 0;
    return sndSepReq(f1, f2, f3, id, f4, 0, 0);
}

char *sePlay3D(Se3D *se, int a, int b, int c)
{
    void *cb = func_000DDA00;
    char *ret;
    switch (__builtin_expect(se->f.cbMode, 0)) { case 0: break; case 1: cb = func_000DDC08; break; default: cb = func_000DDB08; }

    B_001502E0 = (Block64 *)a;
    B_001502E4 = b;
    B_001502E8 = c;
    if (se->f.kind != 0) {
        unsigned int *lp = &se->link;
        unsigned int l = *lp;
        DldTable *m;
        SymObj *o;
        if ((l & 0x3FFFF) != 0)
            m = *(DldTable **)((char *)lp - (l & 0x3FFFF));
        else
            m = 0;
        if (m != 0 && m != (DldTable *)DldSysUndefSymbol)
            o = (SymObj *)(m->data + ((l >> 18) & 0xFFF) * m->type->size);
        else
            o = 0;
        if (o != 0) {
            if (se->f.kind != 2) {
                void *h = sndSepPlayerSrh(o->snd->bank, se->f.ch, se->f.prog);
                if (h != 0) {
                    if ((*(unsigned short *)((char *)se + 0xA) & 3) == 1)
                        return 0;
                    sndSepStopReq(h);
                }
            } else {
                if (sndSepPlayerSrh2(o->snd->bank, se->f.ch) != 0)
                    return 0;
            }
        }
    }
    ret = sepReq3D(func_000DD938, cb, func_000DDDE0, func_000DDD78, *DldSysUndefSymbol, se);
    if (D_00139E6C != 0 && ret != 0)
        D_00139E6C(ret);
    return ret;
}

static inline char *sepReq(void *f1, void *f2, int u, int id, int mode)
{
    if (id == u)
        return 0;
    return sndSepReq(f1, f2, 0, (void *)id, 0, mode, 0);
}

char *sePlayStageEnv(int id, int val)
{
    char *s = sepReq(func_000DD938, func_000DDD28, *DldSysUndefSymbol, id, 2);
    if (s == 0)
        return 0;
    *(int *)(s + 0x3C) = val;
    return s;
}

void initSoundManager(void)
{
    int count = SH_SpuLayoutDEFAULT.count;
    int *definitions = (int *)SH_SpuLayoutDEFAULT.definitions;
    int size = count * sizeof(SoundEntry);
    int i;
    B_001502C0 = iosMallocAlign(&rootPtn, size, 4);
    memset(B_001502C0, 0, size);
    for (i = 0; i < count; ++i)
        ((int *)B_001502C0)[i * 2 + 1] = (int)&definitions[i * 2];
    B_001502C4 = count;
    sndSepInitTickParam(B_0014F8C0, 32, 80);
}

char *sePlay(int id)
{
    return sepReq(func_000DD938, 0, *DldSysUndefSymbol, id, 0);
}

char *sePlaySystemSound(int id)
{
    return sepReq(func_000DD938, 0, *DldSysUndefSymbol, id, 1);
}

void seSetVol(void *arg0, float fparg0)
{
    (*(float *)((char *)(arg0) + 0x18)) = fparg0;
}

void seStop(char *object)
{
    *(int *)(object + 0x40) = 0;
    sndSepStopReq(object);
}

void seStopLoopType(Se *se)
{
    if (se->info->loop == 1) {
        se->state = 0;
        sndSepStopReq((char *)se);
    } else {
        se->playing = 0;
        se->state = 0;
    }
}

void seSopStageTypeAll(void)
{
    sndSepStopTypeAll(2);
}

void seSetDebugTrigFunc(int arg0)
{
    D_00139E6C = (void (*)(char *))arg0;
}

int seLoadHDFile(int file, int unused, int size)
{
    char *data = sheetFileGetDataAdrs((void *)file);
    void *buf = iosMallocAlign(&rootPtn, size, 16);
    int vab = sndVabCreate();

    if (file) {
        sheetFileRead(file, buf, size);
    } else {
        int status;

        sheetMgrDirectFileLoad(0, 0, buf, size, &status);
        while (status != 0xDEAF && status != 0xDEB0)
            ((void (*)(void))0)();
    }
    sndVabHDOpen(vab, buf, size);
    *(int *)(data + 0x1C) = vab;
    return vab;
}

static int func_000DD6C0(void)
{
    int n;
    register int ret REGPIN("$2") = 0;

    n = B_001502C8 > 0x10000 ? 0x10000 : B_001502C8;
    if (B_001502C8 > 0) {
        sheetFileRead((int)B_001502D8, B_001502DC, n);
        B_001502C8 -= n;
        ret = n;
    }
    return ret;
}

static int T_000DD730(void)
{
    int n = B_001502C8;
    int st;

    if (n > 0x10000) {
        n = 0x10000;
    }
    if (B_001502C8 <= 0) {
        return 0;
    }
    sheetMgrDirectFileLoad(B_001502CC, B_001502D0, B_001502DC, n, &st);
    while (st != 0xDEAF && st != 0xDEB0) {
        ((void (*)(void))B_001502D4)();
    }
    B_001502C8 -= n;
    B_001502D0 += n;
    return n;
}

static inline void *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != (char *)DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        char *definition = *(char **)(module + 8);
        char *data = *(char **)(module + 0x10);
        return data + index * *(int *)(definition + 0xC);
    }
    return 0;
}

#ifdef TARGET_PC
/* A sheet load callback: what it returns is stored and later handed to seUnloadBDFile. The PS2 leaves
 * func_000DCEF0's result in $v0. */
void *seLoadBDFile(void *sheet, int unused, int dest)
#else
void seLoadBDFile(void *sheet, int unused, int dest)
#endif
{
    char *adrs = sheetFileGetDataAdrs(sheet);

#ifdef TARGET_PC
    return
#endif
    func_000DCEF0(adrs, resourceData((unsigned int *)(adrs + 0x18)), dest, sheet, 0, 0);
}

void seUnloadBDFile(int a, int b, char *v)
{
    void *p;
    if (v == 0)
        return;
    **(int **)(v + 0x18) = 0;
    sndBDClose(v);
    p = *(void **)(v + 0xC);
    sndVabHDClose(v);
    iosFree(p);
    sndVabDelete(v);
}

static inline void *dldElement(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    DldTable *t = off != 0 ? *(DldTable **)((char *)h - off) : 0;
    return (t != 0 && t != (DldTable *)DldSysUndefSymbol) ? t->data + ((*h >> 18) & 0xFFF) * t->type->size : 0;
}

static int func_000DD938(SepWork *work)
{
    SepSource *source = work->source;
    SepDef *def = dldElement(&source->handle);
    if (def == 0)
        return -1;
    if ((work->bank = def->bank) == 0)
        return -1;
    work->p.s.a = source->a;
    work->p.s.b = source->b;
    work->vol1 = work->vol0 = source->volume;
    sndSepSetDefaultParam(work);
    return 0;
}

static inline void update(Sound3D *sound)
{
    float camPos[4];
    float camMtx[4][4];
    void *geometry = sound->geometry;
    SoundSource *source = sound->source;
    float volume;

    testGetCamPos(camPos, camMtx);
    if (sound->followGeometry)
        GetGeometryPointerPosition(sound->position, geometry);
    if (!source->underWater) {
        volume = sound->volume;
        sound->currentVolume = *getFogUnderWater() ? volume * 0.6f : volume;
    } else {
        if (!*getFogUnderWater())
            sound->currentVolume = 0;
        else
            sound->currentVolume = sound->volume;
    }
    sound3DCalc(sound, sound->position, camPos, camMtx);
}

static int func_000DDA00(Sound3D *sound)
{
    float camPos[4];
    float camMtx[4][4];
    void *geometry = sound->geometry;
    SoundSource *source = sound->source;
    float volume;

    testGetCamPos(camPos, camMtx);
    if (sound->followGeometry)
        GetGeometryPointerPosition(sound->position, geometry);
    if (!source->underWater) {
        volume = sound->volume;
        sound->currentVolume = *getFogUnderWater() ? volume * 0.6f : volume;
    } else {
        if (!*getFogUnderWater())
            sound->currentVolume = 0;
        else
            sound->currentVolume = sound->volume;
    }
    sound3DCalc(sound, sound->position, camPos, camMtx);
    return 3;
}

static int func_000DDB08(Sound3D *sound)
{
    update(sound);
    return 0;
}

static int func_000DDC08(Sound3D *sound)
{
    update(sound);
    sound->followGeometry = 0;
    return 0;
}

static int func_000DDD28(SndSep *s)
{
    if (s->onStop != 0)
        s->onStop(s);
    s->curVol = s->vol;
    sndSepSetVol(s, 1.0f);
    return 0;
}

static void func_000DDD78(char *p)
{
    Snapshot *dst = *(Snapshot **)(p + 0x48);
    dst->block = *B_001502E0;
    dst->a = B_001502E8;
    dst->b = B_001502E4;
}

static void func_000DDDE0(Self *s)
{
    Obj *o = s->obj;

    if (!((s->info->flags >> 12) & 1)) {
        if (o->fn != 0)
            o->fn(o->info);
    }
}
