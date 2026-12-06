cmake_minimum_required(VERSION 3.10)
project(sniper_new_australia C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -Wall")

# 1. Подключаем тулчейн VitaSDK
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

# 2. Явно указываем пути к заголовкам и библиотекам (спасает от psp2/ctrl.h not found)
include_directories("$ENV{VITASDK}/arm-vita-eabi/include")
link_directories("$ENV{VITASDK}/arm-vita-eabi/lib")

add_executable(sniper_new_australia
  src/main.c
  src/input.c
  src/cutscene.c
  src/sniper.c
  src/render3d.c
  src/hud.c
)

# 3. Линкуем библиотеки
target_link_libraries(sniper_new_australia
  vita2d
  SceDisplay_stub
  SceCtrl_stub
  SceKernelThreadMgr_stub
  m
)

vita_create_self(sniper_new_australia.elf sniper_new_australia)
vita_create_vpk(sniper_new_australia.vpk
  ${CMAKE_CURRENT_BINARY_DIR}/sniper_new_australia.elf
  VERSION 01.00
  NAME "Sniper: New Australia"
)
