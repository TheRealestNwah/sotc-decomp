typedef struct {
    unsigned int lsn;
    int size;
    char name[16];
    unsigned char date[8];
    unsigned int flag;
} CdFile;

extern char RO_00042A10[];
extern char RO_00042A18[];
extern char RO_00042A40[];
extern int strncmp(const char *, const char *, int);
extern char *strstr(const char *, const char *);
extern int sceCdSearchFile(CdFile *, const char *);
extern void iosJumpRecoverPoint(void *, ...);
extern int iosLoaderGetFileSizeName(char *);
extern int func_00008BB0(char *, int, int);

/* Both paths end in their own call; the goto removes the fall-through so gcc can
   cross-jump the two calls onto one jal as in the Original. */
int readEModule(char *name, int arg) {
    int result = 0;
    CdFile file;

    if (strncmp(name, RO_00042A40, 7) == 0) {
        char *path = strstr(name, RO_00042A10) + 1;
        if (sceCdSearchFile(&file, path) == 0) {
            iosJumpRecoverPoint(RO_00042A18, path);
        }
        if (file.size >= 0) {
            result = func_00008BB0(name, file.size, arg);
        }
    } else {
        int n = iosLoaderGetFileSizeName(name);

        if (n >= 0) {
            result = func_00008BB0(name, n, arg);
            goto end;
        }
    }
end:
    return result;
}
