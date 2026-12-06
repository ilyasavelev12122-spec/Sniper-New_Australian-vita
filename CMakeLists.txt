cmake_minimum_required(VERSION 3.10)
project(sniper_new_australia C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -Wall")

# Подключаем тулчейн VitaSDK, который определяет команды vita_create_self и vita_create_vpk
include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

add_executable(sniper_new_australia
  src/main.c
  src/input.c
  src/cutscene.c
  src/sniper.c
  src/render3d.c
  src/hud.c
)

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
