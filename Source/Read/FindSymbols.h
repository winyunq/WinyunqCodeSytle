/// @file
/// @brief 在项目中按名称或签名快速检索 C++ 符号，解决重载消歧与定位声明文件的问题。
/// @details 返回所有候选符号的唯一索引 ID、完整签名与声明行号，作为后续读取或编辑操作的精确入口。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 按短名、限定名、签名或索引 ID 搜索当前项目中的 C++ 符号。
/// @details 扫描当前项目的 Doxygen 符号索引，返回所有去重后的匹配声明及其文件路径与行号，用于在读取或编辑前消歧重载。
/// @param query 符号短名、限定名、完整签名或索引 ID；为空时返回空数组。
/// @return JSON 字符串：`{"symbols": [{"id": "...", "name": "...", "kind": "...", "signature": "...", "path": "...", "line": 1}]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see FindReferences
/// @see ReadDeclaration
/// @code{.cpp}
/// std::string matches = FindSymbols("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string FindSymbols(std::string_view query);
}
