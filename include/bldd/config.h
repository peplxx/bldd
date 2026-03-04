#pragma once

#include "bldd/types.h"
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace bldd {

struct Config {
    enum class OutputFormat : uint8_t {
        TXT,
    };

    std::vector<std::string> scan_directories;
    OutputFormat output_format;
    std::string output_file;

    // Filters
    std::vector<std::string> library_filters; // Libraries to search for (empty = all)
    std::optional<Architecture> arch_filter;  // Filter by architecture (nullopt = all)

    bool verbose;
    bool recursive;

    // Default configuration
    Config()
        : scan_directories({ "/usr/bin", "/usr/local/bin" })
        , output_format(OutputFormat::TXT)
        , output_file("bldd_report.txt")
        , verbose(false)
        , recursive(true)
    {
    }

    static Config load_from_file(std::string const& config_path);
};

inline Config::OutputFormat format_from_string(std::string const&)
{
    return Config::OutputFormat::TXT;
}

} // namespace bldd
