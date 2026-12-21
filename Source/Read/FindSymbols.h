#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Search indexed C++ symbols in the active project by short name, qualified name, or signature.
/// @details Scans the active project's Doxygen symbol index and returns all distinct matching
/// declarations (functions, classes, structs, enums, fields, and namespaces) with their source
/// locations so callers can disambiguate overloads before reading or editing.
/// @param query Short name (e.g. `FindReferences`), qualified name (e.g. `WinyunqCodeSytle::FindReferences`),
/// full signature, or Doxygen symbol ID. Empty query returns an empty list.
/// @return JSON string with shape `{"symbols": [{"id": "...", "name": "...", "kind": "...", "signature": "...", "path": "...", "line": 1}]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see FindReferences
/// @see ReadDeclaration
/// @code{.cpp}
/// std::string matches = FindSymbols("WinyunqCodeSytle::FindReferences");
/// @endcode
/// @par 中文
/// 在当前激活项目中按短名、限定名、完整签名或索引 ID 搜索 C++ 符号，返回所有候选符号及其声明文件路径与行号（JSON 字符串），用于在读取或修改前消歧重载。
std::string FindSymbols(std::string_view query);
}
