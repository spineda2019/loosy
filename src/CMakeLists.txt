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

if(NOT DEFINED WIFI_SSID OR "${WIFI_SSID}" STREQUAL "")
  message(FATAL_ERROR "WIFI_SSID must be set (e.g., cmake -WIFI_SSID=<value> ...)")
endif()

if(NOT DEFINED WIFI_PASSWD OR "${WIFI_PASSWD}" STREQUAL "")
    message(FATAL_ERROR "WIFI_PASSWD must be set (e.g., cmake -WIFI_PASSWD=<value> ...)")
endif()

target_compile_definitions(uart_shell PRIVATE "WIFI_SSID=\"${WIFI_SSID}\"")
target_compile_definitions(uart_shell PRIVATE "WIFI_PASSWD=\"${WIFI_PASSWD}\"")
