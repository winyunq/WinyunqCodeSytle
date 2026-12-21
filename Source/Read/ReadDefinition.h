/// @file
/// @brief 直接提取指定 C++ 符号的完整实现源码与起止行号。
/// @details 用于阅读函数逻辑或在调用 EditFunctionBody 修改实现前获取精确上下文。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 读取指定 C++ 符号的完整定义源码及起止行号。
/// @details 用于在阅读实现或修改函数体前直接获取精确源码边界。
/// @param symbol 目标符号名、限定名、签名或索引标识，需唯一匹配；无定义或存在歧义时抛出异常。
/// @pre 调用前需先选定激活项目。
/// @return JSON 字符串，包含符号名、相对路径、起止行号与定义源码。
/// @see ReadDeclaration
/// @see EditFunctionBody
std::string ReadDefinition(std::string_view symbol);
}
