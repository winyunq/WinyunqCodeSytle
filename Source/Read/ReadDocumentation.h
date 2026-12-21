/// @file
/// @brief 读取符号或头文件上已有的结构化 Doxygen 注释内容。
/// @details 将注释拆解为摘要、详情、参数与返回值等结构化字段，便于审校或增量更新文档。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 读取指定 C++ 符号或头文件的结构化注释内容。
/// @details 返回已拆解的摘要、详情、参数与返回值等文档字段，供审校或后续更新使用。
/// @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径，需唯一匹配。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含目标位置与结构化文档对象。
/// @see EditDocumentation
/// @see DeleteDocumentation
std::string ReadDocumentation(std::string_view symbol);
}
