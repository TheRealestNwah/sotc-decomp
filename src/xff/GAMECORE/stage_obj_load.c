#ifdef TARGET_PC
#include "vu0_gpr.h"
#endif
/* GAMECORE stage object loading: loadObj creates the runtime object for one layout entry, and the
 * reload task swaps the stage's segment and loads its layout table. */

#include "port.h"
#include "script_ctrl_def.h"
#include "dld.h"
#include "gc_global.h"
#include "object_class.h"
#include "script_class.h"
#include "vu0.h"
#include "gamecore/stage_obj_load.h"

extern int _GameObject, _SpecialEffect, _SCREventData, _PathObject, _LayoutObjDef, _AliasLayoutObjDef, _ScriptLayoutObjDef, _ScriptCharObjDef, _ScriptAnimationObjDef, _LightObjDef, _AmbientTextureDef, _ScriptSpriteObjDef, _ScriptSpriteMenuObjDef, _ScriptLwsorientObjDef, _SCameraLwsAnimationParam, _SlowGroupNameDef, _SlowGroupDef, _AnimObjSegmentDef, _AdpcmPackage;
extern int _SkelFocusDef;
extern ScriptCtrlDef *ScriptCtrlDef_SCRGflagOnStart;
extern int B_001885C0;
extern int B_001885C4;
extern s128 B_001885D0;
extern s128 B_001885E0;
extern float D_0017A2B8[];
extern int D_0017A2C0;
extern int D_0017A2C4;
extern int D_0017A2C8;
extern char SH_StageDataDEFAULT[];
extern char rootPtn[];
extern s128 IdentityQuaternion;
extern s128 ZeroPoint;

extern int *isysGroupForFirst(void *, int);
extern int *isysGroupForNext(int *, int);
extern void isysGroupForExit(void *, int);
extern void isysRequestDeleteObj(void *);
extern void scrRun(void);
extern void scrRunM(int);
extern void iosResetCpuRapCounter(int);
extern void *createSpecialEffectObj(void *, void *, void *);
extern int GetStageAreaNumberByPos(void *);
#ifdef TARGET_PC
extern void *createEventScriptObj(void *, int, void *);
#define createEventScriptObj(heap, extra, def) createEventScriptObj(heap, extra, &(def))
#else
extern void *createEventScriptObj(void *, int, EventArg);
#endif
extern void *_isysCreateObj(void *, int, int, int, void *, int);
extern void delISysPathObj();
extern int initISysPathObj(void *, void *, void *, int);
extern int isysAddGroupWithLinkParam(void *, void *, int, int);
extern void *initLayoutObj(const char *, void *, void *, void *);
extern void *GetGeometryPointerObject(void *);
extern void *initAliasLayoutObj(void *, void *, void *, void *, void *, void *, int);
extern void *initScriptLayoutObj(void *, void *, void *, int, void *, int, int);
extern void *initScriptCharObj(void *, void *, void *, void *, void *, void *, void *, int);
extern void *initScriptAnimationObj(void *, void *, void *, void *, void *, int, void *, void *, int);
extern void *initLightObj(void *, void *, void *);
extern void *initAmbientLightObj(void *, void *, int);
extern void *initScriptSpriteObj(void *, void *, int, int, void *, int);
extern void *initScriptSpriteMenuObj(void *, void *, int, int, void *, int);
extern void *initScriptLwsorientObj(void *, void *, void *, void *, void *, void *, void *, int, int);
extern void *GetScriptPriorityGroup(void *);
extern void _isysDeleteGroup(void *, void *, int);
extern void AddDefaultAIGroup(void *);
#ifdef TARGET_PC
#define AddDefaultAIGroup(a, ...) ((int (*)())AddDefaultAIGroup)(a, 0, 0, 0)
#endif
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void nico_defaultAI();
extern void st_motionsyncanimation();
extern void st_playObjAnim();
extern int GetSkeletonFocusNode(unsigned int *);
extern ObjCharacter *GetCharacterClass(void *);
extern ScriptAnimation *GetScriptAnimationClass(void *);
extern void *GetScriptAnimationObjChildObjWithName(void *, int);
extern void *GetLayoutObjChildWithName(void *, int);
extern void GetQuaternionByDegEulerYXZ(void *, float, float, float);
extern void SetGeometryPointerNodePosState(void *, void *, int, s128 *, s128 *);
extern void *SCRGetFirstObj(void *);
extern ObjLayout *GetLayoutClass(void *);
extern int ClipCollisionDirect(void *, float *, float *, void *);
extern EE_LONG nico_GetGeometryPointerAttr(void *);
extern void sheetMgrLoadSegmentIndex(void *, int, int *);
extern char *gcGetStageData(int);
extern int fadeChkStat(int);
extern void YattsukeGetSeamlessAreaCenter(void *, int);
extern void ForceUnparentLayoutObj(void *);
extern void DebugSetObjectGeometry(void *, void *, void *);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void reset_game_camera(void *);
extern void forceLoadSeamlessStage(void);
extern int SeamlessStageLoadComplete(void);
extern void iosStopPc(void);
extern void SetupStageManager(int);
extern void sheetMgrAllReqWait(int *);
extern void UnloadAllSeamlessStageObject(int);
extern void windowDeleteAllObjByGroup(int);
extern void seSopStageTypeAll(void);
extern void bgmStageInit(void);
extern void sheetMgrUnloadSegmentIndex(void *, int, int *);
extern void st_WaitGPFinish(int);
extern int GetStageNumberNumber(void);
extern void setLightParamDefault(void);
extern void setFogParamDefault(void);
extern void fadeIn(int, float, int);
#ifdef TARGET_PC
#define fadeIn(a0, a1, a2) ((void (*)(int, int, float))fadeIn)(a0, a2, a1)
#endif
extern EE_LONG iosGetTCountExtension(void);
extern void FlushCollisionWork(int);
extern void UpdateAliasLayoutObjClothGeometry(int);
extern void getClothGeometry(int, int, float, float);
extern void *isysGetThisSubThread(void);

