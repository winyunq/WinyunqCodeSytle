/**
 * @file
 * @brief 在源文件中对唯一匹配的精确代码片段执行原子替换。
 * @details 要求待替换片段在文件内恰好出现一次，兼顾通用修改能力与防误改安全性。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 在指定源文件中原子替换唯一匹配的精确源码片段并落盘。
 * @details 按字面精确匹配执行单点替换，不做语义重写或格式猜测。
 * @param newCode 替换后的新源码文本。
 * @param oldCode 待替换的精确源码片段。
 * @param path 相对于激活项目根目录的目标源文件路径。
 * @post 目标文件中唯一匹配的 oldCode 被替换为 newCode 并原子落盘。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre path 指向激活项目 Source/ 下已存在且可写的源文件。
 * @pre oldCode 非空且在目标文件中严格精确出现一次。
 * @pre 替换后的文件内容仍保持合法 C++ 语法。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see DeleteCodeFragment
 * @warning 零语法与语义校验；oldCode 未命中或命中多处将直接中断，传入破坏语法的 newCode 将直接写入坏代码，后果由调用方自行承担。
**/
std::string EditSource(std::string_view path, std::string_view oldCode, std::string_view newCode);
}
