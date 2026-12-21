#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 读取指定 C++ 符号的声明文本及所在位置。
/// @details 从当前项目索引中解析目标符号，返回精简声明文本以及声明所在的相对路径和 1-based 行号。
/// @param symbol 符号名、限定名、签名或索引 ID，需唯一匹配；未找到或存在重载歧义时抛出异常。
/// @return JSON 字符串：`{"symbol": "...", "path": "...", "line": 1, "declaration": "..."}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see FindSymbols
/// @see ReadDefinition
/// @code{.cpp}
/// std::string decl = ReadDeclaration("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string ReadDeclaration(std::string_view symbol);
}
