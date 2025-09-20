cmake_minimum_required(VERSION 4.0)
project(DavinciAURSetup)

set(CMAKE_CXX_STANDARD 23)

find_package(CURL REQUIRED)

add_executable(DavinciAURSetup src/main.cpp
        src/main.hpp)

target_link_libraries(DavinciAURSetup CURL::libcurl)

SET_TARGET_PROPERTIES(DavinciAURSetup PROPERTIES OUTPUT_NAME "dr-aur")