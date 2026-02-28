
add_library(bldd_lib STATIC
    elf_parser.cpp
)


target_link_libraries(bldd_lib
    PRIVATE
    project_options
    project_warnings
    elf_support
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

if(LIBELF_FOUND)
    target_include_directories(bldd_lib PRIVATE ${LIBELF_INCLUDE_DIRS})
    target_link_libraries(bldd_lib PRIVATE ${LIBELF_LIBRARIES})
endif()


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
