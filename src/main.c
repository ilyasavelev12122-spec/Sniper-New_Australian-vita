#include <vita2d.h>
#include "input.h"
#include "cutscene.h"
#include "sniper.h"

vita2d_pgf *g_font = NULL; // Изменено на pgf

typedef enum { MODE_CUTSCENE, MODE_SNIPER } GameMode;

int main() {
  vita2d_init();
  
  // ИСПОЛЬЗУЕМ ВСТРОЕННЫЙ ШРИФТ VITA (тип pgf)
  g_font = vita2d_load_default_pgf();

  Input input; input_init(&input);
  CutsceneState cs; cutscene_init(&cs, g_font);
  SniperState sniper; sniper_init(&sniper);

  GameMode mode = MODE_CUTSCENE;

  while (1) {
    input_update(&input);
    if (input.quit) break;

    if (mode == MODE_CUTSCENE) {
      cutscene_update(&cs, &input);
      cutscene_render(&cs);
      if (cs.done) { input_reset(&input); mode = MODE_SNIPER; }
    } else if (mode == MODE_SNIPER) {
      sniper_update(&sniper, &input);
      sniper_render(&sniper);
    }
  }

  vita2d_free_pgf(g_font); // Изменено на free_pgf
  vita2d_fini();
  return 0;
}
