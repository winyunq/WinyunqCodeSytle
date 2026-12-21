/// @file
/// @brief 将文档修改与代码修改彻底隔离，提供仅变更注释的独立入口，防止代码与文档在同一次改动中一起漂移而失去对照基准。
/// @details 文档与代码天然分属不同阶段：契约先行时，文档设计早于代码实现；实现稳定后补齐说明时，文档定稿晚于代码确定。两者不应在同一次修改中混做——若允许 AI 同时改代码又改文档，就会出现用改后的注释去“证明”改后代码的死无对证问题。因此 EditDocumentation.h 被专门限定为仅更新 Doxygen 注释的独立入口，不触碰任何可执行代码。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 以结构化 JSON 原地更新指定 C++ 符号的 Doxygen 注释并落盘。
/// @details 将 fieldsJson 中的每个键直接映射为对应的 @<key> 标签（无字段白名单）：字符串生成单条标签，数组生成多条同名标签，对象生成键值标签（如 @param 名称 说明）。
/// @param symbol 目标符号名、限定名、签名或索引 ID，需唯一匹配。
/// @param fieldsJson 非空 JSON 对象，键为任意合法 Doxygen 标签名，值为字符串、字符串数组或键值对象。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see ReadDocumentation
/// @see DeleteDocumentation
/// @code{.cpp}
/// std::string res = EditDocumentation("WinyunqCodeSytle::FindReferences",
///     "{"brief":"检查符号引用。","return":"JSON 字符串。"}");
/// @endcode
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson);
}
