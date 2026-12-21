#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief Update a C++ function's parameter signature across its declaration and definition.
/// @details Applies structured parameter additions, removals, or type/default updates using Clang AST
/// bounds so both header declaration and source definition stay synchronized, and writes directly to disk.
/// @param symbol Target function name, qualified name, signature, or index ID.
/// @param signatureJson JSON object specifying signature changes (e.g. `add`, `remove`, or `replace` parameter descriptors).
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see ReadDeclaration
/// @see EditFunctionBody
/// @code{.cpp}
/// std::string res = EditFunctionSignature("MyClass::Run", "{\"add\":[{\"type\":\"int\",\"name\":\"Count\"}]}");
/// @endcode
/// @par 中文
/// 同步修改指定 C++ 函数的声明与定义签名（新增、删除或更新参数）并直接落盘，返回变更 diff（JSON 字符串）。
std::string EditFunctionSignature(std::string_view symbol, std::string_view signatureJson);

/// @brief Replace the full implementation body of an existing C++ function.
/// @details Locates the function's `{ ... }` body range (using Doxygen bounds and Clang AST when needed)
/// and replaces it directly on disk while preserving surrounding formatting.
/// @param symbol Target function name, qualified name, signature, or index ID.
/// @param body Replacement C++ function body (including outer braces `{ ... }`).
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see ReadDefinition
/// @see EditFunctionSignature
/// @code{.cpp}
/// std::string res = EditFunctionBody("MyClass::Reset", "{\n    Value = 0;\n}");
/// @endcode
/// @par 中文
/// 替换指定 C++ 函数的完整函数体并直接落盘，返回实际改动的 diff（JSON 字符串）。
std::string EditFunctionBody(std::string_view symbol, std::string_view body);

/// @brief Append a new member declaration inside an existing C++ class or struct.
/// @details Uses Clang AST to locate the class body closing brace and inserts the member declaration
/// with matching indentation, verifying the updated type parses cleanly before writing to disk.
/// @param typeName Target class or struct name, qualified name, or index ID.
/// @param declaration Complete C++ member declaration to insert (e.g. `int Count = 0;`).
/// @return JSON string with shape `{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`.
/// @pre @ref SelectProject must have configured an active project before calling.
/// @see ReadTypeMembers
/// @code{.cpp}
/// std::string res = AddMember("MyClass", "int MaxRetries = 3;");
/// @endcode
/// @par 中文
/// 在指定类或结构体内新增一条成员声明并直接落盘，插入前通过 Clang 验证语法有效性。
std::string AddMember(std::string_view typeName, std::string_view declaration);
}
