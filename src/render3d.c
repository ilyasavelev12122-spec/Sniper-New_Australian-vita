#include "render3d.h"
#include <math.h>

#define SCREEN_W 960
#define SCREEN_H 544
#define FOCAL    480.0f
#define TILE     64.0f
#define MAP_W    16
#define MAP_H    16

// 1 = стена, 0 = пусто. Ангар: прямоугольник с колоннами.
static const int map[MAP_H][MAP_W] = {
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,1,0,0,0,0,0,0,0,0,0,0,1,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,0,0,0,0,0,0,0,0,0,0,0,0,0,0,1},
  {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1},
};

static int cell(float wx, float wy) {
  int cx = (int)(wx / TILE), cy = (int)(wy / TILE);
  if (cx < 0 || cy < 0 || cx >= MAP_W || cy >= MAP_H) return 1;
  return map[cy][cx];
}

static float cast(float px, float py, float a) {
  float dx = cosf(a), dy = sinf(a);
  float t = 0.0f;
  while (t < 1200.0f) {
    if (cell(px + dx*t, py + dy*t)) return t;
    t += 4.0f;
  }
  return 1200.0f;
}

void render_hangar(vita2d_texture *tex, float px, float py, float angle,
                   float fov, float fog_start, float fog_end) {
  // потолок/пол
  vita2d_draw_rectangle(0, 0, SCREEN_W, SCREEN_H/2, RGBA8(25,28,34,255));
  vita2d_draw_rectangle(0, SCREEN_H/2, SCREEN_W, SCREEN_H/2, RGBA8(40,38,34,255));

  for (int x = 0; x < SCREEN_W; x += 2) {
    float ra = angle + atanf((x - SCREEN_W/2) / FOCAL);
    float d = cast(px, py, ra);
    int h = (int)(TILE * FOCAL / d);
    if (h > SCREEN_H) h = SCREEN_H;
    int top = SCREEN_H/2 - h/2;

    float fog = (d - fog_start) / (fog_end - fog_start);
    if (fog < 0) fog = 0; if (fog > 1) fog = 1;
    int base = (int)(90 * (1.0f - fog)) + 10;
    vita2d_draw_rectangle(x, top, 2, h, RGBA8(base, base, base+5, 255));
  }
}
