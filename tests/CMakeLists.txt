find_package(Catch2 3 QUIET)

if(NOT Catch2_FOUND)
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG v3.5.2
    )
    FetchContent_MakeAvailable(Catch2)
    list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
endif()

file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS test_*.cpp)

if(NOT BUILD_E2E)
    list(FILTER test_sources EXCLUDE REGEX "e2e/.*")
endif()

add_executable(tests ${test_sources})

target_link_libraries(tests PRIVATE
    bldd_lib
    Catch2::Catch2WithMain
)

target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

if(BUILD_E2E)
    target_compile_definitions(tests PRIVATE BUILD_E2E=1)

    # Set test binary directory path for macOS
    if(APPLE)
        set(TEST_BIN_DIR "${CMAKE_SOURCE_DIR}/playground/bin")
    else()
        set(TEST_BIN_DIR "/workspace/bin")
    endif()

    target_compile_definitions(tests PRIVATE
        TEST_BIN_DIR_PATH="${TEST_BIN_DIR}"
    )
endif()

include(CTest)
include(Catch)
catch_discover_tests(tests)
