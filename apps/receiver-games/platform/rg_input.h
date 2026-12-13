#ifndef RG_INPUT_H
#define RG_INPUT_H
#include <linux/input.h>
#define RG_ACTIONS 5
typedef enum { RG_UP, RG_DOWN, RG_LEFT, RG_RIGHT, RG_OK } RG_Action;
typedef struct { int fd[16]; int count; unsigned short codes[RG_ACTIONS]; } RG_Input;
int rg_input_open(RG_Input *in);
void rg_input_close(RG_Input *in);
int rg_input_next(RG_Input *in, int timeout_ms, unsigned short *code);
int rg_input_action(const RG_Input *in, unsigned short code);
int rg_input_save(const RG_Input *in, const char *path);
#endif
