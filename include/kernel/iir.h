#ifndef KERNEL_IIR_H
#define KERNEL_IIR_H

/* KERNEL biquad IIR filter (src/xff/KERNEL/iir.c designs the coefficients,
 * IirFilter.c runs the filter). Field names follow the RBJ audio EQ
 * cookbook: a0..a2 and b0..b2 are the designed coefficients, nb0..na2 the
 * ones IirFilter uses, normalized by a0. */

typedef struct {
    int type;
    float a0; /* denominator from the design */
    float a1;
    float a2;
    float b0; /* numerator */
    float b1;
    float b2;
    float x2; /* filter state, see IirFilter */
    float x1;
    float y2;
    float y1;
    float gain; /* dB, for the peaking and shelving designs */
    float freq; /* Hz */
    float nb0; /* normalized by a0 */
    float nb1;
    float nb2;
    float na1;
    float na2;
} Iir;

void IirInit(Iir *p);
void IirParam(Iir *p, int type, float freq, float gain);

#endif