static void deleteStageObjects(void *group);
static void *resolveLayoutNode(int *out, void *obj, unsigned int *node);
static void loadStageLayout(unsigned int *h, void *ptn, void *grp, int mode);
static void idleScript(void);

struct Quad { s128 q; };

/* The reference's table, or 0 when it is undefined. */
static inline DldModule *dldSym(unsigned int *h)
{
    DldModule *t = dldModule(h);

    return (t != 0 && t != DldSysUndefSymbol) ? t : 0;
}

void jumphokoraGetDemoInfo(int *arg0, int *arg1)
{
    *arg0 = B_001885C0;
    *arg1 = B_001885C4;
}

static inline void deleteGroupObjs(void *group)
{
    void *o = 0;
    int *g;

    for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
        o = (void *)*g;
        isysRequestDeleteObj(o);
    }
    if (o != 0)
        isysGroupForExit(o, 0);
}

static void deleteStageObjects(void *group)
{
    deleteGroupObjs(&gcGlobalVar.grp278);
    deleteGroupObjs(&gcGlobalVar.grp27C);
    deleteGroupObjs(group);
    for (;;) {
        int n = 0;
        void *o = 0;
        int *g;

        for (g = isysGroupForFirst(group, 0); g != 0; g = isysGroupForNext(g, 0)) {
            o = (void *)*g;
            n++;
        }
        if (o != 0)
            isysGroupForExit(o, 0);
        if (n == 0)
            break;
        scrRun();
    }
    scrRunM(30);
}

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

#define IS_TYPE(h, sym) ((int *)dldSym(h)->type == &sym)
#define ADD(obj, group) isysAddGroupWithLinkParam(obj, group, 0, 0)

/* Creates the runtime object for one stage or script entry, by the type of the symbol the DLD
 * reference points at, and links it into its groups. */
