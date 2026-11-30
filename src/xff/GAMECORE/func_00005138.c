/* Inlined copy of DebugSetObjectGeometry (src/xff/GAMECORE/DebugSetObjectGeometry.c). */
typedef int s128 __attribute__((mode(TI)));
typedef union { s128 q; float f[4]; } Vec4;

extern s128 ZeroVector;
extern int D_00179A54;
extern char *GetLayoutClass(void *);
extern char *GetCharacterClass(void *);
extern void UpdateCharacterClassGeometry(char *);
extern void charrootdyn_getRegularColFinderPosition(char *, char *, void *, s128 *);
extern void UpdateCharacterClassPastGeometry(char *);
extern void SetCharacterObjDemoCutFinishFlag(void *, int);
extern void UpdateLayoutClassSimpleGeometry(char *, float);
extern void GetClothDynamics(void *, float, int, int, float);
extern void UpdateLayoutClassPastSimpleGeometry(char *);
extern void SetLayoutClassRootQuaternion(char *, void *);
extern void ForceUnparentLayoutObj(void *);
extern void CallLayoutObjDebugResetFunc(void *);
extern void ResetCharacterObj(void *);
extern void *get_main_cameraman(void);
extern void *get_game_camera(void *);
extern void reset_game_camera(void *);

static inline void inl_DebugSetObjectGeometry(void *obj, void *quat, s128 *pos)
{
    char *l;
    char *c;
    float scale;

    ForceUnparentLayoutObj(obj);
    CallLayoutObjDebugResetFunc(obj);
    scale = 100.0f;
    ResetCharacterObj(obj);
    l = GetLayoutClass(obj);

    if (l == 0)
        return;
    **(s128 **)(l + 0x134) = *pos;
    *(s128 *)(l + 0x40) = *pos;
    *(s128 *)(l + 0x30) = ZeroVector;
    c = GetCharacterClass(obj);
    if (c != 0) {
        UpdateCharacterClassGeometry(c);
        charrootdyn_getRegularColFinderPosition(c + 0x4C0, c, *(void **)(l + 0x13C), *(s128 **)(l + 0x134));
        UpdateCharacterClassPastGeometry(c);
        SetCharacterObjDemoCutFinishFlag(obj, 1);
    } else {
        UpdateLayoutClassSimpleGeometry(l, scale);
        GetClothDynamics(obj, 0.01f, 1, 0, scale);
        UpdateLayoutClassPastSimpleGeometry(l);
    }
    SetLayoutClassRootQuaternion(l, quat);
}

static void func_00005138(void *obj, void *id)
{
    char *lc = GetLayoutClass(id);
    Vec4 pos;

    if (lc) {
        pos.q = **(s128 **)(lc + 0x134);
        pos.f[1] += 10.0f;
        inl_DebugSetObjectGeometry(obj, *(void **)(lc + 0x13C), &pos.q);
        D_00179A54 += 1;
        reset_game_camera(get_game_camera(get_main_cameraman()));
    }
}
