#include "SelectProject.h"

#include "Internal/NativeProject.h"

#include <json.hpp>

namespace WinyunqCodeSytle
{
std::string SelectProject(std::string_view projectRoot)
{
    SwitchActiveProject(fs::u8path(std::string(projectRoot)));
    return nlohmann::json{{"status", "selected"}, {"project", ActiveProject().Root.generic_u8string()}}.dump();
}
}
