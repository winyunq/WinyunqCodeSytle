/// @file
/// @brief 判断一个 C++ 符号在项目中是否被使用，并精确列出全部调用与引用位置。
/// @details 基于 Clang AST 匹配真实语义引用并排除声明本身，用于删改符号或重构前的安全影响面评估。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 检查当前激活项目中指定 C++ 符号是否被使用，并返回全部引用位置。
/// @details 用于删除或重构符号前评估影响范围；结果排除符号自身的声明与定义。
/// @param symbol 目标符号的短名或限定名；为空时抛出异常。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含符号名、是否被使用以及按文件与行列排序去重后的引用位置列表。
/// @see FindSymbols
std::string FindReferences(std::string_view symbol);
}
