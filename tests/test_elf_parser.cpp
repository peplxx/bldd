#include "bldd/elf_parser.h"
#include <catch2/catch_test_macros.hpp>

using namespace bldd;

TEST_CASE("ElfParser handles invalid files", "[elf_parser]")
{
    ElfParser parser("/nonexistent/file");
    REQUIRE_FALSE(parser.is_valid());
}

TEST_CASE("Architecture strings", "[types]")
{
    REQUIRE(to_string(Architecture::X86_64) == "x86-64");
}
