/**
 * @file
 * @brief 在源文件中按词法边界对唯一匹配的代码片段执行原子替换。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 在指定源文件中原子替换唯一匹配的源码片段。
 * @details 在 C++ 词法 token 空间定位 oldCode（忽略空白与缩进差异），落盘时在 PATH 存在 clang-format 时自动格式化。
 * @param path 相对于激活项目根目录的 Source/ 下源文件路径。
 * @param oldCode 在目标文件中词法唯一匹配的源码片段。
 * @param newCode 替换后的新源码文本。
 * @pre 当前会话已激活项目，path 指向 Source/ 下既有源文件。
 * @post 匹配区间替换为 newCode 并原子落盘。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see DeleteCodeFragment
**/
std::string EditSource(std::string_view path, std::string_view oldCode, std::string_view newCode);
}
