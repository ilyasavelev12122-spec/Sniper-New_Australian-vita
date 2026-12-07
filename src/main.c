#include <psp2/kernel/processmgr.h>
#include <psp2/display.h>
#include <psp2/ctrl.h>
#include <string.h>

// Разрешение экрана Vita
#define SCREEN_W 960
#define SCREEN_H 544

// Буферы для отрисовки (двойная буферизация)
unsigned int framebuf[2][SCREEN_W * SCREEN_H];
int current_buf = 0;

void clear_screen(unsigned int color) {
    for (int i = 0; i < SCREEN_W * SCREEN_H; i++) {
        framebuf[current_buf][i] = color;
    }
}

int main() {
    // Инициализация контроллера
    sceCtrlSetSamplingMode(SCE_CTRL_MODE_ANALOG);
    
    // Настройка дисплея
    SceDisplayFrameBuf framebuf_info;
    memset(&framebuf_info, 0, sizeof(framebuf_info));
    framebuf_info.size = sizeof(SceDisplayFrameBuf);
    framebuf_info.base = framebuf[current_buf];
    framebuf_info.pitch = SCREEN_W;
    framebuf_info.width = SCREEN_W;
    framebuf_info.height = SCREEN_H;
    framebuf_info.pixelformat = SCE_DISPLAY_PIXELFORMAT_A8B8G8R8;

    int running = 1;
    SceCtrlData pad;

    while (running) {
        // Обработка ввода
        sceCtrlPeekBufferPositive(0, &pad, 1);
        if (pad.buttons & SCE_CTRL_START) {
            running = 0;
        }

        // Рисуем: заливаем экран темно-синим (цвет ангара)
        clear_screen(0xFF1A202C); // ARGB формат
        
        // Рисуем полоску для диалога (имитация субтитров)
        for (int y = 400; y < 544; y++) {
            for (int x = 0; x < SCREEN_W; x++) {
                framebuf[current_buf][y * SCREEN_W + x] = 0xFF000000; // Черная полоса
            }
        }

        // Отправляем буфер на экран
        framebuf_info.base = framebuf[current_buf];
        sceDisplaySetFrameBuf(&framebuf_info, SCE_DISPLAY_SETBUF_NEXTFRAME);
        
        // Ждем вертикальную синхронизацию (60 FPS)
        sceDisplayWaitVblankStart();
        
        // Меняем буфер
        current_buf ^= 1;
    }

    sceKernelExitProcess(0);
    return 0;
}
