/// @file
/// @brief 将生成的静态文档隔离提交并推送到独立文档分支，不污染当前开发工作区。
/// @details 通过临时 git worktree 整体替换目标分支快照，确保每次文档发布只包含真实差异且不干扰正在进行的代码改动。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 将已生成的静态文档目录隔离提交并推送到指定文档分支。
/// @details 发布过程不触碰当前开发分支的工作区与暂存区；若目标分支不存在则自动初始化。
/// @param branch 目标文档分支名。
/// @param outputDir 已生成的静态网站目录路径，可为项目相对路径或绝对路径。
/// @param remoteName 推送目标远端名，默认 origin。
/// @pre 调用前需已生成目标文档目录。
/// @return JSON 字符串，包含发布状态、目标分支名与提交标识。
/// @see GenerateWebsite
std::string PublishWebsite(std::string_view outputDir, std::string_view branch,
                           std::string_view remoteName = "origin");
}
