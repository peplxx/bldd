# Third-party dependencies
include(FetchContent)


FetchContent_Declare(
    elfio
    GIT_REPOSITORY https://github.com/serge1/ELFIO.git
    GIT_TAG Release_3.11
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(elfio)

set(USE_ELFIO TRUE)
set(ELFIO_INCLUDE_DIR ${elfio_SOURCE_DIR})

message(STATUS "ELFIO include dir: ${ELFIO_INCLUDE_DIR}")

add_library(elf_support INTERFACE)

target_include_directories(elf_support SYSTEM INTERFACE ${ELFIO_INCLUDE_DIR})
target_compile_definitions(elf_support INTERFACE USE_ELFIO=1)
