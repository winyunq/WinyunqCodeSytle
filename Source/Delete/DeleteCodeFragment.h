#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Remove one exact, uniquely matched C++ source fragment from a project file.
/// @details Verifies that `code` appears exactly once in `path` before deleting it directly on disk.
/// Throws `std::runtime_error` if zero or multiple matches exist.
/// @param path File path relative to the active project root.
/// @param code Exact source fragment to remove. Must match uniquely.
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see EditSource
/// @see DeleteSymbols
/// @code{.cpp}
/// std::string res = DeleteCodeFragment("Source/App.cpp", "#include \"Unused.h\"\n");
/// @endcode
/// @par 中文
/// 从指定源文件中删除唯一匹配的精确代码片段并直接落盘，返回变更 diff（JSON 字符串）。
std::string DeleteCodeFragment(std::string_view path, std::string_view code);
}
