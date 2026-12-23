#ifndef KERNEL_SG2SLOT_SEARCH_H
#define KERNEL_SG2SLOT_SEARCH_H

typedef struct {
    int speed;
    int depth;
    int count;
    void *tbl;
    void *cur;
    void *end;
} SlotLfo6;

typedef struct {
    float a;
    float b;
    float cur;
} SlotTime;

typedef struct {
    int start;
    int cur;
    int target;
    float step;
    float time;
} SlotPolta;

typedef struct {
    int flags;
    int alloc;
    int serial;
    int slotClass;
    int vab;
    int ch;
    int x18;
    int group;
    int x20;
    int note;
    int baseNote;
    int x2C;
    int mas0;
    int mas1;
    int mas2;
    int mas3;
    int mix0;
    int mix1;
    int mix2;
    int mix3;
    int basePan;
    int pan;
    int x58;
    int bend;
    int ssa;
    int x64;
    int x68;
    int x6C;
    int directPitch;
    short volPhase[2];
    SlotLfo6 lfoPitch;
    SlotLfo6 lfoVol;
    SlotTime timeVol;
    SlotTime timePan;
    SlotTime timePitch;
    SlotPolta polta;
} Slot;

int Sg2SlotGetSlotClassIdx(void);
int Sg2SlotFreeSearch(int type);
int Sg2SlotFreeSearchTerm(int type);
int Sg2SlotSearchPriority(int type, int kind, int pri);
int Sg2SlotSearchPriorityOlder(int type, int kind, int pri);
int Sg2SlotSearchParam(int type, int a, int b, int c, int d);
int Sg2SlotSearchParamOlder0(int type, int a, int b, int c, int d);
int Sg2SlotSearchParamOlder1(int type, int a, int b, int c);
int Sg2SlotSearchTypeOlder(int type, int kind);

#endif /* KERNEL_SG2SLOT_SEARCH_H */
