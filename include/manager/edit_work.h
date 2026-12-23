#ifndef MANAGER_EDIT_WORK_H
#define MANAGER_EDIT_WORK_H

/* The "BDIS" work file of the object editor; the data and debug offsets are from the start of the file. */
typedef struct {
    int magic; /* 0x53494442, "BDIS" */
    int size;
    int initData;
    int debugData; /* 0: none */
} EditWork;

EditWork *initLoadObjEditWork(void *file, void *unused, int size);
void delLoadObjEditWork(void *unused1, void *unused2, EditWork *work);
int getEditWorkSize(EditWork *work);
char *getEditWorkInitData(EditWork *work);
char *getEditWorkDebugHeader(EditWork *work);
char *getEditWorkDebugData(EditWork *work);

#endif /* MANAGER_EDIT_WORK_H */
