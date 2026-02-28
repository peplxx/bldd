#pragma once

#include "types.h"
#include <functional>
#include <string>
#include <vector>

namespace bldd {

class Scanner {
public:
    using ProgressCallback = std::function<void(std::string const&, size_t, size_t)>;

    explicit Scanner(std::vector<std::string> const& scan_directories);

    ScanResults scan(ProgressCallback callback = nullptr);

    size_t get_files_scanned() const { return files_scanned_; }

    size_t get_executables_found() const { return executables_found_; }

private:
    std::vector<std::string> scan_directories_;
    size_t files_scanned_;
    size_t executables_found_;

    std::vector<std::string> find_all_files(std::string const& directory);

    bool is_file_executable(std::string const& path);
};

} // namespace bldd
