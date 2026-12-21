#include "SelectProject.h"

#include "Internal/NativeProject.h"

#include <json.hpp>

namespace WinyunqCodeSytle
{
std::string SelectProject(std::string_view projectRoot)
{
    if (projectRoot.empty())
        throw std::runtime_error("Project root path must not be empty.");
    SwitchActiveProject(fs::u8path(std::string(projectRoot)));
    return nlohmann::json{{"status", "selected"}, {"project", ActiveProject().Root.generic_u8string()}}.dump();
}
}
