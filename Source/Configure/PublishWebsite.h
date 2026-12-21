#pragma once

#include <json.hpp>

#include "Configure/NativeProject.h"

namespace WinyunqCodeSytle
{
/// Commit a generated website to the project's documentation branch and push it.
///
/// The branch is kept in a private git worktree, so the user's checkout and index are never touched.
/// The branch snapshot is replaced by the generated files, so each commit contains only the differences.
/// @param project Selected project whose git repository receives the documentation branch.
/// @param output Directory holding the generated website.
/// @param branch Documentation branch name, created as an orphan branch when it does not exist.
/// @param remoteName Git remote that receives the branch.
/// @return Publication status, branch, commit and any push error.
nlohmann::json PublishWebsite(const NativeProject& project, const fs::path& output, const std::string& branch,
                            const std::string& remoteName = "origin");
}
