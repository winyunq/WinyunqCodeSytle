/**
 * @file
 * @brief 清除 C++ 符号或头文件顶部的连续文档注释块。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 移除指定 C++ 符号或头文件顶部的连续文档注释块。
 * @details 保留紧邻声明的反射宏与代码本体；目标原本无注释时保持文件不变。
 * @param symbol 唯一命中目标的符号标识或 Source/ 下头文件相对路径。
 * @pre 当前会话已激活项目，目标位于 Source/ 下。
 * @post 目标前置连续文档注释块被移除并落盘。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see EditDocumentation
 * @see ReadDocumentation
**/
std::string DeleteDocumentation(std::string_view symbol);
}
