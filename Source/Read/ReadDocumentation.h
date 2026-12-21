/// @file
/// @brief 读取符号或头文件上已有的结构化 Doxygen 注释内容。
/// @details 将注释拆解为摘要、详情、参数与返回值等结构化字段，便于审校或增量更新文档。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 读取指定 C++ 符号的结构化 Doxygen 注释。
/// @details 返回目标符号已解析的摘要、详情段落、参数与返回值说明等结构化文档内容。
/// @param symbol 符号名、限定名、签名或索引 ID，需唯一匹配。
/// @return JSON 字符串：`{"symbol": "...", "path": "...", "line": 1, "documentation": {...}}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see EditDocumentation
/// @see DeleteDocumentation
/// @code{.cpp}
/// std::string doc = ReadDocumentation("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string ReadDocumentation(std::string_view symbol);
}
