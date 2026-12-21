#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Check whether a C++ symbol is referenced anywhere in the active project.
/// @details Matches semantic AST usages (calls, variable reads/writes, member accesses,
/// constructor invocations, and type references) across translation units via Clang,
/// excluding the symbol's own declarations and definitions.
/// @param symbol Unqualified name (e.g. `FindReferences`) or qualified name
/// (e.g. `WinyunqCodeSytle::FindReferences`). Throws `std::runtime_error` when empty.
/// @return JSON string with shape `{"symbol": "...", "used": true|false, "references": [{"file": "...", "line": 1, "column": 1}]}`.
/// Usage sites are sorted by `(file, line, column)` and deduplicated; `"used": false` with an empty `"references"` array means the symbol is unused.
/// @pre @ref SetActiveProject must have configured an active project before calling.
/// @note Uses `compile_commands.json` at the project root when present; otherwise
/// falls back to C++17 parsing against `Source/`.
/// @warning Requires `clang-query` alongside the Clang toolchain; throws
/// `std::runtime_error` if a translation unit fails to parse.
/// @see FindSymbols
/// @code{.cpp}
/// std::string result = FindReferences("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 检查当前激活项目中某个 C++ 符号是否被使用，直接返回包含所有 Clang AST 引用点的 JSON 字符串
/// （含函数调用、成员访问、构造与类型引用，自动排除自身声明与定义）。`"used": false` 且 `"references"` 为空即表示未被使用。
std::string FindReferences(std::string_view symbol);
}
