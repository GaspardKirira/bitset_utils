cmake_minimum_required(VERSION 3.20)
project(bitset_utils LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bitset_utils INTERFACE)
add_library(bitset_utils::bitset_utils ALIAS bitset_utils)

target_include_directories(bitset_utils INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(bitset_utils INTERFACE /W4 /permissive-)
else()
  target_compile_options(bitset_utils INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(bitset_utils_basic_test tests/test_basic.cpp)
target_link_libraries(bitset_utils_basic_test PRIVATE bitset_utils::bitset_utils)
add_test(NAME bitset_utils.basic COMMAND bitset_utils_basic_test)
