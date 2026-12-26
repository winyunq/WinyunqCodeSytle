/**
 * @file
 * @brief 按名称、签名或索引标识检索项目中的 C++ 符号。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 检索当前项目中匹配的 C++ 符号清单。
 * @details 支持短名、后缀限定名、完整限定名、签名与索引标识；同名同参的头文件声明与源文件定义合并为单一符号。
 * @param query 符号短名、限定名、完整签名或索引标识。
 * @pre 当前会话已激活项目。
 * @return 含 symbols 候选数组（id、name、kind、signature、path、line）的 JSON 字符串。
 * @see ReadDeclaration
 * @see FindReferences
**/
std::string FindSymbols(std::string_view query);
}
