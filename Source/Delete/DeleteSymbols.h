#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Delete one or more C++ symbols (declarations, definitions, and attached docs) when unreferenced.
/// @details Checks all project translation units via Clang for external references before modifying
/// any file. References solely between symbols in the same batch do not block deletion. If external
/// references remain, leaves files untouched and returns `"status": "referenced"` with every call site;
/// otherwise deletes all matched spans directly on disk.
/// @param targetsJson Either a single symbol name string or a JSON array of symbol names/signatures/IDs
/// (e.g. `"MyNamespace::OldHelper"` or `["MyNamespace::A", "MyNamespace::B"]`).
/// @return JSON string with shape `{"status": "applied", "files": [...], "diff": [...]}` on success,
/// or `{"status": "referenced", "remaining_references": [{"path": "...", "line": 1, "symbol": "..."}]}` if still used.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see FindReferences
/// @see DeleteCodeFragment
/// @code{.cpp}
/// std::string res = DeleteSymbols("[\"MyNamespace::LegacyHelper\"]");
/// @endcode
/// @par 中文
/// 删除一个或多个 C++ 符号（含声明、定义与前置注释）。删除前通过 Clang 检查全项目引用：若仍存在外部引用则拒绝删除并返回全部引用点；若无外部引用则直接落盘删除。
std::string DeleteSymbols(std::string_view targetsJson);
}
