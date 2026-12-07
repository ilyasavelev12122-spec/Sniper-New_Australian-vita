#include "hud.h"
#include <vita2d.h>
#include <stdio.h>

extern vita2d_pgf *g_font; // Изменено на pgf

void hud_draw(int ammo, int hit, int total, int done) {
  char buf[64];
  snprintf(buf, sizeof(buf), "Ammo: %d", ammo);
  // Изменено на vita2d_pgf_draw_text
  vita2d_pgf_draw_text(g_font, 20, 30, RGBA8(255,255,255,255), 20, buf);

  snprintf(buf, sizeof(buf), "Targets: %d/%d", hit, total);
  // Изменено на vita2d_pgf_draw_text
  vita2d_pgf_draw_text(g_font, 20, 60, RGBA8(255,255,255,255), 20, buf);

  if (done) // Изменено на vita2d_pgf_draw_text
    vita2d_pgf_draw_text(g_font, 330, 280, RGBA8(120,255,120,255), 28, "TUTORIAL COMPLETE");
}
