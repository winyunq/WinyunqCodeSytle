#pragma once

#include <string>
#include <string_view>
#include <vector>

namespace WinyunqCodeSytle
{
/// @brief One semantic usage site returned by @ref FindReferences.
/// @par 中文
/// @ref FindReferences 返回的单条符号引用位置，路径默认相对于当前激活项目根目录。
struct Reference
{
    /// Source file containing the reference.
    std::string File;
    /// 1-based line number of the reference.
    unsigned Line;
    /// 1-based column number of the reference.
    unsigned Column;
    /// Symbol name that was matched.
    std::string Symbol;
};

/// @brief Check whether a C++ symbol is referenced anywhere in the active project.
/// @param symbol Unqualified name (e.g. FindReferences) or qualified name (e.g. WinyunqCodeSytle::FindReferences). Throws std::runtime_error when empty.
/// @return Sorted, deduplicated usage sites ordered by (File, Line, Column). Empty means the symbol is unused.
/// @code{.cpp}
/// auto uses = FindReferences("WinyunqCodeSytle::FindReferences");
/// if (uses.empty()) { /* safe to remove */ }
/// @endcode
/// @details Matches semantic AST usages (calls, variable accesses, member accesses, constructor invocations, and type references) across translation units via Clang, excluding the symbol's own declarations and definitions.
/// @note Uses compile_commands.json at the project root when present; otherwise falls back to C++17 parsing against Source/.
/// @par 中文
/// 检查当前激活项目中某个 C++ 符号是否被使用，并返回所有基于 Clang AST 匹配的真实引用点（含调用、成员访问、构造与类型引用），自动排除自身声明与定义。返回空列表即表示未被使用。
/// @pre @ref SetActiveProject must have configured an active project before calling.
/// @see FindSymbols
/// @warning Requires clang-query alongside the Clang toolchain; throws std::runtime_error if a translation unit fails to parse.
std::vector<Reference> FindReferences(std::string_view symbol);
}
