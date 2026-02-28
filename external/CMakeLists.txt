# Third-party dependencies
include(FetchContent)

add_subdirectory(elfio)

if (BUILD_TESTING)
    add_subdirectory(catch2)
endif()
