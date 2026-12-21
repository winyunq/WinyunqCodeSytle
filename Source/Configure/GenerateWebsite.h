#pragma once

#include "Configure/NativeProject.h"
#include <json.hpp>

namespace pugi { class xml_node; }

namespace WinyunqCodeSytle
{
/// Return the active global maintenance profile for the current session.
const nlohmann::json& ActiveProfile();

/// Set or clear the active global maintenance profile for the current session.
void SetActiveProfile(const nlohmann::json* profile);

/// Export API documentation through the shared website renderer.
/// @param audience Target documentation audience ("user" or "developer").
/// @param publish Also commit the generated site to the project's documentation branch and push it.
nlohmann::json GenerateWebsite(const std::string& audience, bool publish = false);
bool Published(pugi::xml_node node);
}
