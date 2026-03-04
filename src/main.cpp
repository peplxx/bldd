#include "bldd/config.h"
#include "bldd/report.h"
#include "bldd/scanner.h"
#include <argparse/argparse.hpp>
#include <iostream>

namespace {

void print_help_examples()
{
    std::cout << R"(
EXAMPLES:
  # Find all executables using libc in /usr/bin
  bldd -d /usr/bin -l libc

  # Find executables using libssl or libcrypto, output to file
  bldd -d /usr/bin -l libssl -l libcrypto -o report.txt

  # Scan multiple directories for x86_64 binaries only
  bldd -d /usr/bin -d /usr/local/bin --arch x86_64

  # Scan with verbose output
  bldd -d /usr/bin -v

  # Scan without recursion
  bldd -d /opt --no-recursive

ARCHITECTURES:
  Supported: x86 (i386), x86_64 (amd64), armv7, aarch64 (arm64)

REPORT FORMAT:
  Results are sorted by usage count (high -> low)
)";
}

} // namespace

int main(int argc, char* argv[])
{
    argparse::ArgumentParser program("bldd", "0.1.0");

    program.add_description(
        "Backward LDD - Find all executable files that use specified shared libraries.\n"
        "This tool scans directories for ELF executables and reports which executables\n"
        "depend on which shared libraries, organized by architecture.");

    program.add_argument("-d", "--directory")
        .help("Directory to scan for executables (can be specified multiple times)")
        .append()
        .default_value(std::vector<std::string> {});

    program.add_argument("-l", "--library")
        .help("Library name to search for (can be specified multiple times, partial match)")
        .append()
        .default_value(std::vector<std::string> {});

    program.add_argument("-a", "--arch")
        .help("Filter by architecture: x86, x86_64, armv7, aarch64")
        .default_value(std::string(""));

    program.add_argument("-o", "--output")
        .help("Output file for the report (default: stdout)")
        .default_value(std::string(""));

    program.add_argument("-f", "--format")
        .help("Output format: txt")
        .default_value(std::string("txt"));

    program.add_argument("-c", "--config")
        .help("Path to configuration file")
        .default_value(std::string(""));

    program.add_argument("-v", "--verbose")
        .help("Enable verbose output")
        .default_value(false)
        .implicit_value(true);

    program.add_argument("--no-recursive")
        .help("Do not scan directories recursively")
        .default_value(false)
        .implicit_value(true);

    program.add_argument("--examples")
        .help("Show usage examples")
        .default_value(false)
        .implicit_value(true);

    program.add_epilog(
        "Use --examples for detailed usage examples.\n"
        "Report bugs to: https://github.com/peplxx/bldd/issues");

    try {
        program.parse_args(argc, argv);
    } catch (std::exception const& err) {
        std::cerr << err.what() << '\n';
        std::cerr << program;
        return 1;
    }

    if (program.get<bool>("--examples")) {
        print_help_examples();
        return 0;
    }

    // Build configuration
    bldd::Config config;

    // Load from config file if specified
    auto config_path = program.get<std::string>("--config");
    if (!config_path.empty()) {
        std::cerr << "Loading configuration from: " << config_path << "\n";
        config = bldd::Config::load_from_file(config_path);
    }

    // Override with command line arguments
    auto directories = program.get<std::vector<std::string>>("--directory");
    if (!directories.empty()) {
        config.scan_directories = directories;
    }

    config.library_filters = program.get<std::vector<std::string>>("--library");
    config.output_file = program.get<std::string>("--output");
    config.output_format = bldd::format_from_string(program.get<std::string>("--format"));
    config.verbose = program.get<bool>("--verbose");
    config.recursive = !program.get<bool>("--no-recursive");

    auto arch_str = program.get<std::string>("--arch");
    if (!arch_str.empty()) {
        auto arch = bldd::arch_from_string(arch_str);
        if (arch == bldd::Architecture::UNSUPPORTED) {
            std::cerr << "Error: Unsupported architecture '" << arch_str << "'\n";
            std::cerr << "Supported: x86, x86_64, armv7, aarch64\n";
            return 1;
        }
        config.arch_filter = arch;
    }

    if (config.verbose) {
        std::cerr << "Configuration:\n";
        std::cerr << "  Directories: ";
        for (auto const& d : config.scan_directories) {
            std::cerr << d << " ";
        }
        std::cerr << "\n";
        if (!config.library_filters.empty()) {
            std::cerr << "  Library filters: ";
            for (auto const& l : config.library_filters) {
                std::cerr << l << " ";
            }
            std::cerr << "\n";
        }
        if (config.arch_filter.has_value()) {
            std::cerr << "  Architecture filter: " << bldd::to_string(config.arch_filter.value()) << "\n";
        }
        std::cerr << "\n";
    }

    // Run scanner
    bldd::Scanner scanner(config);
    auto results = scanner.scan(bldd::Scanner::ProgressCallback {});

    auto const& stats = scanner.get_stats();

    if (config.verbose) {
        std::cerr << "\nScan complete:\n";
        std::cerr << "  Files scanned:     " << stats.files_scanned << "\n";
        std::cerr << "  Executables found: " << stats.executables_found << "\n";
        std::cerr << "  Libraries found:   " << stats.libraries_found << "\n\n";
    }

    // Generate report
    bldd::ReportGenerator generator(config);
    auto entries = bldd::ReportGenerator::generate(results);

    if (config.output_file.empty()) {
        generator.write(std::cout, entries);
    } else {
        if (generator.write_to_file(config.output_file, entries)) {
            std::cerr << "Report written to: " << config.output_file << "\n";
        } else {
            std::cerr << "Error: Could not write to file: " << config.output_file << "\n";
            return 1;
        }
    }

    return 0;
}