void *loadObj(unsigned int *h, char **pos, void *group, void *group2, int flag, void *name)
{
    char *data = dldResolve(h);
    void *obj = 0;
    int chara = 0;

    if (IS_TYPE(h, _GameObject)) {
        char *g = dldData(h);
        if (g != 0 && P(g, 8) == 0) {
            iosResetCpuRapCounter(2);
            obj = loadObj((unsigned int *)g, pos, group, group2, flag, name);
            *(void **)(g + 8) = obj;
        }
        return P(g, 8); /* the Original reads this even when g is 0 */
    }
    if (IS_TYPE(h, _SpecialEffect)) {
        obj = createSpecialEffectObj(group, data, pos);
        if (obj != 0)
            ADD(obj, &gcGlobalVar.grp300);
    } else if (IS_TYPE(h, _SCREventData)) {
        EventArg e = { 0, data, pos[0] != 0 ? GetStageAreaNumberByPos(pos[0]) : -1 };
        obj = createEventScriptObj(group, 0, e);
        if (obj != 0)
            ADD(obj, &gcGlobalVar.grp2FC);
    } else if (IS_TYPE(h, _PathObject)) {
        obj = _isysCreateObj(group, 0x1C, 0x60, 0, delISysPathObj, 0x10);
        if (obj != 0 && initISysPathObj(obj, pos, data, I(data, 0xC)) != 0)
            ADD(obj, &gcGlobalVar.grp2EC[I(data, 0xC)]);
    } else if (IS_TYPE(h, _LayoutObjDef)) {
        if (flag == 0)
            obj = initLayoutObj("", group, data, pos);
    } else if (IS_TYPE(h, _AliasLayoutObjDef)) {
        void *src = GetGeometryPointerObject(pos[8]);
        void *fn = P(data, 0x14);
        if (fn == 0)
            fn = st_collisionalias;
        obj = initAliasLayoutObj(group, data, pos, fn, src, name, 1);
    } else if (IS_TYPE(h, _ScriptLayoutObjDef)) {
        if (flag == 0) {
            obj = initScriptLayoutObj(group, data, pos, 0, *(signed char *)(data + 0x24) < 0 ? name : (void *)5, 0, 1);
            if (obj != 0) {
                ADD(obj, &gcGlobalVar.grp284);
                if (I(data, 4) != 5)
                    ADD(obj, &gcGlobalVar.grp288[I(data, 4)]);
            }
        }
    } else if (IS_TYPE(h, _ScriptCharObjDef)) {
        obj = initScriptCharObj(group, data, pos, name, group2, st_collisionalias, st_motionsyncanimation, 1);
        if (obj != 0) {
            ADD(obj, &gcGlobalVar.grp284);
            chara = 1;
            if (I(data, 4) != 5)
                ADD(obj, &gcGlobalVar.grp288[I(data, 4)]);
            ADD(obj, &gcGlobalVar.objGroups[*(short *)(data + 8)]);
            if (flag != 0)
                CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRGflagOnStart->status);
        }
    } else if (IS_TYPE(h, _ScriptAnimationObjDef)) {
        char *d = dldData(h);
        int own = ((AnimFlags *)(d + 0x14))->own;
        if (own == 0 || flag == 0) {
            void *fn = P(d, 0x70);
            if (fn == 0)
                fn = st_playObjAnim;
            obj = initScriptAnimationObj(group2, &gcGlobalVar.grp284, fn, group, data, own == 0 ? flag : 0, pos, name, 1);
            if (obj != 0)
                ADD(obj, &gcGlobalVar.grp278);
        }
    } else if (IS_TYPE(h, _LightObjDef)) {
        obj = initLightObj(group, data, pos);
    } else if (IS_TYPE(h, _AmbientTextureDef)) {
        obj = initAmbientLightObj(group, data, 0);
    } else if (IS_TYPE(h, _ScriptSpriteObjDef)) {
        obj = initScriptSpriteObj(group, data, 0, 0, name, 1);
    } else if (IS_TYPE(h, _ScriptSpriteMenuObjDef)) {
        obj = initScriptSpriteMenuObj(group, data, 0, 0, name, 1);
    } else if (IS_TYPE(h, _ScriptLwsorientObjDef)) {
        char *d = dldResolve((unsigned int *)(data + 4));
        void *fn = P(d, 0xFC);
        if (fn == 0)
            fn = idleScript;
        obj = initScriptLwsorientObj(&gcGlobalVar.grp27C, group, data, pos, name, group2, fn, 0, 1);
        if (obj != 0) {
            ADD(obj, &gcGlobalVar.grp284);
            chara = 1;
            if (I(d, 4) != 5)
                ADD(obj, &gcGlobalVar.grp288[I(d, 4)]);
            if (P(d, 0xFC) == (char *)nico_defaultAI) {
                _isysDeleteGroup(obj, GetScriptPriorityGroup(name), 0);
                AddDefaultAIGroup(obj);
            }
            if (flag != 0)
                CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRGflagOnStart->status);
        }
    } else if (IS_TYPE(h, _SCameraLwsAnimationParam)) {
        F(data, 0xBC) = F(pos[0], 0);
        F(data, 0xC0) = F(pos[0], 4);
        F(data, 0xC4) = F(pos[0], 8);
    } else if (IS_TYPE(h, _SlowGroupNameDef)) {
        /* nothing to create for these three */
    } else if (IS_TYPE(h, _SlowGroupDef)) {
    } else if (IS_TYPE(h, _AnimObjSegmentDef)) {
    } else if (IS_TYPE(h, _AdpcmPackage)) {
        I(data, 0xC) = GetStageAreaNumberByPos(pos[0]);
    }
    if (obj != 0) {
        if (group2 != 0)
            ADD(obj, group2);
        if (pos[4] != 0)
            ADD(obj, &gcGlobalVar.grp274);
        if (pos[4] != 0 || chara != 0)
            ADD(obj, &gcGlobalVar.grp270);
    }
    return obj;
}

