/* The language selection menu. */

typedef struct {
    char unk0[16];
} SpriteParam;

extern int D_0017A99C; /* a language was selected */
extern int sheetFsLanguageCode;
extern int ScriptSpriteMenuObjDef_SPRITE_CHOOSE_LANGUAGE_LAYOUT;

extern void *isysGetThisSubThread(void);
extern char *GetSpriteMenuClass(void *);
extern void ScrSpriteParamSetup(SpriteParam *, SpriteParam *);
extern void SpriteMenuSetDispFlagAll(void *, int);
extern void _SCRStartSpriteMenuAnim(int, int, int, int, int, int);

void chooseLangScript(SpriteParam *parameters)
{
    SpriteParam local;
    int language;
    void *thread;

    thread = isysGetThisSubThread();
    GetSpriteMenuClass(thread);
    language = 1;
    ScrSpriteParamSetup(&local, parameters);
    SpriteMenuSetDispFlagAll(thread, 0);
    sheetFsLanguageCode = language;
    D_0017A99C = language;
}

int menuSelected(void)
{
    return D_0017A99C;
}

void bootChooseLangScript(void)
{
    _SCRStartSpriteMenuAnim(ScriptSpriteMenuObjDef_SPRITE_CHOOSE_LANGUAGE_LAYOUT, 0, 0, 0, 0, 0);
}
