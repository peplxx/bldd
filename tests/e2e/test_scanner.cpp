#include "bldd/scanner.h"
#include "utils.hpp"
#include <catch2/catch_test_macros.hpp>
#include <set>

namespace {

using namespace bldd;

}

TEST_CASE("[E2E] Scanner run scan", "[scanner][e2e]")
{
    SECTION("Test Targets")
    {
        Scanner scanner({ "/workspace/bin/" });

        auto const result = scanner.scan();
        REQUIRE(result.size() == 1);

        auto libs = result.at(get_system_architecture());
        REQUIRE(libs.size() == 4);

        std::set<std::string> executables;
        for (auto const& lib : libs) {
            auto const& [libname, binaries] = lib;
            executables.insert(binaries.begin(), binaries.end());
        }
        REQUIRE(executables.size() == 2);
    }
}
