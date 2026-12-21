/// @file
/// @brief 以语义边界安全修改 C++ 函数签名、函数体或向类内新增成员。
/// @details 借助 Clang AST 同步更新声明与定义并校验语法，解决纯文本替换容易错位或漏改头文件的问题。
#pragma once

#include <string>
#include <string_view>

namespace WinyunqCodeSytle
{
/// @brief 同步修改指定 C++ 函数的声明与定义参数签名并落盘。
/// @details 基于 Clang AST 边界同步更新头文件声明与源文件定义中的参数增删改，并自动清理已移除参数的 @param 注释。
/// @param symbol 目标函数名、限定名、签名或索引 ID。
/// @param signatureJson 描述参数变更的 JSON 对象（如新增、删除或替换参数）。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see ReadDeclaration
/// @see EditFunctionBody
/// @code{.cpp}
/// std::string res = EditFunctionSignature("MyClass::Run", "{"add":[{"type":"int","name":"Count"}]}");
/// @endcode
std::string EditFunctionSignature(std::string_view symbol, std::string_view signatureJson);

/// @brief 替换指定 C++ 函数的完整函数体并落盘。
/// @details 结合索引行范围与 Clang AST 精确定位函数体花括号边界并原地替换，保留周边格式。
/// @param symbol 目标函数名、限定名、签名或索引 ID。
/// @param body 替换后的完整函数体文本（包含外层花括号）。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see ReadDefinition
/// @see EditFunctionSignature
/// @code{.cpp}
/// std::string res = EditFunctionBody("MyClass::Reset", "{ Value = 0; }");
/// @endcode
std::string EditFunctionBody(std::string_view symbol, std::string_view body);

/// @brief 在指定类或结构体内新增一条成员声明并落盘。
/// @details 通过 Clang AST 定位类体闭合位置并按原有缩进插入成员声明，落盘前校验更新后的语法有效性。
/// @param typeName 目标类或结构体名称、限定名或索引 ID。
/// @param declaration 待插入的完整 C++ 成员声明（如 int MaxRetries = 3;）。
/// @return JSON 字符串：`{"status": "applied"|"unchanged", "files": [...], "diff": [...]}`。
/// @pre 调用前需先通过 @ref SelectProject 配置激活项目。
/// @see ReadTypeMembers
/// @code{.cpp}
/// std::string res = AddMember("MyClass", "int MaxRetries = 3;");
/// @endcode
std::string AddMember(std::string_view typeName, std::string_view declaration);
}
