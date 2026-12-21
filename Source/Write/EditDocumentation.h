/// @file
/// @brief 按 Doxygen 标签结构原地更新符号或文件头注释，避免整段重写破坏原有格式与遗漏标签。
/// @details 支持任意 Doxygen 标签键（无白名单限制），自动保留缩进、换行与已有参数方向标注并直接落盘。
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
