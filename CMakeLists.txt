cmake_minimum_required(VERSION 3.16)


include(FetchContent)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(bldd
        VERSION 0.1.0
        LANGUAGES C CXX
)

add_executable(bldd
    src/main.cpp
)
