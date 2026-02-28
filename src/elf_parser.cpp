#include "bldd/elf_parser.h"

#ifdef USE_ELFIO
#    include <elfio/elfio.hpp>
#else
#    error "ELFIO not available. Run cmake to fetch it."
#endif

namespace bldd {

// Implementation struct
struct ElfParser::Impl {
    ELFIO::elfio reader;
    bool loaded;

    Impl()
        : loaded(false)
    {
    }
};

ElfParser::ElfParser(std::string const& file_path)
    : file_path_(file_path)
    , valid_(false)
    , pimpl_(std::make_unique<Impl>())
{
    pimpl_->loaded = pimpl_->reader.load(file_path);
    valid_ = pimpl_->loaded;
}

ElfParser::~ElfParser() = default;

bool ElfParser::is_executable() const
{
    if (!valid_ || !pimpl_->loaded) {
        return false;
    }

    auto type = pimpl_->reader.get_type();
    return type == ELFIO::ET_EXEC || type == ELFIO::ET_DYN;
}

Architecture ElfParser::get_architecture() const
{
    if (!valid_ || !pimpl_->loaded) {
        return Architecture::UNKNOWN;
    }

    auto machine = pimpl_->reader.get_machine();

    switch (machine) {
    case ELFIO::EM_386:
        return Architecture::X86;
    case ELFIO::EM_X86_64:
        return Architecture::X86_64;
    case ELFIO::EM_ARM:
        return Architecture::ARM;
    case ELFIO::EM_AARCH64:
        return Architecture::AARCH64;
    default:
        return Architecture::UNKNOWN;
    }
}

std::vector<std::string> ElfParser::get_needed_libraries() const
{
    std::vector<std::string> libraries;

    if (!valid_ || !pimpl_->loaded) {
        return libraries;
    }

    // Find dynamic section
    ELFIO::Elf_Half sec_num = pimpl_->reader.sections.size();
    for (ELFIO::Elf_Half i = 0; i < sec_num; ++i) {
        ELFIO::section* sec = pimpl_->reader.sections[i];

        if (sec->get_type() == ELFIO::SHT_DYNAMIC) {
            ELFIO::dynamic_section_accessor dynamic(pimpl_->reader, sec);

            ELFIO::Elf_Xword entries_num = dynamic.get_entries_num();
            for (ELFIO::Elf_Xword j = 0; j < entries_num; ++j) {
                ELFIO::Elf_Xword tag = 0;
                ELFIO::Elf_Xword value = 0;
                std::string str;

                if (dynamic.get_entry(j, tag, value, str)) {
                    if (tag == ELFIO::DT_NEEDED) {
                        libraries.push_back(str);
                    }
                }
            }
            break;
        }
    }

    return libraries;
}

} // namespace bldd
