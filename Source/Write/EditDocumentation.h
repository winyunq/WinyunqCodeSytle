/**
 * @file
 * @brief 将文档修改与代码修改彻底隔离，提供仅变更注释的独立入口，防止代码与文档在同一次改动中一起漂移而失去对照基准。
 * @details 文档与代码天然分属不同阶段：契约先行时，文档设计早于代码实现；实现稳定后补齐说明时，文档定稿晚于代码确定。两者不应在同一次修改中混做——若允许 AI 同时改代码又改文档，就会出现用改后的注释去“证明”改后代码的死无对证问题。因此 EditDocumentation.h 被专门限定为仅更新 Doxygen 注释的独立入口，不触碰任何可执行代码。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 以结构化 JSON 原地新增或更新指定 C++ 符号或头文件的注释并落盘。
 * @details 仅改写文档注释块，绝不触碰任何可执行代码；每个键直接映射为对应 @<key> 标签，仅负责增改不负责删除。
 * @param fieldsJson 描述待写入文档字段的非空 JSON 对象字符串。
 * @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径。
 * @post 目标注释块按原注释风格（新建时默认块注释）原地更新并落盘；未提及的既有标签保持不变。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且唯一匹配当前项目中的一个符号或位于 Source/ 下的头文件。
 * @pre fieldsJson 为语法合法的非空 JSON 对象，每个键均为合法 Doxygen 标签名（字母开头，仅含字母数字下划线）。
 * @pre 每个字段值为非空字符串、非空字符串数组或非空字符串值对象，且不包含空字符、行尾反斜杠或块注释闭合符。
 * @pre 目标声明或文件顶部在磁盘上可写。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see ReadDocumentation
 * @see DeleteDocumentation
 * @warning 零隐式删改与内容修复；违背任一前置条件将直接失败或写入不符合预期的注释，删除标签请显式调用 DeleteDocumentation，后果由调用方自行承担。
**/
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson);
}
