add_library(uart_shell_shell STATIC
    Shell.cpp
)

target_include_directories(uart_shell_shell
    PUBLIC  # exposes to consumers of this library
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(uart_shell::shell ALIAS uart_shell_shell)
