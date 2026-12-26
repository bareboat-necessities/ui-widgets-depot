# Builds libSDL2.so and the showcase as libmain.so, which SDL's activity loads.
cmake_minimum_required(VERSION 3.22)
project(uwd_showcase LANGUAGES C CXX)

set(SDL_STATIC OFF CACHE BOOL "" FORCE)
set(SDL_TEST OFF CACHE BOOL "" FORCE)
add_subdirectory("${SDL_DIR}" SDL2)

set(UWD_BUILD_EXAMPLES ON)
add_subdirectory(../../.. uwd)
