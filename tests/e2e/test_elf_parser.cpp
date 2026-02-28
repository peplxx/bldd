#include "bldd/elf_parser.h"
#include "bldd/types.h"
#include <algorithm>
#include <catch2/catch_test_macros.hpp>
#include <iostream>

namespace {

using namespace bldd;

bool has_lib_prefix(std::vector<std::string> const& libs, std::string const& prefix)
{
    return std::any_of(libs.begin(), libs.end(),
        [&prefix](std::string const& lib) {
            return lib.find(prefix) == 0;
        });
}

inline Architecture get_system_architecture()
{
#if defined(__x86_64__) || defined(_M_X64)
    return Architecture::X86_64;
#elif defined(__i386__) || defined(_M_IX86)
    return Architecture::X86;
#elif defined(__aarch64__) || defined(_M_ARM64)
    return Architecture::AARCH64;
#elif defined(__arm__) || defined(_M_ARM)
    return Architecture::ARM;
#elif defined(__riscv) && (__riscv_xlen == 64)
    return Architecture::RISCV64;
#elif defined(__riscv) && (__riscv_xlen == 32)
    return Architecture::RISCV32;
#else
    return Architecture::UNKNOWN;
#endif
}

}

TEST_CASE("[E2E] ElfParser try to parse valid file", "[elf_parser][e2e]")
{
    SECTION("libc")
    {
        ElfParser parser("/workspace/bin/libc");
        REQUIRE(parser.is_valid());

        REQUIRE(parser.get_architecture() == get_system_architecture());
        auto const libs = parser.get_libraries();

        REQUIRE(has_lib_prefix(libs, "libc.so"));

        REQUIRE(libs.size() == 1);
    }

    SECTION("openssl")
    {
        ElfParser parser("/workspace/bin/openssl");
        REQUIRE(parser.is_valid());
        REQUIRE(parser.get_architecture() == get_system_architecture());
        auto const libs = parser.get_libraries();

        REQUIRE(has_lib_prefix(libs, "libcrypto.so"));
        REQUIRE(has_lib_prefix(libs, "libc.so"));
        REQUIRE(has_lib_prefix(libs, "libstdc++.so"));
        REQUIRE(has_lib_prefix(libs, "ld-linux"));

        REQUIRE(libs.size() == 4);
    }
}
