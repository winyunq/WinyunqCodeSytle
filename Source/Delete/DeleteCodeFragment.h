/**
 * @file
 * @brief 从源文件中精确删除唯一匹配的代码片段。
 * @details 适用于清理多余代码或局部语句，未唯一匹配时直接拒绝以防误删。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 从指定源文件中原子删除唯一匹配的精确源码片段并落盘。
 * @details 按字面精确匹配执行单点删除，不扫描引用也不补全周边代码。
 * @param code 待删除的精确源码片段。
 * @param path 相对于激活项目根目录的目标源文件路径。
 * @post 目标文件中唯一匹配的 code 被删除并原子落盘。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre path 指向激活项目 Source/ 下已存在且可写的源文件。
 * @pre code 非空且在目标文件中严格精确出现一次。
 * @pre 删除该片段不会破坏周边代码语法或引入未解析引用。
 * @return JSON 字符串，包含 status、files 与 diff。
 * @see EditSource
 * @see DeleteSymbols
 * @warning 零引用检查与语法兜底；code 未命中或命中多处直接中断，误删被依赖代码将直接导致编译失败，后果由调用方自行承担。
**/
std::string DeleteCodeFragment(std::string_view path, std::string_view code);
}
