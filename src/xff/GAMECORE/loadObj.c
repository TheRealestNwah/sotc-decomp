/* Creates the runtime object for one stage or script entry, by the type of the symbol the DLD reference points at, and links it into its groups. */
typedef struct { int pad; int x4; } ScriptDef;
typedef struct { int unk0; void *data; int area; } EventArg;
typedef struct { unsigned int a : 15, own : 1, b : 16; } AnimFlags;

typedef struct {
    char pad0[0x270];
    char x270[4];
    char x274[4];
    char x278[4];
    char x27C[8];
    char x284[4];
    int x288[8];
    int x2A8[0x11];
    int x2EC[4];
    char x2FC[4];
    char x300[4];
} GcGlobal;

extern GcGlobal gcGlobalVar;
extern int *DldSysUndefSymbol;
extern int _GameObject, _SpecialEffect, _SCREventData, _PathObject, _LayoutObjDef, _AliasLayoutObjDef, _ScriptLayoutObjDef, _ScriptCharObjDef, _ScriptAnimationObjDef, _LightObjDef, _AmbientTextureDef, _ScriptSpriteObjDef, _ScriptSpriteMenuObjDef, _ScriptLwsorientObjDef, _SCameraLwsAnimationParam, _SlowGroupNameDef, _SlowGroupDef, _AnimObjSegmentDef, _AdpcmPackage;
extern ScriptDef *ScriptCtrlDef_SCRGflagOnStart;
extern void iosResetCpuRapCounter(int);
extern void *createSpecialEffectObj(void *, void *, void *);
extern int GetStageAreaNumberByPos(void *);
extern void *createEventScriptObj(void *, int, EventArg);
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
extern void CharaCtrlSetOutsideScriptCtrlStatus(void *, int);
extern void nico_defaultAI();
extern void st_motionsyncanimation();
extern void st_playObjAnim();
static void st_collisionalias();
static void func_0001C7D0();

#define F(p, o) (*(float *)((char *)(p) + (o)))
#define I(p, o) (*(int *)((char *)(p) + (o)))
#define P(p, o) (*(char **)((char *)(p) + (o)))

static inline char *dldElem(unsigned int *h)
{
    unsigned int v = *h;
    int off = v & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] + ((v >> 18) & 0xFFF) * ((int *)t[2])[3] : 0;
}

static inline char *dldTable(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? (char *)t[4] : 0;
}

static inline int *dldSym(unsigned int *h)
{
    int off = *h & 0x3FFFF;
    int *t = off != 0 ? *(int **)((char *)h - off) : 0;

    return (t != 0 && t != DldSysUndefSymbol) ? t : 0;
}

#define IS_TYPE(h, type) ((int *)dldSym(h)[2] == &type)
#define ADD(obj, group) isysAddGroupWithLinkParam(obj, group, 0, 0)

void *loadObj(unsigned int *h, char **pos, void *group, void *group2, int flag, void *name)
{
    char *data = dldElem(h);
    void *obj = 0;
    int chara = 0;

    if (IS_TYPE(h, _GameObject)) {
        char *g = dldTable(h);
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
            ADD(obj, gcGlobalVar.x300);
    } else if (IS_TYPE(h, _SCREventData)) {
        EventArg e = { 0, data, pos[0] != 0 ? GetStageAreaNumberByPos(pos[0]) : -1 };
        obj = createEventScriptObj(group, 0, e);
        if (obj != 0)
            ADD(obj, gcGlobalVar.x2FC);
    } else if (IS_TYPE(h, _PathObject)) {
        obj = _isysCreateObj(group, 0x1C, 0x60, 0, delISysPathObj, 0x10);
        if (obj != 0 && initISysPathObj(obj, pos, data, I(data, 0xC)) != 0)
            ADD(obj, &gcGlobalVar.x2EC[I(data, 0xC)]);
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
                ADD(obj, gcGlobalVar.x284);
                if (I(data, 4) != 5)
                    ADD(obj, &gcGlobalVar.x288[I(data, 4)]);
            }
        }
    } else if (IS_TYPE(h, _ScriptCharObjDef)) {
        obj = initScriptCharObj(group, data, pos, name, group2, st_collisionalias, st_motionsyncanimation, 1);
        if (obj != 0) {
            ADD(obj, gcGlobalVar.x284);
            chara = 1;
            if (I(data, 4) != 5)
                ADD(obj, &gcGlobalVar.x288[I(data, 4)]);
            ADD(obj, &gcGlobalVar.x2A8[*(short *)(data + 8)]);
            if (flag != 0)
                CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRGflagOnStart->x4);
        }
    } else if (IS_TYPE(h, _ScriptAnimationObjDef)) {
        char *d = dldTable(h);
        int own = ((AnimFlags *)(d + 0x14))->own;
        if (own == 0 || flag == 0) {
            void *fn = P(d, 0x70);
            if (fn == 0)
                fn = st_playObjAnim;
            obj = initScriptAnimationObj(group2, gcGlobalVar.x284, fn, group, data, own == 0 ? flag : 0, pos, name, 1);
            if (obj != 0)
                ADD(obj, gcGlobalVar.x278);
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
        char *d = dldElem((unsigned int *)(data + 4));
        void *fn = P(d, 0xFC);
        if (fn == 0)
            fn = func_0001C7D0;
        obj = initScriptLwsorientObj(gcGlobalVar.x27C, group, data, pos, name, group2, fn, 0, 1);
        if (obj != 0) {
            ADD(obj, gcGlobalVar.x284);
            chara = 1;
            if (I(d, 4) != 5)
                ADD(obj, &gcGlobalVar.x288[I(d, 4)]);
            if (P(d, 0xFC) == (char *)nico_defaultAI) {
                _isysDeleteGroup(obj, GetScriptPriorityGroup(name), 0);
                AddDefaultAIGroup(obj);
            }
            if (flag != 0)
                CharaCtrlSetOutsideScriptCtrlStatus(obj, ScriptCtrlDef_SCRGflagOnStart->x4);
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
            ADD(obj, gcGlobalVar.x274);
        if (pos[4] != 0 || chara != 0)
            ADD(obj, gcGlobalVar.x270);
    }
    return obj;
}
