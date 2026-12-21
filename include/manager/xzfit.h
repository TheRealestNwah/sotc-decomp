#ifndef MANAGER_XZFIT_H
#define MANAGER_XZFIT_H

/* MANAGER motion root dynamics XZ-fit group (src/xff/MANAGER/xzfit.c). Structs
 * are padded views: only the fields the group reads are named. */

typedef int s128 __attribute__((mode(TI)));
typedef struct { float x, y, z, w; } __attribute__((aligned(8))) F4;
typedef union { s128 q; F4 f; } Vec4;
/* Vec4 with indexable floats (motrootdyn_parent_from_falldown). */
typedef union { s128 q; float f[4]; } VecF;
typedef union { char g[0x50]; Vec4 r; struct { Vec4 v; F4 f; } cm; } Tmp;

void motrootdyn_startxz(void *obj, char *ch);
void motrootdyn_startxzfit(void *m, char *cls);
void motrootdyn_parent_from_falldown(void *m, char *cls);
void motrootdyn_startxzfit_from_xz(void *m, char *cls);
void motrootdyn_changehcol_from_xz(void *obj);
void motrootdyn_startxzfit_common(void *motion, char *c);
void motrootdyn_startxzfit_from_falldown(int arg0, int arg1, int arg2);
void motrootdyn_startxzfit_from_edgepoint(void *m, char *c, void *p);
void motrootdyn_startxzfit_from_parentpointxzfit(void *m, char *c, void *p);
void motrootdyn_startxzfit_from_pendulum(void *m, char *c, void *p);
void xzfit(int a, int b, float f0, int c, float f1, float f2, int d, float f3, int e);

#endif
