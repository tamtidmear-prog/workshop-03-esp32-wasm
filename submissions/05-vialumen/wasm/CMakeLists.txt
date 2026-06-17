cmake_minimum_required(VERSION 3.20)
project(vialumen_sim C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# ViaLumen LVGL UI compiled to WASM (Emscripten+SDL2) — same UI as the ESPHome
# host sim (../esphome-lvgl/vialumen.yaml). CMake template adapted from P'Nat's
# esp32-fleet-pulse-esphome/sim (LVGL v9.5 FetchContent + Emscripten SDL2 port).

if(EMSCRIPTEN)
  message(STATUS "Building vialumen_sim for Emscripten / WASM")
endif()

# ── LVGL v9.5 ──────────────────────────────────────────────────────
include(FetchContent)
FetchContent_Declare(
  lvgl
  GIT_REPOSITORY https://github.com/lvgl/lvgl.git
  GIT_TAG v9.5.0
  GIT_SHALLOW TRUE
  SOURCE_SUBDIR _skip_auto_add)
set(LV_CONF_PATH ${CMAKE_CURRENT_SOURCE_DIR}/lv_conf.h CACHE STRING "" FORCE)
set(LV_CONF_BUILD_DISABLE_EXAMPLES ON CACHE BOOL "" FORCE)
set(LV_CONF_BUILD_DISABLE_DEMOS ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(lvgl)

# ARM Helium/NEON .S can't compile on wasm
file(REMOVE
  ${lvgl_SOURCE_DIR}/src/draw/sw/blend/helium/lv_blend_helium.S
  ${lvgl_SOURCE_DIR}/src/draw/sw/blend/neon/lv_blend_neon.S)
add_subdirectory(${lvgl_SOURCE_DIR} ${lvgl_BINARY_DIR})

# ── SDL2: Emscripten built-in port, else system sdl2-config ─────────
if(EMSCRIPTEN)
  set(SDL2_CFLAGS "-sUSE_SDL=2")
  separate_arguments(SDL2_CFLAGS UNIX_COMMAND "${SDL2_CFLAGS}")
else()
  execute_process(COMMAND sdl2-config --cflags OUTPUT_VARIABLE SDL2_CFLAGS OUTPUT_STRIP_TRAILING_WHITESPACE)
  execute_process(COMMAND sdl2-config --libs   OUTPUT_VARIABLE SDL2_LIBS   OUTPUT_STRIP_TRAILING_WHITESPACE)
  separate_arguments(SDL2_CFLAGS UNIX_COMMAND "${SDL2_CFLAGS}")
  separate_arguments(SDL2_LIBS   UNIX_COMMAND "${SDL2_LIBS}")
endif()

target_compile_definitions(lvgl PRIVATE LV_CONF_INCLUDE_SIMPLE=1)
target_compile_options(lvgl PUBLIC ${SDL2_CFLAGS})

add_executable(vialumen_sim main.c)
target_include_directories(vialumen_sim PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(vialumen_sim PRIVATE LV_CONF_INCLUDE_SIMPLE=1 LV_LVGL_H_INCLUDE_SIMPLE=1)
target_compile_options(vialumen_sim PRIVATE ${SDL2_CFLAGS})
target_link_libraries(vialumen_sim PRIVATE lvgl ${SDL2_LIBS})

if(EMSCRIPTEN)
  set_target_properties(vialumen_sim PROPERTIES SUFFIX ".html")
  target_link_options(vialumen_sim PRIVATE
    -sUSE_SDL=2 -sINITIAL_MEMORY=67108864 -sALLOW_MEMORY_GROWTH=1 -sEXIT_RUNTIME=0
    -sEXPORTED_RUNTIME_METHODS=ccall,cwrap
    --shell-file=${CMAKE_CURRENT_SOURCE_DIR}/web/shell.html)
endif()

if(CMAKE_C_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(lvgl PRIVATE -Wno-unused-function -Wno-unused-variable)
endif()
