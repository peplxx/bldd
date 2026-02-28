find_package(Threads REQUIRED)

# ELF library (libelf)
if(USE_SYSTEM_LIBS)
    find_package(PkgConfig)
    if(PKG_CONFIG_FOUND)
        pkg_check_modules(LIBELF libelf)
    endif()

    if(NOT LIBELF_FOUND)
        find_path(LIBELF_INCLUDE_DIR libelf.h
            PATHS /usr/include /usr/local/include
        )
        find_library(LIBELF_LIBRARY
            NAMES elf
            PATHS /usr/lib /usr/local/lib
        )
        if(LIBELF_INCLUDE_DIR AND LIBELF_LIBRARY)
            set(LIBELF_FOUND TRUE)
        endif()
    endif()
endif()

# If system libelf not found, use bundled version
if(NOT LIBELF_FOUND)
    message(STATUS "Using bundled libelf")
    # Handle in external/CMakeLists.txt
endif()

# Filesystem library (may need linking for older compilers)
include(CheckCXXSourceCompiles)
check_cxx_source_compiles("
    #include <filesystem>
    int main() {
        std::filesystem::path p;
        return 0;
    }
" HAVE_STD_FILESYSTEM)

if(NOT HAVE_STD_FILESYSTEM)
    # Try with -lstdc++fs
    set(CMAKE_REQUIRED_LIBRARIES stdc++fs)
    check_cxx_source_compiles("
        #include <filesystem>
        int main() {
            std::filesystem::path p;
            return 0;
        }
    " HAVE_STD_FILESYSTEM_WITH_LIB)
    unset(CMAKE_REQUIRED_LIBRARIES)

    if(HAVE_STD_FILESYSTEM_WITH_LIB)
        set(FILESYSTEM_LIBRARY stdc++fs)
    else()
        message(FATAL_ERROR "C++17 filesystem support required")
    endif()
endif()
