/// @file
/// @brief 将生成的静态文档隔离提交并推送到独立文档分支，不污染当前开发工作区。
/// @details 通过临时 git worktree 整体替换目标分支快照，确保每次文档发布只包含真实差异且不干扰正在进行的代码改动。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 将生成的 API 静态网页提交并推送到指定文档分支。
/// @details 在隔离的临时 git worktree 中替换目标分支快照并提交推送，不会触碰或污染当前工作区与暂存区。
/// @param outputDir 已生成的网页目录路径（相对激活项目根目录或绝对路径）。
/// @param branch 目标文档分支名；若分支尚不存在则自动创建孤立分支。
/// @param remoteName 推送目标 git remote 名称，默认 "origin"。
/// @return JSON 字符串：`{"status": "...", "branch": "...", "commit": "..."}`。
/// @pre 调用前需先通过 @ref GenerateWebsite 生成网页目录。
/// @see GenerateWebsite
/// @code{.cpp}
/// std::string res = PublishWebsite("Saved/Documentation/Website", "release");
/// @endcode
std::string PublishWebsite(std::string_view outputDir, std::string_view branch,
                           std::string_view remoteName = "origin");
}
