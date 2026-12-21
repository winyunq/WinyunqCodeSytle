/// @file
/// @brief 快速查看 C++ 类或结构体的继承关系与全部成员清单及访问权限。
/// @details 无需通读整份头文件即可掌握类型结构，用于接口审阅或新增成员前的上下文确认。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 列出指定类或结构体的直接基类与全部成员声明。
/// @details 返回每个直接基类与成员的名称、类型类别（function、variable、typedef、enum、base）和 C++ 访问权限（public、protected、private）。
/// @param typeName 类或结构体名称、限定名或索引 ID；未找到或存在歧义时抛出异常。
/// @return JSON 字符串：`{"symbol": "...", "members": [{"name": "...", "kind": "...", "access": "..."}]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see AddMember
/// @see FindSymbols
/// @code{.cpp}
/// std::string members = ReadTypeMembers("MyNamespace::MyClass");
/// @endcode
std::string ReadTypeMembers(std::string_view typeName);
}
