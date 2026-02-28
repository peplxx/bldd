#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

// Execute shell command and capture output
std::string exec_command(std::string const& cmd)
{
    std::array<char, 128> buffer;
    std::string result;

    std::unique_ptr<FILE, decltype(&pclose)> pipe(popen(cmd.c_str(), "r"), pclose);
    if (!pipe) {
        throw std::runtime_error("popen() failed!");
    }

    while (fgets(buffer.data(), buffer.size(), pipe.get()) != nullptr) {
        result += buffer.data();
    }

    return result;
}

// Get libraries used by a binary using otool
std::vector<std::string> get_dependencies(std::string const& binary_path)
{
    std::vector<std::string> deps;

    try {
        std::string output = exec_command("otool -L " + binary_path + " 2>/dev/null");
        std::istringstream stream(output);
        std::string line;

        // Skip first line (binary name)
        std::getline(stream, line);

        while (std::getline(stream, line)) {
            // Trim whitespace
            size_t start = line.find_first_not_of(" \t");
            if (start == std::string::npos)
                continue;

            size_t end = line.find(" (");
            if (end == std::string::npos)
                continue;

            std::string lib = line.substr(start, end - start);
            deps.push_back(lib);
        }
    } catch (...) {
        // Binary might not be a Mach-O file
    }

    return deps;
}

// Get architecture of binary
std::string get_architecture(std::string const& binary_path)
{
    try {
        std::string output = exec_command("file " + binary_path);

        if (output.find("x86_64") != std::string::npos) {
            return "x86_64";
        } else if (output.find("arm64") != std::string::npos) {
            return "arm64";
        } else if (output.find("i386") != std::string::npos) {
            return "i386";
        }
    } catch (...) {
        return "unknown";
    }

    return "unknown";
}

// Check if file is executable
bool is_executable(std::string const& path)
{
    std::string output = exec_command("file " + path);
    return output.find("Mach-O") != std::string::npos && output.find("executable") != std::string::npos;
}

// Find executables in directory
std::vector<std::string> find_executables(std::string const& directory)
{
    std::vector<std::string> executables;

    std::string cmd = "find " + directory + " -type f -perm +111 2>/dev/null";
    std::string output = exec_command(cmd);

    std::istringstream stream(output);
    std::string path;

    while (std::getline(stream, path)) {
        if (is_executable(path)) {
            executables.push_back(path);
        }
    }

    return executables;
}
#ifdef __APPLE__
// Use otool for Mach-O
#elif __linux__
// Use ELF parsing
#endif

int main(int argc, char* argv[])
{
    if (argc < 2) {
        std::cout << "Usage: " << argv[0] << " <library_name> [search_directory]\n";
        std::cout << "\nExamples:\n";
        std::cout << "  " << argv[0] << " libSystem.B.dylib /usr/bin\n";
        std::cout << "  " << argv[0] << " libncurses /bin\n";
        return 1;
    }

    std::string target_lib = argv[1];
    std::string search_dir = (argc > 2) ? argv[2] : "/usr/bin";

    std::cout << "Searching for executables using: " << target_lib << "\n";
    std::cout << "Search directory: " << search_dir << "\n";
    std::cout << "-------------------------------------------\n";

    // Find all executables
    std::cout << "Scanning directory...\n";
    auto executables = find_executables(search_dir);
    std::cout << "Found " << executables.size() << " executables\n\n";

    // Map to store results
    std::vector<std::pair<std::string, std::vector<std::string>>> results;

    // Check each executable
    int count = 0;
    for (auto const& exe : executables) {
        auto deps = get_dependencies(exe);

        // Check if target library is in dependencies
        bool found = false;
        for (auto const& dep : deps) {
            if (dep.find(target_lib) != std::string::npos) {
                found = true;
                break;
            }
        }

        if (found) {
            std::string arch = get_architecture(exe);
            results.push_back({ exe, { arch } });
            count++;
        }

        // Progress indicator
        if (executables.size() > 100 && count % 10 == 0) {
            std::cout << "." << std::flush;
        }
    }

    if (executables.size() > 100) {
        std::cout << "\n\n";
    }

    // Display results
    std::cout << "Results:\n";
    std::cout << "========\n\n";
    std::cout << "Found " << results.size() << " executables using " << target_lib << "\n\n";

    for (auto const& [path, info] : results) {
        std::cout << path << " [" << info[0] << "]\n";
    }

    return 0;
}
