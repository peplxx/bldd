#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace bldd {

enum class Architecture : std::uint8_t {
    UNSUPPORTED,
    X86,    // i386
    X86_64, // x86-64
    ARM,    // armv7
    AARCH64 // arm64
};

inline std::string to_string(Architecture arch)
{
    switch (arch) {
    case Architecture::X86:
        return "x86 (i386)";
    case Architecture::X86_64:
        return "x86_64";
    case Architecture::ARM:
        return "armv7";
    case Architecture::AARCH64:
        return "aarch64";
    default:
        return "unsupported";
    }
}

inline Architecture arch_from_string(std::string const& str)
{
    if (str == "x86" || str == "i386" || str == "i686") {
        return Architecture::X86;
    }
    if (str == "x86_64" || str == "x86-64" || str == "amd64") {
        return Architecture::X86_64;
    }
    if (str == "arm" || str == "armv7" || str == "armv7l") {
        return Architecture::ARM;
    }
    if (str == "aarch64" || str == "arm64") {
        return Architecture::AARCH64;
    }
    return Architecture::UNSUPPORTED;
}

// Results: architecture -> (library_name -> list of executables)
using ScanResults = std::map<Architecture, std::map<std::string, std::vector<std::string>>>;

} // namespace bldd
