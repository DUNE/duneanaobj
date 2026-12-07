# CMake project for CI tests
# Written as a standalone project to emulate an external project, e.g. CAF Maker, using duneanaobj as a dependency
# For scoped unit tests (tests of specific behavior), please write a separate CMakeLists.txt
# that is integrated with the top-level `CMakeLists.txt`.
cmake_minimum_required(VERSION 3.20)
project(duneanaobj_tests LANGUAGES CXX)

find_package(duneanaobj REQUIRED CONFIG)

add_executable(caf_io caf_io.cxx)
target_link_libraries(caf_io PRIVATE duneanaobj::StandardRecord)

enable_testing()

set(caf_file "${CMAKE_CURRENT_BINARY_DIR}/example.caf.root")
add_test(NAME caf_write COMMAND caf_io write "${caf_file}")
set_tests_properties(caf_write PROPERTIES FIXTURES_SETUP caf_file)
add_test(NAME caf_read COMMAND caf_io read "${caf_file}")
set_tests_properties(caf_read PROPERTIES FIXTURES_REQUIRED caf_file)
