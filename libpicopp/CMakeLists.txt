add_library(uart_shell_pico STATIC
    src/GPIO.cpp
    src/Uart.cpp
)
# uart_shell::pico is the alias
add_library(uart_shell::pico ALIAS uart_shell_pico)

target_include_directories(uart_shell_pico
    PUBLIC  # exposes to consumers of this library
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(uart_shell_pico
    PUBLIC  # Consumers of this library see that we link against pico_stdlib
        pico_stdlib
        seb
    PRIVATE  # Consumers of this library don't see this
        uart_shell::options
)

if(DEFINED PICO_BOARD AND "${PICO_BOARD}" STREQUAL "pico_w")
    target_compile_definitions(uart_shell_pico
        PUBLIC # makes macro defined in header too
        "PICOPP_PICO_W")
    target_sources(uart_shell_pico
        PRIVATE
        "src/network/Tcp.cpp"
        "src/network/Wifi.cpp")
    target_link_libraries(uart_shell_pico
        PUBLIC  # Consumers of this library see that we link against this
            pico_cyw43_arch_lwip_threadsafe_background
    )
    target_include_directories(uart_shell_pico
        PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/third_party_headers/lwip
    )
endif()

option(PICOPP_SERIAL_DEBUG "Enable debugging through serial" OFF)

if(PICOPP_SERIAL_DEBUG)
    # pico_enable_stdio_usb(uart_shell_pico 1)
    # pico_enable_stdio_uart(uart_shell_pico 0)
    target_compile_definitions(uart_shell_pico
        PUBLIC # makes macro defined in header too
        "PICOPP_PICO_SERIAL_DEBUG")
endif()
