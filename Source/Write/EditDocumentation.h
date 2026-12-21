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
 * @brief 以结构化 JSON 原地更新指定 C++ 符号或头文件的注释并落盘。
 * @details 仅修改文档注释而不触碰可执行代码；输入对象中的键直接映射为对应文档标签，支持字符串、数组与键值对象。
 * @param fieldsJson 非空 JSON 对象，描述需要新增或更新的文档字段。
 * @param symbol 目标符号名、限定名、签名、索引标识或头文件相对路径，需唯一匹配。
 * @pre 调用前需先选定激活项目。
 * @return JSON 字符串，包含应用状态、变更文件列表与差异片段。
 * @see ReadDocumentation
 * @see DeleteDocumentation
 **/
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson);
}
