cmake_minimum_required(VERSION 4.4)
project(GraphicLibrary C)

set(CMAKE_C_STANDARD 23)

add_executable(GraphicLibrary
        main.c
        gfx.c
        gfx.h
        platform.h
        platform_win32.c)
