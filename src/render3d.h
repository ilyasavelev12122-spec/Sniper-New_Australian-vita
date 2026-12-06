#ifndef RENDER3D_H
#define RENDER3D_H
#include <vita2d.h>

// Простейший raycast-рендер ангара (стены-колонки)
void render_hangar(vita2d_texture *tex, float px, float py, float angle,
                   float fov, float fog_start, float fog_end);
#endif
