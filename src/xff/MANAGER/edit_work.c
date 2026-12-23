#include "manager/edit_work.h"

typedef struct Ptn Ptn;
extern Ptn rootPtn;
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosFree(void *);
extern void sheetFileRead(void *, void *, int);
extern void iosJumpRecoverPoint(const char *);

EditWork *initLoadObjEditWork(void *file, void *unused, int size)
{
    EditWork *work = iosMallocAlign(&rootPtn, size, 16);

    sheetFileRead(file, work, size);
    return work;
}

void delLoadObjEditWork(void *unused1, void *unused2, EditWork *work)
{
    iosFree(work);
    work = 0;
}

int getEditWorkSize(EditWork *work)
{
    if (work != 0) {
        if (work->magic == 0x53494442)
            return work->size;
        iosJumpRecoverPoint("edit Work Error!!\n");
    }
    return 0;
}

char *getEditWorkInitData(EditWork *work)
{
    if (work != 0)
        return (char *)work + work->initData;
    return 0;
}

char *getEditWorkDebugHeader(EditWork *work)
{
    if (work != 0 && work->debugData != 0)
        return (char *)work + work->debugData;
    return 0;
}

/* The debug data follows its 0x20-byte header. */
char *getEditWorkDebugData(EditWork *work)
{
    if (work != 0) {
        int offset = work->debugData;

        if (offset != 0)
            return (char *)work + offset + 0x20;
    }
    return 0;
}
