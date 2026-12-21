#pragma once

#include "Configure/NativeProject.h"
#include <json.hpp>

namespace pugi { class xml_node; }

namespace WinyunqCodeSytle
{
/// Export API documentation through the shared website renderer.
/// @param publish Also commit the generated site to the project's documentation branch and push it.
nlohmann::json GenerateWebsite(NativeProject& project, const nlohmann::json& profile, const std::string& audience,
                               bool publish = false);
bool Published(pugi::xml_node node);
}
