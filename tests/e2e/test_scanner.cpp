#include "bldd/config.h"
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
        Config config;
        config.scan_directories = { "/workspace/bin/" };

        Scanner scanner(config);

        auto const result = scanner.scan();
        REQUIRE(result.size() == 1);

        auto libs = result.at(get_system_architecture());
        REQUIRE(libs.size() >= 3);

        std::set<std::string> executables;
        for (auto const& lib : libs) {
            auto const& [libname, binaries] = lib;
            executables.insert(binaries.begin(), binaries.end());
        }
        REQUIRE(executables.size() == 2);
    }

    SECTION("Filter by library name - libc.so")
    {
        Config config;
        config.scan_directories = { "/workspace/bin/" };
        config.library_filters = { "libc.so" };

        Scanner scanner(config);
        auto const result = scanner.scan();

        std::set<std::string> executables;
        for (auto const& [arch, libs] : result) {
            for (auto const& [libname, binaries] : libs) {
                REQUIRE(libname.find("libc.so") != std::string::npos);
                executables.insert(binaries.begin(), binaries.end());
            }
        }
        REQUIRE(executables.size() == 2);
    }
    SECTION("Filter by library name - libcrypto")
    {
        Config config;
        config.scan_directories = { "/workspace/bin/" };
        config.library_filters = { "libcrypto" };

        Scanner scanner(config);
        auto const result = scanner.scan();

        std::set<std::string> executables;
        for (auto const& [arch, libs] : result) {
            for (auto const& [libname, binaries] : libs) {
                REQUIRE(libname.find("libcrypto") != std::string::npos);
                executables.insert(binaries.begin(), binaries.end());
            }
        }
        REQUIRE(executables.size() == 1);
    }
}
