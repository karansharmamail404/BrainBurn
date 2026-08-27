cmake_minimum_required(VERSION 3.10)
project(BRAINBURN VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(brainburn src/brainburn.cpp)

target_compile_options(brainburn PRIVATE
    $<$<CXX_COMPILER_ID:GNU>:-Wall -Wextra -pedantic -O3>
    $<$<CXX_COMPILER_ID:Clang>:-Wall -Wextra -pedantic -O3>
    $<$<CXX_COMPILER_ID:MSVC>:/W4 /O2>
)

enable_testing()
add_test(NAME TestSuite COMMAND python3 ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_suite.py)
