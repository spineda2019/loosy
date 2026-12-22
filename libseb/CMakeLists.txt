# Once we get TUs, change this to STATIC and add the cpp files here
add_library(seb INTERFACE)

target_include_directories(seb
    INTERFACE  # exposes to consumers of this library
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(BUILD_TESTS)
    include(CTest)
    enable_testing()
    add_subdirectory(test)
endif()
