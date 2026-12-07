cmake_minimum_required(VERSION 3.10)
project(sniper_new_australia C)

set(VITASDK_DIR /usr/local/vitasdk)
set(CMAKE_C_COMPILER "${VITASDK_DIR}/bin/arm-vita-eabi-gcc")

include("${VITASDK_DIR}/share/vita.cmake")

add_executable(sniper_new_australia src/main.c)

target_link_libraries(sniper_new_australia
  SceKernelThreadMgr_stub
)

set_target_properties(sniper_new_australia PROPERTIES SUFFIX ".elf")
