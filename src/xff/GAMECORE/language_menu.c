/* Loads and unloads the language menu's sheet segment. */

extern char SH_StageDataDEFAULT[];

extern void sheetMgrLoadSegmentIndex(void *, int, int *);
extern int sheetMgrUnloadSegmentIndex(void *, int, int, int);
extern void scrRun(void);

void languageMenuLoad(void)
{
    int st;

    sheetMgrLoadSegmentIndex(SH_StageDataDEFAULT, 0x760, &st);
    while ((unsigned int)(st - 0xDEAF) >= 2)
        scrRun();
}

int languageMenuUnload(int a, int b, int c, int d)
{
    return sheetMgrUnloadSegmentIndex(SH_StageDataDEFAULT, 0x760, 0, d);
}
