#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Insert or update structured Doxygen documentation fields on a C++ symbol.
/// @details Maps every key in `fieldsJson` directly to the corresponding `@<key>` Doxygen tag
/// without any hardcoded tag whitelist: strings emit `@<key> <value>`, arrays emit repeated tags,
/// and objects emit keyed tags such as `@param <name> <description>`. Writes directly to disk.
/// @param symbol Target symbol name, qualified name, signature, or index ID. Must uniquely resolve to one symbol.
/// @param fieldsJson Non-empty JSON object mapping Doxygen tag names to string, string-array, or key-value object payloads.
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see ReadDocumentation
/// @see DeleteDocumentation
/// @code{.cpp}
/// std::string res = EditDocumentation("WinyunqCodeSytle::FindReferences",
///     "{\"brief\":\"Check symbol usages.\",\"return\":\"JSON string.\"}");
/// @endcode
/// @par 中文
/// 以结构化 JSON 原地更新指定 C++ 符号的 Doxygen 注释并直接落盘。任意合法键名直接映射为 `@<key>` 标签（无字段白名单限制），支持字符串、数组与键值对象。
std::string EditDocumentation(std::string_view symbol, std::string_view fieldsJson);
}
