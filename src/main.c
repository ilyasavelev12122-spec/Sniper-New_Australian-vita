#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <psp2/ctrl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define SCREEN_W 960
#define SCREEN_H 544

// Наш видеобуфер
unsigned int *framebuf = NULL;

int main() {
    // 1. Инициализация
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    
    // 2. Выделяем память под экран
    framebuf = (unsigned int*)malloc(SCREEN_W * SCREEN_H * 4);
    if (!framebuf) {
        sceKernelExitProcess(0); // Если памяти нет — выходим
    }

    // 3. Настройка дисплея
    SceDisplayFrameBuf framebuf_info;
    memset(&framebuf_info, 0, sizeof(framebuf_info));
    framebuf_info.size = sizeof(SceDisplayFrameBuf);
    framebuf_info.base = framebuf;
    framebuf_info.pitch = SCREEN_W;
    framebuf_info.width = SCREEN_W;
    framebuf_info.height = SCREEN_H;
    framebuf_info.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;

    // 4. Пытаемся открыть .gaf (он лежит рядом с eboot.bin)
    FILE *f = fopen("app0:/game.gaf", "rb");
    
    if (f) {
        // Если файл есть — заливаем экран зеленым (успех)
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) framebuf[i] = 0xFF00FF00;
        fclose(f);
    } else {
        // Если файла нет — заливаем красным (ошибка)
        for (int i = 0; i < SCREEN_W * SCREEN_H; i++) framebuf[i] = 0xFFFF0000;
    }

    // 5. Показываем
    sceDisplaySetFrameBuf(&framebuf_info, SCE_DISPLAY_SETBUF_NEXTFRAME);

    // 6. Ждем 3 секунды и выходим
    sceKernelDelayThread(3 * 1000 * 1000);
    
    free(framebuf);
    sceKernelExitProcess(0);
    return 0;
}
