cmake_minimum_required(VERSION 3.22)
project(BomboCityAndroid LANGUAGES C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

get_filename_component(BOMBO_ROOT "${CMAKE_CURRENT_LIST_DIR}/../../../../.." ABSOLUTE)
set(SDL_SHARED ON CACHE BOOL "Build SDL2 shared library for SDLActivity" FORCE)
set(SDL_STATIC OFF CACHE BOOL "Do not build unused static SDL2" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL2_DISABLE_SDL2MAIN ON CACHE BOOL "SDLActivity provides the Android entry point" FORCE)

if(NOT EXISTS "${BOMBO_ROOT}/third_party/SDL/CMakeLists.txt")
    message(FATAL_ERROR "SDL2 source missing. The Android workflow must clone libsdl-org/SDL into third_party/SDL.")
endif()
add_subdirectory("${BOMBO_ROOT}/third_party/SDL" "${CMAKE_CURRENT_BINARY_DIR}/SDL2")

add_library(main SHARED
    "${BOMBO_ROOT}/src/main.cpp"
    "${BOMBO_ROOT}/src/collision.c"
)
target_include_directories(main PRIVATE "${BOMBO_ROOT}/include" "${BOMBO_ROOT}/third_party")
target_compile_definitions(main PRIVATE BOMBO_ANDROID=1)
target_link_libraries(main PRIVATE SDL2::SDL2 android log GLESv2 EGL)
target_compile_options(main PRIVATE -Wall -Wextra)
