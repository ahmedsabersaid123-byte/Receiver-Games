/* Receiver Games - Hardware Abstraction Layer.
 * Games only talk to this interface. Backends: hal_pc (tests), hal_target (UNVERIFIED stub). */
#ifndef HAL_H
#define HAL_H
#include <stdint.h>
#define SCR_W 640
#define SCR_H 360
typedef enum { K_NONE=0, K_UP, K_DOWN, K_LEFT, K_RIGHT, K_OK, K_BACK, K_COUNT } key_t_;
typedef struct {
  void (*fill_rect)(int x,int y,int w,int h,uint32_t argb);
  void (*text)(int x,int y,const char*s,int scale,uint32_t argb);
  void (*present)(void);
  key_t_ (*poll_key)(void);      /* logical key, K_NONE if none */
  uint32_t (*millis)(void);
  void (*sleep_ms)(uint32_t);
} hal_t;
extern const hal_t *HAL;
#endif
