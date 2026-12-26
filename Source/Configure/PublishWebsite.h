/**
 * @file
 * @brief 通过独立临时工作树将静态文档快照提交并推送到文档分支。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 将已生成的静态文档目录发布到指定 Git 文档分支。
 * @details 在临时工作树中以 outputDir 整体替换目标分支快照，保留当前开发分支工作区状态。
 * @param outputDir 已生成的静态文档目录路径。
 * @param branch 目标文档分支名。
 * @param remoteName 目标 Git 远端名。
 * @pre 当前项目为 Git 仓库，outputDir 为已生成目录，环境具备推送 remoteName/branch 的权限。
 * @post 目标分支快照更新为 outputDir 内容；存在差异时创建提交并推送到远端。
 * @return 含 branch、status 与提交哈希（产生新提交时）的 JSON 字符串。
 * @see GenerateWebsite
**/
std::string PublishWebsite(std::string_view outputDir, std::string_view branch,
                           std::string_view remoteName = "origin");
}
