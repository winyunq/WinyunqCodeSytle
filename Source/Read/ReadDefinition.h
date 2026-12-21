#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Read the full source definition of a C++ symbol in the active project.
/// @details Extracts the complete implementation body and line range from the source file where
/// the symbol is defined.
/// @param symbol Symbol name, qualified name, signature, or index ID. Must uniquely identify one symbol;
/// throws `std::runtime_error` if the symbol is not found, ambiguous, or has no indexed definition.
/// @return JSON string with shape `{"symbol": "...", "path": "...", "line": 1, "end_line": 20, "code": "..."}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see ReadDeclaration
/// @see EditFunctionBody
/// @code{.cpp}
/// std::string def = ReadDefinition("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 读取当前激活项目中指定 C++ 符号的完整定义源码及起止行号（JSON 字符串）。适用于在修改函数体前直接获取精确实现。
std::string ReadDefinition(std::string_view symbol);
}
