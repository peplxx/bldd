#pragma once

#include "types.h"
#include <functional>
#include <string>
#include <vector>

namespace bldd {

class Scanner {
    struct State {
        size_t files_scanned = 0;
        size_t executables_found = 0;
    };

public:
    using ProgressCallback = std::function<void(std::string const&, size_t, size_t)>;

    explicit Scanner(std::vector<std::string> const& scan_directories);

    ScanResults scan(ProgressCallback const& callback = default_callback);

    size_t get_files_scanned() const { return state_.files_scanned; }

    size_t get_executables_found() const { return state_.executables_found; }

private:
    static void default_callback(std::string const& filename, size_t index, size_t total);

    std::vector<std::string> scan_directories_;
    State state_;

    static std::vector<std::string> find_all_files(std::string const& directory);

    bool is_file_executable(std::string const& path);
};

} // namespace bldd
