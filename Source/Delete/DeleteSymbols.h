/// @file
/// @brief 在确保无外部引用的前提下，一次性清理符号的声明、定义及前置注释。
/// @details 删除前通过 Clang 扫描全项目引用，杜绝删完符号导致工程编不过的问题；支持批量删除互相引用的死代码。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 在确认无外部引用后删除一个或多个 C++ 符号及其声明、定义与注释。
/// @details 同批次符号间的互相引用不阻塞删除；若仍存在外部引用则保持文件不变并返回剩余引用位置。
/// @param targetsJson 单个符号名字符串，或包含符号名、签名或索引标识的 JSON 数组。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串；删除成功返回应用状态与变更差异，仍有外部引用时返回剩余引用列表。
/// @see FindReferences
/// @see DeleteCodeFragment
std::string DeleteSymbols(std::string_view targetsJson);
}
