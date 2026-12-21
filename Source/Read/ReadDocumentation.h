#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Read structured Doxygen documentation attached to a C++ symbol in the active project.
/// @details Returns the parsed brief summary, detailed paragraphs, parameters, return descriptions,
/// and other indexed documentation sections for the target symbol.
/// @param symbol Symbol name, qualified name, signature, or index ID. Must uniquely identify one symbol.
/// @return JSON string with shape `{"symbol": "...", "path": "...", "line": 1, "documentation": {...}}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see EditDocumentation
/// @see DeleteDocumentation
/// @code{.cpp}
/// std::string doc = ReadDocumentation("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 读取当前激活项目中指定 C++ 符号的结构化 Doxygen 注释（摘要、详情、参数与返回值说明等，返回 JSON 字符串）。
std::string ReadDocumentation(std::string_view symbol);
}
