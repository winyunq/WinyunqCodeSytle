/// @file
/// @brief C++ 符号引用查询接口头文件。
/// @details 对外提供纯字符串入参、JSON 字符串返回的符号使用点查询能力，用于判断符号是否被使用及定位全部引用位置。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 检查当前激活项目中某个 C++ 符号是否被使用并返回全部引用点。
/// @details 通过 Clang AST 匹配全项目编译单元中的语义引用（函数调用、变量读写、成员访问、构造调用与类型引用），自动排除符号自身的声明与定义。
/// @param symbol 符号短名（如 FindReferences）或限定名（如 WinyunqCodeSytle::FindReferences）；为空时抛出异常。
/// @return JSON 字符串：`{"symbol": "...", "used": true|false, "references": [{"file": "...", "line": 1, "column": 1}]}`；按 (file, line, column) 排序去重，used 为 false 即未被使用。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @note 根目录存在 compile_commands.json 时优先使用，否则按 C++17 与 Source/ 目录解析。
/// @warning 需要与 Clang 工具链配套的 clang-query；编译单元解析失败时抛出 std::runtime_error。
/// @see FindSymbols
/// @code{.cpp}
/// std::string result = FindReferences("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string FindReferences(std::string_view symbol);
}
