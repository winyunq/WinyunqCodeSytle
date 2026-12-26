/**
 * @file
 * @brief 检索 C++ 符号在项目中的全部语义引用位置。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 列出指定 C++ 符号在当前项目中的全部语义引用点。
 * @details 排除符号自身声明与定义，结果按文件、行、列排序去重。
 * @param symbol 目标符号短名或限定名。
 * @pre 当前会话已激活项目，环境可用 Clang 工具链解析项目编译单元。
 * @return 含 symbol、used 与 references（file、line、column）的 JSON 字符串。
 * @see FindSymbols
 * @see DeleteSymbols
**/
std::string FindReferences(std::string_view symbol);
}
