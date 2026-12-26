/**
 * @file
 * @brief 快速查看 C++ 类或结构体的继承关系与全部成员清单及访问权限。
 * @details 无需通读整份头文件即可掌握类型结构，用于接口审阅或新增成员前的上下文确认。
**/
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/**
 * @brief 无条件列出指定类、结构体或联合体的直接基类与全部成员清单。
 * @details 直接遍历目标类型的索引成员节点，返回名称、类别与访问权限。
 * @param typeName 目标类、结构体或联合体的名称、限定名或索引标识。
 * @post 返回目标类型的全部直接基类与成员列表；不修改任何文件。
 * @pre 已通过 SelectProject 选定有效的激活项目。
 * @pre typeName 非空且在当前项目索引中唯一匹配一个 class、struct 或 union。
 * @return JSON 字符串，包含 symbol 与 members 数组（name、kind、access）。
 * @see AddMember
 * @see FindSymbols
 * @warning 零类型类别运行期校验；若 typeName 指向非复合类型将直接返回空结果或错误数据，不存在或歧义时直接中断，后果由调用方自行承担。
**/
std::string ReadTypeMembers(std::string_view typeName);
}
