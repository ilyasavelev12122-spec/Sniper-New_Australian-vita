#include <vita2d.h>
#include "input.h"
#include "cutscene.h"
#include "sniper.h"

vita2d_pgf *g_font = NULL;

typedef enum { MODE_CUTSCENE, MODE_SNIPER } GameMode;

int main() {
  // Инициализация графики
  vita2d_init();
  
  // Пытаемся загрузить шрифт. Если не вышло — не крашимся.
  g_font = vita2d_load_default_pgf();
  if (g_font == NULL) {
    // Если шрифта нет, мы не сможем рисовать текст, но игра запустится
    // В реальной игре здесь можно сделать фоллбэк на рисование прямоугольников
  }

  Input input; input_init(&input);
  
  CutsceneState cs; 
  cutscene_init(&cs, g_font);
  
  SniperState sniper; 
  sniper_init(&sniper);

  GameMode mode = MODE_CUTSCENE;

  while (1) {
    input_update(&input);
    if (input.quit) break;

    if (mode == MODE_CUTSCENE) {
      cutscene_update(&cs, &input);
      
      // Защита: рисуем только если шрифт загружен
      if (g_font != NULL) {
          cutscene_render(&cs);
      } else {
          // Если шрифта нет, просто чистим экран
          vita2d_start_drawing();
          vita2d_clear_screen();
          vita2d_end_drawing();
          vita2d_swap_buffers();
      }
      
      if (cs.done) { input_reset(&input); mode = MODE_SNIPER; }
    } else if (mode == MODE_SNIPER) {
      sniper_update(&sniper, &input);
      
      if (g_font != NULL) {
          sniper_render(&sniper);
      } else {
          vita2d_start_drawing();
          vita2d_clear_screen();
          vita2d_end_drawing();
          vita2d_swap_buffers();
      }
    }
  }

  if (g_font != NULL) {
    vita2d_free_pgf(g_font);
  }
  vita2d_fini();
  return 0;
}
