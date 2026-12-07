#include <psp2/kernel/processmgr.h>

int main() {
    // Пустой цикл, который просто ждет 3 секунды и выходит
    sceKernelDelayThread(3 * 1000 * 1000); 
    sceKernelExitProcess(0);
    return 0;
}
