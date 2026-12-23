/* NPE particle-effect LOD loader Source group: set_npe_file_data_to_particle_effect_lod and
   its static helpers, in Original order.

   set_npe_file_data_to_particle_effect_lod: reads the NPE file's format version and, per
   version (0x7BBE20/21 share one branch, then one each from 0x7BBE22 to 0x7BBE3E), copies
   the LOD header and its effect entries (func_000C9C00), then fills in the defaults for the
   entry and LOD fields that version lacks. The if/else-if chain (not a switch) and the empty
   volatile asm before each goto to the shared tail keep gcc from merging the identical
   tails, which the Original didn't. The fields are stored as plain int/float (LI/LF): stores
   through a union would block the Original's scheduling of the ZUnitVectorInv load.

   func_000C9B70 .. func_000C9BF8: set an entry's or the LOD's default ranges and flags.
   func_000C9C00: copies the header (at most 0x140 bytes) and every entry (at most 0x1BC bytes
   each) after recreating the effect array. */

#include "port.h"

typedef int s128 __attribute__((mode(TI)));
typedef union { int i; float f; } W;
typedef struct { W w[0x1BC / 4]; } Entry;
typedef struct {
    W a[0x10];
    s128 q40;
    W b[(0xD0 - 0x50) / 4];
    int count;
    Entry *entries;
} Lod;

#define LI(o) (*(int *)((char *)lod + (o)))
#define LF(o) (*(float *)((char *)lod + (o)))

extern s128 ZUnitVectorInv;
extern void *memcpy(void *, const void *, unsigned int);
extern int recreate_particle_effects(Lod *, int);
extern void constructor_particle_effect_lod_except_npe(Lod *);
static void func_000C9B70(Entry *);
static void func_000C9BA8(Lod *);
static void func_000C9BC0(Entry *);
static void func_000C9BC8(Lod *);
static void func_000C9BE0(Lod *);
static void func_000C9BF8(Lod *);
static int func_000C9C00(Lod *, char *, unsigned int, unsigned int, int);

