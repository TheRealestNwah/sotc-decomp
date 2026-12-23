#ifndef SKELETON_H
#define SKELETON_H

/* One node of a skeleton. */
typedef struct {
    float pad0[4] __attribute__((aligned(16)));
    float pos[4]; /* 0x10: from its parent */
    float quat[4]; /* 0x20 */
    int child; /* 0x30 */
    int sibling;
    int parent; /* 0x38 */
    int pad3C;
} SkeletonNode;

/* A point fixed to a node, such as the tip of a foot. */
typedef struct {
    float pad0[4] __attribute__((aligned(16)));
    float pos[4];
    float quat[4];
    int parent; /* 0x30 */
    char pad34[0xC];
} OptionNode;

/* ObjCharacter's skeleton */
typedef struct {
    int pad0;
    int nodeCount;
    SkeletonNode *nodes;
    char padC[0x14];
    int optionCount; /* 0x20 */
    OptionNode *options;
} Skeleton;

/* An entry of the focus sheet (SkelFocusDef_<NAME>): a named point of a character's body. */
typedef struct {
    int pad0;
    unsigned int bits; /* a dld reference */
    int node; /* 0x8: the node or option node it is */
} SkelFocusDef;

#endif /* SKELETON_H */
