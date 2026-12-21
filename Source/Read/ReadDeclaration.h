/**
 * @file
 * @brief 在不打开整个源文件的前提下，精确获取指定 C++ 符号的声明签名与位置。
 * @details 适用于快速确认函数参数、返回类型或类声明，减少上下文噪音。
 **/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 读取指定 C++ 符号的声明签名及所在位置。
 * @details 在不读取整份文件的前提下返回目标符号的精简声明与声明位置。
 * @param symbol 目标符号名、限定名、签名或索引标识，需唯一匹配；未找到或存在歧义时抛出异常。
 * @pre 调用前需先选定激活项目。
 * @return JSON 字符串，包含符号名、相对路径、行号与声明文本。
 * @see FindSymbols
 * @see ReadDefinition
 **/
std::string ReadDeclaration(std::string_view symbol);
}
