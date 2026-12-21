#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Switch the active global project root for all subsequent MCP operations.
/// @details Updates the global session project context and clears any cached symbol index from
/// the previous project. All file paths accepted or returned by other APIs are relative to this root.
/// @param projectRoot Path to the target C++ project or plugin root directory. Must exist on disk;
/// throws `std::runtime_error` otherwise.
/// @return JSON string with shape `{"status": "selected", "project": "..."}`.
/// @see FindSymbols
/// @see GenerateWebsite
/// @code{.cpp}
/// std::string res = SelectProject("/path/to/MyProject");
/// @endcode
/// @par 中文
/// 切换当前会话的全局激活项目根目录，并清空上一项目的索引缓存。后续所有接口的文件路径默认相对于此根目录。
std::string SelectProject(std::string_view projectRoot);
}
