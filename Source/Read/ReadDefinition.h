/**
 * @file
 * @brief 直接提取指定 C++ 符号的完整实现源码与起止行号。
 * @details 用于阅读函数逻辑或在修改实现前获取精确边界。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 无条件提取指定 C++ 符号的完整定义源码与起止行号。
 * @details 按索引记录的定义行范围直接切取实现源码，供阅读实现或修改函数体前获取边界。
 * @param symbol 目标符号名、限定名、签名或索引标识。
 * @post 返回完整定义源码及其相对路径与起止行号；不修改任何文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且在当前项目索引中唯一匹配一个已提供定义体的符号（非纯声明）。
 * @pre 定义所在源文件在索引建立后未被外部破坏导致行范围越界。
 * @return JSON 字符串，包含 symbol、path、line、end_line 与 code。
 * @see ReadDeclaration
 * @see EditFunctionBody
 * @warning 零容错回退；目标无定义、存在歧义或索引已过期时直接失败或切取错误片段，后果由调用方自行承担。
**/
std::string ReadDefinition(std::string_view symbol);
}
