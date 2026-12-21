#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace WinyunqCodeSytle
{
namespace fs = std::filesystem;

class NativeProject
{
public:
    NativeProject(fs::path root, fs::path doxygen);
    ~NativeProject();
    NativeProject(const NativeProject&) = delete;
    NativeProject& operator=(const NativeProject&) = delete;

    fs::path Resolve(const fs::path& path) const;
    fs::path Index();
    fs::path IndexDeclaration(const std::string& declaration) const;
    std::string AnalyzeCpp(const fs::path& translationUnit, const std::string& name,
                           const std::string* replacement = nullptr) const;
    std::string QueryCppReferences(const std::vector<fs::path>& units, const std::vector<std::string>& names) const;
    const fs::path& Scratch() const { return WorkDirectory; }
    const fs::path& DoxygenExecutable() const { return Doxygen; }

    void RunDoxygen(const fs::path& output, bool html, bool publicHeadersOnly = false,
                    const fs::path& input = {}, const std::vector<fs::path>& files = {},
                    const std::vector<std::string>& defines = {}) const;

    const fs::path Root;

private:
    fs::path Doxygen;
    fs::path WorkDirectory;
};

int RunTool(const fs::path& executable, const std::vector<std::string>& arguments, const fs::path& directory,
            const fs::path& output);

NativeProject& ActiveProject();
void SetActiveProject(NativeProject* project);
void SwitchActiveProject(fs::path projectRoot);

const fs::path& ActiveIndex();
void SetActiveIndex(fs::path index);

std::string ReadBytes(const fs::path& path);
}
