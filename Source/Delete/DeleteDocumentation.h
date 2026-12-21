#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Delete the contiguous Doxygen documentation block attached to a C++ symbol.
/// @details Removes the `///` or `/** ... */` comment immediately preceding the symbol's declaration
/// (preserving UE reflection macros such as `UFUNCTION`/`UPROPERTY`) and writes directly to disk.
/// @param symbol Target symbol name, qualified name, signature, or index ID. Must uniquely resolve to one symbol.
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see EditDocumentation
/// @see ReadDocumentation
/// @code{.cpp}
/// std::string res = DeleteDocumentation("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 删除指定 C++ 符号声明前的整段连续 Doxygen 注释（自动保留 `UFUNCTION`/`UPROPERTY` 等 UE 反射宏）并直接落盘。
std::string DeleteDocumentation(std::string_view symbol);
}
