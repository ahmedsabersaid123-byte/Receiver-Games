#ifndef RNG_H
#define RNG_H
#include <stdint.h>
static inline uint32_t rng_next(uint32_t *s){ *s^=*s<<13; *s^=*s>>17; *s^=*s<<5; return *s; }
#endif
