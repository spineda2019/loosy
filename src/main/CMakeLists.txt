add_executable(uart_shell
    main.cpp
)

target_link_libraries(uart_shell
    PRIVATE
        uart_shell::pico
        uart_shell::options
)

pico_add_extra_outputs(uart_shell)

install(TARGETS uart_shell
    RUNTIME DESTINATION bin
)
