#include "bldd/elf_parser.h"
#include "bldd/types.h"
#include "utils.hpp"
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

}

TEST_CASE("[E2E] ElfParser try to parse valid file", "[elf_parser][e2e]")
{
    SECTION("libc")
    {
        ElfParser parser("/workspace/bin/libc");
        REQUIRE(parser.is_valid());
        REQUIRE(parser.is_executable());

        REQUIRE(parser.get_architecture() == get_system_architecture());
        auto const libs = parser.get_libraries();

        REQUIRE(has_lib_prefix(libs, "libc.so"));

        REQUIRE(libs.size() == 1);
    }

    SECTION("openssl")
    {
        ElfParser parser("/workspace/bin/openssl");
        REQUIRE(parser.is_valid());
        REQUIRE(parser.is_executable());

        REQUIRE(parser.get_architecture() == get_system_architecture());
        auto const libs = parser.get_libraries();

        REQUIRE(has_lib_prefix(libs, "libcrypto.so"));
        REQUIRE(has_lib_prefix(libs, "libc.so"));
        REQUIRE(has_lib_prefix(libs, "libstdc++.so"));
        REQUIRE(has_lib_prefix(libs, "ld-linux"));

        REQUIRE(libs.size() == 4);
    }
}
