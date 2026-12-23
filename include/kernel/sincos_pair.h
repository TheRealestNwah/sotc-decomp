/* How many floats a buffer for iosGetSinCosf needs: it writes four (cos, sin,
 * 0, 0). The Original's two-float arrays get away with that; the port's would
 * have their stack overwritten. Macros only, so any file can include it. */
#ifndef KERNEL_SINCOS_PAIR_H
#define KERNEL_SINCOS_PAIR_H

#ifdef TARGET_PC
#define SINCOS_PAIR 4
#else
#define SINCOS_PAIR 2
#endif

#endif /* KERNEL_SINCOS_PAIR_H */
