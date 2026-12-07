#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <psp2/ctrl.h>
#include <string.h>

#define SCREEN_W 960
#define SCREEN_H 544

// Выделяем память под кадр (в формате ARGB)
unsigned int framebuf[SCREEN_W * SCREEN_H];

int main() {
    // 1. Инициализация контроллера
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    
    // 2. Настройка видеовывода (чистый API Vita)
    SceDisplayFrameBuf framebuf_info;
    memset(&framebuf_info, 0, sizeof(framebuf_info));
    framebuf_info.size = sizeof(SceDisplayFrameBuf);
    framebuf_info.base = framebuf;
    framebuf_info.pitch = SCREEN_W;
    framebuf_info.width = SCREEN_W;
    framebuf_info.height = SCREEN_H;
    framebuf_info.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;

    // 3. Заливаем экран темно-серым цветом (чтобы понять, что мы тут)
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        framebuf[i] = 0xFF202020; // Темно-серый
    }

    // 4. Отправляем картинку на экран
    sceDisplaySetFrameBuf(&framebuf_info, SCE_DISPLAY_SETBUF_NEXTFRAME);

    // 5. Ждем 3 секунды, чтобы убедиться, что не вылетает
    sceKernelDelayThread(3 * 1000 * 1000);

    // 6. Выходим
    sceKernelExitProcess(0);
    return 0;
}
