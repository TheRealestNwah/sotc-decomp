/* Test scripts. */

extern char rootPtn[];

extern void *isysGetThisSubThread(void);
extern void scrInit(void *);
extern void scrRun(void);
extern void scrRunM(int);
extern void iosDebugPrintHashTable(void *);

void home_test_anim(void)
{
    scrInit(isysGetThisSubThread());
    for (;;) {
        scrRun();
    }
}

void st_malloc_test(void)
{
    scrInit(isysGetThisSubThread());
    for (;;) {
        scrRunM(0xB4);
        iosDebugPrintHashTable(rootPtn);
    }
}
