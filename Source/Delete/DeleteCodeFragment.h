/// @file
/// @brief 从源文件中精确删除唯一匹配的代码片段。
/// @details 适用于清理多余的 include、死代码或局部语句，未唯一匹配时直接拒绝以防误删。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 从指定源文件中删除唯一匹配的精确代码片段并落盘。
/// @details 确认 code 在目标文件中唯一匹配后直接删除落盘；未找到或匹配多处时抛出异常。
/// @param path 相对于激活项目根目录的源文件路径。
/// @param code 待删除的精确源码片段，必须在文件中唯一匹配。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see EditSource
/// @see DeleteSymbols
/// @code{.cpp}
/// std::string res = DeleteCodeFragment("Source/App.cpp", "#include \"Unused.h\"\n");
/// @endcode
std::string DeleteCodeFragment(std::string_view path, std::string_view code);
}
