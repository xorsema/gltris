cmake_minimum_required(VERSION 3.16)
project(gltris C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Use a system SDL3 if one is installed, otherwise download and build it
find_package(SDL3 CONFIG QUIET)
if(NOT SDL3_FOUND)
  message(STATUS "SDL3 not found, fetching it")
  include(FetchContent)
  set(SDL_SHARED OFF CACHE BOOL "" FORCE)
  set(SDL_STATIC ON CACHE BOOL "" FORCE)
  set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
  FetchContent_Declare(SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.4.16
    GIT_SHALLOW TRUE)
  FetchContent_MakeAvailable(SDL3)
endif()

# Game rules, shared with the tests
add_library(gltris_core STATIC src/game.c src/block.c src/timer.c)
target_include_directories(gltris_core PUBLIC src)
target_link_libraries(gltris_core PUBLIC SDL3::SDL3)

add_executable(gltris WIN32
  src/gltris.c
  src/graphics.c
  src/gl.c
  src/input.c
  src/text.c)

target_include_directories(gltris PRIVATE third_party)
target_link_libraries(gltris PRIVATE gltris_core)

foreach(t gltris_core gltris)
  if(MSVC)
    target_compile_options(${t} PRIVATE /W4 /wd4244 /wd4267)
    target_compile_definitions(${t} PRIVATE _CRT_SECURE_NO_WARNINGS)
  else()
    target_compile_options(${t} PRIVATE -Wall -Wextra)
  endif()
endforeach()
if(NOT MSVC)
  target_link_libraries(gltris_core PUBLIC m)
endif()

# Copy the resources next to the executable so it can be run from anywhere
add_custom_command(TARGET gltris POST_BUILD
  COMMAND ${CMAKE_COMMAND} -E copy_directory
          ${CMAKE_SOURCE_DIR}/res $<TARGET_FILE_DIR:gltris>/res)

enable_testing()
add_executable(test_block tests/test_block.c)
target_link_libraries(test_block PRIVATE gltris_core)
add_test(NAME test_block COMMAND test_block)
