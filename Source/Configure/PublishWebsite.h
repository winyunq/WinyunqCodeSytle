/**
 * @file
 * @brief 将生成的静态文档隔离提交并推送到独立文档分支，不污染当前开发工作区。
 * @details 确保每次文档发布只包含真实差异且不干扰正在进行的代码改动。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 将已生成的静态文档目录隔离提交并推送到指定文档分支。
 * @details 通过独立临时工作树整体替换目标分支快照，不触碰当前开发分支的工作区与暂存区。
 * @param branch 目标文档分支名。
 * @param outputDir 已生成的静态文档目录路径（项目相对路径或绝对路径）。
 * @param remoteName Git 远端名，默认 origin。
 * @post 目标分支快照更新为 outputDir 内容；存在差异时生成新提交并推送到 remoteName/branch。
 * @pre 已通过 SelectProject 选定有效的激活项目，且项目根目录位于合法 Git 仓库中。
 * @pre outputDir 非空且指向已生成完毕的非空目录。
 * @pre branch 与 remoteName 非空且为合法 Git 引用与远端名。
 * @pre 当前环境具备向 remoteName 推送 branch 的 Git 凭证与网络权限。
 * @return JSON 字符串，包含 branch、status 与提交短哈希（若产生新提交）。
 * @see GenerateWebsite
 * @warning 零前置环境修复；目标分支原有文件将被整体覆盖，违背任一前置条件将直接中断发布，后果由调用方自行承担。
**/
std::string PublishWebsite(std::string_view outputDir, std::string_view branch,
                           std::string_view remoteName = "origin");
}
