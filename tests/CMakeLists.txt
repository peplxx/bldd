find_package(Catch2 3 QUIET)
file(GLOB_RECURSE test_sources CONFIGURE_DEPENDS test_*.cpp)

if(NOT BUILD_E2E)
    list(FILTER test_sources EXCLUDE REGEX "e2e/.*")
endif()


add_executable(tests
    ${test_sources}
)

if(BUILD_E2E)
    set(BUILD_E2E TRUE)
    target_compile_definitions(tests PRIVATE BUILD_E2E=1)
endif()

target_link_libraries(tests PRIVATE
    bldd_lib
    Catch2::Catch2WithMain
)

target_include_directories(tests PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

include(CTest)
include(Catch)
catch_discover_tests(tests)
