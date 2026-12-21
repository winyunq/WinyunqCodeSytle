/// @file
/// @brief 直接提取指定 C++ 符号的完整实现源码与起止行号。
/// @details 用于阅读函数逻辑或在调用 EditFunctionBody 修改实现前获取精确上下文。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 读取指定 C++ 符号的完整定义源码及起止行号。
/// @details 从定义所在源文件提取完整实现代码和起止行范围，便于在修改函数体前直接获取精确源码。
/// @param symbol 符号名、限定名、签名或索引 ID，需唯一匹配；无定义或存在重载歧义时抛出异常。
/// @return JSON 字符串：`{"symbol": "...", "path": "...", "line": 1, "end_line": 20, "code": "..."}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see ReadDeclaration
/// @see EditFunctionBody
/// @code{.cpp}
/// std::string def = ReadDefinition("WinyunqCodeSytle::FindReferences");
/// @endcode
std::string ReadDefinition(std::string_view symbol);
}
