cmake_minimum_required(VERSION 3.10)
project(sniper_new_australia C)

set(VITASDK_DIR /usr/local/vitasdk)
set(CMAKE_C_COMPILER "${VITASDK_DIR}/bin/arm-vita-eabi-gcc")
set(CMAKE_FIND_ROOT_PATH "${VITASDK_DIR}/arm-vita-eabi")
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)

include("${VITASDK_DIR}/share/vita.cmake")

include_directories("${VITASDK_DIR}/arm-vita-eabi/include")
link_directories("${VITASDK_DIR}/arm-vita-eabi/lib")

add_executable(sniper_new_australia src/main.c)

target_link_libraries(sniper_new_australia
  SceDisplay_stub
  SceCtrl_stub
  SceKernelThreadMgr_stub
)

set_target_properties(sniper_new_australia PROPERTIES SUFFIX ".elf")
