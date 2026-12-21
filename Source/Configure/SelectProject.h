/// @file
/// @brief 统一切换当前会话的全局激活项目，避免每个接口重复传递项目根路径。
/// @details 其他读写删接口默认相对当前项目根目录定位文件并共享其符号索引；切换项目时自动清空旧索引缓存。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 切换当前会话的全局激活项目根目录。
/// @details 更新全局项目上下文并清空上一项目的索引缓存。后续所有接口的文件路径默认相对于此根目录。
/// @param projectRoot 目标 C++ 工程或插件的根目录路径，必须存在；为空或不存在时抛出异常。
/// @return JSON 字符串：`{"status": "selected", "project": "..."}`。
/// @see FindSymbols
/// @see GenerateWebsite
/// @code{.cpp}
/// std::string res = SelectProject("/path/to/MyProject");
/// @endcode
std::string SelectProject(std::string_view projectRoot);
}
