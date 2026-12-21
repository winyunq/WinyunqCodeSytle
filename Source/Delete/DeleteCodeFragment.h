/// @file
/// @brief 从源文件中精确删除唯一匹配的代码片段。
/// @details 适用于清理多余的 include、死代码或局部语句，未唯一匹配时直接拒绝以防误删。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 从指定源文件中精确删除唯一匹配的代码片段并落盘。
/// @details 仅当目标片段在文件中唯一匹配时执行删除；未找到或匹配多处时抛出异常以防误删。
/// @param code 待删除的精确源码片段，必须在文件中唯一匹配。
/// @param path 相对于激活项目根目录的源文件路径。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
/// @see EditSource
/// @see DeleteSymbols
std::string DeleteCodeFragment(std::string_view path, std::string_view code);
}
