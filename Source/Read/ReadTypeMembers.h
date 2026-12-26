/**
 * @file
 * @brief 列出 C++ 复合类型的直接基类与全部成员清单。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 列出指定 class、struct 或 union 的直接基类与全部成员。
 * @param typeName 唯一命中目标复合类型的名称、限定名或索引标识。
 * @pre 当前会话已激活项目。
 * @return 含 symbol 与 members 数组（name、kind、access）的 JSON 字符串。
 * @see AddMember
 * @see FindSymbols
**/
std::string ReadTypeMembers(std::string_view typeName);
}
