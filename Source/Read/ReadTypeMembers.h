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
 * @brief 列出指定类或结构体的直接基类与全部成员清单。
 * @details 按名称、成员类别与访问权限返回类型结构，用于接口审阅或新增成员前的上下文确认。
 * @param typeName 目标类或结构体名称、限定名或索引标识；未找到或存在歧义时抛出异常。
 * @pre 调用前需先选定激活项目。
 * @return JSON 字符串，包含类型名以及基类与成员列表。
 * @see AddMember
 * @see FindSymbols
 **/
std::string ReadTypeMembers(std::string_view typeName);
}
