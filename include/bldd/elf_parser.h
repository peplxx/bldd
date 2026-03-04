#pragma once

#include "types.h"
#include <memory>
#include <string>
#include <vector>

namespace bldd {

class ElfParser {
public:
    explicit ElfParser(std::string const& file_path);
    ~ElfParser();

    // Delete copy and move operations
    ElfParser(ElfParser const&) = delete;
    ElfParser& operator=(ElfParser const&) = delete;
    ElfParser(ElfParser&&) = delete;
    ElfParser& operator=(ElfParser&&) = delete;

    bool is_valid() const { return valid_; }

    bool is_executable() const;

    Architecture get_architecture() const;

    std::vector<std::string> get_libraries() const;

    std::string const& get_path() const { return file_path_; }

private:
    std::string file_path_;
    bool valid_;

    struct Impl;
    std::unique_ptr<Impl> pimpl_;
};

} // namespace bldd
