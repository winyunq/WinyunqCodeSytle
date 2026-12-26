/**
 * @file
 * @brief 切换当前会话的激活项目根目录并共享符号索引。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 切换当前会话的激活项目根目录。
 * @param projectRoot 含 Source/ 子目录的项目根目录路径。
 * @pre PATH 中存在可执行 doxygen。
 * @post 全局激活项目更新为规范化后的 projectRoot，旧索引状态重置。
 * @return 含 status 与规范化 project 路径的 JSON 字符串。
 * @see FindSymbols
 * @see GenerateWebsite
**/
std::string SelectProject(std::string_view projectRoot);
}
