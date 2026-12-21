#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace WinyunqCodeSytle
{
namespace fs = std::filesystem;

/// Holds the project root, Doxygen executable and private working directory for one MCP session.
class NativeProject
{
public:
    NativeProject(fs::path root, fs::path doxygen);
    ~NativeProject();
    NativeProject(const NativeProject&) = delete;
    NativeProject& operator=(const NativeProject&) = delete;

    /// Resolve a file path under the project root, including existing link targets.
    fs::path Resolve(const fs::path& path) const;

    /// Generate XML for the project's C++ source and return the XML directory.
    fs::path Index();
    fs::path IndexDeclaration(const std::string& declaration) const;
    std::string AnalyzeCpp(const fs::path& translationUnit, const std::string& name,
                           const std::string* replacement = nullptr) const;
    std::string QueryCppReferences(const std::vector<fs::path>& units, const std::vector<std::string>& names) const;
    const fs::path& Scratch() const { return WorkDirectory; }
    const fs::path& DoxygenExecutable() const { return Doxygen; }

    /// Run Doxygen on the project's Source directory and write output to the supplied directory.
    void RunDoxygen(const fs::path& output, bool html, bool publicHeadersOnly = false,
                    const fs::path& input = {}, const std::vector<fs::path>& files = {},
                    const std::vector<std::string>& defines = {}) const;

    const fs::path Root;

private:
    fs::path Doxygen;
    fs::path WorkDirectory;
};

/// Run an external tool in a directory, writing stdout and stderr to one file; returns its exit code.
int RunTool(const fs::path& executable, const std::vector<std::string>& arguments, const fs::path& directory,
            const fs::path& output);

/// Return the active global project configured for the current session.
NativeProject& ActiveProject();

/// Set or clear the active global project for the current session.
void SetActiveProject(NativeProject* project);

/// Return the active Doxygen XML index directory for the current session.
const fs::path& ActiveIndex();

/// Set or clear the active Doxygen XML index directory.
void SetActiveIndex(fs::path index);

/// Read an existing regular file as bytes, preserving line endings and encoding.
std::string ReadBytes(const fs::path& path);
}
