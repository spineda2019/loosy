cmake_minimum_required(VERSION 3.21)

# This should only ever be opted out of to build and run unit tests
option(UART_SHELL_BUILD_FIRMWARE "Build app for Raspberry Pi Pico" ON)
option(BUILD_TESTS    "Build host unit tests" OFF)
option(FUZZ_TESTS    "Build host libFuzzer targets" OFF)

if(UART_SHELL_BUILD_FIRMWARE AND BUILD_TESTS)
    message(FATAL_ERROR "Cannot simultaneously configure Pico firmware and host tests due to needing a native toolchain for unit tests.")
endif()

if(FUZZ_TESTS AND NOT BUILD_TESTS)
    message(FATAL_ERROR "FUZZ_TESTS requires BUILD_TESTS=ON.")
endif()

# This project uses wifi
set(PICO_BOARD "pico_w")

if(UART_SHELL_BUILD_FIRMWARE)
    if(NOT DEFINED ENV{PICO_SDK_PATH})
        message(FATAL_ERROR "PICO_SDK_PATH is not set")
    else()
        include("$ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake")
    endif()
endif()

project(uart_shell LANGUAGES C CXX ASM)

if(FUZZ_TESTS AND NOT CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    message(FATAL_ERROR "FUZZ_TESTS requires a Clang C++ compiler for libFuzzer.")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(UART_SHELL_BUILD_FIRMWARE)
    pico_sdk_init()
elseif(BUILD_TESTS)
    include(CTest)
    enable_testing()
endif()

include(cmake/CompilerOptions.cmake)

# Platform-independent static libraries (built on both host and Pico)
add_subdirectory(libseb)

# Target-specific static libraries and firmware executable
if(UART_SHELL_BUILD_FIRMWARE)
    add_subdirectory(libpicopp)
    add_subdirectory(server)
endif()

