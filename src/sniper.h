#ifndef SNIPER_H
#define SNIPER_H
#include "input.h"

typedef struct {
  float px, py, angle;
  int scoped;
  float zoom;
  float breath;
  int ammo;
  float reload_t;
  int targets_hit;
  int total_targets;
  int tutorial_done;
  float hit_flash;
} SniperState;

void sniper_init(SniperState *s);
void sniper_update(SniperState *s, Input *in);
void sniper_render(SniperState *s);
#endif
