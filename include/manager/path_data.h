#ifndef MANAGER_PATH_DATA_H
#define MANAGER_PATH_DATA_H

/* A path data file: offsets of its sets from the start of the file, 0 for a missing one. */
typedef struct {
    int x0;
    int x4;
    int points;
    int lines;
    int roots;
    int goals;
    int subs;
    int x1C;
    int interests;
    int deads;
    int layouts;
} PathData;

typedef struct {
    char x0[0x10];
    int lineCount;   /* points: number of connected lines */
    int indexCount;  /* points: offset of the line array; roots and goals: number of child indices */
    int indexOffset; /* roots and goals: offset of the child index array */
    char x1C[0x14];
} PathRecord;

/* A set of points, lines or other records. Offsets in the records are from the start of the set. */
typedef struct {
    unsigned int count;
    int x4[3];
    PathRecord records[1];
} PathSet;

typedef struct {
    char x0[0x20];
} PathInterest;

typedef struct {
    unsigned int count;
    int x4[3];
    PathInterest records[1];
} PathInterestSet;

PathData *loadPathData(void *file, void *unused, int size);
void delPathData(void *unused1, void *unused2, PathData *path);
PathSet *getPointDataHeader(PathData *path);
PathSet *getLineDataHeader(PathData *path);
void *getConnectLineArray(PathSet *set, int index);
PathRecord *getLineData(PathSet *set, int index);
PathSet *getRootDataHeader(PathData *path);
PathSet *getGoalDataHeader(PathData *path);
PathSet *getSubDataHeader(PathData *path);
PathRecord *getRootPointData(PathSet *set, int index);
PathRecord *getGoalPointData(PathSet *set, int index);
PathRecord *getSubPointData(PathSet *set, int index);
void *getChildGoalPointIdxArray(PathSet *set, int index);
void *getChildSubPointIdxArray(PathSet *set, int index);
PathInterestSet *getInterestDataHeader(PathData *path);
PathInterest *getInterestPointData(PathInterestSet *set, int index);
PathSet *getDeadDataHeader(PathData *path);
PathRecord *getDeadPointData(PathSet *set, int index);
PathSet *getLayoutDataHeader(PathData *path);
PathRecord *getLayoutPointData(PathSet *set, int index);
PathRecord *getPointData(PathSet *set, int index);

#endif /* MANAGER_PATH_DATA_H */
