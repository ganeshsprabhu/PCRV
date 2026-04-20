#ifndef SEU_SUPPORT_H
#define SEU_SUPPORT_H

#include <stdint.h>

/* CBMC nondeterministic value */
int nondet_int(void);

/* choose a nondeterministic bit position */
static inline uint32_t nondet_bitpos_0_31(void)
{
    int b = nondet_int();
    __CPROVER_assume(0 <= b && b < 32);
    return (uint32_t)b;
}

/* flip a specific bit */
static inline uint32_t flip_bit_uint32(uint32_t value, uint32_t bitpos)
{
    uint32_t mask = ((uint32_t)1U << bitpos);
    return value ^ mask;
}

/* inject a single-event upset once */
static inline void mimic_seu_effect_uint32(uint32_t *invest_var)
{
    static int injected = 0;

    if (!injected) {
        uint32_t bitpos = nondet_bitpos_0_31();
        *invest_var = flip_bit_uint32(*invest_var, bitpos);
        injected = 1;
    }
}

#endif