static void *resolveLayoutNode(int *out, void *obj, unsigned int *node)
{
    char *e = dldResolve(node);
    int r = 0;

    if (e != 0) {
        if (*(int **)((char *)dldSym(node) + 8) == &_SkelFocusDef) {
            r = GetSkeletonFocusNode(node);
            if (GetCharacterClass(obj) == 0 && r < 0)
                r = 0;
        } else if (*(int **)((char *)dldSym(node) + 8) == &_LayoutObjDef) {
            int name = *(int *)e;

            if (GetScriptAnimationClass(obj)) {
                r = 0;
                obj = GetScriptAnimationObjChildObjWithName(obj, name);
            } else {
                r = 0;
                obj = GetLayoutObjChildWithName(obj, name);
            }
        } else {
            r = 0;
        }
    }
    *out = r;
    return obj;
}

static inline void placeAtNode(void *geo, void *obj, unsigned int *ref)
{
    int node;
    void *owner = resolveLayoutNode(&node, obj, ref);

    SetGeometryPointerNodePosState(geo, owner, node, &IdentityQuaternion, &ZeroPoint);
}

/* Loads the objects of a layout table: first the ones without a parent, then the children, repeating
 * until every parent they hang from has been loaded. */
static void loadStageLayout(unsigned int *h, void *ptn, void *grp, int mode)
{
    LoadReq req;
    Vec pos;
    float rot[4] __attribute__((aligned(16)));
    Vec scale;
    int n = dldCount(h);
    StageLayout *recs = (StageLayout *)dldResolve(h);
    int i;
    int retry;

    for (i = 0; i < n; i++)
        recs[i].obj = 0;
    for (i = 0; i < n; i++) {
        if (dldResolve(&recs[i].parent) == 0 && recs[i].enable != 0) {
            scale = (Vec){ recs[i].scale[0], recs[i].scale[1], recs[i].scale[2], 1.0f };
            pos.x = -recs[i].position[0];
            pos.y = recs[i].position[1];
            pos.z = -recs[i].position[2];
            pos.w = 1.0f;
            GetQuaternionByDegEulerYXZ(rot, recs[i].euler[0], -recs[i].euler[1], recs[i].euler[2]);
            req.pos = &pos;
            req.scale = &scale;
            req.unk0 = 0;
            req.rot = rot;
            req.geo = 0;
            req.unk10 = recs[i].unk8;
            req.res = dldResolve(&recs[i].resource);
            req.unk18 = recs[i].unk40;
            req.unk1C = recs[i].unk44;
            req.unk24 = 0;
            req.unk28 = 0;
            req.unk2C = 1;
            req.unk30 = recs[i].unk14;
            req.unk34 = 0;
            req.unk38 = 0;
            recs[i].obj = (int)loadObj(&recs[i].object, (char **)&req, ptn, grp, 0, (void *)mode);
        }
    }
    do {
        retry = 0;
        for (i = 0; i < n; i++) {
            StageLayout *p = (StageLayout *)dldResolve(&recs[i].parent);

            if (p != 0 && recs[i].enable != 0) {
                if (p->obj != 0) {
                    char geo[0x40] __attribute__((aligned(16)));
                    Vec unused; /* the Original leaves a 16-byte hole in the frame here */

                    placeAtNode(geo, (void *)p->obj, &recs[i].node);
                    scale = (Vec){ recs[i].scale[0], recs[i].scale[1], recs[i].scale[2], 1.0f };
                    pos.x = -recs[i].position[0];
                    pos.y = recs[i].position[1];
                    pos.z = -recs[i].position[2];
                    pos.w = 1.0f;
                    GetQuaternionByDegEulerYXZ(rot, recs[i].euler[0], -recs[i].euler[1], recs[i].euler[2]);
                    req.pos = &pos;
                    req.scale = &scale;
                    req.unk0 = 0;
                    req.rot = rot;
                    req.geo = geo;
                    req.unk10 = recs[i].unk8;
                    req.res = dldResolve(&recs[i].resource);
                    req.unk18 = recs[i].unk40;
                    req.unk1C = recs[i].unk44;
                    req.unk24 = 0;
                    req.unk28 = 0;
                    req.unk2C = 1;
                    req.unk30 = recs[i].unk14;
                    req.unk34 = 0;
                    req.unk38 = 0;
                    recs[i].obj = (int)loadObj(&recs[i].object, (char **)&req, ptn, grp, 0, (void *)mode);
                } else {
                    retry = 1;
                }
            }
        }
    } while (retry);
}

