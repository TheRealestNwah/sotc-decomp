#ifndef GAMECORE_STAFFROLL_H
#define GAMECORE_STAFFROLL_H

#include "common.h"

/* One staff-roll entry. Types 0-5 are text lines (0/1 centred, 2/3 right, 4/5 left; the odd ones
 * advance to the next line), 6-9 are spacers, 10-18 set layout parameters. */
typedef struct {
    int type;
    char *name;
} StaffEntry;

typedef struct {
    char pad[0xC];
    int count;
    StaffEntry *entries;
} StaffDef;

/* A token in the text and the character it stands for ("copyright", "camma"). */
typedef struct {
    char *name;
    unsigned char c;
} StaffCharName;

void StaffRollStart(void);
void StaffRollCancel(void);

#endif /* GAMECORE_STAFFROLL_H */
