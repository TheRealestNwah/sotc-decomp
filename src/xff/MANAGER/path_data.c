#include "manager/path_data.h"

typedef struct Ptn Ptn;
extern Ptn rootPtn;
extern void *iosMallocAlign(Ptn *, int, int);
extern void iosFree(void *);
extern void sheetFileRead(void *, void *, int);

PathData *loadPathData(void *file, void *unused, int size)
{
    PathData *path = iosMallocAlign(&rootPtn, size, 16);

    sheetFileRead(file, path, size);
    return path;
}

void delPathData(void *unused1, void *unused2, PathData *path)
{
    iosFree(path);
    path = 0;
}

PathSet *getPointDataHeader(PathData *path)
{
    int offset = path->points;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathSet *getLineDataHeader(PathData *path)
{
    int offset = path->lines;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

static inline PathRecord *getRecord(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathRecord *getPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

void *getConnectLineArray(PathSet *set, int index)
{
    PathRecord *record = getRecord(set, index);

    if (record != 0) {
        if (record->lineCount != 0)
            return (char *)set + record->indexCount;
    }
    return 0;
}

PathRecord *getLineData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathSet *getRootDataHeader(PathData *path)
{
    int offset = path->roots;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathSet *getGoalDataHeader(PathData *path)
{
    int offset = path->goals;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathSet *getSubDataHeader(PathData *path)
{
    int offset = path->subs;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathRecord *getRootPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathRecord *getGoalPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathRecord *getSubPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

void *getChildGoalPointIdxArray(PathSet *set, int index)
{
    PathRecord *record = getRecord(set, index);

    if (record != 0) {
        if (record->indexCount != 0)
            return (char *)set + record->indexOffset;
    }
    return 0;
}

void *getChildSubPointIdxArray(PathSet *set, int index)
{
    PathRecord *record = getRecord(set, index);

    if (record != 0) {
        if (record->indexCount != 0)
            return (char *)set + record->indexOffset;
    }
    return 0;
}

PathInterestSet *getInterestDataHeader(PathData *path)
{
    int offset = path->interests;

    if (offset != 0)
        return (PathInterestSet *)((char *)path + offset);
    return 0;
}

PathInterest *getInterestPointData(PathInterestSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathSet *getDeadDataHeader(PathData *path)
{
    int offset = path->deads;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathRecord *getDeadPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}

PathSet *getLayoutDataHeader(PathData *path)
{
    int offset = path->layouts;

    if (offset != 0)
        return (PathSet *)((char *)path + offset);
    return 0;
}

PathRecord *getLayoutPointData(PathSet *set, int index)
{
    if (set == 0 || index < 0 || index >= set->count)
        return 0;
    return &set->records[index];
}
