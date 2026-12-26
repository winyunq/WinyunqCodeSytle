/**
 * @file
 * @brief 读取指定 C++ 符号的完整定义源码与行号范围。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 提取指定 C++ 符号的完整定义源码与起止行号。
 * @param symbol 唯一命中已定义符号的名称、限定名、签名或索引标识。
 * @pre 当前会话已激活项目。
 * @return 含 symbol、path、line、end_line 与 code 的 JSON 字符串。
 * @see ReadDeclaration
 * @see EditFunctionBody
**/
std::string ReadDefinition(std::string_view symbol);
}
