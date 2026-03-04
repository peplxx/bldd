#include "bldd/report.h"
#include <algorithm>
#include <cassert>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace bldd {

ReportGenerator::ReportGenerator(Config const& config)
    : config_(config)
{
}

std::vector<ReportEntry> ReportGenerator::generate(ScanResults const& results)
{
    std::vector<ReportEntry> entries;

    for (auto const& [arch, libs] : results) {
        for (auto const& [lib_name, executables] : libs) {
            ReportEntry entry;
            entry.library_name = lib_name;
            entry.architecture = arch;
            entry.executables = executables;
            entries.push_back(entry);
        }
    }

    // Sort by usage count (high to low)
    std::sort(entries.begin(), entries.end());

    return entries;
}

void ReportGenerator::write(std::ostream& os, std::vector<ReportEntry> const& entries) const
{
    switch (config_.output_format) {
    case Config::OutputFormat::TXT:
        write_txt(os, entries);
        return;
    }
    assert(false && "Unreachable: unhandled output format");
}

bool ReportGenerator::write_to_file(std::string const& filename,
    std::vector<ReportEntry> const& entries) const
{
    std::ofstream file(filename);
    if (!file.is_open()) {
        return false;
    }
    write(file, entries);
    return true;
}

void ReportGenerator::write_txt(std::ostream& os, std::vector<ReportEntry> const& entries)
{
    os << "========================================\n";
    os << "Report\n";
    os << "========================================\n";
    os << "Sorted by usage count (high -> low)\n";
    os << "----------------------------------------\n\n";

    if (entries.empty()) {
        os << "No libraries found matching the criteria.\n";
        return;
    }

    size_t rank = 1;
    for (auto const& entry : entries) {
        os << rank++ << ". " << entry.library_name << "\n";
        os << "   Architecture: " << to_string(entry.architecture) << "\n";
        os << "   Usage count:  " << entry.usage_count() << "\n";
        os << "   Executables:\n";

        for (auto const& exe : entry.executables) {
            os << "     - " << exe << "\n";
        }
        os << "\n";
    }

    os << "----------------------------------------\n";
    os << "Total libraries: " << entries.size() << "\n";
}

} // namespace bldd
