#include "cutscene.h"
#include <string.h>
#include <stdio.h>

static const char *speaker[] = { "Captain Coer", "Private Chase" };
static const char *lines[] = {
  "Soldier, you are at our military training ground in \"Tokyo-2\".",
  "Ready to proceed!"
};

void cutscene_init(CutsceneState *cs, vita2d_pgf *font) { // Изменено
  cs->line = 0; cs->timer = 0; cs->done = 0; cs->font = font;
}

void cutscene_update(CutsceneState *cs, Input *in) {
  cs->timer += 0.016f;
  if (in->pressed & SCE_CTRL_SQUARE) {
    if (cs->line < 1) { cs->line++; cs->timer = 0; }
    else cs->done = 1;
  }
}

void cutscene_render(CutsceneState *cs) {
  vita2d_start_drawing();
  vita2d_clear_screen();
  vita2d_draw_rectangle(0, 0, 960, 544, RGBA8(8, 10, 14, 255));
  
  // Кинематографичные полосы
  vita2d_draw_rectangle(0, 0, 960, 60, RGBA8(0,0,0,255));
  vita2d_draw_rectangle(0, 484, 960, 60, RGBA8(0,0,0,255));

  int idx = cs->line;
  // Изменено на vita2d_pgf_draw_text
  vita2d_pgf_draw_text(cs->font, 80, 400, RGBA8(150,200,255,255), 22, speaker[idx]);

  int visible = (int)(cs->timer * 45.0f);
  int len = (int)strlen(lines[idx]);
  if (visible > len) visible = len;
  char buf[256];
  strncpy(buf, lines[idx], visible);
  buf[visible] = '\0';
  // Изменено на vita2d_pgf_draw_text
  vita2d_pgf_draw_text(cs->font, 80, 440, RGBA8(255,255,255,255), 20, buf);

  // Изменено на vita2d_pgf_draw_text
  vita2d_pgf_draw_text(cs->font, 780, 510, RGBA8(180,180,180,255), 18, "[Square] Confirm");
  vita2d_end_drawing();
  vita2d_swap_buffers();
}
