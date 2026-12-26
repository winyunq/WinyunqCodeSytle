/**
 * @file
 * @brief 从源文件中原子删除唯一匹配的代码片段。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 从指定源文件中原子删除唯一匹配的源码片段。
 * @param path 相对于激活项目根目录的 Source/ 下源文件路径。
 * @param code 在目标文件中唯一匹配的源码片段。
 * @pre 当前会话已激活项目，path 指向 Source/ 下既有源文件。
 * @post 匹配片段从目标文件移除并原子落盘。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see EditSource
 * @see DeleteSymbols
**/
std::string DeleteCodeFragment(std::string_view path, std::string_view code);
}
