cmake_minimum_required(VERSION 3.15)

project(avi_loader VERSION 1.0 LANGUAGES C)

add_executable(avi_loader
    avi_loader.c
    main.c
    avi_loader.h
    avi_structs.h
)
