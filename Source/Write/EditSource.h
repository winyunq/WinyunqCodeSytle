#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Replace one exact, uniquely matched C++ source fragment in a project file.
/// @details Searches the target file for an exact match of `oldCode`. Fails if zero or multiple
/// occurrences exist so edits never silently hit the wrong location; otherwise writes directly to disk.
/// @param path File path relative to the active project root (must be under `Source/`).
/// @param oldCode Exact existing source fragment to replace. Must appear exactly once in the file.
/// @param newCode Replacement source text.
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see DeleteCodeFragment
/// @code{.cpp}
/// std::string res = EditSource("Source/App.cpp", "int Timeout = 10;", "int Timeout = 30;");
/// @endcode
/// @par 中文
/// 在指定源文件中对唯一匹配的精确代码片段执行替换并直接落盘；若未匹配或匹配多处则报错拒绝，避免误改。
std::string EditSource(std::string_view path, std::string_view oldCode, std::string_view newCode);
}