int checkReadyPlayerCollision(void)
{
    char buf[0x50] __attribute__((aligned(16)));
    Vec4 from;
    Vec4 to;
    Vec4 pos;
    void *obj;
    ObjCharacter *cc;
    int i;
    int j;

    obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
    if (obj == 0)
        return 0;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            from.q = ((Vec4 *)GetLayoutClass(obj)->worldPos)->q;
            from.f[0] += D_0017A2B8[i];
            from.f[2] += D_0017A2B8[j];
            to.q = from.q;
            from.f[1] += 1000.0f;
            to.f[1] -= 1000.0f;
            cc = GetCharacterClass(obj);
            if (ClipCollisionDirect(buf, from.f, to.f, (void *)((int)cc->finderGroups + GetCharacterClass(obj)->type * 4)) == 0
                || (nico_GetGeometryPointerAttr(buf) & 0x2000000) != 0)
                return 0;
        }
    }
    pos.q = ((Vec4 *)GetLayoutClass(obj)->worldPos)->q;
    pos.f[1] = *(float *)(buf + 0x44) + *(float *)((char *)GetCharacterClass(obj)->skeleton + 0x14);
    return 1;
}

int commonDataLoad(int *out)
{
    float pos[4];
    float unit[4];
    int res;
    int ok;
    int st;
    int loaded;
    char *p;
    char *sh;
    char *ptn;

    loaded = 1;
    sh = SH_StageDataDEFAULT;
    res = -loaded;
    sheetMgrLoadSegmentIndex(sh, 0, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2) {
        scrRun();
    }
    ok = dldModule((unsigned int *)(*(char **)(sh + 0x10) + 0x1C)) != 0;
    ptn = rootPtn;
    p = dldResolve((unsigned int *)(gcGetStageData(0) + 4));
    if (p != 0) {
        loadStageLayout((unsigned int *)p, ptn, 0, 4);
    }
    *(s128 *)pos = ZeroPoint;
    vu0_clear((s128 *)unit);
    D_0017A2C4 = loaded;
    B_001885D0 = *(s128 *)pos;
    B_001885E0 = *(s128 *)unit;
    D_0017A2C8 = res;
    *out = res;
    return ok;
}

