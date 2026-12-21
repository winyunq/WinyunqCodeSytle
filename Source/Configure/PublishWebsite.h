#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Commit a generated API website directory to a documentation git branch and push it.
/// @details Operates in an isolated temporary git worktree so the caller's working tree and index
/// are never modified. Replaces the branch snapshot cleanly so each commit contains only real diffs.
/// @param outputDir Path to the generated website directory (relative to active project root or absolute).
/// @param branch Target git branch name; created as an orphan branch if it does not yet exist.
/// @param remoteName Git remote name to push to (defaults to `"origin"`).
/// @return JSON string with shape `{"status": "...", "branch": "...", "commit": "..."}`.
/// @pre @ref GenerateWebsite should have produced the website directory before calling.
/// @see GenerateWebsite
/// @code{.cpp}
/// std::string res = PublishWebsite("Saved/Documentation/Website", "release");
/// @endcode
/// @par 中文
/// 将已生成的 API 静态网页目录通过隔离的 git worktree 提交并推送到指定文档分支，不会污染当前工作区。
std::string PublishWebsite(std::string_view outputDir, std::string_view branch,
                           std::string_view remoteName = "origin");
}
