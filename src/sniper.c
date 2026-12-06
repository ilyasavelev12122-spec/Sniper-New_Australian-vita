#include "sniper.h"
#include "render3d.h"
#include "hud.h"
#include <vita2d.h>
#include <math.h>

extern vita2d_font *g_font;

// Мишени в мировых координатах (x, y) — внутри ангара
typedef struct { float x, y; int alive; } Target;
static Target targets[3] = {
  { 3*64+32, 3*64+32, 1 },
  { 8*64+32, 6*64+32, 1 },
  {12*64+32,11*64+32, 1 },
};

void sniper_init(SniperState *s) {
  s->px = 2*64+32; s->py = 2*64+32; s->angle = 0.0f;
  s->scoped = 0; s->zoom = 1.0f; s->breath = 0.0f;
  s->ammo = 5; s->reload_t = 0; s->targets_hit = 0;
  s->total_targets = 3; s->tutorial_done = 0; s->hit_flash = 0;
  for (int i=0;i<3;i++) targets[i].alive = 1;
}

void sniper_update(SniperState *s, Input *in) {
  // поворот камеры правым стиком
  s->angle += in->rx * 2.0f * 0.016f;

  // L — прицел
  if (in->pressed & SCE_CTRL_LTRIGGER) {
    s->scoped = !s->scoped;
    s->zoom = s->scoped ? 2.5f : 1.0f;
  }

  // дыхание (зажать левый стик)
  if (s->scoped) {
    if (in->held & SCE_CTRL_L3) s->breath += 0.016f;
    else s->breath -= 0.016f * 0.5f;
    if (s->breath > 1) s->breath = 1;
    if (s->breath < 0) s->breath = 0;
  }

  // R — выстрел
  if (s->reload_t > 0) s->reload_t -= 0.016f;
  if ((in->pressed & SCE_CTRL_RTRIGGER) && s->scoped && s->ammo>0 && s->reload_t<=0) {
    s->ammo--; s->reload_t = 1.2f; s->hit_flash = 0.15f;

    // хитскан: ближайшая мишень в конусе
    for (int i=0;i<3;i++) {
      if (!targets[i].alive) continue;
      float dx = targets[i].x - s->px;
      float dy = targets[i].y - s->py;
      float dist = sqrtf(dx*dx+dy*dy);
      float a = atan2f(dy, dx) - s->angle;
      while (a > M_PI) a -= 2*M_PI;
      while (a < -M_PI) a += 2*M_PI;
      if (fabsf(a) < 0.08f && dist < 900.0f) {
        targets[i].alive = 0;
        s->targets_hit++;
        if (s->targets_hit >= s->total_targets) s->tutorial_done = 1;
        break;
      }
    }
  }
  if (s->hit_flash > 0) s->hit_flash -= 0.016f;
}

void sniper_render(SniperState *s) {
  vita2d_start_drawing();
  vita2d_clear_screen();

  render_hangar(NULL, s->px, s->py, s->angle, 1.0f, 200.0f, 900.0f);

  // мишени как простые прямоугольники (билборды) — через raycast-проекцию
  for (int i=0;i<3;i++) {
    if (!targets[i].alive) continue;
    float dx = targets[i].x - s->px;
    float dy = targets[i].y - s->py;
    float dist = sqrtf(dx*dx+dy*dy);
    float a = atan2f(dy, dx) - s->angle;
    while (a > M_PI) a -= 2*M_PI;
    while (a < -M_PI) a += 2*M_PI;
    if (fabsf(a) > 1.0f) continue;
    int sx = 960/2 + (int)(tanf(a) * 480.0f);
    int h = (int)(120.0f * 480.0f / dist);
    if (h > 300) h = 300;
    vita2d_draw_rectangle(sx-20, 544/2 - h/2, 40, h, RGBA8(200,60,60,255));
  }

  // прицел
  if (s->scoped) {
    // виньетка
    vita2d_draw_rectangle(0,0,960,120, RGBA8(0,0,0,220));
    vita2d_draw_rectangle(0,424,960,120, RGBA8(0,0,0,220));
    vita2d_draw_rectangle(0,0,120,544, RGBA8(0,0,0,220));
    vita2d_draw_rectangle(840,0,120,544, RGBA8(0,0,0,220));
    // сетка
    vita2d_draw_rectangle(476, 200, 8, 144, RGBA8(0,0,0,255));
    vita2d_draw_rectangle(380, 268, 200, 8, RGBA8(0,0,0,255));
  }

  if (s->hit_flash > 0)
    vita2d_draw_rectangle(0,0,960,544, RGBA8(255,255,255,60));

  hud_draw(s->ammo, s->targets_hit, s->total_targets, s->tutorial_done);

  vita2d_end_drawing();
  vita2d_swap_buffers();
}