void st_reloadtask(void)
{
    int areaOk;
    s128 center;
    char *sheet;
    int r0, r1, r2;

    sheet = SH_StageDataDEFAULT;
    for (;;) {
        if (D_0017A2C4 == gcGlobalVar.stage && (areaOk = D_0017A2C8 >= 0)) {
            int area;
            void *obj;

            while (!fadeChkStat(2))
                scrRun();
            area = D_0017A2C8;
            obj = SCRGetFirstObj(&gcGlobalVar.objGroups[OBJ_PLAYER]);
            if (obj != 0) {
                YattsukeGetSeamlessAreaCenter(&center, area);
#ifdef TARGET_PC
                {
                    EeReg o0 = EE_REG(&center);
                    EeReg o1 = EE_REG(&B_001885D0);
                    vu0_load(5, EE_ADDR(o0, 0x0));
                    vu0_load(6, EE_ADDR(o1, 0x0));
                    vu0_add(&VF(5), VU0_XYZ, VF(5), VF(6));
                    vu0_store(EE_ADDR(o0, 0x0), 5);
                }
#else
                __asm__ __volatile__("lqc2 vf5, 0x0(%0)\n"
                                     "lqc2 vf6, 0x0(%1)\n"
                                     "vadd.xyz vf5, vf5, vf6\n"
                                     "sqc2 vf5, 0x0(%0)\n"
                                     : : "r"(&center), "r"(&B_001885D0) : "memory");
#endif
                ForceUnparentLayoutObj(obj);
                DebugSetObjectGeometry(obj, &B_001885E0, &center);
                reset_game_camera(get_game_camera(get_main_cameraman()));
            }
            scrRun();
            forceLoadSeamlessStage();
            while (!SeamlessStageLoadComplete())
                scrRun();
            D_0017A2C4 = -1;
        } else if (D_0017A2C4 != -1) {
            int id;
            char *p;
            int n;
            char *root;
            void *grp;

            iosStopPc();
            SetupStageManager(-1);
            sheetMgrAllReqWait(&r0);
            while ((unsigned)(r0 + 0xFFFF2151) >= 2)
                scrRun();
            UnloadAllSeamlessStageObject(3);
            deleteStageObjects(&gcGlobalVar.grp280);
            windowDeleteAllObjByGroup(1);
            seSopStageTypeAll();
            bgmStageInit();
            if (gcGlobalVar.stage >= 0) {
                sheetMgrUnloadSegmentIndex(sheet, gcGlobalVar.stage, &r1);
                while ((unsigned)(r1 + 0xFFFF2151) >= 2)
                    scrRun();
            }
            st_WaitGPFinish(3);
            sheetMgrLoadSegmentIndex(sheet, D_0017A2C4, &r2);
            while ((unsigned)(r2 + 0xFFFF2151) >= 2)
                scrRun();
            root = rootPtn;
            {
                GcGlobalVar *g = &gcGlobalVar;

                grp = &g->grp280;
            }
            SetupStageManager(D_0017A2C4);
            id = D_0017A2C4;
            gcGlobalVar.stage = id;
            p = dldResolve((unsigned int *)(gcGetStageData(id) + 4));
            if (p != 0)
                loadStageLayout((unsigned int *)p, root, grp, 4);
            n = GetStageNumberNumber();
            gcGetStageData(n == -1 ? id : n);
            setLightParamDefault();
            setFogParamDefault();
            forceLoadSeamlessStage();
            if (D_0017A2C4 != 1)
                fadeIn(1, 1.0f, 1);
            D_0017A2C4 = -1;
            D_0017A2C0 = 0;
        }
        gcGlobalVar.ticks[7].end = iosGetTCountExtension();
        scrRun();
    }
}

int gcCheckStageLoadFinish(void)
{
    return ~D_0017A2C4 == 0;
}

void st_collisionalias(void)
{
    int thread = (int)isysGetThisSubThread();

    for (;;) {
        LayoutClass *layout;

        FlushCollisionWork(thread);
        layout = (LayoutClass *)GetLayoutClass((void *)thread);
        if (layout->alias != 0) {
            UpdateAliasLayoutObjClothGeometry(thread);
            getClothGeometry(thread, layout->cloth, gcGlobalVar.gameDelta, gcGlobalVar.gameRate);
        }
        scrRun();
    }
}

static void idleScript(void)
{
    for (;;)
        scrRun();
}

void unloadObj(void *object)
{
    isysRequestDeleteObj(object);
}

void getStageLayoutGeometryPointer(void *g, void *obj, unsigned int *node)
{
    int t[4];
    void *n = resolveLayoutNode(t, obj, node);
    SetGeometryPointerNodePosState(g, n, t[0], &IdentityQuaternion, &ZeroPoint);
}

/* Returns the boot flag. */
int checkBoot(void)
{
    return D_0017A2C0;
}

/* Requests a stage reload at the zero position. */
void reloadStage(int a, int b)
{
    struct Quad v[2];

    v[0] = *(struct Quad *)&ZeroPoint;
    vu0_clear(&v[1]);
    if (a != 0) {
        D_0017A2C4 = a;
        D_0017A2C8 = b;
        *(struct Quad *)&B_001885D0 = v[0];
        *(struct Quad *)&B_001885E0 = v[1];
    }
}

/* Requests a stage reload with the given player position and rotation. */
void reloadStageWithPlayerPos(int arg0, int arg1, s128 *arg2, s128 *arg3) {
    if (arg0 != 0) {
        D_0017A2C4 = arg0;
        D_0017A2C8 = arg1;
        B_001885D0 = *arg2;
        B_001885E0 = *arg3;
    }
}
