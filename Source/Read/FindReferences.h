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
    /// @brief Source file containing the reference.
    std::string File;
    /// @brief 1-based line number of the reference site in File.
    unsigned Line;
    /// @brief 1-based column number of the reference site in File.
    unsigned Column;
    /// @brief Matched symbol name passed to @ref FindReferences.
    std::string Symbol;
};

/// @brief Check whether a C++ symbol is referenced anywhere in the active project.
/// @details Matches semantic AST usages (calls, variable reads/writes, member accesses,
/// constructor invocations, and type references) across translation units via Clang,
/// excluding the symbol's own declarations and definitions.
/// @param symbol Unqualified name (e.g. `FindReferences`) or qualified name
/// (e.g. `WinyunqCodeSytle::FindReferences`). Throws `std::runtime_error` when empty.
/// @return Sorted, deduplicated usage sites ordered by `(File, Line, Column)`.
/// An empty vector means no usage was found (the symbol is unused).
/// @pre @ref SetActiveProject must have configured an active project before calling.
/// @note Uses `compile_commands.json` at the project root when present; otherwise
/// falls back to C++17 parsing against `Source/`.
/// @warning Requires `clang-query` alongside the Clang toolchain; throws
/// `std::runtime_error` if a translation unit fails to parse.
/// @see FindSymbols
/// @code{.cpp}
/// auto uses = FindReferences("WinyunqCodeSytle::FindReferences");
/// if (uses.empty())
/// {
///     // Safe to remove
/// }
/// @endcode
/// @par 中文
/// 检查当前激活项目中某个 C++ 符号是否被使用，并返回所有基于 Clang AST 匹配的真实引用点
/// （含函数调用、成员访问、构造与类型引用），自动排除符号自身的声明与定义。返回空列表即表示未被使用。
std::vector<Reference> FindReferences(std::string_view symbol);
}
