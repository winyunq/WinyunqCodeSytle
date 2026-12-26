/**
 * @file
 * @brief 判断一个 C++ 符号在项目中是否被使用，并精确列出全部调用与引用位置。
 * @details 用于删改符号或重构前评估真实影响面，避免仅靠文本搜索误删或漏改。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 检索当前激活项目中指定 C++ 符号的全部语义引用位置。
 * @details 用于删除或重构符号前评估影响面；结果排除符号自身的声明与定义并按文件、行、列排序去重。
 * @param symbol 目标符号的短名或限定名。
 * @post 返回按 (file, line, column) 排序去重后的全部语义引用点；不修改任何源文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre symbol 非空且为合法 C++ 符号短名或限定名。
 * @pre 项目编译单元可被当前环境的 Clang 工具链与 clang-query 正常解析。
 * @return JSON 字符串，包含 symbol、used 布尔标记与 references 位置数组。
 * @see FindSymbols
 * @warning 零运行期防御校验；传空符号名或工具链缺失将直接导致查询失败或返回失真结果，后果由调用方自行承担。
**/
std::string FindReferences(std::string_view symbol);
}