int set_npe_file_data_to_particle_effect_lod(Lod *lod, char *data, int flag)
{
    int version;
    int i;

    memcpy(&version, data, 4);
    data += 4;
    if (version == 0x7BBE20 || version == 0x7BBE21) {
        LI(0x0) = 0;
        LI(0x4) = 0;
        LI(0x8) = 0;
        LI(0x10) = 0;
        LI(0x18) = 0;
        LI(0x14) = 0;
        LI(0xC) = 0;
        if (!recreate_particle_effects(lod, 1)) return 0;
        memcpy(lod->entries, data, 0x1BC);
        lod->entries->w[0x11C / 4].i = 0;
        lod->entries->w[0x120 / 4].i = 0;
        lod->entries->w[0x124 / 4].i = 0;
        lod->entries->w[0x128 / 4].f = 1.0f;
        lod->entries->w[0x12C / 4].f = 1.0f;
        lod->entries->w[0x130 / 4].i = 0;
        lod->entries->w[0x134 / 4].i = 0;
        lod->entries->w[0x138 / 4].i = 0;
        lod->entries->w[0x13C / 4].i = 0;
        lod->entries->w[0x140 / 4].f = -1e7f;
        lod->entries->w[0x144 / 4].f = 1.0f;
        lod->entries->w[0x148 / 4].f = 1.0f;
        lod->entries->w[0x14C / 4].f = 1.0f;
        lod->entries->w[0x150 / 4].f = 1.0f;
        lod->entries->w[0x154 / 4].f = 1.0f;
        lod->entries->w[0x158 / 4].f = 1.0f;
        lod->entries->w[0x15C / 4].i = 0;
        lod->entries->w[0x160 / 4].i = 0;
        lod->entries->w[0x164 / 4].i = 1;
        lod->entries->w[0x168 / 4].i = 0;
        lod->entries->w[0x16C / 4].i = 0;
        lod->entries->w[0x170 / 4].i = 0;
        lod->entries->w[0x174 / 4].i = 0;
        lod->entries->w[0x178 / 4].i = 0;
        lod->entries->w[0x17C / 4].i = 0;
        lod->entries->w[0x180 / 4].f = 1.0f;
        lod->entries->w[0x184 / 4].i = 0;
        lod->entries->w[0x188 / 4].i = 0;
        lod->entries->w[0x18C / 4].i = 0;
        func_000C9B70(lod->entries);
        func_000C9BC0(lod->entries);
        LI(0x1C) = lod->entries->w[1].i;
        LI(0x20) = 0;
        LF(0x24) = 1.0f;
        LI(0x28) = 0;
        LF(0x2C) = 100000.0f;
        LF(0x30) = 100000.0f;
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE22) {
        if (!func_000C9C00(lod, data, 0x34, 0x128, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x124 / 4].i = 0;
            lod->entries[i].w[0x128 / 4].f = 1.0f;
            lod->entries[i].w[0x12C / 4].f = 1.0f;
            lod->entries[i].w[0x130 / 4].i = 0;
            lod->entries[i].w[0x134 / 4].i = 0;
            lod->entries[i].w[0x138 / 4].i = 0;
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x20) = 0;
        LF(0x24) = 1.0f;
        LI(0x28) = 0;
        LF(0x2C) = 100000.0f;
        LF(0x30) = 100000.0f;
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE23) {
        if (!func_000C9C00(lod, data, 0x3C, 0x12C, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x128 / 4].f = 1.0f;
            lod->entries[i].w[0x12C / 4].f = 1.0f;
            lod->entries[i].w[0x130 / 4].i = 0;
            lod->entries[i].w[0x134 / 4].i = 0;
            lod->entries[i].w[0x138 / 4].i = 0;
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x28) = 0;
        LF(0x2C) = 100000.0f;
        LF(0x30) = 100000.0f;
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE24) {
        if (!func_000C9C00(lod, data, 0x44, 0x134, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x130 / 4].i = 0;
            lod->entries[i].w[0x134 / 4].i = 0;
            lod->entries[i].w[0x138 / 4].i = 0;
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x28) = 0;
        LF(0x2C) = 100000.0f;
        LF(0x30) = 100000.0f;
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE25) {
        if (!func_000C9C00(lod, data, 0x50, 0x134, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x130 / 4].i = 0;
            lod->entries[i].w[0x134 / 4].i = 0;
            lod->entries[i].w[0x138 / 4].i = 0;
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE26) {
        if (!func_000C9C00(lod, data, 0x58, 0x134, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x130 / 4].i = 0;
            lod->entries[i].w[0x134 / 4].i = 0;
            lod->entries[i].w[0x138 / 4].i = 0;
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE27) {
        if (!func_000C9C00(lod, data, 0x58, 0x140, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x13C / 4].i = 0;
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE28) {
        if (!func_000C9C00(lod, data, 0x58, 0x144, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x140 / 4].f = -1e7f;
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x34) = 1;
        lod->q40 = ZUnitVectorInv;
        LF(0x50) = 1.0f;
        LF(0x54) = 1.0f;
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE29) {
        if (!func_000C9C00(lod, data, 0x100, 0x148, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x144 / 4].f = 1.0f;
            lod->entries[i].w[0x148 / 4].f = 1.0f;
            lod->entries[i].w[0x14C / 4].f = 1.0f;
            lod->entries[i].w[0x150 / 4].f = 1.0f;
            lod->entries[i].w[0x154 / 4].f = 1.0f;
            lod->entries[i].w[0x158 / 4].f = 1.0f;
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2A) {
        if (!func_000C9C00(lod, data, 0x100, 0x160, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x15C / 4].i = 0;
            lod->entries[i].w[0x160 / 4].i = 0;
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x58) = 1.0f;
        LF(0x5C) = 1.0f;
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2B) {
        if (!func_000C9C00(lod, data, 0x100, 0x168, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x60) = 0;
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2C) {
        if (!func_000C9C00(lod, data, 0x110, 0x168, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x64) = 0;
        LF(0x68) = 1.0f;
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2D) {
        if (!func_000C9C00(lod, data, 0x110, 0x168, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x164 / 4].i = 1;
            lod->entries[i].w[0x168 / 4].i = 0;
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2E) {
        if (!func_000C9C00(lod, data, 0x110, 0x170, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE2F) {
        if (!func_000C9C00(lod, data, 0x110, 0x170, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x16C / 4].i = 0;
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE30) {
        if (!func_000C9C00(lod, data, 0x110, 0x174, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LF(0x6C) = 1.0f;
        LI(0x70) = 0;
        LI(0x74) = 0;
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE31) {
        if (!func_000C9C00(lod, data, 0x110, 0x180, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x170 / 4].i = 0;
            lod->entries[i].w[0x174 / 4].i = 0;
            lod->entries[i].w[0x178 / 4].i = 0;
            lod->entries[i].w[0x17C / 4].i = 0;
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE32) {
        if (!func_000C9C00(lod, data, 0x110, 0x184, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x180 / 4].f = 1.0f;
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE33) {
        if (!func_000C9C00(lod, data, 0x110, 0x188, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x78) = 0;
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE34) {
        if (!func_000C9C00(lod, data, 0x120, 0x188, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x184 / 4].i = 0;
            lod->entries[i].w[0x188 / 4].i = 0;
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE35) {
        if (!func_000C9C00(lod, data, 0x120, 0x190, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            lod->entries[i].w[0x18C / 4].i = 0;
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE36) {
        if (!func_000C9C00(lod, data, 0x120, 0x194, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE37) {
        if (!func_000C9C00(lod, data, 0xD0, 0x194, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0x7C) = 1;
        LI(0x80) = 1;
        LI(0x84) = 0;
        LI(0x88) = 0;
        LI(0x8C) = 0;
        LI(0x90) = 0;
        LI(0x94) = 0;
        LI(0x98) = 0;
        LF(0x9C) = 1.0f;
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE38) {
        if (!func_000C9C00(lod, data, 0x110, 0x194, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            func_000C9B70(&lod->entries[i]);
            func_000C9BC0(&lod->entries[i]);
        }
        func_000C9BA8(lod);
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE39) {
        if (!func_000C9C00(lod, data, 0x120, 0x1B8, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            func_000C9BC0(&lod->entries[i]);
        }
        LI(0xAC) = 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE3A) {
        if (!func_000C9C00(lod, data, 0x120, 0x1B8, flag)) return 0;
        for (i = 0; i < lod->count; i++) {
            func_000C9BC0(&lod->entries[i]);
        }
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE3B) {
        if (!func_000C9C00(lod, data, 0x120, 0x1BC, flag)) return 0;
        func_000C9BC8(lod);
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE3C) {
        if (!func_000C9C00(lod, data, 0x130, 0x1BC, flag)) return 0;
        func_000C9BE0(lod);
        ASM_BARRIER_VOLATILE("");
        goto common;
    } else if (version == 0x7BBE3D) {
        if (!func_000C9C00(lod, data, 0x140, 0x1BC, flag)) return 0;
    common:
        func_000C9BF8(lod);
        return 1;
    } else if (version == 0x7BBE3E) {
        if (!func_000C9C00(lod, data, 0x140, 0x1BC, flag)) return 0;
    }
    return 1;
}

static void func_000C9B70(Entry *e)
{
    char *p = (char *)e;

    *(float *)(p + 0x190) = -1.0f;
    *(int *)(p + 0x194) = 0;
    *(float *)(p + 0x198) = 1.0f;
    *(float *)(p + 0x19C) = -1.0f;
    *(int *)(p + 0x1A0) = 0;
    *(float *)(p + 0x1A4) = 1.0f;
    *(float *)(p + 0x1A8) = -1.0f;
    *(int *)(p + 0x1AC) = 0;
    *(float *)(p + 0x1B0) = 1.0f;
}

static void func_000C9BA8(Lod *lod)
{
    LF(0xA4) = 1.0f;
    LI(0xA0) = 0;
    LI(0xA8) = 0;
}

static void func_000C9BC0(Entry *e)
{
    *(int *)((char *)e + 0x1B4) = 0;
}

static void func_000C9BC8(Lod *lod)
{
    LF(0xB4) = 1.0f;
    LI(0xB0) = 0;
    LI(0xB8) = 0;
}

static void func_000C9BE0(Lod *lod)
{
    LI(0xBC) = 3;
    LI(0xC0) = 0;
    LI(0xC4) = 0;
    LI(0xC8) = 0;
}

static void func_000C9BF8(Lod *lod)
{
    LI(0xCC) = 0;
}

static int func_000C9C00(Lod *lod, char *src, unsigned int size, unsigned int esize, int flag)
{
    int i;
    int count;
    unsigned int len;

    memcpy(lod, src, size > 0x140 ? 0x140 : size);
    src += size;
    constructor_particle_effect_lod_except_npe(lod);
    if (flag != 0)
        count = 3;
    else
        count = LI(8) + 1;
    if (!recreate_particle_effects(lod, count))
        return 0;
    len = esize > 0x1BC ? 0x1BC : esize;
    for (i = 0; i < count; i++) {
        memcpy((char *)lod->entries + i * 0x1BC, src, len);
        src += esize;
    }
    return 1;
}
