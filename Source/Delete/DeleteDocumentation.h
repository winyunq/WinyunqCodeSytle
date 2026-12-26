/**
 * @file
 * @brief 整体清除符号或头文件顶部的连续文档注释块。
 * @details 自动保留紧邻声明的反射宏等代码，避免删注释时误伤代码声明。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 整体清除指定 C++ 符号或头文件顶部的连续文档注释块并落盘。
 * @details 仅移除紧邻目标前的连续文档注释，保留紧邻声明的反射宏与代码本身。
 * @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径。
 * @post 目标前置的连续文档注释块被完全移除并落盘；原本无注释时文件保持不变。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且唯一匹配一个位于 Source/ 下的符号或头文件。
 * @pre 目标文件磁盘可写。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see EditDocumentation
 * @see ReadDocumentation
 * @warning 不可逆原地删除注释；目标不存在或存在歧义时直接中断，后果由调用方自行承担。
**/
std::string DeleteDocumentation(std::string_view symbol);
}
