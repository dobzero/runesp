cmake_minimum_required(VERSION 4.3)
project(runesp)

set(CMAKE_CXX_STANDARD 23)

add_library(esp_xtensa STATIC
        xtensa/ulp_coprocessor.cpp
        xtensa/ulp_coprocessor.h
        xtensa/types.h
        xtensa/ulp_list.cpp
)

add_executable(runesp main.cpp)
target_link_libraries(runesp PRIVATE esp_xtensa)
