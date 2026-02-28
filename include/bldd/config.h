#pragma once

#include <string>
#include <vector>

namespace bldd {

struct Config {
    std::vector<std::string> scan_directories;
    std::string output_format; // "txt", "pdf"
    std::string output_file;
    bool verbose;
    bool recursive;

    // Default configuration
    Config()
        : scan_directories({ "/home" })
        , output_format("txt")
        , output_file("bldd_report.txt")
        , verbose(false)
        , recursive(true)
    {
    }

    static Config load_from_file(std::string const& config_path);

    static Config parse_args(int argc, char* argv[]);

    static void print_usage(char const* program_name);
};

} // namespace bldd
