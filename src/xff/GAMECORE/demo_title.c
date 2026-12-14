extern char rootPtn[], gcGlobalVar[], padManagerData[];
extern char *GameObject_DEMO_TITLE_STARTER;
extern int titleDemoFinishFlag, B_0019CF44;
extern char *SDemoStationedMotOriData_TITLEDEMO_CAMERA, *SDemoStationedMotOriData_TITLEDEMO_PLAYER;
extern char *SDemoStationedMotOriData_TITLEDEMO_HORSE, *SDemoStationedMotOriData_TITLEDEMO_LWS;
extern int ScriptSpriteMenuObjDef_SPRITE_TITLE;
extern void *DldSysUndefSymbol;
extern int isysGetThisSubThread(void);
extern int iosCreatePartition(void *, int);
extern char *GetScriptLayoutClass(int);
extern void SetScriptLayoutObjLetterProcMode(int, int);
extern char *_SCRMallocAlign(char *, int, int);
extern void demoManBootRequest(int);
extern int demoManBootChk(int);
extern void scrRun(void);
extern int opflowChkTitleDemoStart(void);
extern void fadeIn(int, int, float);
extern int get_main_cameraman_camera_obj(void);
extern char *GetLayoutClass(int);
extern int PlayDemoCameraOrient(int, void *, void *, int, int, float);
extern int get_main_cameraman(void);
extern int get_game_camera(int);
extern void begin_stream_lws_movie_playing_game_camera(int);
extern char *SCRGetFirstObj(void *);
extern char *GetScriptCharacterClass(int);
extern void SetCharacterObjDemoMotionMode(int, void *, void *, float);
extern void isysAddGroupWithLinkParam(int, int, int, int);
extern int _SCRStartLwsDemoOrient(int, void *, void *, int);
extern void demoManStart(int, int);
extern void SetScriptObjDeleteCallBackFunc(int, void *, int);
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int *, int);
extern int opflowChkAbort(void);
extern int CheckDemoCameraOrientFinished(int);
extern void func_000C9078(int, int);

static inline char *resourceData(unsigned int *reference)
{
    unsigned int encoded = *reference;
    unsigned int offset = encoded & 0x3FFFF;
    char *module;
    if (offset)
        module = *(char **)((char *)reference - offset);
    else
        module = 0;
    if (module && module != DldSysUndefSymbol) {
        int index = (encoded >> 18) & 0xFFF;
        return *(char **)(module + 0x10) + index * *(int *)(*(char **)(module + 8) + 0xC);
    }
    return 0;
}

#ifdef NONMATCHING /* 3 diffs (was 113), same size (260 words). The partition from iosCreatePartition is stored at layout +0x2D4 and used for the allocation, the wait loops test before running, the camera timing is 1.0 (kept in $f20) unless layout +0x2DC holds a value, the demo data are pointers offset by 4, and the LWS movie gets the game camera. The menu loop runs scrRun every pass and only does its work while the sprite menu flag is set; it leaves through gotos. Remaining: the gcGlobalVar +0x1AC wait loop computes the base in $v0 and copies it to $s0 in the branch delay slot (ours computes it straight into $s0). */
void demo_title(void)
{
    int flag;
    register int s2 asm("$18") = *(int *)(GameObject_DEMO_TITLE_STARTER + 8);
    int s4 = isysGetThisSubThread();
    register char *s0 asm("$16");
    register char *s1 asm("$17");
    register char *lay asm("$18");
    int *s5;
    float t, f21;
    register int cam asm("$17");
    int p, q;
    register int one asm("$19") = 1;

    s0 = (char *)iosCreatePartition(rootPtn, 0x3B);
    *(char **)(GetScriptLayoutClass(s4) + 0x2D4) = s0;
    SetScriptLayoutObjLetterProcMode(s4, 1);
    s1 = GetScriptLayoutClass(s4);
    s5 = (int *)_SCRMallocAlign(s0, 8, 0x10);
    *(int **)(s1 + 0x2D8) = s5;
    titleDemoFinishFlag = 0;
    demoManBootRequest(s2);
    while (demoManBootChk(s2) != one)
        scrRun();
    while (!opflowChkTitleDemoStart())
        scrRun();
    {
        char *gc = gcGlobalVar;
        while (*(int *)(gc + 0x1AC))
            scrRun();
    }
    t = 1.0f;
    fadeIn(0, 0, t);
    cam = get_main_cameraman_camera_obj();
    lay = GetLayoutClass(s4);
    {
        float u;
        if (*(int *)(GetScriptLayoutClass(*(int *)(GameObject_DEMO_TITLE_STARTER + 8)) + 0x2DC))
            u = *(float *)(resourceData((unsigned int *)*(int *)(GetScriptLayoutClass(*(int *)(GameObject_DEMO_TITLE_STARTER + 8)) + 0x2DC)) + 0x10);
        else
            u = t;
        s5[0] = PlayDemoCameraOrient(cam, SDemoStationedMotOriData_TITLEDEMO_CAMERA + 4, *(void **)(lay + 0x134), s4, *(int *)(GameObject_DEMO_TITLE_STARTER + 8), u);
    }
    begin_stream_lws_movie_playing_game_camera(get_game_camera(get_main_cameraman()));
    s0 = SCRGetFirstObj(gcGlobalVar + 0x2B0);
    *(int *)(GetScriptCharacterClass((int)s0) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode((int)s0, SDemoStationedMotOriData_TITLEDEMO_PLAYER + 4, *(void **)(GetLayoutClass(s4) + 0x134), 0.0f);
    isysAddGroupWithLinkParam((int)s0, s5[0], 0, 0);
    s0 = SCRGetFirstObj(gcGlobalVar + 0x2B4);
    *(int *)(GetScriptCharacterClass((int)s0) + 0x1204) = 1;
    SetCharacterObjDemoMotionMode((int)s0, SDemoStationedMotOriData_TITLEDEMO_HORSE + 4, *(void **)(GetLayoutClass(s4) + 0x134), 0.0f);
    isysAddGroupWithLinkParam((int)s0, s5[0], 0, 0);
    s5[1] = _SCRStartLwsDemoOrient(s5[0], SDemoStationedMotOriData_TITLEDEMO_LWS + 4, *(void **)(GetLayoutClass(s4) + 0x134), s4);
    demoManStart(*(int *)(GameObject_DEMO_TITLE_STARTER + 8), s5[0]);
    SetScriptObjDeleteCallBackFunc(s4, (void *)func_000C9078, (int)s5);
    p = 1;
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_TITLE, s4, 0, 0, &p, 0);
    B_0019CF44 = 0;
    f21 = 0.0f;
    for (;;) {
        if (p) {
            if (*(int *)padManagerData & 0x5040)
                f21 = 30.0f;
            if (0.0f < f21)
                { char *g = gcGlobalVar; f21 -= *(float *)(g + 0x180); }
            if ((B_0019CF44 = opflowChkAbort()) != 0)
                goto end;
            if (CheckDemoCameraOrientFinished(s5[0]) && f21 <= 0.0f)
                goto end;
        }
        scrRun();
    }
end:
    func_000C9078(s4, (int)s5);
    p = 0;
    SetScriptObjDeleteCallBackFunc(s4, 0, 0);
}
#endif
