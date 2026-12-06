#ifndef CUTSCENE_H
#define CUTSCENE_H
#include "input.h"
#include <vita2d.h>

typedef struct {
  int line;
  float timer;
  int done;
  vita2d_pgf *font; // Изменено на pgf
} CutsceneState;

void cutscene_init(CutsceneState *cs, vita2d_pgf *font); // Изменено на pgf
void cutscene_update(CutsceneState *cs, Input *in);
void cutscene_render(CutsceneState *cs);
#endif
