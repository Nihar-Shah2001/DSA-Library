cmake_minimum_required(VERSION 3.16)
project(DSA_Library LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(dsa INTERFACE)
target_include_directories(dsa INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(demo examples/demo.cpp)
target_link_libraries(demo PRIVATE dsa)

enable_testing()
add_executable(test_dsa tests/test_dsa.cpp)
target_link_libraries(test_dsa PRIVATE dsa)
add_test(NAME test_dsa COMMAND test_dsa)
