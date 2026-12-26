/**
 * @file
 * @brief 将文档注释更新与代码实现变更分离，提供独立的 Doxygen 注释增改入口。
 * @details 文档契约与代码实现分属独立阶段，此入口仅修改注释块，保持可执行代码不变。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 以结构化 JSON 原地新增或更新指定 C++ 符号或头文件的 Doxygen 注释。
 * @details 每个键映射为对应 @<key> 标签；仅增改提及的字段，保留未提及的既有标签。
 * @param symbol 唯一命中目标的符号标识或 Source/ 下头文件相对路径。
 * @param fieldsJson 描述待写入 Doxygen 字段的 JSON 对象字符串，键为合法标签名。
 * @pre 当前会话已激活项目，目标文件位于 Source/ 下。
 * @post 目标注释块按语义顺序原地更新并落盘，新建注释默认采用块注释格式。
 * @return 含 status、files 与 diff 的 JSON 字符串。
 * @see ReadDocumentation
 * @see DeleteDocumentation
**/
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson);
}
