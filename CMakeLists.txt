cmake_minimum_required(VERSION 3.10)

set(CMAKE_CXX_FLAGS "-std=c++26 -freflection -Wall -Wextra -Wpedantic -Werror -fno-strict-aliasing -O0 -ggdb")

project(json VERSION 1.0)

file(GLOB_RECURSE SRC_FILES src/*.cpp)
add_executable(json ${SRC_FILES})

target_include_directories(json PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
