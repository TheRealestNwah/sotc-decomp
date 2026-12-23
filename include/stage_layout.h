#ifndef STAGE_LAYOUT_H
#define STAGE_LAYOUT_H

#include "common.h"

/* One entry of a stage's layout table: an object to load and where it goes. The unsigned ints are .dld references. */
typedef struct {
    int enable; /* 0x0 */
    unsigned int object; /* 0x4 */
    int unk8;
    unsigned int parent; /* 0xC: entry of the object it hangs from */
    unsigned int node; /* 0x10: of the parent */
    int unk14;
    float position[3]; /* 0x18: x and z are negated when it is loaded */
    float euler[3]; /* 0x24: degrees */
    float scale[3]; /* 0x30 */
    unsigned int resource; /* 0x3C */
    float unk40;
    int unk44;
    int obj; /* 0x48: the loaded object, 0 before */
} StageLayout;

#endif /* STAGE_LAYOUT_H */
