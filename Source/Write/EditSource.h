/// @file
/// @brief 在源文件中对唯一匹配的精确代码片段执行原子替换。
/// @details 要求待替换片段在文件内恰好出现一次，兼顾通用修改能力与防误改安全性。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 在指定源文件中精确替换唯一匹配的代码片段并落盘。
/// @details 要求 oldCode 在目标文件中恰好出现一次；未找到或匹配多处时直接报错拒绝，防止误改。
/// @param path 相对于激活项目根目录的源文件路径。
/// @param oldCode 待替换的精确源码片段，必须在文件中唯一匹配。
/// @param newCode 替换后的新源码文本。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see DeleteCodeFragment
/// @code{.cpp}
/// std::string res = EditSource("Source/App.cpp", "int Timeout = 10;", "int Timeout = 30;");
/// @endcode
std::string EditSource(std::string_view path, std::string_view oldCode, std::string_view newCode);
}
