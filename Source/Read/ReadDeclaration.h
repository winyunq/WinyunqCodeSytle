#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Read the declaration text and source location of a C++ symbol in the active project.
/// @details Resolves the symbol from the active project index and returns its compact declaration
/// text together with the header/source file path and 1-based line number.
/// @param symbol Symbol name, qualified name, signature, or index ID. Must uniquely identify one symbol;
/// throws `std::runtime_error` if not found or ambiguous.
/// @return JSON string with shape `{"symbol": "...", "path": "...", "line": 1, "declaration": "..."}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see FindSymbols
/// @see ReadDefinition
/// @code{.cpp}
/// std::string decl = ReadDeclaration("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 读取当前激活项目中指定 C++ 符号的声明文本及声明所在的相对文件路径与行号（JSON 字符串）。若符号不存在或存在未消歧重载则抛出异常。
std::string ReadDeclaration(std::string_view symbol);
}
