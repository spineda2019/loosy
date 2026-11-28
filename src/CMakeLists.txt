# Platform-independent static libraries (built on both host and Pico)
add_subdirectory(shell)

# Target-specific static libraries and firmware executable
if(UART_SHELL_BUILD_FIRMWARE)
    add_subdirectory(pico)
    add_subdirectory(main)
endif()
