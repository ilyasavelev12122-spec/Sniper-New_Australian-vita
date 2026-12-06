#ifndef INPUT_H
#define INPUT_H
#include <psp2/ctrl.h>

typedef struct {
  unsigned int pressed;
  unsigned int held;
  unsigned int released;
  float lx, ly, rx, ry;   // стики -1..1
  int quit;
} Input;

void input_init(Input *in);
void input_update(Input *in);
void input_reset(Input *in);
#endif
