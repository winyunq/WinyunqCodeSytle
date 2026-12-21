#include "FindReferences.h"

#include "Configure/NativeProject.h"

#include <algorithm>
#include <json.hpp>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace WinyunqCodeSytle
{
namespace
{
bool IsSourceExtension(const std::string& ext)
{
    return ext == ".cpp" || ext == ".cc" || ext == ".cxx";
}

bool IsHeaderExtension(const std::string& ext)
{
    return ext == ".h" || ext == ".hpp" || ext == ".hh" || ext == ".hxx";
}

std::vector<fs::path> CollectUnits(const NativeProject& project)
{
    const auto root = fs::is_directory(project.Root / "Source") ? (project.Root / "Source") : project.Root;
    std::vector<fs::path> sources;
    std::vector<fs::path> headers;
    for (const auto& entry : fs::recursive_directory_iterator(root))
    {
        if (!entry.is_regular_file())
            continue;
        const auto ext = entry.path().extension().string();
        if (IsSourceExtension(ext))
            sources.push_back(fs::weakly_canonical(entry.path()));
        else if (IsHeaderExtension(ext))
            headers.push_back(fs::weakly_canonical(entry.path()));
    }
    return sources.empty() ? headers : sources;
}
}

std::string FindReferences(std::string_view symbol)
{
    if (symbol.empty())
        throw std::runtime_error("Symbol name must not be empty.");

    const std::string target(symbol);
    const auto& project = ActiveProject();
    const auto units = CollectUnits(project);

    std::vector<std::tuple<std::string, unsigned, unsigned>> sites;
    if (!units.empty())
    {
        std::istringstream output(project.QueryCppReferences(units, {target}));
        static const std::regex pattern(R"place(^(.+):([0-9]+):([0-9]+): note: "(decl|use)" binds here\s*$)place");
        for (std::string line; std::getline(output, line); )
        {
            std::smatch match;
            if (!std::regex_match(line, match, pattern) || match[4] != "use")
                continue;
            const auto canonical = fs::weakly_canonical(fs::u8path(match[1].str()));
            const auto relative = canonical.lexically_relative(project.Root);
            const auto file = relative.empty() ? canonical.generic_u8string() : relative.generic_u8string();
            sites.emplace_back(file, static_cast<unsigned>(std::stoul(match[2].str())),
                               static_cast<unsigned>(std::stoul(match[3].str())));
        }
        std::sort(sites.begin(), sites.end());
        sites.erase(std::unique(sites.begin(), sites.end()), sites.end());
    }

    nlohmann::json items = nlohmann::json::array();
    for (const auto& [file, line, column] : sites)
        items.push_back({{"file", file}, {"line", line}, {"column", column}});
    return nlohmann::json{{"symbol", target}, {"used", !sites.empty()}, {"references", std::move(items)}}.dump();
}
}
