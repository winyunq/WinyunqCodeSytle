/// @file
/// @brief 整体清除符号或头文件顶部的连续 Doxygen 注释块。
/// @details 自动识别并保留 UFUNCTION/UPROPERTY 等 UE 反射宏，避免手删注释时误伤宏声明。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 删除指定 C++ 符号或头文件顶部的整段连续注释并落盘。
/// @details 移除目标前紧邻的连续文档注释块，同时保留紧邻声明的反射宏等代码。
/// @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径，需唯一匹配。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
/// @see EditDocumentation
/// @see ReadDocumentation
std::string DeleteDocumentation(std::string_view symbol);
}
