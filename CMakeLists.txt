cmake_minimum_required(VERSION 3.20)

project(
    MultithreadedForwardingEngine
    VERSION 1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(PkgConfig REQUIRED)

pkg_check_modules(
    PCAP REQUIRED IMPORTED_TARGET libpcap
)

add_executable(
    router
    src/main.cpp
    src/packet/ethernet.cpp
    src/capture/packet_capture.cpp
)

target_include_directories(
    router PRIVATE include
)

target_link_libraries(
    router PRIVATE PkgConfig::PCAP
)

target_compile_options(
    router PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)