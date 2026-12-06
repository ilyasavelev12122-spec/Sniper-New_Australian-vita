#ifndef CUTSCENE_H
#define CUTSCENE_H
#include "input.h"
#include <vita2d.h>

typedef struct {
  int line;
  float timer;
  int done;
  vita2d_font *font;
} CutsceneState;

void cutscene_init(CutsceneState *cs, vita2d_font *font);
void cutscene_update(CutsceneState *cs, Input *in);
void cutscene_render(CutsceneState *cs);
#endif
