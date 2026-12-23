/* KERNEL Sg2 sound slots: finding a free one, or one in use to take over by priority or age. */
#include "kernel/sg2slot_search.h"

extern unsigned int B_000DE360;
extern int B_000DE364[];
extern Slot B_000DE370[];
extern char D_000414A0[];
extern char D_000414DC[];
extern int DIntr(void);
extern int EIntr(void);

/* Sets the current value of all three time envelopes. */
static inline void setTimeCur(int a, float x)
{
    B_000DE370[a].timeVol.cur = B_000DE370[a].timePitch.cur = B_000DE370[a].timePan.cur = x;
}

/* Puts a slot back to its defaults and takes it (alloc 5). */
#define RESET_SLOT(slot) \
    { \
        B_000DE370[(slot)].flags = 0; \
        B_000DE370[(slot)].alloc = B_000DE370[(slot)].serial = 0; \
        B_000DE370[(slot)].x20 = 0; \
        B_000DE370[(slot)].x18 = B_000DE370[(slot)].group = -1; \
        B_000DE370[(slot)].mas2 = B_000DE370[(slot)].mas3 = 127; \
        B_000DE370[(slot)].mix0 = B_000DE370[(slot)].mix1 = 127; \
        B_000DE370[(slot)].mix3 = B_000DE370[(slot)].basePan = 0x40; \
        B_000DE370[(slot)].mix2 = B_000DE370[(slot)].pan = -1; \
        B_000DE370[(slot)].mas1 = B_000DE370[(slot)].directPitch = 0x1000; \
        B_000DE370[(slot)].mas0 = 0; \
        B_000DE370[(slot)].x58 = 0; \
        B_000DE370[(slot)].bend = 0x40; \
        B_000DE370[(slot)].volPhase[0] = B_000DE370[(slot)].volPhase[1] = 1; \
        B_000DE370[(slot)].lfoPitch.tbl = B_000DE370[(slot)].lfoPitch.cur = D_000414A0; \
        B_000DE370[(slot)].lfoPitch.end = D_000414A0 + 0x3C; \
        B_000DE370[(slot)].lfoPitch.speed = B_000DE370[(slot)].lfoVol.depth = 0; \
        B_000DE370[(slot)].lfoVol.tbl = B_000DE370[(slot)].lfoVol.cur = D_000414A0; \
        B_000DE370[(slot)].lfoVol.end = D_000414A0 + 0x3C; \
        B_000DE370[(slot)].lfoVol.speed = B_000DE370[(slot)].lfoVol.depth = 0; \
        B_000DE370[(slot)].x68 = B_000DE370[(slot)].x6C = -1; \
        B_000DE370[(slot)].polta.start = B_000DE370[(slot)].polta.cur = B_000DE370[(slot)].polta.target = -1; \
        setTimeCur((slot), B_000DE370[(slot)].polta.step = (B_000DE370[(slot)].polta.time = 0.0f)); \
        B_000DE370[(slot)].flags = 0; \
        B_000DE370[(slot)].alloc = 5; \
        B_000DE370[(slot)].slotClass = B_000DE370[(slot)].ch = B_000DE370[(slot)].x18 = -1; \
    }

int Sg2SlotGetSlotClassIdx(void)
{
    int *p = B_000DE364;

    return (*p)++;
}

int Sg2SlotFreeSearch(int type)
{
    int ret;
    int enabled;
    int lo, hi, i, n, idx;
    ret = -1;
    switch (type) {
    case 2:
        idx = B_000DE360 % 0x30;
        lo = 0;
        hi = 0x30;
        break;
    case 0:
        idx = B_000DE360 % 0x18;
        lo = 0;
        hi = 0x18;
        break;
    case 1:
        idx = B_000DE360 % 0x18 + 0x18;
        lo = 0x18;
        hi = 0x30;
        break;
    }
    enabled = DIntr();
    i = idx;
    for (n = lo; n < hi; n++) {
        if (B_000DE370[i].alloc == 0) {
            RESET_SLOT(i);
            ret = i;
            break;
        }
        i++;
        if (i >= hi)
            i = lo;
    }
    if (enabled)
        EIntr();
    return ret;
}

int Sg2SlotFreeSearchTerm(int type)
{
    int ret;
    int enabled;
    int lo, hi, i;
    ret = -1;
    switch (type) {
    case 2:
        hi = 0x2F;
        lo = 0;
        break;
    case 0:
        hi = 0x17;
        lo = 0;
        break;
    case 1:
        hi = 0x2F;
        lo = 0x18;
        break;
    }
    enabled = DIntr();
    for (i = hi; i >= lo; i--) {
        if (B_000DE370[i].alloc == 0) {
            RESET_SLOT(i);
            ret = i;
            break;
        }
    }
    if (enabled)
        EIntr();
    return ret;
}

