#ifndef IR_LEARN_H
#define IR_LEARN_H
#include <stdint.h>
#include "hal.h"
/* Learning sequence: for each logical key, user presses a button twice.
 * The two raw codes must be equal, else the step restarts. Codes are opaque uint32 from the
 * platform IR driver; this module never fabricates any code. */
typedef struct {
  uint32_t code[K_COUNT]; uint8_t known[K_COUNT];
  int step;            /* index of logical key being learned, 1..K_COUNT-1; K_COUNT = done */
  int phase;           /* 0 = waiting first press, 1 = waiting confirmation */
  uint32_t first; int error;  /* error=1 when last confirmation mismatched */
} irmap_t;
void irmap_begin(irmap_t*m);
int  irmap_feed(irmap_t*m,uint32_t raw);   /* returns 1 when all keys learned */
key_t_ irmap_lookup(const irmap_t*m,uint32_t raw);
int  irmap_serialize(const irmap_t*m,uint8_t*out,int cap);   /* returns bytes or -1 */
int  irmap_load(irmap_t*m,const uint8_t*in,int n);           /* 0 ok, -1 invalid */
const char* irmap_key_name(int k);
#endif
