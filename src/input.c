#include "input.h"
#include <string.h>

static SceCtrlData old_pad;

void input_init(Input *in) {
  memset(in, 0, sizeof(*in));
  memset(&old_pad, 0, sizeof(old_pad));
  sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
}

void input_update(Input *in) {
  SceCtrlData pad;
  sceCtrlPeekBufferPositive(0, &pad, 1);

  in->held     = pad.buttons;
  in->pressed  = pad.buttons & ~old_pad.buttons;
  in->released = ~pad.buttons & old_pad.buttons;

  in->lx = (pad.lx - 128) / 128.0f;
  in->ly = (pad.ly - 128) / 128.0f;
  in->rx = (pad.rx - 128) / 128.0f;
  in->ry = (pad.ry - 128) / 128.0f;

  in->quit = (pad.buttons & SCE_CTRL_START) && (pad.buttons & SCE_CTRL_SELECT);
  old_pad = pad;
}

void input_reset(Input *in) {
  in->pressed = in->held = in->released = 0;
  in->lx = in->ly = in->rx = in->ry = 0;
}
