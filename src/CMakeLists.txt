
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
    PUBLIC
        LIEF::LIEF
    PRIVATE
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


add_executable(bldd
    main.cpp
)


target_link_libraries(bldd
    PRIVATE
    bldd_lib
    project_options
    project_warnings
)

install(TARGETS bldd
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
)
