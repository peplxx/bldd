#include "bldd/scanner.h"
#include "bldd/elf_parser.h"
#include <cstddef>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <sys/stat.h>

namespace {

namespace fs = std::filesystem;
bool is_executable_file(std::string const& path)
{
    struct stat st;
    if (stat(path.c_str(), &st) != 0) {
        return false;
    }

    // Check if regular file and has execute permission
    return S_ISREG(st.st_mode) && (st.st_mode & (S_IXUSR | S_IXGRP | S_IXOTH));
}

}
namespace bldd {

void Scanner::default_callback(std::string const& filename,
    size_t index, size_t total)
{
    std::stringstream progress;
    progress << "(" << index << "/" << total << ")" << " Scanning: ";
    std::cout << progress.str() << ' ' << filename << '\n';
}

Scanner::Scanner(std::vector<std::string> const& scan_directories)
    : scan_directories_(scan_directories)
{
}

ScanResults Scanner::scan(ProgressCallback const& callback)
{
    ScanResults results;

    for (auto const& dir : scan_directories_) {
        fs::path abs_dir = fs::canonical(fs::absolute(dir));

        if (!fs::exists(abs_dir)) {
            std::cerr << "Warning: Directory does not exist: " << abs_dir << "\n";
            continue;
        }
        std::cout << abs_dir.string() << '\n';

        auto files = find_all_files(abs_dir.string());

        size_t total_files = files.size();

        for (size_t i = 0; i < files.size(); i++) {
            auto const& file = files[i];
            state_.files_scanned++;

            if (!is_executable_file(file)) {
                continue;
            }

            if (callback) {
                callback(file, i + 1, total_files);
            }

            try {
                ElfParser parser(file);

                if (!parser.is_valid()) {
                    continue;
                }

                if (!parser.is_executable()) {
                    continue;
                }

                state_.executables_found++;

                Architecture arch = parser.get_architecture();
                if (arch == Architecture::UNKNOWN) {
                    std::cerr << "unknown architecture found: " << to_string(arch) << '\n';
                    continue;
                }

                auto libs = parser.get_libraries();

                for (auto const& lib : libs) {
                    results[arch][lib].push_back(file);
                    std::cout << "|- " << lib << ' ' << to_string(arch) << '\n';
                }

            } catch (std::exception const& e) {
                // Skip files that can't be parsed
                std::cerr << "Catch an error during parsing: " << e.what() << '\n';
                continue;
            }
        }
    }

    return results;
}
std::vector<std::string> Scanner::find_all_files(std::string const& directory)
{
    std::vector<std::string> files;

    try {
        for (auto const& entry : fs::recursive_directory_iterator(
                 directory, fs::directory_options::skip_permission_denied)) {

            if (entry.is_regular_file()) {
                files.push_back(entry.path().string());
            }
        }
    } catch (fs::filesystem_error const& e) {
        std::cerr << "Error accessing directory: " << e.what() << std::endl;
    }

    return files;
}

} // namespace bldd
