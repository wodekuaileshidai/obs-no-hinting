cmake_minimum_required(VERSION 3.22)
project(obs-no-hinting LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)

add_library(obs-no-hinting MODULE obs_no_hinting.cpp)
target_link_libraries(obs-no-hinting PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets)
set_target_properties(obs-no-hinting PROPERTIES
    PREFIX ""
    OUTPUT_NAME "obs-no-hinting"
)
