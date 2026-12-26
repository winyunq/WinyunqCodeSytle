/**
 * @file
 * @brief 读取指定 C++ 符号的声明文本与声明位置。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 提取指定 C++ 符号的声明文本与位置。
 * @param symbol 唯一命中目标的符号名、限定名、签名或索引标识。
 * @pre 当前会话已激活项目。
 * @return 含 symbol、path、line 与 declaration 的 JSON 字符串。
 * @see FindSymbols
 * @see ReadDefinition
**/
std::string ReadDeclaration(std::string_view symbol);
}
