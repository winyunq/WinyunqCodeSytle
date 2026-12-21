/// @file
/// @brief 整体清除符号或头文件顶部的连续 Doxygen 注释块。
/// @details 自动识别并保留 UFUNCTION/UPROPERTY 等 UE 反射宏，避免手删注释时误伤宏声明。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 删除指定 C++ 符号声明前的整段连续 Doxygen 注释并落盘。
/// @details 移除声明前紧邻的连续文档注释块，自动保留 UFUNCTION/UPROPERTY 等 UE 反射宏。
/// @param symbol 目标符号名、限定名、签名或索引 ID，需唯一匹配。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see EditDocumentation
/// @see ReadDocumentation
/// @code{.cpp}
/// std::string res = DeleteDocumentation("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string DeleteDocumentation(std::string_view symbol);
}