int Sg2SlotSearchPriority(int type, int kind, int pri)
{
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    best = pri;
    ret = -1;
    for (i = lo; i < hi; i++) {
        if ((B_000DE370[i].alloc == kind) && (B_000DE370[i].x18 <= best)) {
            ret = i;
            best = B_000DE370[i].x18;
        }
    }

    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}

int Sg2SlotSearchPriorityOlder(int type, int kind, int pri)
{
    int ret;
    int m1;
    int enabled;
    int lo;
    int hi;
    int i;
    unsigned int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    best = B_000DE360;
    ret = -1;
    for (i = lo; i < hi; i++) {
        if ((B_000DE370[i].alloc == kind) && (B_000DE370[i].x18 <= pri)) {
            unsigned int v = B_000DE370[i].serial;
            if (v < best) {
                ret = i;
                best = v;
            }
        }
    }

    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}

int Sg2SlotSearchParam(int type, int a, int b, int c, int d)
{
    int found[0x30];
    int pick[0x30];
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    int n;
    int m;
    int *list;
    unsigned int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    n = 0;
    for (i = lo; i < hi; i++) {
        if (((B_000DE370[i].alloc == a) && (B_000DE370[i].slotClass == b)) && (B_000DE370[i].ch == c)) {
            found[n++] = i;
        }
    }

    if (n == 0) {
        return -1;
    }
    m = 0;
    for (i = 0; i < n; i++) {
        if (B_000DE370[found[i]].note == d) {
            pick[m++] = found[i];
        }
    }

    if (m <= 0) {
        m = n;
        list = found;
    } else {
        list = pick;
    }
    best = 0;
    ret = -1;
    for (i = 0; i < m; i++) {
        int v = B_000DE370[list[i]].x18;
        if (v >= (int)best) {
            ret = list[i];
            best = v;
        }
    }
    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}

int Sg2SlotSearchParamOlder0(int type, int a, int b, int c, int d)
{
    int found[0x30];
    int pick[0x30];
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    int n;
    int m;
    int *list;
    unsigned int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    n = 0;
    for (i = lo; i < hi; i++) {
        if (((B_000DE370[i].alloc == a) && (B_000DE370[i].slotClass == b)) && (B_000DE370[i].ch == c)) {
            found[n++] = i;
        }
    }

    if (n == 0) {
        return -1;
    }
    m = 0;
    for (i = 0; i < n; i++) {
        if (B_000DE370[found[i]].note == d) {
            pick[m++] = found[i];
        }
    }

    if (m <= 0) {
        m = n;
        list = found;
    } else {
        list = pick;
    }
    best = B_000DE360;
    ret = -1;
    for (i = 0; i < m; i++) {
        unsigned int v = B_000DE370[list[i]].serial;
        if (v < best) {
            ret = list[i];
            best = v;
        }
    }
    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}

/* Slot reset shared with Sg2SlotInit's loop body (same store sequence). */
int Sg2SlotSearchParamOlder1(int type, int a, int b, int c)
{
    int found[0x30];
    int ret;
    int enabled;
    int lo, hi, i, n;
    unsigned int best;

    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;
    case 0:
        lo = 0;
        hi = 0x18;
        break;
    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }
    enabled = DIntr();
    n = 0;
    for (i = lo; i < hi; i++) {
        if (B_000DE370[i].alloc == a && B_000DE370[i].slotClass == b && B_000DE370[i].ch == c) {
            found[n++] = i;
        }
    }
    if (n == 0)
        return -1;
    best = B_000DE360;
    ret = -1;
    for (i = 0; i < n; i++) {
        unsigned int v = B_000DE370[found[i]].serial;
        if (v < best) {
            ret = found[i];
            best = v;
        }
    }
    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled)
        EIntr();
    return ret;
}

int Sg2SlotSearchTypeOlder(int type, int kind)
{
    int ret;
    int enabled;
    int lo;
    int hi;
    int i;
    unsigned int best;
    switch (type) {
    case 2:
        lo = 0;
        hi = 0x30;
        break;

    case 0:
        lo = 0;
        hi = 0x18;
        break;

    case 1:
        lo = 0x18;
        hi = 0x30;
        break;
    }

    enabled = DIntr();
    best = B_000DE360;
    ret = -1;
    for (i = lo; i < hi; i++) {
        if (B_000DE370[i].alloc == kind) {
            unsigned int v = B_000DE370[i].serial;
            if (v < best) {
                ret = i;
                best = v;
            }
        }
    }

    i = ret;
    if (i >= 0) {
        RESET_SLOT(i);
    }
    if (enabled) {
        EIntr();
    }
    return ret;
}
