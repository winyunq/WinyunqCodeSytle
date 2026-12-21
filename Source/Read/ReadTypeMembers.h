#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief List direct base types and declared members of a C++ class or struct in the active project.
/// @details Returns every direct base class and member declaration along with its kind (function,
/// variable, typedef, enum, base) and C++ access level (`public`, `protected`, `private`).
/// @param typeName Class or struct name, qualified name, or index ID. Throws `std::runtime_error`
/// if not found or ambiguous.
/// @return JSON string with shape `{"symbol": "...", "members": [{"name": "...", "kind": "...", "access": "..."}]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see AddMember
/// @see FindSymbols
/// @code{.cpp}
/// std::string members = ReadTypeMembers("MyNamespace::MyClass");
/// @endcode
/// @par 中文
/// 列出当前激活项目中指定类或结构体的直接基类与全部成员声明及其访问权限（JSON 字符串）。
std::string ReadTypeMembers(std::string_view typeName);
}
