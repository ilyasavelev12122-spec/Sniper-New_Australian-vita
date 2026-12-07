cmake_minimum_required(VERSION 3.10)
project(sniper_new_australia C)

# 1. Жестко задаем компилятор и пути
set(VITASDK_DIR /usr/local/vitasdk)
set(CMAKE_C_COMPILER "${VITASDK_DIR}/bin/arm-vita-eabi-gcc")
set(CMAKE_FIND_ROOT_PATH "${VITASDK_DIR}/arm-vita-eabi")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

# 2. Подключаем макросы
include("${VITASDK_DIR}/share/vita.cmake")

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O2 -Wall")

include_directories("${VITASDK_DIR}/arm-vita-eabi/include")
link_directories("${VITASDK_DIR}/arm-vita-eabi/lib")

add_executable(sniper_new_australia
  src/main.c
  src/input.c
  src/cutscene.c
  src/sniper.c
  src/render3d.c
  src/hud.c
)

# ВОТ ТУТ МЫ ДОБАВИЛИ НУЖНЫЕ БИБЛИОТЕКИ (строки 31-39)
target_link_libraries(sniper_new_australia
  vita2d
  SceDisplay_stub
  SceCtrl_stub
  SceKernelThreadMgr_stub
  SceGxm_stub
  SceFont_stub
  SceSysmodule_stub
  SceCommonDialog_stub
  m
)

vita_create_self(sniper_new_australia.elf sniper_new_australia)

vita_create_vpk(sniper_new_australia.vpk
  ${CMAKE_CURRENT_BINARY_DIR}/sniper_new_australia.elf
  VERSION 01.00
  NAME "Sniper New Australia"
)
