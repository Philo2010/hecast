cmake_minimum_required(VERSION 3.16)
project(debug C)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED raylib)

add_executable(debug debug.c raycast.c level.c input.c render.c)

# Use what pkg-config returns directly
target_compile_options(debug PRIVATE ${RAYLIB_CFLAGS_OTHER})
target_include_directories(debug PRIVATE ${RAYLIB_INCLUDE_DIRS})
target_link_directories(debug PRIVATE ${RAYLIB_LIBRARY_DIRS})
target_link_libraries(debug PRIVATE ${RAYLIB_LIBRARIES})
