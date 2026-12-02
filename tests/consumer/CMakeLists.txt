cmake_minimum_required(VERSION 3.20)
project(duneanaobj_consumer LANGUAGES CXX)

find_package(duneanaobj REQUIRED CONFIG)

add_executable(consumer main.cxx)
target_link_libraries(consumer PRIVATE duneanaobj::StandardRecord)

enable_testing()
add_test(NAME consumer COMMAND consumer)
