#pragma once

#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace bldd {

enum class Architecture : std::uint8_t {
    UNKNOWN,
    X86,    // i386
    X86_64, // x86-64
    ARM,    // armv7
    AARCH64 // arm64
};

inline std::string to_string(Architecture arch)
{
    switch (arch) {
    case Architecture::X86:
        return "i386 (x86)";
    case Architecture::X86_64:
        return "x86-64";
    case Architecture::ARM:
        return "armv7";
    case Architecture::AARCH64:
        return "aarch64";
    default:
        return "unknown";
    }
}

struct LibraryUsage {
    std::string library_name;
    Architecture arch;
    std::vector<std::string> executables;

    size_t count() const { return executables.size(); }
};

using ScanResults = std::map<Architecture, std::map<std::string, std::vector<std::string>>>;

} // namespace bldd
