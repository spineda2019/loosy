include(FetchContent)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.15.2
)

FetchContent_MakeAvailable(googletest)

add_executable(seb_tests
    test_RingBuffer.cpp
)

target_link_libraries(seb_tests
    PRIVATE
        seb
        GTest::gtest_main
)

target_compile_features(seb_tests
    PRIVATE
        cxx_std_26
)

include(GoogleTest)
gtest_discover_tests(seb_tests)

if(FUZZ_TESTS)
    add_executable(seb_fuzz_tests
        fuzz_RingBuffer.cpp
    )

    target_link_libraries(seb_fuzz_tests
        PRIVATE
            seb
    )

    target_compile_features(seb_fuzz_tests
        PRIVATE
            cxx_std_26
    )

    target_compile_options(seb_fuzz_tests
        PRIVATE
            -fsanitize=fuzzer,address,undefined
            -fno-omit-frame-pointer
    )

    target_link_options(seb_fuzz_tests
        PRIVATE
            -fsanitize=fuzzer,address,undefined
    )
endif()
