/// @file
/// @brief 在确保无外部引用的前提下，一次性清理符号的声明、定义及前置注释。
/// @details 删除前通过 Clang 扫描全项目引用，杜绝删完符号导致工程编不过的问题；支持批量删除互相引用的死代码。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 在确认无外部引用后删除一个或多个 C++ 符号及其声明、定义与注释。
/// @details 删除前通过 Clang 检查全项目引用（同批次符号间的互相引用不阻塞删除）；若仍有外部引用则不改文件并返回全部引用位置，否则直接落盘删除。
/// @param targetsJson 单个符号名字符串，或符号名/签名/索引 ID 的 JSON 数组。
/// @return 删除成功返回 `{"status": "applied", "files": [...], "diff": [...]}`；仍有外部引用返回 `{"status": "referenced", "remaining_references": [{"path": "...", "line": 1, "symbol": "..."}]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see FindReferences
/// @see DeleteCodeFragment
/// @code{.cpp}
/// std::string res = DeleteSymbols("["MyNamespace::LegacyHelper"]");
/// @endcode
std::string DeleteSymbols(std::string_view targetsJson);
}
