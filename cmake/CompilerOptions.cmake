# Just provides common compilation flags for all projects. From CMake docs:
#
# Add an Interface Library target that may
# specify usage requirements for dependents but does not compile sources
# and does not produce a library artifact on disk.

# An interface library with no source files is not included as a target
# in the generated buildsystem.  However, it may have
# properties set on it and it may be installed and exported.

add_library(uart_shell_options INTERFACE)
target_compile_options(uart_shell_options INTERFACE
    -Wall
    -Wextra
    -Wshadow
    -Werror
    # SDK build fails if we enable these, even if I want to
    # -Wpedantic
    # -Wconversion
)
add_library(uart_shell::options ALIAS uart_shell_options)
