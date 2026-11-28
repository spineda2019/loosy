cmake_minimum_required(VERSION 3.21)

option(UART_SHELL_BUILD_FIRMWARE "Build app for Raspberry Pi Pico" ON)
option(UART_SHELL_BUILD_TESTS    "Build host unit tests" OFF)

if(UART_SHELL_BUILD_FIRMWARE AND UART_SHELL_BUILD_TESTS)
    message(FATAL_ERROR "Cannot simultaneously configure Pico firmware and host tests.")
endif()

if(UART_SHELL_BUILD_FIRMWARE)
    if(NOT DEFINED ENV{PICO_SDK_PATH})
        message(FATAL_ERROR "PICO_SDK_PATH is not set")
    endif()
    include("$ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake")
endif()

project(uart_shell LANGUAGES C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(UART_SHELL_BUILD_FIRMWARE)
    pico_sdk_init()
endif()

include(cmake/CompilerOptions.cmake)

add_subdirectory(src)

if(UART_SHELL_BUILD_TESTS)
    include(CTest)
    enable_testing()
    add_subdirectory(test)
endif()
