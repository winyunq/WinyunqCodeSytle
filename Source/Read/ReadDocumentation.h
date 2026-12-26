/**
 * @file
 * @brief 读取符号或头文件上已有的结构化注释内容。
 * @details 将注释拆解为摘要、详情、参数与返回值等结构化字段，便于审校或增量更新文档。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 无条件读取指定 C++ 符号或头文件的结构化注释内容。
 * @details 将目标已有的 Doxygen 注释拆解为摘要、详情、参数、前置条件、返回值与警告等结构化字段。
 * @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径。
 * @post 返回目标位置及解析后的结构化文档对象；不修改任何文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且在当前项目索引中唯一匹配一个符号或头文件。
 * @return JSON 字符串，包含 symbol、path、line 与 documentation 对象。
 * @see EditDocumentation
 * @see DeleteDocumentation
 * @warning 零模糊匹配与歧义兜底；目标不存在或存在同名歧义时直接中断，后果由调用方自行承担。
**/
std::string ReadDocumentation(std::string_view symbol);
}
