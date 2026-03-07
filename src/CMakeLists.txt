
file(
    GLOB_RECURSE
    bldd_lib_sources
    CONFIGURE_DEPENDS
    lib/*.cpp
)


add_library(bldd_lib STATIC
    ${bldd_lib_sources}
)

target_link_libraries(bldd_lib
    PRIVATE
    $<IF:$<CONFIG:DEBUG>, elf_support, LIEF::LIEF>
    project_options
    project_warnings
    Threads::Threads
    ${FILESYSTEM_LIBRARY}
)

target_include_directories(bldd_lib
    PUBLIC
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
    PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

file(
    GLOB_RECURSE
    bldd_sources
    CONFIGURE_DEPENDS
    cmd/*.cpp
    main.cpp
)

add_executable(bldd
    ${bldd_sources}
)


target_link_libraries(bldd
    PRIVATE
    bldd_lib
    argparse
    project_options
    project_warnings
)

install(TARGETS bldd
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
